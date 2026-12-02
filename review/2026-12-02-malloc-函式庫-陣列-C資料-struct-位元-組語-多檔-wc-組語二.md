# 2026-12-02 複習：malloc、函式庫、陣列、C資料、struct、位元、組語、多檔、wc、組語二

> 依[複習排程](../learning/複習排程.md)出 2026-12-02 以前到期的全部題目（每天出完所有到期題），共 **29 列、29 個作答框**；沒有過期的題目。
>
> - **盒子 1**：第 11 課自我測驗（malloc 1-1～5-2，14 小題）**第一次作答**——12-01 第 11 課作業過關，整份排進來；函式庫 8-3、11-2，陣列 5-3，C資料 2、C資料 10（昨天不是「對」，照昨天同一個變形題再考）。
> - **盒子 2**：函式庫 9-1（照 11-28 同一個變形題）；struct 3-2、位元 1-1、位元 4-3（照原題）。
> - **盒子 3**：位元 4-2、多檔 6-3、wc 7-1（照原題）；組語 6-2、組語二 2-3（照 11-22 同一個變形題）。
> - **盒子 4**：組語二 3-4——**改考變形題**：原題是 8 個 `long` 參數的 `sum8`，今天換成 10 個 `char` 參數的 `sum10`，問 `call` 後面那行 `add` 的數字與決定它的規則（範例 [`args10.c`](../small-project/s1-05-asm-calls/args10.c)）。
>
> **每個小題標了能不能用終端機**：【預測題】看程式推結果，不准編譯執行；【回想題】闔上筆記寫。今天沒有實測題。
> **排序**：依筆記分節，節的順序照最小的盒子。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡（malloc 3 補附了 `remove_special`，malloc 4-2 補附了 `mylist.h` 用到的幾段）。

## 批改結果（2026-12-02）

> 29 個作答框全部批改完：對 22、大致對 1（malloc 3-3）、不完整 2（malloc 1-3、2-3）、錯 2（malloc 2-2、4-1）、未作答 1（malloc 4-3）。malloc 3-2、陣列 5-3 在對話裡補答後判定（陣列 5-3 對；malloc 3-2 原判不完整，申訴後改判對）；malloc 5-2 原判不完整，因為「區域變數沒給初值不是 0」沒教過，改判對並補教。不是「對」的小題要在自我練習框重寫到過關。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| malloc 1-1 | 對 | 1 → 2 | 2026-12-05 | 32、48 | — |
| malloc 1-2 | 對 | 1 → 2 | 2026-12-05 | 錯；`malloc`→`free`→`malloc` 拿回同一塊，前 8 byte 是 tcache 指標 | — |
| malloc 1-3 | 不完整 | 1 → 1 | 2026-12-03 | `calloc` 回 `NULL` 對；`malloc(n * 4)` 是 **4** byte（回繞），寫成 8 | ✅ 過關（12-02） |
| malloc 2-1 | 對 | 1 → 2 | 2026-12-05 | UAF、double free、越界（`heap-buffer-overflow`） | — |
| malloc 2-2 | 錯 | 1 → 1 | 2026-12-03 | 答「對」；ASan 只查位址能不能碰，不追蹤未初始化 | ✅ 過關（12-02） |
| malloc 2-3 | 不完整 | 1 → 移除 | — | 怎麼發現（檢查值）對；漏了 `abort()` → `SIGABRT` → 128＋6＝134 | 移除（12-02，不再考解釋題） |
| malloc 3-1 | 對 | 1 → 2 | 2026-12-05 | 還是 NULL、洩漏 | — |
| malloc 3-2 | 對（改判） | 1 → 2 | 2026-12-05 | 改判：題目沒附 `main`（違反「題目附程式碼」），照「頭節點」讀法答案成立；正解是 `pp` 指向 `head` 變數本身、節點 2 的 `next` | — |
| malloc 3-3 | 大致對 | 1 → 移除 | — | `pp` 換掉指著的那一格對；沒講第一個節點由 `head` 指著、跟 `next` 同一種指標 | 移除（12-02，不再考解釋題） |
| malloc 4-1 | 錯 | 1 → 1 | 2026-12-03 | `offsetof` 是 40（`peer` 到 33、對齊 8），寫成 8；連帶位址、`leaq -40` 都錯 | ✅ 過關（12-02） |
| malloc 4-2 | 對 | 1 → 2 | 2026-12-05 | 第三段讀已 `free` 的 `it`；改 `_safe` | — |
| malloc 4-3 | 未作答 | 1 → 1 | 2026-12-03 | 不記得；`head.next`＝`&head`（指向自己） | ✅ 過關（12-02） |
| malloc 5-1 | 對 | 1 → 2 | 2026-12-05 | `free(buf)`、`close(in)`、−1 | — |
| malloc 5-2 | 對（改判） | 1 → 2 | 2026-12-05 | 改判：`close(out)` 對；「區域變數沒給初值不是 0」課程沒教過，已補教（筆記第七節） | — |
| 函式庫 8-3 | 對 | 1 → 2 | 2026-12-05 | `%rax`＝0、segfault（12-01 錯的這次對）；跳過去 vs 直接讀 | — |
| 函式庫 11-2 | 對 | 1 → 2 | 2026-12-05 | 會、`B`、16（12-01 寫成 `U`，這次對） | — |
| 函式庫 9-1 | 對 | 2 → 3 | 2026-12-09 | 一樣；`.text` 共用，其他各一份 | — |
| 陣列 5-3 | 對 | 1 → 2 | 2026-12-05 | 對話補上 `-fsanitize=address`；禁區＋每次讀寫檢查（12-01 漏的機制這次有） | — |
| C資料 2 | 對 | 1 → 2 | 2026-12-05 | `0x0c`／`0x0a`、`0x0b`／`0x0d`、`0x0d0c0b0a`（12-01 錯的 (3) 這次對） | — |
| C資料 10 | 對 | 1 → 2 | 2026-12-05 | 1、0、1；只有 `c < d`（12-01 錯的 `short` 提升這次對） | — |
| struct 3-2 | 對 | 2 → 3 | 2026-12-09 | 改 `const` 是 UB → 編譯器假設不會變 | — |
| 位元 1-1 | 對 | 2 → 3 | 2026-12-09 | 不相等、−241、−1、−256 | — |
| 位元 4-2 | 對 | 3 → 4 | 2026-12-16 | 位移量在變數裡；`-fsanitize=undefined` | — |
| 位元 4-3 | 對 | 2 → 3 | 2026-12-09 | `1 << 31`、`-1 << 1`、`1U << 40` | — |
| 組語 6-2 | 對 | 3 → 4 | 2026-12-16 | `l` | — |
| 多檔 6-3 | 對 | 3 → 4 | 2026-12-16 | `c`／`5f`／`75`；填位址 | — |
| wc 7-1 | 對 | 3 → 4 | 2026-12-16 | `O_CREAT`；新檔權限 | — |
| 組語二 2-3 | 對 | 3 → 4 | 2026-12-16 | `big`；紅區 128 byte | — |
| 組語二 3-4 | 對 | 4 → 5 | 2027-01-01 | `0x20`；呼叫者推的呼叫者清（變形題） | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | malloc 1-1～5-2（第 11 課自我測驗，第一次作答） | 1 | 2026-12-02 |
| 2 | 函式庫 8-3、11-2——同一個變形題 | 1 | 2026-12-02 |
| 3 | 函式庫 9-1——同一個變形題 | 2 | 2026-12-02 |
| 4 | 陣列 5-3 | 1 | 2026-12-02 |
| 5 | C資料 2、C資料 10——同一個變形題 | 1 | 2026-12-02 |
| 6 | struct 3-2 | 2 | 2026-12-02 |
| 7 | 位元 1-1、4-3 | 2 | 2026-12-02 |
| 8 | 位元 4-2 | 3 | 2026-12-02 |
| 9 | 組語 6-2——同一個變形題 | 3 | 2026-12-02 |
| 10 | 多檔 6-3 | 3 | 2026-12-02 |
| 11 | wc 7-1 | 3 | 2026-12-02 |
| 12 | 組語二 2-3——同一個變形題 | 3 | 2026-12-02 |
| 13 | 組語二 3-4——變形題 | 4 | 2026-12-02 |

## malloc：[動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html)

### malloc 1. `malloc` 家族

> 盒子 1｜第一次作答（12-01 第 11 課作業過關，整份排入）；題目出自 [s1-11 quiz.md 第 1 題](../small-project/s1-11-malloc-list/quiz.md#1-malloc-家族)

#### malloc 1-1. 【預測題】預測：下面的程式在本機（glibc，程式一開始的三次配置）執行，`b - a`、`c - b` 各是多少？

```c
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>

int main(void)
{
	char *a = malloc(24);
	char *b = malloc(25);
	char *c = malloc(1);

	printf("b - a = %td, c - b = %td\n", b - a, c - b);
	free(a);
	free(b);
	free(c);
	return 0;
}
```

```
b-a = 32
c-b = 48
```

> **批改**：**對**。32、48 都對。
>
> **參考答案**【[第二節〈實驗：一塊實際佔多少〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗一塊實際佔多少)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `b - a` 是 32。
> 2. `c - b` 是 48。
>
> **詳細說明**：區塊大小是「要的 byte＋8 byte 標頭」補到 16 的倍數、最小 32：24＋8＝32、25＋8＝33 → 48、1 → 32。

#### malloc 1-2. 【預測題】對或錯？「`malloc` 拿到的記憶體一定是 0，因為 kernel 給的新分頁都清成 0。」錯的話給一個反例（寫出會拿到非 0 內容的幾行程式）。

```
錯
int *a = malloc(4)
free(a)
int *b = malloc(4)
```

> **批改**：**對**。錯＋反例對。你的反例沒寫入值，但 `free` 時 glibc 會把 tcache 的指標寫進這塊的前 8 byte，`b` 拿回同一塊時那 8 byte 還在：本機實測 `b == a`，`b[0]` 是 `0xcb1436c3` 這種非 0 的值（每次執行不同）。
>
> **參考答案**【[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗malloc-不清-0calloc-清-0realloc-會搬家)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯。
> 2. 反例：先 `malloc`、（寫入值、）`free`，再 `malloc` 同樣大小，拿到同一塊，裡面是上次留下的值或 glibc 寫進去的串列指標。
>
> **詳細說明**：「新分頁是 0」只對第一次從 kernel 拿來的記憶體成立；`free` 掉的小區塊留在 glibc 的空閒串列給下一次 `malloc`。檢查值那 8 byte（`b[2]`、`b[3]`）在重新配出去時會被清成 0，所以實測只有前 8 byte 非 0。要 0 就用 `calloc`。

#### malloc 1-3. 【預測題】預測：`size_t n = SIZE_MAX / 4 + 2;`（本機 `SIZE_MAX` ＝ 2⁶⁴ − 1 ＝ 18446744073709551615 ＝ `0xffffffffffffffff`）之後，`malloc(n * 4)` 實際要了幾 byte？`calloc(n, 4)` 回傳什麼？

```
1. 8byte
2. 0x00 00 00 00 00 00 00 00
```

> **批改**：**不完整**。`calloc` 回傳 `NULL`（你寫的全 0 位址就是 `NULL`）對；`malloc(n * 4)` 要的是 **4** byte，不是 8。`n` ＝ `SIZE_MAX / 4 + 2` ＝ `0x3fff…ffff + 2` ＝ `0x4000000000000001`；乘 4 是 `0x1_0000000000000004`，超過 64 位元的部分丟掉，剩 `4`（本機實測 `n * 4 = 4`）。
>
> **參考答案**【[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗malloc-不清-0calloc-清-0realloc-會搬家)最後一點】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `malloc(n * 4)` 只要了 4 byte（`n * 4` 無號回繞成 4）。
> 2. `calloc(n, 4)` 回傳 `NULL`。
>
> **詳細說明**：`calloc` 自己做乘法並檢查溢位，乘不下就失敗。危險的是 `malloc` **成功**了，程式以為有 `n` 個元素，接著就越界寫。kernel 用 `kcalloc`、`kmalloc_array`、`array_size()` 防這件事。

**自我練習**（不批改）

```
size_max / 4 + 2 = size_max >> 2 + 2 = 3f....ff + 2 = 400....01
n * 4 = n << 2 = 4
所以是4byte

0x00000000
```

### malloc 2. 記憶體錯誤

> 盒子 1｜第一次作答（12-01 第 11 課作業過關，整份排入）；題目出自 [s1-11 quiz.md 第 2 題](../small-project/s1-11-malloc-list/quiz.md#2-記憶體錯誤)

#### malloc 2-1. 【預測題】預測：下面三段各自放進 `int main(void) { … return 0; }`（`#include` 了 `<stdio.h>`、`<stdlib.h>`、`<string.h>`），用 `gcc -g -fsanitize=address` 編譯執行，ASan 報告第一行 `ERROR: AddressSanitizer:` 後面接的錯誤種類各是什麼？

```c
/* A */
char *s = strdup("abc");
if (!s)
	return 1;
free(s);
putchar(s[0]);
```

```c
/* B */
int *a = malloc(40);
int *b = a;
free(a);
a = NULL;
free(b);
```

```c
/* C */
char *p = malloc(8);
if (!p)
	return 1;
memset(p, 0, 9);
free(p);
```

```
A: use after free
B: double free
C: 越界
```

> **批改**：**對**。三種都對；C 寫「越界」，ASan 印的是 `heap-buffer-overflow`（堆積上的緩衝區溢位），意思一樣。
>
> **參考答案**【[第三節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#三五種記憶體錯誤用-asan-抓)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. A：`heap-use-after-free`。
> 2. B：`attempting double-free`。
> 3. C：`heap-buffer-overflow`。
>
> **詳細說明**：C 要 8 byte、寫 9 byte，第 9 個落在紅區。

#### malloc 2-2. 【預測題】對或錯？「程式用 `-fsanitize=address` 跑過、ASan 沒有報任何錯，就代表程式沒有讀到未初始化的記憶體。」錯的話給一個反例。

```
對
```

> **批改**：**錯**。ASan 只檢查「這個位址能不能碰」，不追蹤「值有沒有寫過」，所以抓不到未初始化。
>
> **參考答案**【[第三節〈⑤ 未初始化〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#⑤-未初始化uninitc)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯。
> 2. 反例：`int *sum = malloc(sizeof(*sum));` 之後直接 `*sum += i;`（沒給初值就讀），ASan 不報錯。
>
> **詳細說明**：ASan 把新配置的記憶體填成 `0xbe`，`uninit.c` 印出 `-1094795580`（`0xbebebebe`＋6），結束狀態 0。抓未初始化要用 `-O2 -Wall` 的 `-Wmaybe-uninitialized`、`-fanalyzer`、clang 的 MemorySanitizer 或 Valgrind。

**自我練習**（不批改）

```
Asan 只檢查有沒有讀寫到不能寫的記憶體,不檢查這個記憶體有沒有初始化

int *a = malloc(sizeof *a)
*a += 1;
```

#### malloc 2-3. 【回想題】下面的 `dfree.c`（同一塊 `free` 兩次）不開 ASan 執行，印出 `free(): double free detected in tcache 2`，結束狀態 134。決定「程式自己停下來、而且是 134」的是哪一個機制？寫一句。

```c
#include <stdlib.h>

int main(void)
{
	char *p = malloc(32);
	char *alias = p;

	free(p);
	free(alias);
	return 0;
}
```

```
32byte的前16byte在第一次被free的時候會有個編碼8byte與檢查值8byte
第二次free的時候會被檢查值擋下
```

> **批改**：**不完整**。你寫的是 glibc **怎麼發現**的（`free` 時在區塊裡寫了檢查值，第二次 `free` 看到它就知道），這部分對；但題目問的是「自己停下來、而且是 134」：發現之後 glibc 呼叫 `abort()`，行程收到 `SIGABRT`（6 號訊號）被殺掉，shell 的結束狀態是 128＋6＝134。這一半沒寫。
>
> **參考答案**【[第三節〈③ 重複釋放〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#③-重複釋放dfreec)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. glibc 的 `free` 自己檢查到這塊已經在 tcache 裡，就用 `SIGABRT`（6）把自己的行程結束；被訊號殺掉的行程，shell 把結束狀態設成 128＋訊號編號＝134。
>
> **詳細說明**：glibc 是呼叫 `abort()` 送出 `SIGABRT` 的（函式名不列入核心關鍵）。這個檢查只抓得到「剛 `free` 過又馬上 `free`」這種簡單情況；中間隔了別的配置與釋放就可能抓不到。ASan 則每次都抓得到（結束狀態 1）。
>
> **補註（12-02）**：使用者問「134 不會要我記住吧」。不用背 134（題目已給）也不用背 6：要寫的是機制「`abort()` → 被 `SIGABRT` 殺掉 → shell 把結束狀態設成 128＋訊號編號」（[第 3 課〈結束狀態 139 和 134 是什麼〉](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#結束狀態-139-和-134-是什麼)）。訊號編號是查表就有的代號，照「答案是代號時附對照表」原本就該附在題目裡，筆記〈自我測驗〉與 `quiz.md` 已補：`SIGINT` 2、`SIGABRT` 6、`SIGKILL` 9、`SIGSEGV` 11、`SIGTERM` 15。使用者再問「呼叫 `abort` 也要記住嗎」：不用，函式名 `abort()` 移出核心關鍵、放進詳細說明；核心只剩「glibc 發現後用 `SIGABRT` 結束自己＋128＋訊號編號」。

**自我練習**（不批改）

```
free 會檢查這塊有沒有在tcache, 有就會噴錯, 然後返回134
```

### malloc 3. 指標的指標與 `**pp`

> 盒子 1｜第一次作答（12-01 第 11 課作業過關，整份排入）；題目出自 [s1-11 quiz.md 第 3 題](../small-project/s1-11-malloc-list/quiz.md#3-指標的指標與-pp)

malloc 3-2、3-3 用的 `remove_pp`（筆記第五節）：

```c
struct node {
	int val;
	struct node *next;
};

static void remove_pp(struct node **headp, int val)
{
	struct node **pp = headp;

	while (*pp && (*pp)->val != val)
		pp = &(*pp)->next;
	if (*pp) {
		struct node *victim = *pp;

		*pp = victim->next;
		free(victim);
	}
}
```

malloc 3-3 用的 `remove_special`（筆記第五節的版本一，檔案：[`remove.c`](../small-project/s1-11-malloc-list/examples/pp/remove.c)）：

```c
static void remove_special(struct node **headp, int val)
{
	struct node *prev = NULL;
	struct node *cur = *headp;

	while (cur && cur->val != val) {
		prev = cur;
		cur = cur->next;
	}
	if (!cur)
		return;
	if (!prev)
		*headp = cur->next;	/* 刪的是第一個 */
	else
		prev->next = cur->next;
	free(cur);
}
```

#### malloc 3-1. 【預測題】預測：下面的程式在終端機執行，印出哪一行？用 `-fsanitize=address` 編譯，ASan 會報哪一種錯？

```c
#include <stdio.h>
#include <stdlib.h>

static void make_buf(char *p)
{
	p = malloc(16);
}

int main(void)
{
	char *buf = NULL;

	make_buf(buf);
	printf("buf %s\n", buf ? "有了" : "還是 NULL");
	free(buf);
	return 0;
}
```

```
1. buf 還是NULL
2. leak
```

> **批改**：**對**。`buf 還是 NULL`、洩漏都對。
>
> **參考答案**【[第四節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#四指標的指標要改呼叫者的指標)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `buf 還是 NULL`。
> 2. ASan（LeakSanitizer）報記憶體洩漏（16 byte）。
>
> **詳細說明**：參數是傳值，`p = malloc(16);` 改的是 `make_buf` 自己的複本。改法是傳 `char **p`、寫 `*p = malloc(16);`、呼叫 `make_buf(&buf)`。

#### malloc 3-2. 【預測題】預測：`main` 的 `head` 指向串列 `1 2 3`，呼叫 `remove_pp(&head, 1)`，`while` 結束時 `pp` 指向哪一格記憶體？改成呼叫 `remove_pp(&head, 3)` 呢？

```
1. 指向1的指標的記憶體位址
2. 指向3的指標的記憶體位址
```

> **批改**：**不完整**（作答只寫了 `pp` 的定義，對話裡補答後判定）。對話補答：「刪1的時候，存着head的next的記憶體位址；刪3的時候，存着2的next的記憶體位址」。刪 3 對：`pp` 指向節點 2 的 `next` 欄位。刪 1 錯：`main` 的 `head` 是一個 `struct node *` 變數，它本身就是「指著節點 1 的那個指標」，沒有「`head` 的 `next`」。`pp = headp` 之後 `(*pp)->val` 就是 1，迴圈一次都沒跑，`pp` 指向的就是 `head` 這個變數（`pp == &head`）。如果 `pp` 指向節點 1 的 `next`，`*pp = victim->next` 刪掉的會是節點 2。
>
> **參考答案**【[第五節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 刪 1：`pp` 指向 `main` 的 `head` 這個變數（`pp == headp`，迴圈一次都沒跑）。
> 2. 刪 3：`pp` 指向節點 2 的 `next` 欄位。
>
> **詳細說明**：`pp` 一直指著「指向目前節點的那個指標」。節點 1 是被 `head` 指著，所以刪 1 時 `*pp = victim->next` 改的就是 `main` 的 `head`；節點 3 是被節點 2 的 `next` 指著，`*pp = victim->next`（`NULL`）把節點 2 的 `next` 改成 `NULL`。這也正是 3-3 的答案：`head` 和 `next` 是同一種格子。
>
> **申訴（12-02）**：「我沒有 `main` 可以看，我以為像是 `list_head` 會有一個頭節點」。**維持原判**：題目給了 `remove_pp(&head, 1)`，參數型別是 `struct node **headp`，所以 `&head` 是 `struct node **`、`head` 是 `struct node *`——一個指標變數，不是節點；如果 `head` 是頭節點（`struct node head;`），`&head` 的型別是 `struct node *`，傳不進去。第五節 `remove.c` 的 `main` 也是 `struct node *head = NULL;`。有理的部分：題目沒寫出宣告、同一份測驗第 4 題又是帶頭節點的 `list_head`，容易聯想錯，所以筆記〈自我測驗〉與 `quiz.md` 的 3-2 題目已補上「`struct node *head;`，不是 `list_head` 那種頭節點」。
>
> **改判（12-02）：不完整 → 對**。使用者再指出「`main` 還是沒有提供」：題目講了 `main` 的 `head`，照 `CLAUDE.md`「題目用到程式碼，就把程式碼附在題目裡」，`main` 的完整程式本來就該附，這是出題的缺失；靠型別推得出來不能取代附程式碼。在「`head` 是頭節點」的讀法下，你的「`head` 的 `next`」是對的，刪 3 也對，`pp` 指著「指向那個節點的指標」這個觀念沒有錯，所以改判為對。筆記〈自我測驗〉與 `quiz.md` 已附上完整的 `main`（[`rm123.c`](../small-project/s1-11-malloc-list/examples/pp/rm123.c)）。

#### malloc 3-3. 【回想題】筆記第五節的 `remove_special` 要 `if (!prev)` 特判刪第一個，`remove_pp` 不用。決定這件事的是哪一個機制？寫一句。

```
pp 是指向指標的記憶體位址, 所以這個位址上的指標可以換成下一個,next就直接被換掉了
```

> **批改**：**大致對**。「`pp` 指著一個指標，把那個指標換成下一個」是 `remove_pp` 怎麼刪，對；但題目問的是**為什麼第一個節點不必特判**，關鍵那一點沒寫：第一個節點是被 `head` 這個變數指著，其他節點是被前一個節點的 `next` 指著，兩者都是 `struct node *` 這種「一格指標」，所以 `*pp = victim->next` 對第一個和其他節點一樣成立。
>
> **參考答案**【[第五節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `pp` 指向「指向目前節點的那個指標」，第一個節點由 `head` 指著、其他由前一個節點的 `next` 指著，兩者都是 `struct node *`，所以 `*pp = victim->next` 對第一個和其他節點都一樣成立。
>
> **詳細說明**：`remove_special` 想的是「改前一個**節點**的 `next`」，第一個節點沒有前一個節點，只好特判；`remove_pp` 想的是「改指著它的那一格」。Linus good taste〈消除特殊情況〉的經典例子。

**自我練習**（不批改）

```
因爲special想的是改掉前一個的next,
而pp想的是改掉指着next的那一格
```

### malloc 4. `list_head` 與 `container_of`

> 盒子 1｜第一次作答（12-01 第 11 課作業過關，整份排入）；題目出自 [s1-11 quiz.md 第 4 題](../small-project/s1-11-malloc-list/quiz.md#4-list_head-與-container_of)

#### malloc 4-1. 【預測題】預測：下面的 `offsetof(struct conn, node)` 是多少？`to_conn((struct list_head *)0x7f0000001238)` 回傳的位址是多少？`to_conn` 用 `-O2` 編譯，組合語言是哪兩行？

```c
struct list_head {
	struct list_head *next, *prev;
};

#define container_of(ptr, type, member) \
	((type *)((char *)(ptr) - offsetof(type, member)))

struct conn {
	int fd;
	char peer[30];
	struct list_head node;
	long bytes;
};

struct conn *to_conn(struct list_head *p)
{
	return container_of(p, struct conn, node);
}
```

```
1. 8
2. 0x7f0000001230
3.
-8(%rdi), rax
ret
```

> **批改**：**錯**。三個都錯，錯在同一個地方：`offsetof(struct conn, node)` 是 **40**，不是 8。`fd` 佔 0～3，`peer[30]` 佔 4～33，`node` 裡面是兩個指標、要對齊 8，34 往上補到 40。所以回傳 `0x7f0000001238 − 40` ＝ `0x7f0000001210`，組合語言是 `leaq -40(%rdi), %rax` 接 `ret`（你寫的 `-8(%rdi)` 也漏了指令 `leaq`）。
>
> **參考答案**【[第六節〈`container_of`：從成員退回整個 `struct`〉、〈`container_of` 編出來是一條減法〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of-編出來是一條減法)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `offsetof` 是 40。
> 2. 回傳 `0x7f0000001210`（`0x…1238` 減 40，`0x28`）。
> 3. `leaq -40(%rdi), %rax` 接 `ret`。
>
> **詳細說明**：`node` 40～55、`bytes` 56～63，`sizeof` 64（本機實測 `node=40`、`0x7f0000001210`、`leaq -40(%rdi), %rax`）。`container_of` 只是一條減法：成員的位址減掉它在 `struct` 裡的偏移。

**自我練習**（不批改）

```
40,
0x7f0000001210

leaq -40(%rdi),%rax
ret
```

#### malloc 4-2. 【預測題】抓錯：下面想把串列上的每個 `item` 拿下來並釋放，用 ASan 跑會報 `heap-use-after-free`。指出錯的那一行，寫出改好的那一行（可以多宣告一個變數）。

（`list_for_each_entry`、`list_for_each_entry_safe`、`list_del` 是筆記第六節 [`mylist.h`](../small-project/s1-11-malloc-list/examples/klist/mylist.h) 的定義，用到的幾段如下：）

```c
#define container_of(ptr, type, member) \
	((type *)((char *)(ptr) - offsetof(type, member)))

#define list_entry(ptr, type, member) container_of(ptr, type, member)

static inline void list_del(struct list_head *entry)
{
	entry->next->prev = entry->prev;
	entry->prev->next = entry->next;
	entry->next = NULL;
	entry->prev = NULL;
}

#define list_for_each_entry(pos, head, member)				\
	for (pos = list_entry((head)->next, typeof(*pos), member);	\
	     &pos->member != (head);					\
	     pos = list_entry(pos->member.next, typeof(*pos), member))

/* 邊走邊刪：先把下一個存進 n */
#define list_for_each_entry_safe(pos, n, head, member)			\
	for (pos = list_entry((head)->next, typeof(*pos), member),	\
	     n = list_entry(pos->member.next, typeof(*pos), member);	\
	     &pos->member != (head);					\
	     pos = n, n = list_entry(n->member.next, typeof(*n), member))
```

```c
struct item {
	int val;
	struct list_head node;
};

static void drop_all(struct list_head *head)
{
	struct item *it;

	list_for_each_entry(it, head, node) {
		list_del(&it->node);
		free(it);
	}
}
```

```
pos = list_entry(pos->member.next, typeof(*pos), member) it 已經被free掉了

struct item *n;
list_for_each_entry_safe(it, n, head, node) {
    list_del(&it->node);
    free(it);
}
```

> **批改**：**對**。錯在 `for` 的第三段讀 `pos->member.next`（`it` 已經 `free`），改用 `_safe` 版多一個 `n`，對。
>
> **參考答案**【[第六節〈邊走邊 `free`：為什麼要 `_safe`〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#邊走邊-free為什麼要-_safe)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯在 `list_for_each_entry(it, head, node)`：`free(it)` 之後，`for` 的第三段還要讀 `it->node.next`。
> 2. 改成 `list_for_each_entry_safe(it, n, head, node)`（多宣告 `struct item *n;`）。
>
> **詳細說明**：`_safe` 版在進迴圈體之前就把下一個存進 `n`。這裡 `list_del` 也會把 `it->node.next` 設成 `NULL`，所以就算不 `free`，沒用 `_safe` 也走不下去。

#### malloc 4-3. 【回想題】對或錯？「用 `LIST_HEAD(head);` 宣告的空串列，`head.next` 是 `NULL`。」錯的話寫出它實際的值。

（`LIST_HEAD` 的定義故意不附：這題考的就是它展開成什麼，筆記第六節〈實驗：`mylist.h` 與 `tasks.c`〉② 教過。`struct list_head` 是 `{ struct list_head *next, *prev; }`。）

```
不記得了LIST_HEAD
```

> **批改**：**未作答**。寫「不記得了」，照「不會」處理。
>
> **參考答案**【[第六節〈環狀雙向、帶一個頭〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#環狀雙向帶一個頭)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯。
> 2. `head.next` 和 `head.prev` 都是 `&head`（指向自己）。
>
> **詳細說明**：`LIST_HEAD(name)` 展開成 `struct list_head name = { &(name), &(name) }`。空串列是「頭指向自己」，所以 `list_empty` 比的是 `head->next == head`；也因為沒有 `NULL`，插入、刪除不必特判空串列或頭尾。

**自我練習**（不批改）

```
錯,
應該是自己
```

### malloc 5. `goto` 集中清理

> 盒子 1｜第一次作答（12-01 第 11 課作業過關，整份排入）；題目出自 [s1-11 quiz.md 第 5 題](../small-project/s1-11-malloc-list/quiz.md#5-goto-集中清理)

malloc 5-1、5-2 用的 `copy_file`（筆記第七節 `copy.c`，檔案：[`copy.c`](../small-project/s1-11-malloc-list/examples/cleanup/copy.c)）：

```c
static int copy_file(const char *src, const char *dst)
{
	int ret = -1;
	int in, out;
	char *buf;
	ssize_t n;

	in = open(src, O_RDONLY);
	if (in < 0) {
		perror(src);
		goto out;
	}
	buf = malloc(BUFSZ);
	if (!buf) {
		perror("malloc");
		goto out_close_in;
	}
	out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out < 0) {
		perror(dst);
		goto out_free;
	}
	while ((n = read(in, buf, BUFSZ)) > 0) {
		if (write(out, buf, n) != n) {
			perror("write");
			goto out_close_out;
		}
	}
	if (n < 0) {
		perror("read");
		goto out_close_out;
	}
	ret = 0;

out_close_out:
	close(out);
out_free:
	free(buf);
out_close_in:
	close(in);
out:
	return ret;
}
```

#### malloc 5-1. 【預測題】預測：`in` 開成功、`malloc` 成功、`open(dst, …)` 失敗。從 `perror(dst)` 之後，依序執行了哪幾行？回傳值是多少？

```
free(buf), close(in)
-1
```

> **批改**：**對**。`free(buf)`、`close(in)`、回傳 −1，對。
>
> **參考答案**【[第七節〈寫法：標籤依「拿的相反順序」排在函式尾端〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#寫法標籤依拿的相反順序排在函式尾端)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `goto out_free` → `free(buf);` → `close(in);` → `return ret;`（`close(out)` 不執行）。
> 2. 回傳 −1。
>
> **詳細說明**：跳進 `out_free` 之後一路往下掉，把開 `dst` 之前拿到的 `buf`、`in` 依相反順序還掉；`ret` 一開始是 −1，只有成功的路才改成 0。

#### malloc 5-2. 【預測題】抓錯：有人把 `malloc` 失敗那裡的 `goto out_close_in;` 寫成 `goto out_close_out;`。`malloc` 失敗時，哪一行出事、出什麼事？

```
close(out) 出事, out默認是0 那是stdin應該關不掉
```

> **批改**：**不完整**。出事的那一行 `close(out);` 對，但出什麼事錯了：區域變數**不會**自動設成 0（第 11 課第二節剛看過 `malloc` 的垃圾值，堆疊上的區域變數也一樣），`out` 這時還沒被賦值，是堆疊上剩下的隨便一個數，關的是一個不知道是誰的 fd——可能關掉別人正在用的檔案。另外，就算真的是 0，`close(0)` 也會成功（把 stdin 關掉），不是「關不掉」。
>
> **參考答案**【[第七節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 出事的是 `close(out);`：`out` 還沒被設定（未初始化），關的是一個隨機的 fd 編號，可能關掉別人正在用的檔案。
>
> **詳細說明**：之後 `free(buf)`（`NULL`，沒事）、`close(in)`，所以 `in` 有還。本機 `gcc -Wall -Wextra -O2` 會警告 `‘out’ may be used uninitialized`。這就是「失敗時跳到還**前一樣**東西的標籤」這條規則的原因。
>
> **改判（12-02）：不完整 → 對**。使用者問「`int out;` 難道 `out` 不是 0 嗎？」——查過筆記，「沒給初值的區域變數不是 0」課程沒有明講（第 6 課只比較了兩個都有初值的 `static int n = 0;`／`int n = 0;`），照批改規則「沒教過的不能算錯」。你抓到出事的是 `close(out)`、而且原因是 `out` 沒被 `open` 設過，這是核心；錯的部分（以為是 0、`close(0)` 關不掉）都出在沒教過的事實，已補教寫進筆記[第七節〈補教：沒給初值的區域變數不是 0〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#補教沒給初值的區域變數不是-0)（實驗 `stackval.c`：`-O0` 下 `out` 讀到 32169、再讀到上一個函式留下的 12345；`close(0)` 回傳 0）。

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 8. 變形題：`tick@plt` 與 `.got.plt` 那一格

> 盒子 1｜過去的作答：[12-01 複習](./2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#函式庫-8-變形題tickplt-與-gotplt-那一格)（同一個變形題；更早的作答與原題見那裡的連結）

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
1. rax 是 0, segfault
2. 函式可以jmp到程式碼的位址,但mov拿到位址就是把位址存的值填入,沒有jump到程式碼的能力
```

> **批改**：**對**。`%rax` ＝ 0、segfault，這次對了（12-01 錯在這裡）；機制一句也對。
>
> **參考答案**【[第九節第 4 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#4-plt-存函式位址got-存變數位址嗎plt-是跳板以及延遲綁定)〈PLT 存函式位址、GOT 存變數位址嗎？〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `%rax`＝0（那格沒填），`mov (%rax),%eax` 讀位址 0 → segfault。
> 2. 函式是「跳過去」：GOT 那格可以先指向會呼叫 `ld.so` 的程式碼。變數是「直接讀」：讀到什麼就用什麼，中間沒有地方插進 `ld.so`，所以載入時就要填好。

### 函式庫 11. 變形題：主程式只寫 `extern int table[4];`

> 盒子 1｜過去的作答：[12-01 複習](./2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#函式庫-11-變形題主程式只寫-extern-int-table4)（同一個變形題；更早的作答與原題見那裡的連結）

> 11-1、11-3、11-4 下次 12-31，今天不考。

`libtab.so` 定義一個陣列 `table` 和把它四格加起來的 `sum4()`；主程式 `usetab.c` 只寫了 `extern int table[4];`，先印 `table[0]`，改成 10，再呼叫 `sum4()`（檔案：[`tab.c`](../small-project/s1-07-libraries/examples/table/tab.c)、[`usetab.c`](../small-project/s1-07-libraries/examples/table/usetab.c)）。主程式是 Ubuntu 預設的 `-fPIE`。

```c
/* tab.c */
int table[4] = { 1, 2, 3, 4 };

int sum4(void)
{
	int s = 0;

	for (int i = 0; i < 4; i++)
		s = s + table[i];
	return s;
}
```

```c
/* usetab.c */
#include <stdio.h>

extern int table[4];
int sum4(void);

int main(void)
{
	printf("table[0] = %d\n", table[0]);
	table[0] = 10;
	printf("sum4() = %d\n", sum4());
	return 0;
}
```

```sh
gcc -Wall -fPIC -c tab.c -o tab.pic.o && gcc -shared tab.pic.o -o libtab.so
gcc -Wall usetab.c -L. -ltab -Wl,-rpath,'$ORIGIN' -o usetab && ./usetab
```

**11-2 用的對照表：`nm` 的類型字母**（大寫全域、小寫 `static`；完整的見[〈實用 C 工具〉第六節](../html/c/實用C工具-常查的表放在同一頁.html#六nm-的符號類型字母tdbru全部-19-個)）：

| 字母 | 意思 |
|---|---|
| `T`／`t` | 程式碼區（text） |
| `D`／`d` | 已初始化的資料區（data） |
| `B`／`b` | 未初始化的資料區（BSS） |
| `R`／`r` | 唯讀資料區（read-only） |
| `U` | 未定義，需要別人提供 |
| `W`／`w` | 弱符號 |

#### 函式庫 11-2. 【預測題】（變形題，[原題](./2026-11-17-字元-位元-hello-函式庫-C資料-gcc-ELF-objdump-陣列-組語-組語二-多檔.md#函式庫-11-2-nm-setlevel-會不會看到-level在哪一種區段為什麼原始碼只有-extern-卻會有)）`nm -S usetab | grep table`（`-S` 會多印一欄大小）會不會印出一行？會的話，類型字母是什麼、大小是多少 byte（寫十進位）？

```
會
B
16byte
```

> **批改**：**對**。會、`B`、16，這次字母對了（12-01 寫成 `U`）。
>
> **參考答案**【[第九節第 3 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#3-主程式只寫-extern-int-counter變數放進執行檔複製重定位)〈主程式只寫 `extern int counter;`：變數放進執行檔（複製重定位）〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 會；`B`（執行檔的 `.bss`）；16。
>
> **詳細說明**：主程式是 `-fPIE`，用 `%rip` 加固定距離讀 `table`，`ld` 在執行檔自己的 `.bss` 替它留 16 byte（再寫一筆 `R_X86_64_COPY`）。

### 函式庫 9. 變形題：`hits` 初值 10，旁邊多一個沒人寫的 `limit`

> 盒子 2｜過去的作答：[11-29 複習](./2026-11-29-函式庫-struct-位元.md#函式庫-9-變形題hits-初值-10旁邊多一個沒人寫的-limit)（同一個變形題；更早的作答與原題見那裡的連結）

> 9-2 下次 12-28、9-3 下次 12-05，今天不考。

兩支程式 `x`、`y` 都連 `libhits.so`（檔案：[`examples/hitlimit/`](../small-project/s1-07-libraries/examples/hitlimit/)）：

```c
/* hits.c */
int hits = 10;
int limit = 100;

int hit(void)
{
	hits = hits + 1;
	return hits;
}
```

```c
/* x.c */
#include <stdio.h>
#include <unistd.h>

int hit(void);

int main(void)
{
	int r = 0;

	for (int i = 0; i < 4; i++)	/* x 呼叫 4 次 */
		r = hit();
	printf("x: &hit=%p  hit() 回傳 %d\n", (void *)hit, r);
	fflush(stdout);
	sleep(3);
	return 0;
}
```

```c
/* y.c */
#include <stdio.h>
#include <unistd.h>

int hit(void);

int main(void)
{
	int r = 0;

	for (int i = 0; i < 3; i++)	/* y 呼叫 3 次 */
		r = hit();
	printf("y: &hit=%p  hit() 回傳 %d\n", (void *)hit, r);
	fflush(stdout);
	sleep(3);
	return 0;
}
```

編譯：`gcc -Wall -fPIC -c hits.c -o hits.pic.o && gcc -shared hits.pic.o -o libhits.so && gcc -Wall x.c -L. -lhits -Wl,-rpath,'$ORIGIN' -o x && gcc -Wall y.c -L. -lhits -Wl,-rpath,'$ORIGIN' -o y`，同時執行：`./x & ./y & wait`。

`nm libhits.so` 的兩行、`readelf -SW libhits.so` 的三個區段（一頁是 4096 byte ＝ `0x1000`）：

```text
0000000000004008 D hits
000000000000400c D limit
  [10] .text             PROGBITS        0000000000001040 001040 0000e1 00  AX  0   0 16
  [17] .got              PROGBITS        0000000000003fc0 002fc0 000028 08  WA  0   0  8
  [19] .data             PROGBITS        0000000000004000 003000 000010 00  WA  0   0  8
```

#### 函式庫 9-1. 【預測題】（變形題，[原題](./2026-11-14-hello-wc-函式庫.md#函式庫-9-1-x-印出的-hit-和-y-印出的不一樣這代表記憶體裡有兩份-hit-的程式碼嗎兩個位址為什麼會不一樣libhitsso-的哪些部分兩個行程共用同一份實體記憶體哪些是各自一份)）(1) `./x & ./y & wait` 印出 `x: &hit=0x7720cf3750f9`、`y: &hit=0x7c804459a0f9`。改成 `setarch -R ./x & setarch -R ./y & wait`（`setarch -R` 讓後面那支程式關掉位址隨機化（ASLR）再執行），兩個 `&hit` 會一樣還是不一樣？(2) 兩個行程都呼叫完 `hit()`、停在 `sleep(3)` 時，下面四樣東西所在的頁，兩個行程是**共用同一份實體頁**還是**各一份**：`hit` 的程式碼（`.text`）、`.got`、`hits`、`limit`（沒有人寫它）？

```
1. 會
2. 
同一份: .text
不同分: .got, hits, limits
```

> **批改**：**對**。(1) 關掉 ASLR 後一樣；(2) `.text` 共用，`.got`、`hits`、`limit` 各一份，對。
>
> **參考答案**【[第九節第 6 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#6-兩支程式都用-libcountso記憶體裡是同一份嗎)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 關掉 ASLR 後兩個 `&hit` 一樣。
> 2. `.text` 共用；`.got`、`hits`、`limit` 各一份（`limit` 跟 `hits` 在同一頁，寫入時複製以頁為單位）。

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 5. 情境題：當掉的那一行

> 盒子 1｜過去的作答：[12-01 複習](./2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#陣列-5-情境題當掉的那一行)（更早的作答見那裡的連結）

> 5-1、5-2 下次 12-18，今天不考。

同事的程式偶爾 segfault，gdb 的 `bt` 顯示當在 `parse()` 裡 `x = buf[k];` 這一行，`k` 的值是 523871，而 `buf` 只有 256 個元素。

#### 陣列 5-3. 【回想題】同上的 `x = buf[k];` segfault。要在「第一次越界的當下」就抓到它，寫出重新編譯的 `gcc` 指令（要加哪些選項）。決定它抓得到第一次越界、原本的程式卻要等到碰到不能碰的分頁才當掉的，是哪一個機制？寫一句。

```
Asan 會在陣列前後插入標記,一旦讀寫,就會立刻噴出報告
```

> **批改**：**對**（對話裡補上指令後判定）。指令：對話補答 `-fsanitize=address`（完整寫法 `gcc -g -fsanitize=address …`，`-g` 讓報告有行號）；機制：ASan 在陣列前後放標記（禁區），每次讀寫都先檢查，一碰到就報告 ✓。12-01 漏的機制這次寫了。
>
> **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `gcc -g -fsanitize=address …` 重新編譯，再重現一次。
> 2. 機制（一句）：ASan 在陣列前後放禁區（redzone），每次讀寫前都先檢查。原本的程式什麼都不檢查，越界的位址只要還落在有映射的分頁裡，就照樣讀寫。

## C資料：[C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html)

### C資料 2. 變形題：`0x0a0b0c0d` 的第 1、3 個 byte，寫進檔案再讀回來

> 盒子 1｜過去的作答：[12-01 複習](./2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#c資料-2-變形題0x0a0b0c0d-的第-13-個-byte寫進檔案再讀回來)（同一個變形題；更早的作答與原題見那裡的連結）

`bytes.c` 用 `unsigned char *` 看 `x` 的第 1、3 個 byte，再把 `x` 的 4 個 byte 原樣寫進檔案 `x.bin`（檔案：[`bytes.c`](../small-project/s1-02-data-repr/examples/bytes/bytes.c)）：

```c
#include <stdio.h>

int main(void)
{
	unsigned int x = 0x0a0b0c0d;
	unsigned char *b = (unsigned char *)&x;
	FILE *f = fopen("x.bin", "wb");

	printf("b[1] = 0x%02x, b[3] = 0x%02x\n", b[1], b[3]);
	fwrite(&x, sizeof(x), 1, f);
	fclose(f);
	return 0;
}
```

編譯：`gcc -Wall -Wextra bytes.c -o bytes && ./bytes`

#### C資料 2. 【預測題】（變形題，[原題](./2026-11-17-字元-位元-hello-函式庫-C資料-gcc-ELF-objdump-陣列-組語-組語二-多檔.md#c資料-2-int-x--0x12345678-unsigned-char-b--unsigned-char-x-在本機-b-是多少換到大端序的機器上是多少各是為什麼另外為什麼-int-p--x-的-p-在兩種機器上都是-0x12345678)）(1) 在本機執行，`b[1]`、`b[3]` 各印多少？(2) 同一支程式在大端序的機器上執行，`b[1]`、`b[3]` 各印多少？(3) 把本機寫出的 `x.bin` 拿到大端序的機器，用 `unsigned int y; fread(&y, sizeof(y), 1, f);` 讀進來，`printf("0x%08x\n", y)` 印什麼？

```
1. 0c, 0a
2. 0b, 0d
3. 0x0d0c0b0a 
幫我確認一下我的觀念是否正確: 因爲印在x.bin 是 0d0c0b0a , 然後大端序讀 把0d放在低位址開始往上放, 而大端序低位被當作高位所以print出來就是
0x0d0c0b0a
```

> **批改**：**對**。三個都對（12-01 錯的 (3) 這次對了）。你問的觀念也對，精確一點的說法是：大端序把**低位址的 byte 當成最高位**。檔案裡依序是 `0d 0c 0b 0a`，`fread` 原樣放進 `y` 的位址 +0～+3，大端序從 +0 開始當最高位讀，所以是 `0x0d0c0b0a`。
>
> **參考答案**【[第三節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#三位元組順序endianness)〈什麼時候要在意位元組順序？〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `b[1] = 0x0c`、`b[3] = 0x0a`。
> 2. `b[1] = 0x0b`、`b[3] = 0x0d`。
> 3. `0x0d0c0b0a`。
>
> **詳細說明**：檔案存的是 byte 的順序，不是「數值」；同樣 4 個 byte 換一種位元組順序解讀，就是另一個數。

### C資料 10. 變形題：`short` 與 `unsigned short`、`int` 與 `unsigned int`

> 盒子 1｜過去的作答：[12-01 複習](./2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#c資料-10-變形題short-與-unsigned-shortint-與-unsigned-int)（同一個變形題；更早的作答與原題見那裡的連結）

`cmp2.c`（檔案：[`cmp2.c`](../small-project/s1-02-data-repr/examples/cmp/cmp2.c)），用 `-Wall -Wextra` 編譯：

```c
#include <stdio.h>

int main(void)
{
	short a = -1;
	unsigned short b = 1;

	int c = -1;
	unsigned int d = 1;

	long e = -1;
	unsigned int f = 1;

	printf("a < b: %d\n", a < b);
	printf("c < d: %d\n", c < d);
	printf("e < f: %d\n", e < f);
	return 0;
}
```

編譯：`gcc -Wall -Wextra cmp2.c -o cmp2 && ./cmp2`

#### C資料 10. 【預測題】（變形題，[原題](./2026-11-17-字元-位元-hello-函式庫-C資料-gcc-ELF-objdump-陣列-組語-組語二-多檔.md#c資料-10-long-a---1-unsigned-int-b--1-與-int-c---1-unsigned-long-d--1a--b-和-c--d-各是真還是假兩邊各被轉成什麼型別依據的是哪一條規則為什麼-gcc-只對其中一個發出--wsign-compare-警告)）(1) 三行各印 `1` 還是 `0`？(2) 編譯時 `-Wsign-compare` 警告出現在哪幾行（寫 `a < b`、`c < d`、`e < f`）？

```
1. 1, 0, 1
2. c < d
```

> **批改**：**對**。`1`、`0`、`1`，只有 `c < d` 警告，對（12-01 錯的 `short` 提升這次對了）。
>
> **參考答案**【[位元第六節](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#六整數提升比-int-小的先變成-int)〈整數提升：比 `int` 小的先變成 `int`〉；[C資料第七節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#七陷阱有號和無號混在一起比較)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `1`、`0`、`1`。
> 2. 只有 `c < d`。
>
> **詳細說明**：`short`、`unsigned short` 都先提升成 `int`，兩邊有號；`int` 對 `unsigned int` 轉成無號，−1 變成 4294967295；`long` 裝得下 `unsigned int` 的所有值，`f` 轉成 `long`。

## struct：[struct與函式指標-記憶體版面與對齊、union、enum、const與操作表](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)

### struct 3. `const` 與 `volatile`

> 盒子 2｜過去的作答：[11-29 複習](./2026-11-29-函式庫-struct-位元.md#struct-3-const-與-volatile)（更早的作答見那裡的連結）

> 3-1、3-3 下次 12-05，3-4 下次 12-04，今天不考。

3-2 用的 `castaway.c`（檔案：[`castaway.c`](../small-project/s1-10-struct-fnptr/examples/const/castaway.c)，下面省略了字串常數那兩行）：用轉型拿掉 `const` 再寫。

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

#### struct 3-2. 【回想題】`gcc -Wall -Wextra -O2 castaway.c -o castaway` 編譯執行，印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。同一個位址印出兩個不同的值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。

```
因爲-O2 認爲const不會變, 所以變動他是UB, 而local與limit雖然都寫了*p=5, *p=200但都不會真的去改local與limit的值
*p會打印6,是因爲gcc 看到*p = 6, 因此打印出來
```

> **批改**：**對**。「改 `const` 是 UB → `-O2` 假設它不會變」就是核心關鍵。（你寫的「都寫了 `*p=5`」應該是 `*p = 6`。）
>
> **參考答案**【[第六節〈`const` 與 `volatile`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#六const-與-volatile)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 修改定義成 `const` 的物件是未定義行為，編譯器假設它不會被改。
>
> **詳細說明**：最佳化器怎麼利用這個假設是 `-O2` 的實作細節，不列入核心關鍵。

## 位元：[位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html)

### 位元 1. `~` 一個 `unsigned char`

> 盒子 2｜過去的作答：[11-29 複習](./2026-11-29-函式庫-struct-位元.md#位元-1--一個-unsigned-char)（更早的作答見那裡的連結）

> 1-2 下次 12-09、1-3 下次 12-12，今天不考。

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

#### 位元 1-1. 【預測題】程式印出「相等」還是「不相等」？`~c` 的值是多少（寫十進位）？把 `c` 換成 `0x00`、`0xFF`，`~c` 各是多少（十進位）？

```
1. 不相等
2. 0xffffff0f = -241
3. 0xffffffff = -1
   0xffffff00 = -256
```

> **批改**：**對**。不相等、−241、−1、−256 全對。
>
> **參考答案**【[第六節〈整數提升〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#六整數提升比-int-小的先變成-int)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印「不相等」；`~c` ＝ −241。
> 2. `c` 換成 `0x00`、`0xFF`：`~c` 各是 −1、−256。

### 位元 4. `1 << 32`

> 4-2 盒子 3｜過去的作答：[11-25 複習](./2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#位元-4-1--32)；4-3 盒子 2｜過去的作答：[11-29 複習](./2026-11-29-函式庫-struct-位元.md#位元-4-1--32)（更早的作答見那裡的連結）

> 4-1 下次 12-12，今天不考。4-3 只問下面五個運算，用不到上面的程式。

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
因爲編譯器不知道n是多少
編譯用 -fsanitize=undefined
```

> **批改**：**對**。位移量在變數裡、編譯時不知道；測試用 `-fsanitize=undefined`。
>
> **參考答案**【[第五節〈實驗：位移量放在變數裡，編譯器沒辦法事先警告〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗位移量放在變數裡編譯器沒辦法事先警告)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 位移量放在變數裡，編譯時不知道它的值，所以沒辦法警告（常數才有 `-Wshift-count-overflow`）。
> 2. 測試時加 `-fsanitize=undefined`（UBSan），執行到時會報 `shift exponent 32 is too large for 32-bit type`。

#### 位元 4-3. 【預測題】下面五個運算，哪幾個是未定義行為（`int`、`unsigned int` 是 32 位元，`unsigned long` 是 64 位元）：`1 << 31`、`1U << 31`、`-1 << 1`、`1U << 40`、`1UL << 40`？

```
1<<31
-1 << 1
1U << 40
```

> **批改**：**對**。三個 UB 全挑出來，沒多挑。
>
> **參考答案**【[第五節〈位移的未定義行為〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#五位移的未定義行為)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 未定義行為的是 `1 << 31`、`-1 << 1`、`1U << 40`；`1U << 31`、`1UL << 40` 合法。

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 6. 變形題：大小字尾、C 的 `long`、gdb 的 `x`

> 盒子 3｜過去的作答：[11-25 複習](./2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#組語-6-變形題大小字尾c-的-longgdb-的-x)（同一個變形題；更早的作答與原題見那裡的連結）

> 6-1、6-3、6-4 下次 12-21，今天不考。（6-2 照 11-22、11-25 考過的同一個變形題）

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

> **批改**：**對**。`l`（`movl`）。
>
> **參考答案**【[第三節〈為什麼 `l` 叫 long 卻是 4 byte〉](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#為什麼-l-叫-long-卻是-4-byte組合語言的大小名稱和-c-的型別是兩套)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `movl`。
>
> **詳細說明**：`-m32` 的 `long` 是 4 byte，4 byte 的字尾是 `l`。

## 多檔：[多檔案的C程式-標頭檔、static與extern、連結錯誤與make](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html)

### 多檔 6. 符號是什麼：`t.o` 的符號表裡有誰

> 盒子 3｜過去的作答：[11-25 複習](./2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#多檔-6-符號是什麼to-的符號表裡有誰)（更早的作答見那裡的連結）

> 6-1 下次 12-18、6-2 下次 12-15，今天不考。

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
c: total
5f: limit
75: puts

還需要補洞, 以這裏來說就是要填上各自的位址(或者說相對位置)
```

> **批改**：**對**。三行與三個名字對；補洞＝填上位址（或相對距離），對。
>
> **參考答案**【[第一節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#一本課在做什麼編譯器一次只看一個-c)〈上面說的「符號」到底是什麼〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 有重定位項目的是 `c`（`total`）、`5f`（`limit`）、`75`（`puts`）三行；`8`、`1a`、`4e` 沒有。
> 2. 重定位：算出那個符號的最終位址，填進機器碼裡的洞。

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

> 盒子 3｜過去的作答：[11-25 複習](./2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#wc-7-情境fopen-用-w-寫檔的系統呼叫2026-11-04-追加課後討論第-1-章)（更早的作答見那裡的連結）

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
檔案權限
```

> **批改**：**對**。`O_CREAT`；第 4 個參數是新檔的權限。
>
> **參考答案**【[第八節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#fopen-的模式)〈`fopen` 的模式〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 旗標是 `O_CREAT`；第 4 個參數是新檔的權限（`0666`）。

## 組語二：[x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html)

### 組語二 2. 變形題：堆疊框的序言、`leave` 與紅區

> 盒子 3｜過去的作答：[11-25 複習](./2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#組語二-2-變形題堆疊框的序言leave-與紅區)（同一個變形題；更早的作答與原題見那裡的連結）

> 2-1、2-2 下次 12-21，今天不考。（2-3 照 11-22、11-25 考過的同一個變形題）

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
1.big
2. ABI 紅區128byte的限制
buf太大了,超過128,所以rsp只能往下更多
```

> **批改**：**對**。`big`；紅區 128 byte 放不下 200 byte 的 `buf`。
>
> **參考答案**【[第四節〈上圖 `add3` 的變數在 `%rsp` 的「下面」：紅區〉](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html#上圖-add3-的變數在-rsp-的下面紅區)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `big` 有 `sub`，`small` 沒有。
> 2. 限制是紅區只有 128 byte：`%rsp` 下面 128 byte 內葉函式可以直接用，`buf[200]` 放不下。

### 組語二 3. 變形題：10 個 `char` 參數

> 盒子 4｜過去的作答：[11-18 複習](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#組語二-3-8-個參數)（原題用 8 個 `long` 參數的 `sum8`；更早的作答見那裡的連結）

> 3-1～3-3 下次 12-18，今天不考。

`args10.c` 的 `sum10` 有 10 個 `char` 參數，`call10` 呼叫它一次（檔案：[`args10.c`](../small-project/s1-05-asm-calls/args10.c)，只有兩個函式、沒有 `main`，只編成 `.o` 看組合語言）：

```c
/* args10.c：10 個 char 參數 */
int sum10(char a, char b, char c, char d, char e,
	  char f, char g, char h, char i, char j)
{
	return a + b + c + d + e + f + g + h + i + j;
}

int call10(void)
{
	int r = sum10(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
	return r * 2;
}
```

```sh
gcc -O0 -c -fno-asynchronous-unwind-tables -fcf-protection=none args10.c -o args10.o
objdump -d --no-show-raw-insn args10.o
```

`call10` 的組合語言（本機實測；`call` 後面那一行的數字挖掉了，中文註解是加上去的）：

```asm
push   %rbp               # 序言第 1 行
mov    %rsp,%rbp          # 序言第 2 行
sub    $0x10,%rsp         # 開出區域變數 r 的空間
push   $0xa               # 第 10 個參數
push   $0x9               # 第 9 個參數
push   $0x8               # 第 8 個參數
push   $0x7               # 第 7 個參數
mov    $0x6,%r9d          # 第 6 個參數
mov    $0x5,%r8d
mov    $0x4,%ecx
mov    $0x3,%edx
mov    $0x2,%esi
mov    $0x1,%edi          # 第 1 個參數
call   sum10
add    $____,%rsp         # ← 挖掉的數字
mov    %eax,-0x4(%rbp)    # r = 回傳值
mov    -0x4(%rbp),%eax
add    %eax,%eax          # r * 2
leave
ret
```

#### 組語二 3-4. 【預測題】（變形題，[原題](./2026-11-18-位元-C資料-陣列-組語-組語二-多檔.md#組語二-3-4-call8-在-call-之後要-add-0x10rsp決定這件事的是哪一個規則寫一句)）(1) `add $____,%rsp` 挖掉的數字是多少（寫十六進位）？(2) 這一行為什麼寫在 `call10` 裡，而不是由 `sum10` 回去時自己清掉？決定這件事的是哪一個規則？寫一句。

```
1. 0x20
2. 因爲這個空間是call10做出來的,自己弄自己清除
```

> **批改**：**對**。(1) `0x20` 對：推了第 7～10 個參數 4 個，每個 `push` 佔 8 byte（`char` 也佔 8），4 × 8 ＝ 32。(2)「誰推的誰清」對。可以補一句：`sum10` 的 `ret` 只拿走返回位址，不知道呼叫者推了幾個參數。
>
> **參考答案**【[第五節〈實驗：8 個參數，第 7、8 個去哪了〉](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html#五參數與回傳值放哪裡)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `0x20`（4 個 `push` × 8 byte）。
> 2. 規則是呼叫者清：`ret` 只拿走返回位址、不清參數；那 32 byte 是 `call10` 自己 `push` 的第 7～10 個參數，所以由它自己丟掉。
>
> **詳細說明**：堆疊上的參數一格 8 byte，不管 C 的型別是 `char` 還是 `long`（本機 `args10.c` 實測 `push $0xa`～`push $0x7` 後 `add $0x20,%rsp`）。
