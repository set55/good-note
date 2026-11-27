# 2026-11-27 複習：函式庫、陣列、objdump、struct

> 依[複習排程](../learning/複習排程.md)出 2026-11-27 以前到期的全部題目（每天出完所有到期題），共 **17 列、17 個作答框**；沒有過期的題目。
>
> - **盒子 1**：函式庫 8-3、13-4，陣列 2-1～2-3，objdump 3（11-26 變形題沒答對、自我練習過關，照同一個變形題再考一次）。
> - **盒子 2**：struct 1-1、1-3、2-2、2-3、3-4、4-1、4-2、5-1、5-3、5-5、6-1（照第 10 課自我測驗的原題，11-24 第一次作答）。
>
> **每個小題標了能不能用終端機**：【預測題】看程式推結果，不准編譯執行；【回想題】闔上筆記寫。今天沒有實測題。struct 的原題沒有標籤，今天補上。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 函式庫 8-3、13-4，陣列 2-1～2-3，objdump 3——同一個變形題 | 1 | 2026-11-27 |
| 2 | struct 1-1、1-3、2-2、2-3、3-4、4-1、4-2、5-1、5-3、5-5、6-1 | 2 | 2026-11-27 |

---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 8. 變形題：`tick@plt` 與 `.got.plt` 那一格

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#函式庫-8-變形題tickplt-與-gotplt-那一格)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)（原題用 `liblogger.so` 的 `log_msg`）

> 8-1、8-2 下次 12-26，今天不考。

`libcounter.so` 的 `run2()` 呼叫 `tick()` 兩次，`tick()` 讀寫全域變數 `calls`；主程式 `drive.c` 只呼叫 `run2()`。（檔案：[`counter.c`](../small-project/s1-07-libraries/examples/counter/counter.c)、[`drive.c`](../small-project/s1-07-libraries/examples/counter/drive.c)）

```c
/* counter.c */
#include <stdio.h>

int calls = 0;

void tick(const char *who)
{
	calls = calls + 1;
	printf("%s %d\n", who, calls);
}

void run2(void)
{
	tick("first");
	tick("second");
}
```

```c
/* drive.c */
void run2(void);

int main(void)
{
	run2();
	return 0;
}
```

編譯：`gcc -Wall -fPIC -c counter.c -o counter.pic.o && gcc -shared counter.pic.o -o libcounter.so && gcc -Wall drive.c -L. -lcounter -Wl,-rpath,'$ORIGIN' -o drive`

`objdump -d --no-show-raw-insn libcounter.so` 的三段（`objdump` 原本在 `jmp`、`mov` 右邊印的 `# …` 註解拿掉了，中文註解是加上去的）：

```asm
0000000000001060 <tick@plt>:
    1060:	endbr64                            ← 間接跳躍的保護標記，可以忽略
    1064:	jmp    *0x2f96(%rip)               ← 跳到「%rip 加 0x2f96 那格裡存的位址」
    106a:	nopw   0x0(%rax,%rax,1)            ← 不做事的填充指令

0000000000001139 <tick>:
    1139:	endbr64
    ...
    1149:	mov    0x2e80(%rip),%rax           ← 從 %rip 加 0x2e80 的地方讀 8 byte 放進 %rax
    1150:	mov    (%rax),%eax                 ← 照 %rax 裡的位址讀 4 byte（calls 的值）
    1152:	lea    0x1(%rax),%edx              ← %edx = calls + 1
    ...

0000000000001185 <run2>:
    ...
    1197:	call   1060 <tick@plt>             ← 第一次呼叫 tick（參數 "first"）
    ...
    11a6:	call   1060 <tick@plt>             ← 第二次呼叫 tick（參數 "second"）
```

`readelf -SW libcounter.so` 的幾個區段、`readelf -r libcounter.so` 的兩個重定位項目：

```text
  [11] .plt              PROGBITS        0000000000001020 001020 000030 10  AX  0   0 16
  [13] .plt.sec          PROGBITS        0000000000001060 001060 000020 10  AX  0   0 16
  [22] .got              PROGBITS        0000000000003fc0 002fc0 000028 08  WA  0   0  8
  [23] .got.plt          PROGBITS        0000000000003fe8 002fe8 000028 08  WA  0   0  8
000000003fd0  000600000006 R_X86_64_GLOB_DAT 000000000000401c calls + 0
000000004000  000700000007 R_X86_64_JUMP_SLO 0000000000001139 tick + 0
```

`objdump -s -j .got.plt libcounter.so`（檔案裡的內容，每行開頭是位址，後面每 4 byte 一組）：

```text
 3fe8 003e0000 00000000 00000000 00000000  .>..............
 3ff8 00000000 00000000 30100000 00000000  ........0.......
 4008 40100000 00000000                    @.......
```

#### 函式庫 8-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-3-全域變數為什麼不能用這種第一次用到才查的方式一定要載入時就把-got-那格填好)）假設 `ld.so` 把 `calls` 那一格（`0x3fd0`，在檔案裡是 0）也留到「第一次用到才填」，載入時不填。執行到 `1150` 那行 `mov (%rax),%eax` 時，`%rax` 是多少、這一行的結果是什麼？決定「函式可以延後填、變數不行」的是哪一件事？寫一句。

```
1. 0, eax = 0
2. 函式可以跳到jmp程式碼,讓ld.so去找正確的位址, mov只有做寫入的動作,ld.so介入不了
```

### 函式庫 13. 變形題：兩個 `.so`，讀到時清單裡有誰

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#函式庫-13-變形題兩個-so讀到時清單裡有誰)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13---as-needed讀到-so-那一刻的清單)（原題用一個 `libtxt.so`）

> 13-1、13-2 下次 12-26，13-3 下次 12-10，今天不考。

三個檔案：`area()` 呼叫 `sq()`，`main.c` 只呼叫 `area`；另外有一個什麼都不呼叫的 `none.c`（檔案：[`examples/order2/`](../small-project/s1-07-libraries/examples/order2/)）：

```c
/* sq.c */
long sq(long x)
{
	return x * x;
}
```

```c
/* area.c */
long sq(long x);

long area(long side)
{
	return sq(side);
}
```

```c
/* main.c */
#include <stdio.h>

long area(long side);

int main(void)
{
	printf("%ld\n", area(7));
	return 0;
}
```


```c
/* none.c */
int main(void)
{
	return 0;
}
```

做成兩個 `.so`（`libarea.so` 做的時候**沒有**連 `libsq.so`，所以 `sq` 在 `libarea.so` 裡是未定義符號）：`gcc -Wall -fPIC -shared sq.c -o libsq.so && gcc -Wall -fPIC -shared area.c -o libarea.so`。Ubuntu 的 gcc 預設傳 `--as-needed`。

13-4 用的靜態函式庫：`libsq.a` 只有 `sq.o`，`libarea.a` 只有 `area.o`，建法：`gcc -Wall -c sq.c area.c && ar rcs libsq.a sq.o && ar rcs libarea.a area.o`。

#### 函式庫 13-4. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13-4-把-libtxtso-換成同樣三個-o-做成的-libtxta並刪掉-libtxtsogcc--wall--l--wl--no-as-needed--ltxt-mainc--o-app_a-會成功嗎為什麼)）改回上面 13-4 用的 `libsq.a`、`libarea.a`（`.so` 刪掉）。`gcc -Wall -L. -Wl,--no-as-needed -lsq -larea main.c -o app_a` 會成功嗎？失敗的話，`undefined reference to` 的是哪個符號？

```
```

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 2. 變形題：`double` 陣列傳進 `average`

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#陣列-2-變形題double-陣列傳進-average)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-陣列傳進函式之後)（原題用筆記的 `decay.c`，`int a[10]`）

有人寫了一個算平均的函式，參數還特地寫成 `double t[6]`（檔案：[`temps.c`](../small-project/s1-03-arrays-pointers/examples/temps/temps.c)），編譯：`gcc -Wall -Wextra -O0 temps.c -o temps && ./temps`（gcc 會給一個警告，但照樣編出執行檔）。

```c
/* temps.c */
#include <stdio.h>

double average(double t[6])
{
	size_t n = sizeof t / sizeof t[0];
	double sum = 0;

	for (size_t i = 0; i < n; i++)
		sum += t[i];
	return sum / n;
}

int main(void)
{
	double t[6] = {10, 20, 30, 40, 50, 60};

	printf("%zu %zu\n", sizeof t, sizeof t[0]);
	printf("%.1f\n", average(t));
	printf("%p %p %p\n", (void *)t, (void *)(t + 1), (void *)(&t + 1));
	return 0;
}
```

#### 陣列 2-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-1-int-a10-在-main-裡-sizeof-a-是-40傳進-void-fint-a-之後-sizeof-a-變成-8為什麼)）`./temps` 的第一行、第二行各印什麼？

```
```

#### 陣列 2-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-2-這件事對怎麼設計接收陣列的函式有什麼影響)）`average` 算錯了。指出錯的是哪一行，再寫出改好的兩行：改好的 `average` 函式頭（`double average(…)` 那一行），和改好的 `main` 裡呼叫 `average` 的那一行（2026-11-26 題目措辭改清楚，內容沒變）。

```
```

#### 陣列 2-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-3-a-和-a-印出來的位址一樣它們差在哪裡)）第三行的第一個 `%p` 印出 `0x7ffe53208a20`，第二個、第三個各是多少？

```
```

## objdump：[objdump能不能代替ldd找依賴庫-需求單與實際載入](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html)

### objdump 3. 變形題：只把執行檔複製走

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#objdump-3-變形題只把執行檔複製走)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)（原題是沒寫 `rpath`）

在 `/home/me/proj/` 下做 `lib/libfoo.so` 和用它的 `app`，這次有寫 `rpath`（檔案：[`examples/origin/`](../small-project/s1-01-hello-compile/examples/origin/)）：

```c
/* foo_v1.c */
const char *foo_version(void)
{
	return "v1";
}
```

```c
/* main.c */
#include <stdio.h>

const char *foo_version(void);

int main(void)
{
	printf("%s\n", foo_version());
	return 0;
}
```

```sh
cd /home/me/proj
gcc -Wall -fPIC -shared foo_v1.c -o lib/libfoo.so
gcc -Wall main.c -Llib -lfoo -Wl,-rpath,'$ORIGIN/lib' -o app
./app                       # 印 v1
mkdir -p /home/me/elsewhere
cp app /home/me/elsewhere/  # 只複製 app，沒有複製 lib/
cd /home/me/elsewhere
```

#### objdump 3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)）在 `/home/me/elsewhere` 裡：(1) `./app` 印 `v1` 還是出錯？(2) `objdump -p app | grep -E 'NEEDED|RUNPATH'` 印出哪幾行（寫每行的值）？(3) `ldd ./app | grep foo` 印出什麼？

```
```

## struct：[struct與函式指標-記憶體版面與對齊、union、enum、const與操作表](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)

### struct 1. 尾巴的 padding 與 `packed`

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#1-尾巴的-padding-與-packed)（11-24 第一次作答）

> 1-2 下次 11-28，今天不考。

```c
struct tail {
	int i;
	char c;
};

struct tight {
	int i;
	char c;
} __attribute__((packed));
```

#### struct 1-1. 【預測題】`struct tail t[2];` 的 `(char *)&t[1].i - (char *)&t[0]` 是多少？假設 `struct tail` 尾巴不補、大小是 5，`t[1].i` 從陣列開頭 `&t[0]` 算起的偏移會是多少？它是不是 4 的倍數？

```
```

#### struct 1-3. 【預測題】下面這個 `struct` 是 24 byte。只能調整欄位順序（不准用 `packed`），`sizeof` 最小能到多少？寫出一個順序。原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？

```c
struct s {
	char a;
	long b;
	char c;
};
```

**第 1 次（2026-11-27）**

```
```

### struct 2. 從組合語言看欄位存取

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#2-從組合語言看欄位存取)（11-24 第一次作答）

> 2-1 下次 11-28，今天不考。

下面是 `access.c` 的兩個函式與它們的 `-O2` 組合語言（`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none access.c`；檔案：[`access.c`](../small-project/s1-10-struct-fnptr/examples/access/access.c)）。

```c
struct point {
	int x;
	int y;
};

struct rec {
	char tag;
	int id;
	int score;
};

int get_y_val(struct point p)
{
	return p.y;
}

int nth_score(struct rec *r, long i)
{
	return r[i].score;
}
```

```asm
get_y_val:
	shrq	$32, %rdi         # %rdi 邏輯右移 32 位
	movl	%edi, %eax        # 取低 4 byte 當回傳值
	ret
nth_score:
	leaq	(%rsi,%rsi,2), %rax   # %rax = %rsi + %rsi*2
	movl	8(%rdi,%rax,4), %eax  # %eax = 位址 %rdi + %rax*4 + 8 的 4 byte
	ret
```

#### struct 2-2. 【預測題】把 `struct rec` 的 `char tag;` 改成 `long tag;`，其他不變。`sizeof(struct rec)` 變成多少？`score` 的偏移變成多少？

```
```

#### struct 2-3. 【預測題】再寫一個 `int get_x_val(struct point p) { return p.x; }`，同樣用 `-O2` 編譯，它的組合語言是哪幾行？

```
```

### struct 3. `const` 與 `volatile`

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#3-const-與-volatile)（11-24 第一次作答）

> 3-1～3-3 下次 11-28，今天不考。

#### struct 3-4. 【預測題】對或錯？「把共用的計數器宣告成 `volatile int`，兩條執行緒各做 `count++` 100 萬次，結果一定是 200 萬。」錯的話，用一句話寫出結果會怎樣、是哪一步出事。

```
```

### struct 4. `union` 與 `enum`

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#4-union-與-enum)（11-24 第一次作答）

> 4-3 下次 11-28，今天不考。

#### struct 4-1. 【預測題】寫 `w.f = 9.0f;` 之後，用 `w.u` 讀是 `0x41100000`。在 x86 上用 `w.b[0]`～`w.b[3]` 讀，依序是哪四個 byte？`sizeof(union word)` 是多少？

```c
union word {
	uint32_t u;
	float f;
	unsigned char b[4];
};
```

**第 1 次（2026-11-27）**

```
```

#### struct 4-2. 【預測題】下面的程式想印出 `float 1.5`，實際印出 `int 1069547520`。指出錯的那一行，寫出改好的那一行。

```c
#include <stdio.h>

enum kind { K_INT, K_FLOAT };

struct value {
	enum kind kind;
	union {
		int i;
		float f;
	};
};

static void print_value(const struct value *v)
{
	switch (v->kind) {
	case K_INT:
		printf("int %d\n", v->i);
		break;
	case K_FLOAT:
		printf("float %g\n", v->f);
		break;
	}
}

int main(void)
{
	struct value v;

	v.kind = K_INT;
	v.f = 1.5f;
	print_value(&v);
	return 0;
}
```

**第 1 次（2026-11-27）**

```
```

### struct 5. 函式指標與操作表

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#5-函式指標與操作表)（11-24 第一次作答）

> 5-2、5-4 下次 11-28，今天不考。

5-3 用的 `devread.c`（筆記第七節，檔案：[`devread.c`](../small-project/s1-10-struct-fnptr/examples/devops/devread.c)）：有一張操作表，`main` 用 `find_dev` 在 `devices[]` 裡用 `strcmp` 找名字，找到那一列再呼叫 `dev->read(buf, sizeof(buf))`；`main` 和 `find_dev` 裡沒有任何裝置的名字。

```c
struct dev_ops {
	const char *name;
	size_t (*read)(unsigned char *buf, size_t n);
};

static const struct dev_ops devices[] = {
	{ .name = "zero",  .read = zero_read },
	{ .name = "count", .read = count_read },
	{ .name = "null",  .read = null_read },
};
```

#### struct 5-1. 【回想題】`int (*op)(int, int);` 和 `int *op(int, int);` 各宣告了什麼？各用一句話寫。

```
```

#### struct 5-3. 【回想題】要加一個新裝置 `random`，要改哪幾個地方？列出來就好（不用寫程式碼）。

```
```

#### struct 5-5. 【預測題】`indirect.c`（檔案：[`indirect.c`](../small-project/s1-10-struct-fnptr/examples/fnptr/indirect.c)）的 `dev_read`，`-O2` 編成下面的組合語言。兩個 `8` 各是哪個欄位的偏移？如果在 `struct ops` 的 `open` **前面**再加一個 `int (*close)(void);`，`jmp` 那一行會變成什麼？

```c
struct ops {
	int (*open)(void);
	int (*read)(char *buf, int n);
};

struct dev {
	const char *name;
	const struct ops *ops;
};

int dev_read(struct dev *d, char *buf, int n)
{
	return d->ops->read(buf, n);
}
```

```asm
dev_read:
	movq	%rdi, %rax            # %rax = d
	movq	%rsi, %rdi            # buf 變成第 1 個參數
	movl	%edx, %esi            # n 變成第 2 個參數
	movq	8(%rax), %rax
	jmp	*8(%rax)
```

**第 1 次（2026-11-27）**

```
```

### struct 6. 位元的位置與端序

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#6-位元的位置與端序)（11-24 第一次作答）

> 6-2、6-3 下次 11-28，今天不考。

```c
unsigned int x = 0x12345678;
unsigned int a = x & 0xff;
unsigned int b = *(unsigned char *)&x;
```

#### struct 6-1. 【預測題】在 x86（小端序）上，`a`、`b` 各是多少？

```
```
