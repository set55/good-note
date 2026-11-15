# s1-10 自我測驗作答

> 第 ① 站第 10 課的自我測驗寫在這裡。題目從筆記複製過來；參考答案寫在筆記每題下面（HTML 版預設收起，寫完再打開）。
>
> **怎麼寫**：直接在每題下面的空白區塊裡作答，**闔上筆記、用自己的話**（把 `YYYY-MM-DD` 換成作答日期）。寫完跟 Claude 說「幫我批改」。
> 批改與參考答案會寫在你的答案下方，**不重答**：不是「對」的小題要在批改下方的自我練習框重寫，練到 Claude 判定算對才過關；全部過關後整份才進複習排程。
>
> **複習**：間隔複習的作答寫在 repo 根目錄的 [`review/`](../../review/README.md)（每天一個檔），排程見 [複習排程](../../learning/複習排程.md)。本檔只放第一次作答。
>
> **順序**：讀完筆記 → 寫[作業](./README.md) → 作業不對的小題練到過關 → 再寫這份測驗。

## 目錄

| 測驗 | 對應筆記 | 狀態 |
|---|---|---|
| [第 10 課：`struct`、`union`、`enum`、`const` 與函式指標](#未答第-10-課structunionenumconst-與函式指標) | [struct與函式指標-記憶體版面與對齊、union、enum、const與操作表](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#自我測驗) | 未答 |

---

## 未答：第 10 課：`struct`、`union`、`enum`、`const` 與函式指標

> 題目來自 [struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)。
> 每題拆成小題（`N-M`），每個小題各有一個作答框；整題共用的程式碼附在大題開頭，只給某幾個小題用的情境放在第一個用到它的小題下面。批改寫在該小題的作答框正下方。

### 1. 尾巴的 padding 與 `packed`

下面兩個 `struct` 欄位一樣，差在第二個加了 `packed`。`sizeof(struct tail)` 是 8、`sizeof(struct tight)` 是 5。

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

#### 1-1. `struct tail` 尾巴那 3 byte 為什麼要補？如果大小是 5，`struct tail t[2];` 的 `t[1].i` 會有什麼問題？

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-2. `struct tight p[2];` 之後寫 `int *ip = &p[1].i;`，gcc 為什麼警告？為什麼在 x86 上照樣跑得出正確結果，換一個架構卻可能當掉？

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-3. 情境題：同事想把 kernel 裡一個很常用的 `struct { char a; long b; char c; }`（24 byte）加上 `packed` 省空間。你會建議怎麼做？為什麼不用 `packed`？什麼情況才該用 `packed`？

**第 1 次（YYYY-MM-DD）**
```
```

### 2. 從組合語言看欄位存取

下面是 `access.c` 的兩個函式與它們的 `-O2` 組合語言（`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none access.c`；檔案：[`access.c`](./examples/access/access.c)）。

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

#### 2-1. `nth_score` 的 `movl` 讀的是哪個位址（用 `r`、`i` 表示）？為什麼要先 `leaq` 算 `3i`、再在定址模式裡乘 4，而不直接乘 12？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-2. 定址模式裡的 `8` 代表什麼？為什麼是 8 而不是 5（`char` 1 byte＋`int` 4 byte）？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-3. `get_y_val` 為什麼要 `shrq $32`？kernel 為什麼幾乎都傳 `struct` 的指標而不是整個 `struct`？

**第 1 次（YYYY-MM-DD）**
```
```

### 3. `const` 與 `volatile`

#### 3-1. `-O0` 時，為什麼寫 `local` 沒事、寫 `limit` 卻 segfault？

> 題目：`castaway.c`（檔案：[`castaway.c`](./examples/const/castaway.c)，下面省略了字串常數那兩行）用轉型拿掉 `const` 再寫。`-O0` 編譯執行印出 `local = 6, *p = 6`、`about to write limit`，然後結束狀態 139；`-O2` 印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。`-O0` 時，為什麼寫 `local` 沒事、寫 `limit` 卻 segfault？

```c
#include <stdio.h>

static const int limit = 100;

int main(void)
{
	const int local = 5;
	int *p = (int *)&local;

	*p = 6;
	printf("local = %d, *p = %d\n", local, *p);

	int *q = (int *)&limit;
	printf("about to write limit\n");
	fflush(stdout);
	*q = 200;
	printf("limit = %d\n", limit);
	return 0;
}
```

編譯：`gcc -Wall -Wextra -O0 castaway.c -o castaway`（`-O2` 版把 `-O0` 換成 `-O2`）

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-2. （承上）`-O2` 時，為什麼同一個位址會印出 `local = 5`、`*p = 6` 兩個不同的值？為什麼 `*q = 200` 沒有 segfault？

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-3. `flag` 是 0 時，`wait_flag` 為什麼會永遠卡住，即使別的執行緒後來把 `flag` 設成 1？`volatile` 讓編譯器做了什麼不一樣的事？

> 題目：`volatile.c`（檔案：[`volatile.c`](./examples/volatile/volatile.c)）的兩個函式在 `-O2` 編成下面的組合語言。`flag` 是 0 時，`wait_flag` 為什麼會永遠卡住，即使別的執行緒後來把 `flag` 設成 1？`volatile` 讓編譯器做了什麼不一樣的事？

```c
int flag;
volatile int vflag;

void wait_flag(void)  { while (!flag) ; }
void wait_vflag(void) { while (!vflag) ; }
```

```asm
wait_flag:
	movl	flag(%rip), %eax      # 讀 flag
	testl	%eax, %eax
	jne	.L1                   # 不是 0 就跳到 ret
.L3:
	jmp	.L3                   # 跳回自己
.L1:
	ret
wait_vflag:
.L6:
	movl	vflag(%rip), %eax     # 讀 vflag
	testl	%eax, %eax
	je	.L6                   # 是 0 就跳回 .L6
	ret
```

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-4. kernel 為什麼不鼓勵把共用的變數宣告成 `volatile`？真的要確保某一次讀一定去讀記憶體時，kernel 用什麼？

**第 1 次（YYYY-MM-DD）**
```
```

### 4. `union` 與 `enum`

#### 4-1. 為什麼 `b` 的順序跟 `u` 的十六進位看起來是反的？為什麼 `sizeof(union word)` 是 4 而不是 4＋4＋4？

> 題目：寫 `w.f = 9.0f;` 之後，用 `w.u` 讀是 `0x41100000`，用 `w.b[0]`～`w.b[3]` 讀是 `00 00 10 41`。為什麼 `b` 的順序跟 `u` 的十六進位看起來是反的？為什麼 `sizeof(union word)` 是 4 而不是 4＋4＋4？

```c
union word {
	uint32_t u;
	float f;
	unsigned char b[4];
};
```

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-2. 下面的 `struct value` 為什麼需要 `kind` 這個欄位？拿掉它，`print_value` 會遇到什麼問題？

```c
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
```

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-3. `enum color { RED, GREEN, BLUE };`，寫 `enum color c = 42;` 沒有任何警告。既然 C 不檢查範圍，`enum` 比 `#define` 好在哪裡？kernel 對 `enum` 做 `switch` 時為什麼不寫 `default`？

**第 1 次（YYYY-MM-DD）**
```
```

### 5. 函式指標與操作表

#### 5-1. `int (*op)(int, int);` 和 `int *op(int, int);` 各宣告了什麼？括號為什麼不能省？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-2. 下面的排序為什麼把 −2147483648 排到最後？比較函式要怎麼寫才不會出錯？

> 題目：下面的程式（檔案：[`badcmp.c`](./examples/fnptr/badcmp.c)，編譯：`gcc -Wall -Wextra badcmp.c -o badcmp`）執行結果是 `-7 0 5 42 2147483647 -2147483648`。排序為什麼把 −2147483648 排到最後？比較函式要怎麼寫才不會出錯？

```c
#include <stdio.h>
#include <stdlib.h>

static int cmp_sub(const void *a, const void *b)
{
	return *(const int *)a - *(const int *)b;
}

int main(void)
{
	int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
	size_t n = sizeof(v) / sizeof(v[0]);

	qsort(v, n, sizeof(v[0]), cmp_sub);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	return 0;
}
```

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-3. 情境題：要加一個新裝置 `random`，要改哪些地方？為什麼 `main` 不用改？這張表為什麼要宣告成 `const`？

> 題目：筆記第七節的 `devread.c`（檔案：[`devread.c`](./examples/devops/devread.c)）有一張 `static const struct dev_ops devices[]`（`zero`、`count`、`null` 三列，每列是名字和一個 `read` 函式指標），`main` 用 `find_dev` 找到那一列再呼叫 `dev->read(buf, sizeof(buf))`。要加一個新裝置 `random`，要改哪些地方？為什麼 `main` 不用改？這張表為什麼要宣告成 `const`？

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

static const struct dev_ops *find_dev(const char *name)
{
	for (size_t i = 0; i < sizeof(devices) / sizeof(devices[0]); i++)
		if (strcmp(devices[i].name, name) == 0)
			return &devices[i];
	return NULL;
}

int main(int argc, char *argv[])
{
	const struct dev_ops *dev;
	unsigned char buf[8];

	if (argc != 2) {
		fprintf(stderr, "usage: devread DEVICE\n");
		return 2;
	}
	dev = find_dev(argv[1]);
	if (!dev) {
		fprintf(stderr, "devread: no such device '%s'\n", argv[1]);
		return 1;
	}
	for (int round = 0; round < 2; round++) {
		size_t got = dev->read(buf, sizeof(buf));

		printf("%s: read %zu:", dev->name, got);
		for (size_t i = 0; i < got; i++)
			printf(" %02x", buf[i]);
		putchar('\n');
	}
	return 0;
}
```

（`zero_read`、`count_read`、`null_read` 三個函式的完整內容見檔案連結；這題用不到它們的內容。）

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-4. 透過函式指標呼叫是 `call *%rcx`，一般呼叫是 `call add`，兩者差在哪？`dev_read` 的 `-O2` 版是 `movq 8(%rax), %rax` 接 `jmp *8(%rax)`，這兩個 `8` 各是什麼？

> 題目：`indirect.c`（檔案：[`indirect.c`](./examples/fnptr/indirect.c)）的 `dev_read`，`-O2` 編成下面的組合語言。透過函式指標呼叫是 `call *%rcx`，一般呼叫是 `call add`，兩者差在哪？這兩個 `8` 各是什麼？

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

**第 1 次（YYYY-MM-DD）**
```
```

### 6. 位元的位置與端序

```c
unsigned int x = 0x12345678;
unsigned int a = x & 0xff;
unsigned int b = *(unsigned char *)&x;
```

#### 6-1. 在 x86（小端序）上，`a`、`b` 各是多少？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-2. 換到大端序的機器，`a`、`b` 哪一個會變？為什麼另一個不會變？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-3. 驅動程式要描述裝置暫存器（例如「第 4～7 位是鮑率除數」）時，為什麼用遮罩而不用位元欄位？

**第 1 次（YYYY-MM-DD）**
```
```
