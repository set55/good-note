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
>
> 2026-11-18 照新題型重出：大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好，不用附理由；寫著「哪一個機制？寫一句」的小題才寫理由，而且只要一句。

### 1. 尾巴的 padding 與 `packed`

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

#### 1-1. 預測：`struct tail t[2];` 的 `(char *)&t[1].i - (char *)&t[0]` 是多少？假設 `struct tail` 尾巴不補、大小是 5，`t[1].i` 的偏移會是多少？它是不是 4 的倍數？

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-2. `int *ip = &p[1].i;` 在 x86 上跑得對、換到某些架構會當掉——決定這個差別的是哪一個機制？寫一句。

> 題目：`struct tight p[2];` 之後寫 `int *ip = &p[1].i;`，gcc 會警告。同一支程式在 x86 上跑得出正確結果，換到某些架構卻會當掉——決定這個差別的是哪一個機制？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-3. 只能調整欄位順序，`sizeof` 最小能到多少？寫出一個順序。原本的順序加上 `packed`，`sizeof` 是多少？

> 題目：下面這個 `struct` 是 24 byte。只能調整欄位順序（不准用 `packed`），`sizeof` 最小能到多少？寫出一個順序。原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？

```c
struct s {
	char a;
	long b;
	char c;
};
```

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

#### 2-1. `nth_score` 的 `movl` 讀的是哪個位址？用 `r`、`i` 寫成一個式子。

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-2. 預測：把 `char tag;` 改成 `long tag;`，`sizeof(struct rec)` 與 `score` 的偏移各變成多少？

> 題目：預測：把 `struct rec` 的 `char tag;` 改成 `long tag;`，其他不變。`sizeof(struct rec)` 變成多少？`score` 的偏移變成多少？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-3. 預測：`get_x_val` 的 `-O2` 組合語言是哪幾行？

> 題目：預測：再寫一個 `int get_x_val(struct point p) { return p.x; }`，同樣用 `-O2` 編譯，它的組合語言是哪幾行？

**第 1 次（YYYY-MM-DD）**
```
```

### 3. `const` 與 `volatile`

#### 3-1. 預測：`-O0` 編譯執行，會印出哪幾行？結束狀態是多少？

> 題目：`castaway.c`（檔案：[`castaway.c`](./examples/const/castaway.c)，下面省略了字串常數那兩行）用轉型拿掉 `const` 再寫。預測：`gcc -Wall -Wextra -O0 castaway.c -o castaway` 編譯執行，會印出哪幾行？結束狀態是多少？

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-2. （承上）`-O2` 時同一個位址印出兩個值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。

> 題目：（承上）改用 `-O2` 編譯，印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。同一個位址印出兩個不同的值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-3. 抓錯：指出讓 `wait_flag` 卡住的那一行；寫兩種 C 的改法（改宣告、kernel 的寫法）。

> 題目：`volatile.c`（檔案：[`volatile.c`](./examples/volatile/volatile.c)）的 `wait_flag` 在 `-O2` 編成下面的組合語言。`flag` 是 0 時，`wait_flag` 永遠卡住，即使別的執行緒後來把 `flag` 設成 1。指出組合語言裡讓它卡住的那一行；再寫兩種 C 的改法：一種改宣告、一種是 kernel 的寫法，只改迴圈裡那一次讀。

```c
int flag;

void wait_flag(void) { while (!flag) ; }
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
```

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-4. 對或錯？「`volatile int` 計數器，兩條執行緒各 `count++` 100 萬次，結果一定是 200 萬。」錯的話寫出結果會怎樣、是哪一步出事。

> 題目：對或錯？「把共用的計數器宣告成 `volatile int`，兩條執行緒各做 `count++` 100 萬次，結果一定是 200 萬。」錯的話，用一句話寫出結果會怎樣、是哪一步出事。

**第 1 次（YYYY-MM-DD）**
```
```

### 4. `union` 與 `enum`

#### 4-1. 預測：`w.b[0]`～`w.b[3]` 依序是哪四個 byte？`sizeof(union word)` 是多少？

> 題目：寫 `w.f = 9.0f;` 之後，用 `w.u` 讀是 `0x41100000`。在 x86 上用 `w.b[0]`～`w.b[3]` 讀，依序是哪四個 byte？`sizeof(union word)` 是多少？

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

#### 4-2. 抓錯：想印 `float 1.5`、實際印出 `int 1069547520`。指出錯的那一行，寫出改好的那一行。

> 題目：下面的程式想印出 `float 1.5`，實際印出 `int 1069547520`。指出錯的那一行，寫出改好的那一行。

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-3. 預測：加了 `PURPLE`、`switch` 沒改，編譯有沒有警告、指出什麼？原本就有 `default` 的話呢？

> 題目：下面的 `name` 原本只有 `RED`、`GREEN`、`BLUE` 三個值，後來有人在 `enum` 加了 `PURPLE`，`switch` 沒有改。`gcc -Wall -Wextra sw.c -o sw` 編譯會不會有警告？有的話，警告指出什麼？如果 `switch` 裡原本就有 `default: return "?";`，編譯會不會有警告？

```c
#include <stdio.h>

enum color { RED, GREEN, BLUE, PURPLE };

static const char *name(enum color c)
{
	switch (c) {
	case RED:
		return "red";
	case GREEN:
		return "green";
	case BLUE:
		return "blue";
	}
	return "?";
}

int main(void)
{
	puts(name(PURPLE));
	return 0;
}
```

**第 1 次（YYYY-MM-DD）**
```
```

### 5. 函式指標與操作表

#### 5-1. `int (*op)(int, int);` 和 `int *op(int, int);` 各宣告了什麼？各用一句話寫。

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-2. 抓錯：`cmp_sub` 把 −2147483648 排到最後。指出錯的那一行，寫出改好的那一行。

> 題目：下面的程式（檔案：[`badcmp.c`](./examples/fnptr/badcmp.c)，編譯：`gcc -Wall -Wextra badcmp.c -o badcmp`）執行結果是 `-7 0 5 42 2147483647 -2147483648`，把 −2147483648 排到最後。指出錯的那一行，寫出改好的那一行。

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

#### 5-3. 加一個新裝置 `random`，要改哪幾個地方？列出來就好。

> 題目：筆記第七節的 `devread.c`（檔案：[`devread.c`](./examples/devops/devread.c)）有一張操作表，`main` 用 `find_dev` 在 `devices[]` 裡用 `strcmp` 找名字，找到那一列再呼叫 `dev->read(buf, sizeof(buf))`；`main` 和 `find_dev` 裡沒有任何裝置的名字。要加一個新裝置 `random`，要改哪幾個地方？列出來就好（不用寫程式碼）。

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-4. （承上）`devices[]` 宣告成 `const`，決定性的好處是什麼？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-5. 預測：`dev_read` 的兩個 `8` 各是哪個欄位的偏移？在 `open` 前面加 `close` 後，`jmp` 那一行變成什麼？

> 題目：`indirect.c`（檔案：[`indirect.c`](./examples/fnptr/indirect.c)）的 `dev_read`，`-O2` 編成下面的組合語言。兩個 `8` 各是哪個欄位的偏移？如果在 `struct ops` 的 `open` **前面**再加一個 `int (*close)(void);`，`jmp` 那一行會變成什麼？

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

#### 6-1. 預測：在 x86（小端序）上，`a`、`b` 各是多少？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-2. 預測：換到大端序的機器，`a`、`b` 各是多少？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-3. 驅動程式描述裝置暫存器用遮罩、不用位元欄位——決定這件事的是哪一個機制？寫一句。

> 題目：驅動程式要描述裝置暫存器（例如「第 4～7 位是鮑率除數」）時用遮罩、不用位元欄位。決定這件事的是哪一個機制？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```
