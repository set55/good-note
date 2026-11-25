# 2026-11-25 複習：struct、位元、多檔、組語、wc、組語二、函式庫、ELF

> 依[複習排程](../learning/複習排程.md)出 2026-11-25 以前到期的全部題目（每天出完所有到期題），共 **31 列、31 個作答框**；沒有過期的題目。
>
> - **盒子 1**：struct 1-2、2-1、3-1、3-2、3-3、4-3、5-2、5-4、6-2、6-3（第 10 課自我測驗 11-24 不是「對」、自我練習過關的小題，第一次複習）。
> - **盒子 2**：位元 4-2，多檔 6-3，組語 6-2，wc 7-1，組語二 2-3（組語 6-2、組語二 2-3 照 11-22 考過的同一個變形題）。
> - **盒子 3**：位元 1-2、2-1、2-2、2-3、3-1、3-2、6-2、6-3、7-2、7-3。
> - **盒子 4 考變形題**：函式庫 6-1～6-5，ELF 1。標題開頭寫「（變形題，[原題](…)）」，點「原題」跳到上次考原題的 [11-11 複習](./2026-11-11-函式庫-ELF.md)。答案都在本機實際跑過。
>
> **依新題型改寫**（多原因的「為什麼」改成只問一個機制）：wc 7-1。筆記〈自我測驗〉的原題與核心關鍵同步改，盒子不變；標題裡標「（2026-11-25 依新題型改寫）」。
> **每個小題標了能不能用終端機**：【預測題】看程式推結果，不准編譯執行；【回想題】闔上筆記寫；【實測題】可以到終端機跑（今天沒有實測題）。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | struct 1-2、2-1、3-1、3-2、3-3、4-3、5-2、5-4、6-2、6-3 | 1 | 2026-11-25 |
| 2 | 位元 4-2，多檔 6-3，組語 6-2，wc 7-1，組語二 2-3 | 2 | 2026-11-25 |
| 3 | 位元 1-2、2-1、2-2、2-3、3-1、3-2、6-2、6-3、7-2、7-3 | 3 | 2026-11-25 |
| 4 | 函式庫 6-1～6-5，ELF 1——變形題 | 4 | 2026-11-25 |

---

## struct：[struct與函式指標-記憶體版面與對齊、union、enum、const與操作表](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)

### struct 1. 尾巴的 padding 與 `packed`

> 盒子 1｜過去的作答：s1-10 quiz.md [1-2](../small-project/s1-10-struct-fnptr/quiz.md#1-2-struct-tight-p2-之後寫-int-ip--p1igcc-會警告同一支程式在-x86-上跑得出正確結果換到某些架構卻會當掉決定這個差別的是哪一個機制寫一句)（11-24 第一次作答）

> 1-1、1-3 下次 11-27，今天不考。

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

#### struct 1-2. 【回想題】`struct tight p[2];` 之後寫 `int *ip = &p[1].i;`，gcc 會警告。同一支程式在 x86 上跑得出正確結果，換到某些架構卻會當掉——決定這個差別的是哪一個機制？寫一句。

```
x86允許struct沒有對齊,其他例如舊的arm不允許
```

---

### struct 2. 從組合語言看欄位存取

> 盒子 1｜過去的作答：s1-10 quiz.md [2-1](../small-project/s1-10-struct-fnptr/quiz.md#2-1-nth_score-的-movl-讀的是哪個位址用-ri-寫成一個式子)（11-24 第一次作答）

> 2-2、2-3 下次 11-27，今天不考。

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

#### struct 2-1. 【預測題】`nth_score` 的 `movl` 讀的是哪個位址？用 `r`、`i` 寫成一個式子。

```
r + 12*i + 8
```

---

### struct 3. `const` 與 `volatile`

> 盒子 1｜過去的作答：s1-10 quiz.md [3-1](../small-project/s1-10-struct-fnptr/quiz.md#3-1-預測gcc--wall--wextra--o0-castawayc--o-castaway-編譯執行會印出哪幾行結束狀態是多少)、[3-2](../small-project/s1-10-struct-fnptr/quiz.md#3-2-承上改用--o2-編譯印出-local--5-p--6about-to-write-limitlimit--100結束狀態-0同一個位址印出兩個不同的值寫-limit-也沒當掉決定這個結果的是哪一個機制寫一句)、[3-3](../small-project/s1-10-struct-fnptr/quiz.md#3-3-volatilec檔案volatilec的-wait_flag-在--o2-編成下面的組合語言flag-是-0-時wait_flag-永遠卡住即使別的執行緒後來把-flag-設成-1指出組合語言裡讓它卡住的那一行再寫兩種-c-的改法一種改宣告一種是-kernel-的寫法只改迴圈裡那一次讀)（11-24 第一次作答）

> 3-4 下次 11-27，今天不考。

3-1、3-2 用的 `castaway.c`（檔案：[`castaway.c`](../small-project/s1-10-struct-fnptr/examples/const/castaway.c)，下面省略了字串常數那兩行）：用轉型拿掉 `const` 再寫。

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

3-3 用的程式碼：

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

#### struct 3-1. 【預測題】預測：`gcc -Wall -Wextra -O0 castaway.c -o castaway` 編譯執行，會印出哪幾行？結束狀態是多少？

```
1.
local = 6, *p = 6
about to write limit

2. 
139
```

#### struct 3-2. 【回想題】（承上）改用 `-O2` 編譯，印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。同一個位址印出兩個不同的值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。

```
因爲對C而言 改變const變數是UB, -O2假設UB不會發生, 所以local還是5, limit也還是100
可以猜測 p跟q應該都是寫到別的記憶體位址(C認爲你不可能會要去改const的記憶體內容),否則,如過q真的寫到.rodata(limit在的地方),kernel一定會噴139
```

#### struct 3-3. 【預測題】`volatile.c`（檔案：[`volatile.c`](../small-project/s1-10-struct-fnptr/examples/volatile/volatile.c)）的 `wait_flag` 在 `-O2` 編成下面的組合語言。`flag` 是 0 時，`wait_flag` 永遠卡住，即使別的執行緒後來把 `flag` 設成 1。指出組合語言裡讓它卡住的那一行；再寫兩種 C 的改法：一種改宣告、一種是 kernel 的寫法，只改迴圈裡那一次讀。

```
1. jmp .L3
2. 
a. volatile int flag;宣告帶volatile,這樣每次迴圈讀到flag都要去讀記憶體
b. while (!READ_ONCE(flag))
```

---

### struct 4. `union` 與 `enum`

> 盒子 1｜過去的作答：s1-10 quiz.md [4-3](../small-project/s1-10-struct-fnptr/quiz.md#4-3-下面的-name-原本只有-redgreenblue-三個值後來有人在-enum-加了-purpleswitch-沒有改gcc--wall--wextra-swc--o-sw-編譯會不會有警告有的話警告指出什麼如果-switch-裡原本就有-default-return-編譯會不會有警告)（11-24 第一次作答）

> 4-1、4-2 下次 11-27，今天不考。

4-3 用的程式碼：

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

#### struct 4-3. 【預測題】下面的 `name` 原本只有 `RED`、`GREEN`、`BLUE` 三個值，後來有人在 `enum` 加了 `PURPLE`，`switch` 沒有改。`gcc -Wall -Wextra sw.c -o sw` 編譯會不會有警告？有的話，警告指出什麼？如果 `switch` 裡原本就有 `default: return "?";`，編譯會不會有警告？

```
1. 會
2. 少了一個enum PURPLE
3. 不會
```

---

### struct 5. 函式指標與操作表

> 盒子 1｜過去的作答：s1-10 quiz.md [5-2](../small-project/s1-10-struct-fnptr/quiz.md#5-2-下面的程式檔案badcmpc編譯gcc--wall--wextra-badcmpc--o-badcmp執行結果是--7-0-5-42-2147483647--2147483648把-2147483648-排到最後指出錯的那一行寫出改好的那一行)、[5-4](../small-project/s1-10-struct-fnptr/quiz.md#5-4-承上devices-宣告成-const決定性的好處是什麼寫一句)（11-24 第一次作答）

> 5-1、5-3、5-5 下次 11-27，今天不考。

5-4 用的 `devread.c`（筆記第七節，檔案：[`devread.c`](../small-project/s1-10-struct-fnptr/examples/devops/devread.c)）：有一張操作表，`main` 用 `find_dev` 在 `devices[]` 裡用 `strcmp` 找名字，找到那一列再呼叫 `dev->read(buf, sizeof(buf))`；`main` 和 `find_dev` 裡沒有任何裝置的名字。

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

5-2 用的程式碼：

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

#### struct 5-2. 【預測題】下面的程式（檔案：[`badcmp.c`](../small-project/s1-10-struct-fnptr/examples/fnptr/badcmp.c)，編譯：`gcc -Wall -Wextra badcmp.c -o badcmp`）執行結果是 `-7 0 5 42 2147483647 -2147483648`，把 −2147483648 排到最後。指出錯的那一行，寫出改好的那一行。

```
```

#### struct 5-4. 【回想題】（承上）`devices[]` 宣告成 `const`，決定性的好處是什麼？寫一句。

```
```

---

### struct 6. 位元的位置與端序

> 盒子 1｜過去的作答：s1-10 quiz.md [6-2](../small-project/s1-10-struct-fnptr/quiz.md#6-2-預測換到大端序的機器ab-各是多少)、[6-3](../small-project/s1-10-struct-fnptr/quiz.md#6-3-驅動程式要描述裝置暫存器例如第-47-位是鮑率除數時用遮罩不用位元欄位決定這件事的是哪一個機制寫一句)（11-24 第一次作答）

> 6-1 下次 11-27，今天不考。

```c
unsigned int x = 0x12345678;
unsigned int a = x & 0xff;
unsigned int b = *(unsigned char *)&x;
```

#### struct 6-2. 【預測題】預測：換到大端序的機器，`a`、`b` 各是多少？

```
```

#### struct 6-3. 【回想題】驅動程式要描述裝置暫存器（例如「第 4～7 位是鮑率除數」）時用遮罩、不用位元欄位。決定這件事的是哪一個機制？寫一句。

```
```

---

## 位元：[位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html)

### 位元 1. `~` 一個 `unsigned char`

> 盒子 3｜過去的作答：[11-18 複習](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#位元-1--一個-unsigned-char)

> 1-1、1-3 下次 11-28，今天不考。

下面的程式想檢查「`c` 的每一位翻過來是不是 `0x0F`」。

```c
#include <stdio.h>

int main(void)
{
	unsigned char c = 0xF0;

	if (~c == 0x0F)
		printf("相等\n");
	else
		printf("不相等\n");
	return 0;
}
```

編譯：`gcc -Wall -Wextra q1.c -o q1`

#### 位元 1-2. 【回想題】gcc 的警告 `comparison of promoted bitwise complement of an unsigned value with constant` 裡的 promoted 指的是什麼？

```
```

---

### 位元 2. 右移與除以 2

> 盒子 3｜過去的作答：[11-18 複習](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#位元-2-右移與除以-2)

下面三個函式的 `-O2` 組合語言如下（編譯：`gcc -O2 -S -fno-asynchronous-unwind-tables rshift.c`；`endbr64` 已省略；檔案：[`rshift.c`](../small-project/s1-09-bitops/examples/shift/rshift.c)）。

```c
int sar1(int x) { return x >> 1; }
unsigned int shr1(unsigned int x) { return x >> 1; }
int div2(int x) { return x / 2; }
```

```asm
sar1:
	movl	%edi, %eax        # %eax = x
	sarl	%eax              # 算術右移 1 位
	ret
shr1:
	movl	%edi, %eax        # %eax = x
	shrl	%eax              # 邏輯右移 1 位
	ret
div2:
	movl	%edi, %eax        # %eax = x
	shrl	$31, %eax         # %eax = x 的最高位移到最低位
	addl	%edi, %eax        # %eax = %eax + x
	sarl	%eax              # 算術右移 1 位
	ret
```

#### 位元 2-1. 【預測題】（2026-11-18 依新題型改寫）`sar1(-7)` 和 `div2(-7)` 各回傳多少？

```
```

#### 位元 2-2. 【預測題】（2026-11-18 依新題型改寫）預測：`div2(-7)` 執行時，`shrl $31`、`addl`、`sarl` 三行各執行完，`%eax` 依序是多少（寫十進位）？

```
```

#### 位元 2-3. 【回想題】為什麼 `shr1` 用的是 `shrl` 而不是 `sarl`？寫一句。

```
```

---

### 位元 3. 情境：驅動程式裡的忙碌檢查

> 盒子 3｜過去的作答：[11-18 複習](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#位元-3-情境驅動程式裡的忙碌檢查)

> 3-3 下次 12-08，今天不考。

你在讀一段驅動程式，看到下面的判斷，作者想在「裝置沒有忙碌」時才送下一個命令。

```c
#define DEV_BUSY	(1u << 4)

	if (status & DEV_BUSY == 0)
		send_next_command();
```

#### 位元 3-1. 【預測題】（2026-11-18 依新題型改寫）這段程式在 `status` 是 0（不忙）和 `0x10`（忙）時，`send_next_command()` 各會不會執行？編譯器實際把條件讀成什麼（寫成加了括號的式子）？

```
```

#### 位元 3-2. 【預測題】要怎麼改？寫出改好的那一行 `if`。

```
```

---

### 位元 4. `1 << 32`

> 盒子 2｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md#位元-4-1--32)

> 4-1、4-3 下次 11-28，今天不考。

下面的程式在本機沒有參數執行，`ushl(1, n)` 印出 `0x1`；但把同一個運算寫成常數 `1 << 32`，編譯時有警告、印出 `0`。

```c
#include <stdio.h>

unsigned int ushl(unsigned int x, int n)
{
	return x << n;
}

int main(int argc, char *argv[])
{
	int n = argc + 31;	/* 不給參數時 n = 32 */

	(void)argv;
	printf("0x%x\n", ushl(1, n));
	printf("%d\n", 1 << 32);
	return 0;
}
```

編譯：`gcc q4.c -o q4`（`1 << 32` 那行會有 `-Wshift-count-overflow` 警告）

#### 位元 4-2. 【回想題】為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

```
```

---

### 位元 6. 情境：`st_mode` 的類型欄位與權限位元（11-11 課後討論第 2 章追加）

> 盒子 3｜過去的作答：[11-18 複習](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#位元-6-情境st_mode-的類型欄位與權限位元11-11-課後討論第-2-章追加)

> 6-1 下次 11-28，今天不考。

（2026-11-11 課後討論第 2 章延伸）情境題：用 `lstat` 讀到某個檔案的 `st_mode`，存在 `unsigned int m` 裡，`m` 是 `0120777`。用到的定義如下（[第十節第 2 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)）：

```c
/* 本機 /usr/include/linux/stat.h 的定義（節錄） */
#define S_IFMT  00170000
#define S_IFLNK	 0120000
#define S_IFREG  0100000
#define S_ISREG(m)	(((m) & S_IFMT) == S_IFREG)
#define S_IRWXU 00700
#define S_IRUSR 00400
```

#### 位元 6-2. 【預測題】（2026-11-18 依新題型改寫）下面四個 `m` 分別是一般檔案 `0100644`、符號連結 `0120777`、socket `0140755`、目錄 `0040755`。同學判斷「是不是一般檔案」寫成 `if (m & S_IFREG)`：哪幾個 `m` 會讓條件為真？改用 `S_ISREG(m)`，哪幾個為真？

```
```

#### 位元 6-3. 【預測題】（2026-11-18 依新題型改寫）`m` 是 `0120777` 時，`m & S_IRWXU`、`m & S_IRUSR` 各是多少？對或錯：「判斷是不是目錄，可以寫 `if (m & S_IFDIR)`（`S_IFDIR` 是 `0040000`）。」錯的話，從 6-2 的四個 `m` 裡找一個反例。

```
```

---

### 位元 7. 情境：`unsigned long m = 1 << 31`（11-14 課後討論第 7 章追加）

> 盒子 3｜過去的作答：[11-18 複習](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#位元-7-情境unsigned-long-m--1--3111-14-課後討論第-7-章追加)

> 7-1 下次 12-01，今天不考。

下面的程式想把 64 位元的 `reg` 的第 31 位設成 1（[第十節第 7 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#7-有號左移的-ub-實際會怎樣gcc-不拿它做最佳化真正咬人的是負數的符號擴展)）。

```c
#include <stdio.h>

int main(void)
{
	unsigned long reg = 0;
	unsigned long m = 1 << 31;

	reg |= m;
	printf("0x%016lx\n", reg);
	return 0;
}
```

編譯：`gcc -Wall -Wextra q7.c -o q7`

#### 位元 7-2. 【回想題】這個錯是「有號左移溢位是 UB」造成的嗎？為什麼？【前提：程式本意是只設第 31 位，`reg` 應該是 `0x0000000080000000`；實際印出 `0xffffffff80000000`，高 32 位也被設成 1——「這個錯」指的就是這件事。（2026-11-18 批改時補上：7-1 改寫後不再提到本意，「這個錯」失去了指涉）】

```
```

#### 位元 7-3. 【預測題】（2026-11-18 依新題型改寫）預測：把 `1 << 31` 改成 `1U << 31`，`reg` 印出什麼？如果要設的是第 40 位，寫出 `m` 的那一行。

```
```

---

## 多檔：[多檔案的C程式-標頭檔、static與extern、連結錯誤與make](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html)

### 多檔 6. 符號是什麼：`t.o` 的符號表裡有誰

> 盒子 2｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md#多檔-6-符號是什麼to-的符號表裡有誰)

> 6-1 下次 12-18、6-2 下次 12-01，今天不考。

（2026-10-20 提問「符號代表什麼」追加，出處：[第一節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#一本課在做什麼編譯器一次只看一個-c)〈上面說的「符號」到底是什麼〉）下面的 `t.c` 用 `gcc -c t.c` 編成 `t.o`。

```c
#include <stdio.h>

long total = 0;
extern long limit;

void add(long n)
{
    long sum = total + n;
    total = sum;
}

int main(void)
{
    for (int i = 0; i < 3; i++)
        add(i);
    if (total > limit)
        puts("big");
    return 0;
}
```

編譯：`gcc -c t.c`（只編不連結；`limit` 沒有定義，連結會失敗，這題不用連結）

6-3 用的 6 行（本機 `gcc -c t.c` 後 `objdump -dr --no-show-raw-insn t.o` 的節錄，重定位那幾行拿掉了；`0x0(%rip)` 的 `0x0` 是組譯時先填的 0）：

```asm
   8:	mov    %rdi,-0x18(%rbp)      # add：把參數 n 存進堆疊
   c:	mov    0x0(%rip),%rdx        # add：讀 total
  1a:	mov    %rax,-0x8(%rbp)       # add：把 sum 存進堆疊
  4e:	addl   $0x1,-0x4(%rbp)       # main：i++
  5f:	mov    0x0(%rip),%rax        # main：讀 limit
  75:	call   7a <main+0x4e>        # main：呼叫 puts
```

#### 多檔 6-3. 【預測題】（2026-11-18 依新題型改寫）預測：上面 6 行，哪幾行底下會有重定位項目？各標著哪個符號名字？（承上）連結器替每個洞找到那個名字的定義之後，還要做哪一件事？寫一句。

```
```

---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 6. 變形題：大小字尾、C 的 `long`、gdb 的 `x`

> 盒子 2｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md#組語-6-變形題大小字尾c-的-longgdb-的-x)

> 6-1、6-3、6-4 下次 12-21，今天不考。（6-2 照 11-22 考過的同一個變形題）

用到的程式：

```c
/* sizes.c */
#include <stdio.h>

long lv = 0x1122334455667788;
short sv = 0x1234;

void set(long *pl, short *ps, char *pc, long l, short s, char c)
{
	*pl = l;
	*ps = s;
	*pc = c;
}

int main(void)
{
	char cv;

	set(&lv, &sv, &cv, 5, 6, 7);
	printf("%ld %d %d\n", lv, sv, cv);
	return 0;
}
```

看組合語言：`gcc -O2 -fno-asynchronous-unwind-tables -S sizes.c`（看 `sizes.s` 裡的 `set`）；用 gdb：`gcc -g -O0 sizes.c -o sizes`、`gdb ./sizes`，`break main`、`run` 之後再下 `x` 命令。

#### 組語 6-2. 【預測題】（變形題，[原題](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#組語-6-2-本機-c-的-long-在組合語言裡對到哪個字尾)）改用 `gcc -m32 -O2 -fno-asynchronous-unwind-tables -S`（32 位元 x86，那裡 C 的 `long` 是 4 byte）編 `void set(long *pl, long l) { *pl = l; }`。預測：存進 `*pl` 的那個 `mov` 帶哪個字尾？

```
```

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

> 盒子 2｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md#wc-7-情境fopen-用-w-寫檔的系統呼叫2026-11-04-追加課後討論第-1-章)

> 7-2 下次 12-05、7-3 下次 12-06，今天不考。

情境題：下面的 `savemsg.c` 用 `fopen(…, "w")` 把一行訊息寫進檔案（檔案：[`savemsg.c`](../small-project/s1-08-wc-cat/examples/savemsg/savemsg.c)，編譯：`gcc -Wall savemsg.c -o savemsg`）。執行前 `note.txt` 不存在，`strace -o tr.txt ./savemsg note.txt hello` 裡跟這個檔案有關的是：

```c
/* savemsg.c：把第二個參數寫進第一個參數指定的檔案（檔案不存在就建立、存在就清空） */
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "用法：%s 檔名 訊息\n", argv[0]);
        return 2;
    }
    FILE *fp = fopen(argv[1], "w");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }
    fprintf(fp, "%s\n", argv[2]);
    fclose(fp);
    return 0;
}
```

```text
    33	openat(AT_FDCWD, "note.txt", O_WRONLY|O_CREAT|O_TRUNC, 0666) = 3
    34	fstat(3, {st_mode=S_IFREG|0664, st_size=0, ...}) = 0
    35	write(3, "hello\n", 6)                  = 6
    36	close(3)                                = 0
```

一般使用者換成執行 `strace -o tr.txt ./savemsg /etc/passwd hi 2>err.txt`（錯誤訊息導到 `err.txt`），`tr.txt` 第 33 行以後是：

```text
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x8001 (flags O_WRONLY|O_LARGEFILE)
    36	close(3)                                = 0
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
```

（第 34～36 行是 `perror` 先檢查 fd 2 的開檔模式，見[第十節第 6 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)，這題不考。2026-11-10 修正：原本附的輸出省略了這三行，而且沒有 `2>err.txt`；直接在終端機跑會看到 `write(3, …)`，原因也在第 6 章。）

#### wc 7-1. 【回想題】（2026-11-25 依新題型改寫）第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有。決定 `openat` 要不要第 4 個參數的是哪一個旗標？第 4 個參數是什麼？

```
```

---

## 組語二：[x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html)

### 組語二 2. 變形題：堆疊框的序言、`leave` 與紅區

> 盒子 2｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md#組語二-2-變形題堆疊框的序言leave-與紅區)

> 2-1、2-2 下次 12-21，今天不考。（2-3 照 11-22 考過的同一個變形題）

用到的程式：

```c
/* frames.c */
#include <stdio.h>

int small(int a)
{
	int t = a * 2;

	return t + 1;
}

int big(int a)
{
	volatile char buf[200];

	buf[0] = a;
	return buf[0];
}

int caller(int a)
{
	int t = small(a);

	return t + 1;
}

int main(void)
{
	printf("%d\n", caller(1) + big(2));
	return 0;
}
```

編譯：`gcc -O0 -g -fcf-protection=none -fno-stack-protector frames.c -o frames`（後兩個選項拿掉 `endbr64` 和堆疊保護，讓組合語言短一點）

`caller` 的組合語言（`disassemble caller`，本機實測）：

```asm
push   %rbp               # 序言第 1 行
mov    %rsp,%rbp          # 序言第 2 行
sub    $0x18,%rsp
mov    %edi,-0x14(%rbp)   # 參數 a 存進堆疊
mov    -0x14(%rbp),%eax
mov    %eax,%edi          # 準備 small 的參數
call   small
mov    %eax,-0x4(%rbp)    # t = small(a)
mov    -0x4(%rbp),%eax
add    $0x1,%eax          # 回傳 t + 1
leave
ret
```

#### 組語二 2-3. 【預測題】（變形題，[原題](./2026-11-07-函式庫-C資料-組語二.md#組語二-2-3-add3-把區域變數放在-rsp-下面沒有-sub-rspmain-卻要-sub-0x10rsp為什麼)）預測：`-O0` 的 `small`、`big` 兩個函式（都不呼叫別的函式），哪一個的序言後面有 `sub $…,%rsp`？決定它要 `sub`、另一個不用的，是哪一個限制？寫一句。

```
```

---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 6. 變形題：`int` 變數的 GOT 那一格

> 盒子 4｜過去的作答：[11-11 複習](./2026-11-11-函式庫-ELF.md#函式庫-6-gotdrip-的距離got-那一格與變數本身10-25-追問新增)（原題用 `libtally.so` 的 `long total`）

這次換一個函式庫，變數是 `int`。

```c
/* meter.c */
int calls = 0;
int level = 0;

void bump(int v)
{
	calls = calls + 1;
	level = level + v;
}
```

編譯與觀察：`gcc -Wall -fPIC -c meter.c -o meter.pic.o && gcc -shared meter.pic.o -o libmeter.so`，再 `objdump -d --no-show-raw-insn libmeter.so`。`level = level + v;` 那一段是（`objdump` 原本在 `1119`、`1127` 右邊印的 `# …` 註解拿掉了，中文註解是加上去的）：

```asm
    1119:	mov    0x2ea8(%rip),%rax      ← 從 %rip 加 0x2ea8 的地方讀 8 byte 放進 %rax
    1120:	mov    (%rax),%edx            ← 照 %rax 裡的位址讀，放進 %edx
    1122:	mov    -0x4(%rbp),%eax        ← 從堆疊取出參數 v 放進 %eax
    1125:	add    %eax,%edx              ← %edx = %edx + v
    1127:	mov    0x2e9a(%rip),%rax      ← 同第一行，D 不同
    112e:	mov    %edx,(%rax)            ← 把 %edx 寫到 %rax 裡的位址
```

`readelf -s libmeter.so` 裡 `level` 那一行（`Value` 是符號的位址，`Ndx 20` 是 `.bss`）：

```text
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     7: 0000000000004010     4 OBJECT  GLOBAL DEFAULT   20 level
```

#### 函式庫 6-1. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-1-111a-那一行的-0x2eaf-是從哪裡到哪裡的距離用這段的數字算出右邊註解的-3fd0)）`1119` 那一行實際去讀的是哪個位址（寫十六進位）？寫出算式。

```
```

#### 函式庫 6-2. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-2-112b-那一行的-d-是-0x2e9e跟-0x2eaf-不一樣為什麼算出來還是-3fd0)）`1127` 那一行的 `D` 是 `0x2e9a`，它去讀的是哪個位址？寫出算式。

```
```

#### 函式庫 6-3. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-3-註解-total-0x48-是說-total-放在-0x3fd0-嗎0x3fd0-是什麼total-本身在哪)）對或錯：「6-1 算出來的那個位址，就是 `level` 這個變數放的地方。」錯的話，寫出 `level` 本身的位址，以及 6-1 那個位址裡裝的是什麼。

```
```

#### 函式庫 6-4. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-4-執行完-111a-那一行rax-裡裝的是什麼1121-讀到的又是什麼)）執行完 `1119`，`%rax` 裡裝的是什麼？`1120` 的 `mov (%rax),%edx` 讀幾個 byte、讀到的是什麼？

```
```

#### 函式庫 6-5. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-5-為什麼用-objdump--s--j-got-libtallyso-看0x3fd0-那格在檔案裡是-0)）`objdump -s -j .got libmeter.so` 看 6-1 那一格，檔案裡存的是多少？把 `int level = 0;` 改成 `int level = 7;` 重新做 `.so`，那一格又是多少？決定這一格在檔案裡是這個值的是哪一件事？寫一句。

```
```

---

## ELF：[ELF是什麼-可執行與可連結格式的兩種視角](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html)

### ELF 1. 變形題：少了一張表的兩個 ELF 檔

> 盒子 4｜過去的作答：[11-11 複習](./2026-11-11-函式庫-ELF.md#elf-1-elf-三個字母各代表什麼為什麼說executable和linkable對應兩種不同的讀者)

用一支最小的程式做出三個 ELF 檔：`.o`、執行檔，以及把執行檔的**區段標頭表**整張刪掉的版本。

```c
/* hi.c */
#include <stdio.h>

int main(void)
{
	puts("hi");
	return 0;
}
```

```sh
gcc -c hi.c -o hi.o                    # 只編譯、組譯，不連結
gcc hi.o -o hi                         # 連結成執行檔
cp hi hi_nosh
strip --strip-section-headers hi_nosh  # binutils 2.42 起有的選項：刪掉整張區段標頭表，程式標頭表不動
chmod +x hi.o                          # 讓 hi.o 也有執行權限，下面才試得了 ./hi.o
```

`readelf -l` 印程式標頭表（沒有時印 `There are no program headers in this file.`），`readelf -S` 印區段標頭表（沒有時印 `There are no sections in this file.`）。

#### ELF 1. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#elf-1-elf-三個字母各代表什麼為什麼說executable和linkable對應兩種不同的讀者)）(1) `readelf -l hi.o`、`readelf -S hi.o`、`readelf -l hi_nosh`、`readelf -S hi_nosh` 四個指令，各印得出表，還是印「沒有」？(2) `./hi_nosh` 能不能印出 `hi`？`./hi.o` 能不能執行？

```
```
