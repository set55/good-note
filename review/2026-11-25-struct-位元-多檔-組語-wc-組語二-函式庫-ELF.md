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

## 批改結果（2026-11-25）

> 31 個作答框全部批改完：對 30（函式庫 6-4 改判）、錯 1（函式庫 6-5）；位元 1-2 對話補答「提升成 `int`、對提升後的值做」，判對。不對的 1 小題（函式庫 6-5）11-25 自我練習過關。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| struct 1-2 | 對 | 1 → 2 | 2026-11-28 | 沒對齊的存取 x86 允許、舊 ARM 不允許（11-24 大致對的改對了） | — |
| struct 2-1 | 對 | 1 → 2 | 2026-11-28 | `r + 12i + 8`（11-24 錯的改對了） | — |
| struct 3-1 | 對 | 1 → 2 | 2026-11-28 | 兩行、沒有 `limit =`、139 | — |
| struct 3-2 | 對 | 1 → 2 | 2026-11-28 | 改 const 是 UB、`-O2` 假設不會被改。補充：寫入是被刪掉，不是寫到別處 | — |
| struct 3-3 | 對 | 1 → 2 | 2026-11-28 | `jmp .L3`、`volatile`、`READ_ONCE` | — |
| struct 4-3 | 對 | 1 → 2 | 2026-11-28 | 沒 `default` 警告 `PURPLE`；有 `default` 不警告 | — |
| struct 5-2 | 對 | 1 → 2 | 2026-11-28 | 相減那行；`(x > y) - (x < y)`。品味：轉型丟掉 `const`（坑 18 再犯）、少 `;` | — |
| struct 5-4 | 對 | 1 → 2 | 2026-11-28 | 表唯讀、執行時改不掉。小修：放在 `.data.rel.ro` | — |
| struct 6-2 | 對 | 1 → 2 | 2026-11-28 | `a` 0x78、`b` 0x12 | — |
| struct 6-3 | 對 | 1 → 2 | 2026-11-28 | 位元欄位排法由實作決定 | — |
| 位元 1-2 | 對（對話補答） | 3 → 4 | 2026-12-09 | 整數提升：提升成 `int`、`~` 對提升後的值做（型別與對象是對話補答） | — |
| 位元 2-1 | 對 | 3 → 4 | 2026-12-09 | −4、−3 | — |
| 位元 2-2 | 對 | 3 → 4 | 2026-12-09 | 1、−6、−3 | — |
| 位元 2-3 | 對 | 3 → 4 | 2026-12-09 | 無號右移＝邏輯右移 | — |
| 位元 3-1 | 對 | 3 → 4 | 2026-12-09 | 都不執行；`status & (DEV_BUSY == 0)` | — |
| 位元 3-2 | 對 | 3 → 4 | 2026-12-09 | 加括號（筆誤 `DEV_BUS`） | — |
| 位元 4-2 | 對 | 2 → 3 | 2026-12-02 | 變數位移量編譯時不知道；UBSan | — |
| 位元 6-2 | 對 | 3 → 4 | 2026-12-09 | 三個 / 一個 | — |
| 位元 6-3 | 對 | 3 → 4 | 2026-12-09 | `0700`、`0400`；反例 socket（筆誤 `004000`） | — |
| 位元 7-2 | 對 | 3 → 4 | 2026-12-09 | 不是 UB，是負 `int` 符號擴展 | — |
| 位元 7-3 | 對 | 3 → 4 | 2026-12-09 | `0x0000000080000000`；`1UL << 40` | — |
| 多檔 6-3 | 對 | 2 → 3 | 2026-12-02 | `c`／`5f`／`75`；重定位 | — |
| 組語 6-2 | 對 | 2 → 3 | 2026-12-02 | `movl` | — |
| wc 7-1 | 對 | 2 → 3 | 2026-12-02 | `O_CREAT`；新檔的權限 | — |
| 組語二 2-3 | 對 | 2 → 3 | 2026-12-02 | `big`；紅區 128 byte | — |
| 函式庫 6-1 | 對 | 4 → 5 | 2026-12-25 | `0x1120 + 0x2ea8 = 0x3fc8` | — |
| 函式庫 6-2 | 對 | 4 → 5 | 2026-12-25 | `0x112e + 0x2e9a = 0x3fc8` | — |
| 函式庫 6-3 | 對 | 4 → 5 | 2026-12-25 | 錯；`level` 在 `0x4010`；那格存 `level` 的位址 | — |
| 函式庫 6-4 | 對（改判） | 4 → 5 | 2026-12-25 | `level` 的位址、讀 4 byte、0。改判：原判因沒寫「基底 ＋」判大致對；基底是 6-5 考的觀念，6-4 不重複扣 | — |
| 函式庫 6-5 | 錯 | 4 → 1 | 2026-11-26 | 檔案裡是 0（寫成 `10 40 00 00`），`= 7` 也是 0；決定的是載入時 `ld.so` 照 `GLOB_DAT` 才填，不是 `.bss`／`.data`（11-11 原題答對過） | ✅ 過關（11-25） |
| ELF 1 | 對 | 4 → 5 | 2026-12-25 | `hi.o` 只有區段表、`hi_nosh` 只有程式表；`hi_nosh` 能跑、`hi.o` 不能 | — |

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

> **批改**：**對**。抓到：x86 允許沒對齊的存取，舊 ARM 這類架構不允許。用詞小修：不是「允許 `struct` 沒有對齊」，是 CPU 允許**沒對齊的位址存取**（`p[1].i` 的位址不是 4 的倍數，透過 `int *` 讀它）。
>
> **參考答案**【[第二節〈尾巴的 padding 是為了陣列〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)、〈對齊規則〉後面的「為什麼要對齊」】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 硬體對「沒對齊的存取」的規定不同：x86 允許（只是可能變慢），有些架構（舊 ARM、SPARC）不允許、會觸發例外。
>
> **詳細說明**：`packed` 讓對齊變 1，`p[1].i` 的位址不是 4 的倍數；存進一般的 `int *` 後，透過它存取的程式碼會假設它對齊，所以 gcc 用 `-Waddress-of-packed-member` 警告。直接寫 `p[1].i = 7` 不會警告，因為編譯器知道它是 packed 欄位，會在需要的架構上產生逐 byte 的存取；拿出位址後這個資訊就丟了。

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

> **批改**：**對**。`r + 12*i + 8`：12 是 `sizeof(struct rec)`、8 是 `score` 的偏移。11-24 錯的這次改對了。
>
> **參考答案**【[第三節〈`nth_score`：`struct` 的陣列〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `r + 12i + 8`（寫成 `r + 3i × 4 + 8` 也對）。
>
> **詳細說明**：`r[i]` 在 `r + i × sizeof(struct rec)`，`sizeof` 是 12（`tag` 1＋padding 3＋`id` 4＋`score` 4）。定址模式的比例只能是 1、2、4、8，不能是 12，所以先用 `leaq (%rsi,%rsi,2)` 算 `3i`，再在定址模式裡乘 4。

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

> **批改**：**對**。兩行輸出、沒有 `limit = …`，結束狀態 139。11-24 錯的這次改對了。
>
> **參考答案**【[第六節〈`const` 是編譯時的檢查：硬拿掉會怎樣〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const-是編譯時的檢查硬拿掉會怎樣)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `local = 6, *p = 6` 與 `about to write limit`，沒有 `limit = …` 那行。
> 2. 寫 `limit` 時 segfault，結束狀態 139。
>
> **詳細說明**：`local` 在堆疊，堆疊的分頁可寫；`limit` 是全域的 const，放在 `.rodata`，載入時對映成唯讀分頁，寫它被 CPU 擋下（SIGSEGV，139 ＝ 128＋11）。`fflush` 讓 `about to write limit` 在當掉前就寫出去。

#### struct 3-2. 【回想題】（承上）改用 `-O2` 編譯，印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。同一個位址印出兩個不同的值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。

```
因爲對C而言 改變const變數是UB, -O2假設UB不會發生, 所以local還是5, limit也還是100
可以猜測 p跟q應該都是寫到別的記憶體位址(C認爲你不可能會要去改const的記憶體內容),否則,如過q真的寫到.rodata(limit在的地方),kernel一定會噴139
```

> **批改**：**對**。第一句就是核心：改 const 物件是 UB，`-O2` 假設它不會被改。第二句的猜測**錯了**（不扣分，因為不在核心關鍵）：`*p`、`*q` 不是寫到別的位址，`-O2` 是直接把讀 `local` 換成常數 5、印 `limit` 換成常數 100，而對 `limit` 的寫入**整個刪掉**，所以沒有任何寫入 `.rodata` 的指令，自然不會 139。`*p = 6` 確實寫進了 `local` 那格（`*p` 讀出 6 就是證據），只是印 `local` 時沒有去讀它。
>
> **參考答案**【[第六節〈`const` 是編譯時的檢查：硬拿掉會怎樣〉②](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const-是編譯時的檢查硬拿掉會怎樣)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 修改定義成 const 的物件是未定義行為，編譯器假設它不會被改，所以 `local` 直接當常數 5 用、對 `limit` 的寫入整個刪掉。
>
> **詳細說明**：`-O2` 的組合語言裡是 `movl $5, %edx`、`movl $6, %ecx`、`movl $100, %edx`，沒有任何對 `limit` 的寫入，連 `limit` 符號都沒有。跟第 2 課的有號溢位一樣：UB 的結果隨最佳化等級變。

#### struct 3-3. 【預測題】`volatile.c`（檔案：[`volatile.c`](../small-project/s1-10-struct-fnptr/examples/volatile/volatile.c)）的 `wait_flag` 在 `-O2` 編成下面的組合語言。`flag` 是 0 時，`wait_flag` 永遠卡住，即使別的執行緒後來把 `flag` 設成 1。指出組合語言裡讓它卡住的那一行；再寫兩種 C 的改法：一種改宣告、一種是 kernel 的寫法，只改迴圈裡那一次讀。

```
1. jmp .L3
2. 
a. volatile int flag;宣告帶volatile,這樣每次迴圈讀到flag都要去讀記憶體
b. while (!READ_ONCE(flag))
```

> **批改**：**對**。卡住的是 `.L3: jmp .L3`；`volatile int flag;`；`while (!READ_ONCE(flag)) ;`。11-24 不完整的這次全對。
>
> **參考答案**【[第六節〈`volatile`：每一次讀寫都要真的去碰記憶體〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#volatile每一次讀寫都要真的去碰記憶體)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 卡住的是 `.L3: jmp .L3`：跳回自己，再也不讀 `flag`。
> 2. 改宣告：`volatile int flag;`。
> 3. kernel 的寫法：`while (!READ_ONCE(flag)) ;`。
>
> **詳細說明**：迴圈裡沒有東西會改 `flag`，編譯器推論讀一次就夠（它不知道別的執行緒、硬體會改它）。kernel 不鼓勵把變數整個宣告成 `volatile`，而是用 `READ_ONCE()`／`WRITE_ONCE()` 標在需要的那一次存取上。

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

> **批改**：**對**。沒有 `default` 有警告、指出 `PURPLE` 沒處理；有 `default` 沒警告。11-24 不完整的這次全對。
>
> **參考答案**【[第五節〈`enum`：一組有名字的 `int` 常數〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#enum一組有名字的-int-常數)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 沒有 `default`：有警告，指出 `PURPLE` 沒有在 `switch` 裡處理（`-Wswitch`）。
> 2. 有 `default`：沒有警告，`PURPLE` 安靜地掉進 `default`。
>
> **詳細說明**：本機實測：`warning: enumeration value ‘PURPLE’ not handled in switch [-Wswitch]`。所以 kernel 對 `enum` 做 `switch` 時不寫 `default`：以後加新值，所有沒處理到它的 `switch` 都會被點名。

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
1.  *(const int *)a - *(const int *)b;
2.
static int cmp_sub(const void *a, const void *b)
{
	int *x = (int *)a;
        int *y = (int *)b;
        return (*x > *y) - (*x < *y)
}
```

> **批改**：**對**。錯的是相減那一行；改成 `(x > y) - (x < y)`。11-24 錯的這次改對了。兩個小地方：`return` 那行少了 `;`（編不過）；`int *x = (int *)a;` 把 `const` 轉掉了。
>
> **品味（good taste）**：轉型拿掉 `const` 違反[風格](../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#6-風格)（`const` 要加在指標指向的東西上，就是[踩坑紀錄坑 18](../html/c/good-taste踩坑紀錄-我寫C時犯過的品味問題與改法.html#坑-18const-加錯位置) 再犯）：`qsort` 傳進來的是 `const void *`，那是「比較函式不會改元素」的保證；轉成 `int *` 等於丟掉這個保證，以後有人在裡面寫 `*x = 0` 編譯器也不會擋。`void *` 轉成物件指標不必寫轉型，直接取值最短：
>
> ```c
> static int cmp_int(const void *a, const void *b)
> {
> 	int x = *(const int *)a;
> 	int y = *(const int *)b;
>
> 	return (x > y) - (x < y);
> }
> ```
>
> **參考答案**【[第七節〈callback：`qsort` 不知道怎麼比，讓你告訴它〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#callbackqsort-不知道怎麼比讓你告訴它)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯在 `return *(const int *)a - *(const int *)b;`：相減遇到極端值會有號溢位。
> 2. 改成只比較不相減，例如 `return (x > y) - (x < y);`（先把兩個值取到 `int x`、`int y`），或用 `if` 分別回傳 1、0、−1。
>
> **詳細說明**：例如 2147483647 − (−2147483648) 超出 `int`，本機實際算出 −1，`qsort` 只看回傳值的正負，就以為大的比較小。有號溢位是未定義行為（第 2 課第八節）。

#### struct 5-4. 【回想題】（承上）`devices[]` 宣告成 `const`，決定性的好處是什麼？寫一句。

```
全域const 會存在.rodata, 只有read沒有write權限,所以別人去改 就會segfault
```

> **批改**：**對**。抓到：表在唯讀記憶體，執行時改它會 segfault（改不掉）。位置小修：PIE 下這張表放在 `.data.rel.ro`，不是 `.rodata`——裡面有函式位址，要等 `ld.so` 載入時填好，填完才由 RELRO 改成唯讀。
>
> **參考答案**【[第七節〈操作表：裝滿函式指標的 `struct`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)、[第十節第 4 章](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 表放進唯讀記憶體，裡面的函式指標在執行時改不掉（就算有越界寫入的 bug 或攻擊，也不能把它換成別的位址去執行）。
>
> **詳細說明**：筆記的 `poke.c` 硬改它會 segfault，拿掉 `const` 就被改掉。kernel 的 `file_operations` 也幾乎都宣告成 `static const`。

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
a = 0x78
b = 0x12
```

> **批改**：**對**。`a` 不變 `0x78`、`b` 變 `0x12`。11-24 錯的這次改對了。
>
> **參考答案**【[第十節第 1 章〈1-2〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-2-第幾位是值的概念低位址是記憶體的概念)〈1-3〉】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `a` 還是 `0x78`，`b` 變成 `0x12`。
>
> **詳細說明**：`b` 是拿 `&x` 去讀**最低位址**的那個 byte，大端序的最低位址放的是最高位 byte。`a` 不變：`&` 是對載入後的**值**運算，值沒有位址。

#### struct 6-3. 【回想題】驅動程式要描述裝置暫存器（例如「第 4～7 位是鮑率除數」）時用遮罩、不用位元欄位。決定這件事的是哪一個機制？寫一句。

```
位元欄位 是從低位還是高位開始,要看實現,如果kernel換一個環境可能就會不同
```

> **批改**：**對**。抓到：位元欄位從哪一端排由實作決定，換環境可能不同。完整的說法再補半句：硬體暫存器每一位的意義是寫死的，遮罩把第幾位寫死在程式碼裡，所以在哪個架構上都一樣。
>
> **參考答案**【[第二節〈位元欄位〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#位元欄位讓編譯器替你做位移與遮罩)最後一點、[第十節第 1 章〈1-1〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-1-兩種暫存器cpu-的與裝置的)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 位元欄位放在第幾位由編譯器決定（implementation-defined，gcc 會隨端序改），硬體暫存器每一位的意義卻是寫死的；遮罩把第幾位寫死在程式碼裡，在哪個架構上都一樣。
>
> **詳細說明**：另一個理由是存取寬度與次數：位元欄位的寫入會變成編譯器決定的「讀－改－寫」，遮罩讓你明確控制（K 站）。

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
整數提升
```

> **批改**：**對**（對話補答）。作答只寫「整數提升」；對話裡補答「提升成 `int`、`~` 對提升後的值做」，正確，判對。
>
> **參考答案**【[第六節〈整數提升：比 `int` 小的先變成 `int`〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#六整數提升比-int-小的先變成-int)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. promoted 指**整數提升**：`unsigned char` 參加運算前先轉成 `int`（保留值，240 還是 240），`~` 是對提升後的 `int` 做的。
>
> **詳細說明**：提升後高 24 位是 0，`~` 一翻全變 1，結果一定是負數（−1～−256），所以跟 `0x0F` 比永遠不相等。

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
sar1(-7) -4
div2(-7) -3
```

> **批改**：**對**。−4、−3。
>
> **參考答案**【[第四節〈實驗：`x >> 1`、`x / 2`、`(unsigned)x >> 1`〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗x--1x--2unsignedx--1)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `sar1(-7)` ＝ −4，`div2(-7)` ＝ −3。
>
> **詳細說明**：算術右移往**負無窮**捨入（−3.5 → −4）；C 的整數除法往 **0** 捨入（−3.5 → −3）。

#### 位元 2-2. 【預測題】（2026-11-18 依新題型改寫）預測：`div2(-7)` 執行時，`shrl $31`、`addl`、`sarl` 三行各執行完，`%eax` 依序是多少（寫十進位）？

```
shrl $31: 1
addl: -6
sarl: -3
```

> **批改**：**對**。1、−6、−3。
>
> **參考答案**【[第四節〈組合語言：`sar`、`shr`，以及 `x / 2` 為什麼多了兩行〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#組合語言sarshr以及-x--2-為什麼多了兩行)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `%eax` 依序是 1、−6、−3。
>
> **詳細說明**：為了讓結果**往 0 捨入**：`shrl $31` 把符號位移到最低位（負數得 1），`addl` 把它加回 `x`（−7 ＋ 1 ＝ −6），再 `sarl`（−6 >> 1 ＝ −3）。

#### 位元 2-3. 【回想題】為什麼 `shr1` 用的是 `shrl` 而不是 `sarl`？寫一句。

```
unsigned int是無號,無號右移補0, 符合邏輯右移
```

> **批改**：**對**。`unsigned int` 是無號數，無號右移補 0，就是邏輯右移 `shr`。
>
> **參考答案**【[第四節〈組合語言：`sar`、`shr`，以及 `x / 2` 為什麼多了兩行〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#組合語言sarshr以及-x--2-為什麼多了兩行)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `shr1` 的參數是 **`unsigned int`**，無號數右移一律是**邏輯右移**（左邊補 0），x86 指令是 `shr`；有號的 `int` 才用補符號位的 `sar`。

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
1.
0: 不會
0x10: 不會
2.
if (status & (DEV_BUSY == 0))
```

> **批改**：**對**。兩種都不執行；讀成 `status & (DEV_BUSY == 0)`。
>
> **參考答案**【[第三節〈優先順序：`&` 比 `==` 低〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#優先順序-比--低)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 兩種情況 `send_next_command()` 都不會執行。
> 2. 條件被讀成 `status & (DEV_BUSY == 0)`。
>
> **詳細說明**：`DEV_BUSY == 0` 是假（0），`status & 0` 永遠是 0，`if` 永遠不成立：不忙時也不送命令。

#### 位元 3-2. 【預測題】要怎麼改？寫出改好的那一行 `if`。

```
if ((status & DEV_BUS) == 0)
```

> **批改**：**對**。括號加對了。筆誤：`DEV_BUS` 少了 `Y`（照抄會編不過：`'DEV_BUS' undeclared`），結構對、不扣分。
>
> **參考答案**【[第三節〈優先順序：`&` 比 `==` 低〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#優先順序-比--低)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 加括號：`if ((status & DEV_BUSY) == 0)`（或 `if (!(status & DEV_BUSY))`）。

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
1. 因爲 n對於編譯器是未知, 他不知道是否會位移超過31位元
2. gcc -fsanitize=undefined, 因爲超過31位元是UB,用這個option可以讓我們偵測到未定義的行爲
```

> **批改**：**對**。位移量在變數裡、編譯時不知道值；測試時用 `-fsanitize=undefined`。
>
> **參考答案**【[第五節〈實驗：位移量放在變數裡，編譯器沒辦法事先警告〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗位移量放在變數裡編譯器沒辦法事先警告)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 位移量放在變數裡，編譯時不知道它的值，所以沒辦法警告（常數才有 `-Wshift-count-overflow`）。
> 2. 測試時加 **`-fsanitize=undefined`**（UBSan），執行到時會報 `shift exponent 32 is too large for 32-bit type`。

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
1. 0100644 0120777 0140755
2. 0100644
```

> **批改**：**對**。`& S_IFREG` 為真的是 `0100644`、`0120777`、`0140755`；`S_ISREG` 只有 `0100644`。
>
> **參考答案**【[第十節第 2 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)〈`S_IFMT`、`S_IFREG`、`S_ISREG`、`S_IRWXU`、`S_IRUSR` 逐行看〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `m & S_IFREG` 為真的是 `0100644`、`0120777`、`0140755`（符號連結和 socket 被誤判成一般檔案）。
> 2. `S_ISREG(m)` 為真的只有 `0100644`。
>
> **詳細說明**：類型欄位的 4 位合起來是一個**代號**，`S_IFREG` 是其中一個值，不是一個獨立的位元；只測位元 15，凡是位元 15 是 1 的類型都會被誤判。`S_ISREG` 先用 `S_IFMT` 取出整個欄位再 `==`。

#### 位元 6-3. 【預測題】（2026-11-18 依新題型改寫）`m` 是 `0120777` 時，`m & S_IRWXU`、`m & S_IRUSR` 各是多少？對或錯：「判斷是不是目錄，可以寫 `if (m & S_IFDIR)`（`S_IFDIR` 是 `0040000`）。」錯的話，從 6-2 的四個 `m` 裡找一個反例。

```
1.
m & S_IRWXU = 0700
m & S_IRUSR = 0400
2. 
錯, 0140755 & 004000 != 0, 但實際上他是socket
```

> **批改**：**對**。`0700`、`0400`；錯，反例 socket `0140755`。筆誤：`S_IFDIR` 是 `0040000`，你寫成 `004000`（少一個 0，那是 `04000`，`0140755 & 04000` 反而是 0）；意思是對的、不扣分。
>
> **參考答案**【[第十節第 2 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)〈`S_IFMT`、`S_IFREG`、`S_ISREG`、`S_IRWXU`、`S_IRUSR` 逐行看〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `m & S_IRWXU` ＝ `0700`，`m & S_IRUSR` ＝ `0400`。
> 2. 錯；反例是 socket `0140755`：`& S_IFDIR` 不是 0，但它不是目錄（類型欄位 `1100` 的位元 14 也是 1）。
>
> **詳細說明**：權限位元**每一位各自獨立**代表一件事，`&` 非 0 就是那一位有設；類型欄位是好幾位合成的代號，要整段比對。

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
1. 不是
2. 1 << 31 , 1被當成int, 賦值給unsigned long m,所以符號擴展, 最高位爲1且int爲signed, 所以高位補1
所以是符號擴展造成的
```

> **批改**：**對**。不是 UB 造成的，是 `1 << 31` 得到負的 `int`、存進 `unsigned long` 時符號擴展。
>
> **參考答案**【[第十節第 7 章〈有號左移的 UB 實際會怎樣〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#7-有號左移的-ub-實際會怎樣gcc-不拿它做最佳化真正咬人的是負數的符號擴展)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 不是：問題出在 `1 << 31` 的結果是**有號的負數**，任何負的 `int`（例如 `unsigned long d = -16;`，沒有位移也沒有溢位）存進 `unsigned long` 都會符號擴展；就算標準把 `1 << 31` 規定成合法的 `INT_MIN`，這個 bug 也還在。

#### 位元 7-3. 【預測題】（2026-11-18 依新題型改寫）預測：把 `1 << 31` 改成 `1U << 31`，`reg` 印出什麼？如果要設的是第 40 位，寫出 `m` 的那一行。

```
1. 0x0000000080000000
2. 1UL << 40
```

> **批改**：**對**。`0x0000000080000000`；`1UL << 40`。
>
> **參考答案**【[第十節第 7 章〈有號左移的 UB 實際會怎樣〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#7-有號左移的-ub-實際會怎樣gcc-不拿它做最佳化真正咬人的是負數的符號擴展)、[第五節〈位移的未定義行為〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#五位移的未定義行為)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `0x0000000080000000`。
> 2. `unsigned long m = 1UL << 40;`（kernel 寫 `BIT(40)`）。
>
> **詳細說明**：`1U` 是無號的，結果是正的 2³¹，存進 `unsigned long` 時補 0；`1U << 40` 不行：`1U` 是 32 位元，位移量 40 ≥ 寬度 32，是 UB；要用 64 位元的 `1UL`。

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
1. c, 5f, 75
2. total, limit, puts
3. 還要在每個洞添上對應的記憶體位址
```

> **批改**：**對**。`c`、`5f`、`75` 三行，`total`、`limit`、`puts`；算出位址填進洞＝重定位。
>
> **參考答案**【[第一節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#一本課在做什麼編譯器一次只看一個-c)〈上面說的「符號」到底是什麼〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 有重定位項目的是 `c`（`total`）、`5f`（`limit`）、`75`（`puts`）三行；`8`、`1a`、`4e`（`n`、`sum`、`i`）沒有。
> 2. 重定位：算出那個符號的最終位址，填進機器碼裡的洞。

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
l
```

> **批改**：**對**。`l`（`movl`）：`-m32` 的 `long` 是 4 byte。
>
> **參考答案**【[第三節〈為什麼 `l` 叫 long 卻是 4 byte〉](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#為什麼-l-叫-long-卻是-4-byte組合語言的大小名稱和-c-的型別是兩套)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `movl`。
>
> **詳細說明**：本機 `gcc -m32 -O2 -fno-asynchronous-unwind-tables -S` 的輸出是 `movl %edx, (%eax)`。字尾看的是運算元幾個 byte，32 位元 x86 的 `long` 是 4 byte。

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
1. O_CREAT
2. 這個檔案的權限
```

> **批改**：**對**。`O_CREAT`；第 4 個參數是權限。精確一點：是**新建的那個檔**的權限，檔案已經存在時不起作用。
>
> **參考答案**【[第八節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#fopen-的模式)〈`fopen` 的模式〉、[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. 旗標是 **`O_CREAT`**；第 4 個參數是**新檔的權限**（`0666`）。
>
> **詳細說明**：`"w"` 在檔案不存在時要建立新檔，所以旗標有 `O_CREAT`；`"r"`（`O_RDONLY`）不建檔，用不到權限。`0666` 是建立時要給的權限，實際的 `0664` 差在 umask（這題不考）。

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
1. big
2. 因爲buf 200byte的大小 超過紅區限制的128byte, 所以把rsp往下移
```

> **批改**：**對**。`big` 有 `sub`；紅區 128 byte 放不下 200 byte 的 `buf`。
>
> **參考答案**【[第四節〈上圖 `add3` 的變數在 `%rsp` 的「下面」：紅區〉](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html#上圖-add3-的變數在-rsp-的下面紅區)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `big` 有 `sub`，`small` 沒有。
> 2. 限制是紅區只有 128 byte：`%rsp` 下面 128 byte 內葉函式可以直接用，`buf[200]` 放不下。
>
> **詳細說明**：本機 `disassemble`：`big` 多了 `sub $0x68,%rsp`。只有葉函式能用紅區：`call` 會把返回位址推到 `%rsp` 下面，蓋掉那塊。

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
0x3fc8
0x2ea8 + 0x1120
```

> **批改**：**對**。`0x1120 + 0x2ea8 = 0x3fc8`：`%rip` 是下一行的位址 `1120`。
>
> **參考答案**【[第九節第 1 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#1-0x2ec8-和-0x3fd0-各是什麼mov-0x2ec8riprax-的兩個數字)〈`0x2ec8` 和 `0x3fd0` 各是什麼〉】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `0x3fc8` ＝ `0x1120`（下一行的位址，也就是執行這行時的 `%rip`）＋ `0x2ea8`。
>
> **詳細說明**：本機 `objdump` 原本的註解就是 `# 3fc8`；`readelf -r` 顯示 `0x3fc8` 那格有 `R_X86_64_GLOB_DAT level`。

#### 函式庫 6-2. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-2-112b-那一行的-d-是-0x2e9e跟-0x2eaf-不一樣為什麼算出來還是-3fd0)）`1127` 那一行的 `D` 是 `0x2e9a`，它去讀的是哪個位址？寫出算式。

```
0x3fc8
0x2e9a + 0x112e
```

> **批改**：**對**。`0x112e + 0x2e9a = 0x3fc8`：D 不同是因為 `%rip` 不同，兩行去的是同一格。
>
> **參考答案**【[第九節第 1 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#1-0x2ec8-和-0x3fd0-各是什麼mov-0x2ec8riprax-的兩個數字)〈`0x2ec8` 和 `0x3fd0` 各是什麼〉】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `0x3fc8` ＝ `0x112e` ＋ `0x2e9a`（跟 6-1 同一格）。

#### 函式庫 6-3. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-3-註解-total-0x48-是說-total-放在-0x3fd0-嗎0x3fd0-是什麼total-本身在哪)）對或錯：「6-1 算出來的那個位址，就是 `level` 這個變數放的地方。」錯的話，寫出 `level` 本身的位址，以及 6-1 那個位址裡裝的是什麼。

```
錯, level readelf -s 在0x4010
6-1的位址應該是在got 存 level的位址
```

> **批改**：**對**。錯；`level` 在 `0x4010`；`0x3fc8` 是 GOT 裡存 `level` 位址的那一格。
>
> **參考答案**【[第九節第 1 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#1-0x2ec8-和-0x3fd0-各是什麼mov-0x2ec8riprax-的兩個數字)〈`0x2ec8` 和 `0x3fd0` 各是什麼〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯：`level` 本身在 `0x4010`（`.bss`）。
> 2. `0x3fc8` 是 GOT 的一格，裡面裝的是 `level` 的**位址**。

#### 函式庫 6-4. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-4-執行完-111a-那一行rax-裡裝的是什麼1121-讀到的又是什麼)）執行完 `1119`，`%rax` 裡裝的是什麼？`1120` 的 `mov (%rax),%edx` 讀幾個 byte、讀到的是什麼？

```
1. 0x4010
2. 讀4個byte, 讀到的是0
```

> **批改**：**對**（改判，原判大致對）。`%rax` 是 `level` 的位址、`mov (%rax),%edx` 讀 4 byte、讀到 0，都對。原本因為寫成 `0x4010`、沒寫「載入基底 ＋」判大致對；使用者爭論後改判：題目問的是 `%rax`「裝的是什麼」，核心是「`level` 的位址」，原題核心關鍵也沒要求基底；「位址要等載入時才定、要加基底」是 6-5 考的觀念，已經在 6-5 判錯，6-4 再扣一次是重複扣分。使用者也在對話裡說明了執行時要加基底。
>
> **參考答案**【[第九節第 1 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#1-0x2ec8-和-0x3fd0-各是什麼mov-0x2ec8riprax-的兩個數字)〈`0x2ec8` 和 `0x3fd0` 各是什麼〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `%rax` 是 `level` 的位址（GOT 那格的內容，載入時 `ld.so` 填的）。
> 2. `1120` 讀 4 byte（`%edx`，`int`），讀到 `level` 的值（一開始是 0）。
>
> **詳細說明**：執行時的實際值是 `.so` 的載入基底 ＋ `0x4010`，每次執行都不一樣（ASLR）；`0x4010` 是 `level` 相對於 `.so` 開頭的位址。（2026-11-25 改判：基底從核心關鍵移到詳細說明。）
>
> 這題是 `int`，所以第二行用 `%edx`、讀 4 byte；原題是 `long total`，用 `%rdx`、讀 8 byte。

#### 函式庫 6-5. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-5-為什麼用-objdump--s--j-got-libtallyso-看0x3fd0-那格在檔案裡是-0)）`objdump -s -j .got libmeter.so` 看 6-1 那一格，檔案裡存的是多少？把 `int level = 0;` 改成 `int level = 7;` 重新做 `.so`，那一格又是多少？決定這一格在檔案裡是這個值的是哪一件事？寫一句。

```
1. 10 40 00 00 
2. 他應該會被 改成存.data, 可是我不能預測.data的位址
3. level的初值如果是0 爲.bss, 非0 是.data
```

> **批改**：**錯**。三問都錯：
>
> 1. 檔案裡那格是 **0**（8 byte 全 0），不是 `10 40 00 00`。
> 2. 改成 `= 7` 之後 `level` 確實搬到 `.data`（本機 `0x4008`），但 GOT 那格在檔案裡**還是 0**。
> 3. 決定它是 0 的不是 `level` 在 `.bss` 還是 `.data`：做 `.so` 時不知道它會被載入到哪個基底位址，所以連結器只在那格留一個重定位項目 `R_X86_64_GLOB_DAT level`，**載入時由 `ld.so` 算出真正位址再填**。
>
> 11-11 原題你答對了（「要等執行時 `ld.so` 才填」），這次的誤會是把 `readelf -s` 的 `0x4010` 當成最終位址，以為連結時就能填進去。`0x4010` 只是 `level` 相對於 `.so` 開頭的偏移。
>
> 本機實測（檔案：[`meter.c`](../small-project/s1-07-libraries/examples/meter/meter.c)）：
>
> ```text
> $ objdump -s -j .got libmeter.so | tail -3
>  3fb8 00000000 00000000 00000000 00000000  ................
>  3fc8 00000000 00000000 00000000 00000000  ................
>  3fd8 00000000 00000000 00000000 00000000  ................
> $ readelf -r libmeter.so | grep -w level
> 000000003fc8  000700000006 R_X86_64_GLOB_DAT 0000000000004010 level + 0
> ```
>
> 改成 `int level = 7;` 重做：`level` 變成 `0000000000004008 … 19 level`（`.data`），`3fc8` 那一行照樣全是 0，重定位項目變成 `… 4008 level + 0`。
>
> **參考答案**【[第九節第 1 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#1-0x2ec8-和-0x3fd0-各是什麼mov-0x2ec8riprax-的兩個數字)〈`0x2ec8` 和 `0x3fd0` 各是什麼〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 兩次都是 0（初值是 0 或 7 都一樣）。
> 2. 決定它的是：這格要等**載入時** `ld.so` 照 `R_X86_64_GLOB_DAT level` 把 `level` 的真正位址填進去；做 `.so` 時填不了（載入基底每次不同，最後用的 `level` 也可能是執行檔那份）。
>
> **詳細說明**：初值只影響 `level` 自己放在 `.bss`（0）還是 `.data`（非 0），以及它的偏移；GOT 那格存的是**位址**，不是值，所以跟初值無關。

**自我練習**（不批改）

```
1. 是0 , 因爲這個是後got 0x3fc8還沒有被ld.so填入level的位址,got存的位址要等實際執行後決定 順序是 執行檔> .so
2. 也是0, 理由同上
3. 同1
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
1. 
readelf -l hi.o 沒有
readelf -S hi.o 有
readelf -l hi_nosh 有
readelf -S hi_nosh 沒有

2. ./hi_nosh 可以
  ./hi.o 不行
```

> **批改**：**對**。`hi.o` 沒有程式標頭表、有區段標頭表；`hi_nosh` 相反；`./hi_nosh` 印得出 `hi`，`./hi.o` 不能執行。11-11 缺的「兩種讀者讀兩張不同的表」這次用變形題答對了。
>
> **參考答案**【[第四節](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html#四名字的關鍵兩種視角)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `readelf -l hi.o` 印「沒有」、`readelf -S hi.o` 印得出；`readelf -l hi_nosh` 印得出、`readelf -S hi_nosh` 印「沒有」。
> 2. `./hi_nosh` 印得出 `hi`；`./hi.o` 不能執行。
>
> **詳細說明**：本機實測：`hi.o` 有 14 個區段、沒有程式標頭；`./hi.o` 得到 `exec format error`（kernel 執行要讀的是程式標頭表，`.o` 沒有）。`hi_nosh` 刪掉區段標頭表還能跑：kernel 和 `ld.so` 只看程式標頭表；區段標頭表是給連結器、`objdump`、gdb 看的。
