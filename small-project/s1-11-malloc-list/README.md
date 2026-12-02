# s1-11：動態記憶體與鏈結串列

> 對應課程：第 ① 站第 11 課（C 補完第三課）
> 課程筆記：[動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html)
> 自我測驗：寫在同資料夾的 [quiz.md](./quiz.md)

## 說明

> **題目標籤**（2026-11-24 使用者指定）：每個小題的標題開頭標明能不能用終端機——【預測題】看程式推出結果（值、輸出、哪一行錯、對錯與反例），**不准**實際編譯執行；【回想題】寫出筆記教過的事實或機制，**不准**用終端機、闔上筆記寫；【實測題】可以（或必須）到終端機實際操作、寫程式，看輸出回答。

- 第 1～4 題不用寫程式，答案寫在作答框裡；第 5 題寫程式，放在 `hw5/`（資料夾自己建）。
- 編譯一律用 `gcc -Wall -Wextra`，**有警告就要處理**。
- **寫程式的題目，驗證由 Claude 執行**：題目列出要跑的指令，你只要寫好程式、說一聲；Claude 編譯、執行，把實際輸出貼在批改裡。先過規格，再評 good taste（`CLAUDE.md`「批改」的四個階段）。
- 寫程式的題目排在最後（第 5 題）。

**題型**：大多數小題只問**結果**（值、那一行、輸出），寫幾個值或一兩行就好，**不用附理由**。預測錯了，原因由 Claude 在批改裡補。

每題都標了答案的來源：
- 【筆記第 X 節】：本課教過，回筆記那一節找；節名是連結，點了直接跳到那一節。
- 【新觀念，先猜】：還沒教過，寫下你的猜測就好，猜錯不算錯。

**「預測」的題目，先把預測寫進作答框，再（想的話）自己執行驗證。** 預測錯了沒關係。

**怎麼作答**：每個小題下面有作答框，直接寫在裡面（把 `YYYY-MM-DD` 換成作答日期）。批改與參考答案寫在作答框正下方，不重答。

---

## 筆記的範例程式

課程筆記裡每個實驗的原始碼都放在 [`examples/`](./examples/)，一個實驗一個子資料夾。**它們是範例，不是作業**；作業寫在 `hw5/`。

| 資料夾 | 檔案 | 筆記裡的位置 | 示範什麼 |
|---|---|---|---|
| [`examples/heap/`](./examples/heap/) | [`heap.c`](./examples/heap/heap.c)、[`alloc.c`](./examples/heap/alloc.c)、[`big.c`](./examples/heap/big.c)、[`slack.c`](./examples/heap/slack.c)、[`realloc_uaf.c`](./examples/heap/realloc_uaf.c)、[`big_header.c`](./examples/heap/big_header.c)、[`prevsize.c`](./examples/heap/prevsize.c) | [第二節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#二malloccallocreallocfree) | 區塊大小與標頭 `0x21`、`/proc/self/maps` 的 `[heap]` 起點；`malloc` 拿到舊資料、`calloc` 清 0、`realloc` 搬家、`calloc` 檢查乘法溢位；大塊用 `mmap`、小塊用 `brk`；〈一塊實際佔多少〉的補充：寫進多出來的空間（ASan）、ASan 紅區的影子記憶體、堆積起點；`realloc` 搬家後舊塊被 `realloc` 自己 `free`（讀舊指標 ASan 報 use-after-free）；`mmap` 大塊的標頭 `0x31002` 與前面空著的 8 byte、標頭前那 8 byte 的三種用途 |
| [`examples/errors/`](./examples/errors/) | [`leak.c`](./examples/errors/leak.c)、[`uaf.c`](./examples/errors/uaf.c)、[`dfree.c`](./examples/errors/dfree.c)、[`overflow.c`](./examples/errors/overflow.c)、[`uninit.c`](./examples/errors/uninit.c) | [第三節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#三五種記憶體錯誤用-asan-抓) | 五種記憶體錯誤，一般執行 vs ASan |
| [`examples/pp/`](./examples/pp/) | [`remove.c`](./examples/pp/remove.c)、[`rm123.c`](./examples/pp/rm123.c) | [第四、五節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)；`rm123.c` 是[自我測驗](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#自我測驗)第 3 題 3-2 用的完整程式 | `push_front` 用指標的指標；刪節點的特判版與 `**pp` 版；`rm123.c`：`head` 是指標變數的串列 `1 2 3` |
| [`examples/klist/`](./examples/klist/) | [`mylist.h`](./examples/klist/mylist.h)、[`tasks.c`](./examples/klist/tasks.c)、[`to_task.c`](./examples/klist/to_task.c)、[`unsafe.c`](./examples/klist/unsafe.c)、[`null_member.c`](./examples/klist/null_member.c)、[`arrow_dot.c`](./examples/klist/arrow_dot.c) | [第六節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#六kernel-的串列list_head-與-container_of) | 照 kernel 介面寫的簡化 `list.h`；一個物件掛兩條串列；`container_of` 編成 `leaq -16(%rdi)`；邊走邊 `free` 要用 `_safe`；`((struct task *)0)->member` 放進 `sizeof`／`typeof` 只取型別、不讀位址 0；`(&all_tasks)->next` 和 `all_tasks.next` 編出同一條 `movq all_tasks(%rip), %rax`（⑧ 展開的第 3 步） |
| [`examples/cleanup/`](./examples/cleanup/) | [`copy.c`](./examples/cleanup/copy.c)、[`early_return.c`](./examples/cleanup/early_return.c) | [第七節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源) | `goto` 集中清理 vs 每個錯誤直接 `return`（洩漏記憶體與 fd） |
| [`examples/stackval/`](./examples/stackval/) | [`stackval.c`](./examples/stackval/stackval.c) | [第七節〈補教：沒給初值的區域變數不是 0〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#補教沒給初值的區域變數不是-0) | 全域、`static` 沒初值是 0；區域變數讀到那格堆疊上次留下的值（`-O0`：32169、12345）；`close(0)` 成功（12-02 複習 malloc 5-2 補教） |
| [`examples/memset/`](./examples/memset/) | [`memfill.c`](./examples/memset/memfill.c)、[`wipe.c`](./examples/memset/wipe.c) | 不是第 11 課筆記，是[〈實用 C 函式〉第二節](../../html/c/實用C函式-常用的函式依用途放在同一頁.html#二把一塊記憶體填成同一個值清-0memset)（2026-12-02 使用者指定） | `memset` 一次填一個 byte（填 1 得到 `0x01010101`、`sizeof` 指標只清 8 byte）；`-O2` 刪掉清密碼的 `memset`、`explicit_bzero` 不會被刪 |

## 批改結果

> 第 1～3 題 2026-11-29 批改（不用寫程式的 9 小題，先批 7 小題）：對 3、不完整 1、錯 3；1-4 於 11-30 補答後批改為對；3-2 於 11-30 判未作答。第 1～3 題全部批改完、不對的全部過關；第 4 題 11-30 批改：4-1、4-2 都對。答案都在本機實際跑過（`grow.c`、`squares.c`、`freelist.c`、`buf.c`、`badpp.c` 與 `file_x` 的偏移、`gcc -O2 -S`，由 Claude 在 scratchpad 執行）。不是「對」的小題要在批改下方的自我練習框重寫，判定算對才過關；全部過關才進自我測驗。
>
> **2026-12-01 作業過關**：新規則把寫程式的題目改成不擋進度的小專案（[專案練習](../../learning/專案練習.md)），作業過關只看第 1～4 題（全部過關）；自我測驗 14 小題 12-01 排進複習排程（盒子 1、12-02）。第 5 題 `tasks` 照舊寫在 `hw5/`，寫好照四個階段批改。

| 題目 | 結果 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|
| 1-1 | 對 | 抓到：`p = realloc(p, want);` 失敗時蓋掉唯一的指標 → 洩漏；改用 `tmp`、失敗時 `free(p)` | — |
| 1-2 | 錯 | 種類「越界」對；錯的那一行是 `malloc(n)`（參數是 byte 數，要 `n * sizeof(*sq)`），不是 `int n = 5;`；改成 `n = 20` 迴圈也變 20 次，照樣越界 | ✅ 過關（11-30） |
| 1-3 | 對 | 抓到：`free(n)` 後才做 `n = n->next` → 釋放後使用；用 `head` 先存下一個的改法正確；tcache 蓋掉 `next` 的解釋也對 | — |
| 1-4 | 對 | 11-30 補答：`malloc(sizeof(b))` 量到指標的 8 byte → 越界，ASan 報在 `b->cap = 64;`（第 18 行），改成 `sizeof(*b)` | — |
| 2-1 | 錯 | 實際 32／48／56（寫 16／32／48）：`size` 之後漏算 `char name[20]` 與 `int flags` 的 24 byte | ✅ 過關（11-30） |
| 2-2 | 錯 | 方法對，偏移跟著 2-1 錯：回傳 `0x55550000a0b0`、`leaq -32(%rdi), %rax`；暫存器要寫 `%rax`，不是 `eax` | ✅ 過關（11-30） |
| 2-3 | 對 | 抓到：偏移 0 → 不用減，回傳 `%rdi` 原值（gcc 編成 `movq %rdi, %rax`）；暫存器一樣要寫 `%rax` | — |
| 3-1 | 不完整 | ` 5` 對；ASan 報的是洩漏 48 byte（3 個節點），不是釋放後使用：`*pp = …` 改的是 `head` 本身，前 3 個節點被跳過、沒 `free` | ✅ 過關（11-30） |
| 3-2 | 未作答 | 11-30 回覆想不出來：`while` 裡要寫 `pp = &(*pp)->next;`（移動 `pp` 自己），不是 `*pp = …`（改寫 `head`） | ✅ 過關（11-30） |
| 4-1 | 對 | 只有 `open(dst)` 失敗會漏 `close(in)`（跳到 `out_free`，`close(in)` 在它上面） | — |
| 4-2 | 對 | `close(in)` → `free(buf)`；`free(NULL)` 多餘但無害（`close(int)` 是筆誤） | — |

---

## 1. 抓錯：四段程式各錯在哪

不用寫程式。下面四支程式各有一個記憶體錯誤。每個小題：**指出錯的那一行、它是筆記[第三節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#三五種記憶體錯誤用-asan-抓)五種錯誤的哪一種，再寫出改好的那一行（或那幾行）**。

### 1-1. 【預測題】下面的程式不帶參數執行正常；帶任何一個參數執行（例如 `./grow x`，讓 `realloc` 要不到記憶體）時有記憶體錯誤。錯的是哪一行、哪一種錯誤？寫出改法。【筆記[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗malloc-不清-0calloc-清-0realloc-會搬家)；[第三節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#三五種記憶體錯誤用-asan-抓)】

`grow.c`（編譯：`gcc -Wall -Wextra -g -fsanitize=address grow.c -o grow`；帶參數執行時要加 `ASAN_OPTIONS=allocator_may_return_null=1`，否則 ASan 會在 `realloc` 那裡直接結束）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
	char *p = malloc(16);
	size_t want = argc > 1 ? SIZE_MAX : 32;

	if (!p)
		return 1;
	strcpy(p, "data");
	p = realloc(p, want);
	if (!p) {
		perror(argv[0]);
		return 1;
	}
	printf("%s\n", p);
	free(p);
	return 0;
}
```

**第 1 次（2026-11-29）**
```
p = realloc(p, want); p malloc 那塊heap 記憶體泄漏,
char *tmp = realloc(p, want);
if (!tmp) {
     free(p);
     perror(argv[0]);
     return 1;
}
p = tmp;
```

> **批改（2026-11-29）：對。** 錯的那一行 `p = realloc(p, want);`、錯誤是洩漏、改法（先存進 `tmp`，失敗時 `free(p)` 再結束，成功才 `p = tmp`）全對。你的改法實測過：帶參數執行時印 `./gu: Cannot allocate memory`、結束狀態 1，ASan 不再報洩漏；不帶參數照常印 `data`。
>
> 原本的程式帶參數執行（`ASAN_OPTIONS=allocator_may_return_null=1 ./grow x`），實測：
>
> ```text
> ./grow: Cannot allocate memory
> Direct leak of 16 byte(s) in 1 object(s) allocated from:
> SUMMARY: AddressSanitizer: 16 byte(s) leaked in 1 allocation(s).
> ```
>
> **參考答案**【[筆記第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗malloc-不清-0calloc-清-0realloc-會搬家)；[第三節〈① 洩漏〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#①-洩漏leakc)】
>
> 核心關鍵：
> 1. 錯的是 `p = realloc(p, want);`；錯誤是**洩漏**。
> 2. 改法：結果先放進另一個變數（`char *tmp = realloc(p, want);`），失敗時 `free(p)`，成功才 `p = tmp;`。
>
> **詳細說明**：`realloc` 失敗時回傳 `NULL`，**原本那塊不動、也不釋放**。直接寫回 `p`，`p` 變成 `NULL`，原本 16 byte 那塊的位址就沒有任何變數記得，再也 `free` 不到。題目的 `if (!p)` 只檢查了「失敗」，但失敗的那一刻已經把唯一的指標蓋掉了。（這支程式接著就 `return`，作業系統會收回整個行程的記憶體；但同樣的寫法放在長期執行的程式或 kernel 裡，每失敗一次就漏一塊。）

### 1-2. 【預測題】下面的程式一般編譯執行印出 `16`、結束狀態 0。錯的是哪一行、哪一種錯誤？寫出改好的那一行。【筆記[第二節〈文法：四個函式〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#文法四個函式)；[第三節〈④ 越界〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#④-越界overflowc)】

`squares.c`（編譯：`gcc -Wall -Wextra -g squares.c -o squares`）：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int n = 5;
	int *sq = malloc(n);

	if (!sq)
		return 1;
	for (int i = 0; i < n; i++)
		sq[i] = i * i;
	printf("%d\n", sq[n - 1]);
	free(sq);
	return 0;
}
```

**第 1 次（2026-11-29）**
```
int n = 5; 只有給5byte,但後面的for卻遍歷了5次, 需要20byte的空間,所以到第二個的時候已經越界
int n = 20;
```

> **批改（2026-11-29）：錯。** 錯誤種類「越界」對，「到第二個的時候已經越界」也對（`sq[1]` 佔第 4～7 byte，只有第 4 byte 在 5 byte 裡）；但**錯的那一行**和**改法**都不對：
> - 錯的不是 `int n = 5;`。`n` 是**元素個數**，5 個平方數本來就是要的；錯的是 `int *sq = malloc(n);`：`malloc` 的參數是 **byte 數**，要的是 `n` 個 `int`，卻只要了 `n` 個 byte。
> - 改成 `int n = 20;` 沒有修好：`n` 同時是迴圈次數，變成要寫 20 個 `int`（80 byte），`malloc(20)` 只給 20 byte，照樣越界。實測（你的改法，加 ASan）：
>
> ```text
> ==18198==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x503000000054 ...
> 0x503000000054 is located 0 bytes after 20-byte region [0x503000000040,0x503000000054)
> ```
>
> 原本的程式加 ASan，報在第 12 行（`sq[i] = i * i;`）、第一次越界就是 `i = 1`：
>
> ```text
> WRITE of size 4 at 0x502000000014 thread T0
>     #0 ... in main squares.c:12
> 0x502000000015 is located 0 bytes after 5-byte region [0x502000000010,0x502000000015)
> ```
>
> 照下面的改法改完，加 ASan 執行印 `16`、結束狀態 0，沒有報錯。
>
> **參考答案**【[筆記第二節〈文法：四個函式〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#文法四個函式)；[第三節〈④ 越界〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#④-越界overflowc)】
>
> 核心關鍵：
> 1. 錯的是 `int *sq = malloc(n);`；錯誤是**越界**（heap buffer overflow）。
> 2. 改好的那一行：`int *sq = malloc(n * sizeof(*sq));`（寫 `n * sizeof(int)` 也算）。
>
> **詳細說明**：`malloc(size)` 的 `size` 是 byte 數，不是元素個數。5 個 `int` 要 5 × 4 ＝ 20 byte。寫 `sizeof(*sq)` 而不寫 `sizeof(int)`，好處是 `sq` 的型別以後改成 `long *` 時這行不用跟著改。一般執行沒當掉、還印出正確的 `16`，是因為 5 byte 的請求實際拿到一塊 24 byte 可用的區塊（[第二節〈實驗：一塊實際佔多少〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗一塊實際佔多少)），寫出去的 15 byte 剛好落在這塊自己的空間裡——結果正確不代表沒越界。

**自我練習**（不批改）

```
錯的是 int *sq = malloc(n); 這樣只會分配5byte
改成
int *sq = malloc(n * sizeof(*sq));
```

### 1-3. 【預測題】下面的程式想把整條串列釋放掉，一般執行 segfault。錯的是哪一行、哪一種錯誤？寫出改法（可以多宣告一個變數）。【筆記[第三節〈② 釋放後使用〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#②-釋放後使用uafc)；[第六節〈邊走邊 `free`：為什麼要 `_safe`〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#邊走邊-free為什麼要-_safe)】

`freelist.c`（編譯：`gcc -Wall -Wextra -g freelist.c -o freelist`）：

```c
#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

int main(void)
{
	struct node *head = NULL, *n;

	for (int v = 3; v >= 1; v--) {
		n = malloc(sizeof(*n));
		if (!n)
			return 1;
		n->val = v;
		n->next = head;
		head = n;
	}
	for (n = head; n; n = n->next)
		free(n);
	return 0;
}
```

**第 1 次（2026-11-29）**
```
for (n = head; n; n = n->next)
		free(n);
已經釋放掉的n還繼續使用(use-after-free), tcache 應該會把前16byte寫成8byte的編碼 8byte的檢查值
n->next 是在 n+8byte的地方 有可能跑到沒有對應或權限的記憶體位址所以噴segfault
for (n = head; n; n = head) {
  head = n->next;
  free(n);
}
```

> **批改（2026-11-29）：對。** 錯的那一行（`for` 的 `n = n->next`）、錯誤是釋放後使用、改法都對。你的改法用 `head` 當暫存：每圈先 `head = n->next` 存下下一個，再 `free(n)`，下一圈 `n = head`——沒有讀到已經 `free` 的節點。實測加 ASan 執行，結束狀態 0、沒有報錯。
>
> 你寫的當掉原因也對，實測確認：`free` 前後在 `gdb` 看第一個節點（`val = 1` 那個，位址 `0x5555555592e0`）：
>
> ```text
> $2 = {val = 1, next = 0x5555555592c0}
> （free(n) 之後）
> $3 = {val = 1431655769, next = 0x2d6151e40d968210}
> 0x5555555592e0:	0x0000000555555559	0x2d6151e40d968210
> ```
>
> 前 8 byte 被 tcache 寫成編碼過的「下一個空塊」（這個 bin 原本是空的，所以是位址右移 12 位 `0x555555559`），後 8 byte 是檢查值；`next` 正好在偏移 8，讀到的是檢查值 `0x2d6151e40d968210`，拿它當位址去讀 `n->next` → segfault（結束狀態 139）。另外：這支程式 `gcc -Wall -Wextra` 編譯時其實有警告 `pointer 'n' used after 'free' [-Wuse-after-free]`（第 21 行），編譯器已經看出來了。
>
> **參考答案**【[筆記第三節〈② 釋放後使用〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#②-釋放後使用uafc)；[第六節〈邊走邊 `free`：為什麼要 `_safe`〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#邊走邊-free為什麼要-_safe)】
>
> 核心關鍵：
> 1. 錯的是 `for (n = head; n; n = n->next)` 的 `n = n->next`：`free(n)` 之後才讀 `n->next`；錯誤是**釋放後使用**。
> 2. 改法：`free` 之前先把下一個存起來，例如
>    ```c
>    struct node *next;
>
>    for (n = head; n; n = next) {
>    	next = n->next;
>    	free(n);
>    }
>    ```
>    （你用 `head` 當暫存也對。）
>
> **詳細說明**：`for` 的第三段 `n = n->next` 在迴圈本體 `free(n)` **之後**才執行，所以讀的是已經還回去的記憶體。kernel 的 `list_for_each_entry_safe` 多一個 `n` 參數，就是做這件事：先存下一個，再處理目前這個。

### 1-4. 【預測題】下面的程式一般編譯執行印出 `hi`，`-Wall -Wextra` 沒有警告，但用 ASan 跑會報錯。錯的是哪一行、哪一種錯誤？ASan 會說是在哪一行**寫**出事（寫出行號或那行程式）？寫出改好的那一行。【筆記[第二節〈文法：四個函式〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#文法四個函式)；[第三節〈④ 越界〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#④-越界overflowc)】

`buf.c`（編譯：`gcc -Wall -Wextra -g -fsanitize=address buf.c -o buf`）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct buf {
	size_t len;
	size_t cap;
	char *data;
};

int main(void)
{
	struct buf *b = malloc(sizeof(b));

	if (!b)
		return 1;
	b->len = 0;
	b->cap = 64;
	b->data = malloc(b->cap);
	if (!b->data) {
		free(b);
		return 1;
	}
	strcpy(b->data, "hi");
	printf("%s\n", b->data);
	free(b->data);
	free(b);
	return 0;
}
```

**第 1 次（2026-11-29）**
```
struct buf *b = malloc(sizeof(b)); 忘了給b加*, 這個sizeof是指標

struct buf *b = malloc(sizeof(*b));

越界
b->cap = 64; 這一行, 因爲b->len已經用了8byte, 到cap就越界了
```

> **批改（2026-11-30）：對。** 錯的那一行 `malloc(sizeof(b))`（量的是指標 8 byte，不是 `struct buf` 的 24 byte）、種類越界（heap-buffer-overflow）、ASan 報在 `b->cap = 64;`（第 18 行）、改法 `malloc(sizeof(*b))`，四樣都對；「`len` 已經用掉 8 byte，寫 `cap` 就超出」也說對了原因。實測（原本的程式加 ASan）：
>
> ```text
> ==13413==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x502000000018 ...
> WRITE of size 8 at 0x502000000018 thread T0
>     #0 ... in main buf.c:18
> 0x502000000018 is located 0 bytes after 8-byte region [0x502000000010,0x502000000018)
> ```
>
> 改成 `malloc(sizeof(*b))` 後加 ASan 執行印 `hi`、結束狀態 0，沒有報錯。
>
> **參考答案**【[筆記第二節〈文法：四個函式〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#文法四個函式)；[第三節〈④ 越界〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#④-越界overflowc)】
>
> 核心關鍵：
> 1. 錯的是 `struct buf *b = malloc(sizeof(b));`，越界（heap-buffer-overflow）。
> 2. ASan 報在 `b->cap = 64;`（第 18 行）。
> 3. 改成 `struct buf *b = malloc(sizeof(*b));`。
>
> **詳細說明**：`b` 是指標，`sizeof(b)` 是 8；`struct buf` 是三個 8 byte 的欄位共 24 byte。`len` 在偏移 0～7，剛好落在 8 byte 裡；`cap` 在偏移 8，第一次寫就超出，所以 ASan 報在第 18 行而不是 `malloc` 那行（`allocated by` 那段才會指到 `malloc`）。一般執行不會當，是因為 glibc 至少切 24 byte 可用的區塊（第二節〈實驗：一塊實際佔多少〉），越界剛好還在區塊裡。寫 `sizeof(*b)` 的好處是型別改了也不用跟著改。

## 2. `container_of` 要退多少

不用寫程式。

```c
#include <stdio.h>
#include <stddef.h>

struct list_head { struct list_head *next, *prev; };
#define container_of(ptr, type, member) \
	((type *)((char *)(ptr) - offsetof(type, member)))

struct file_x {
	long size;
	char name[20];
	int flags;
	struct list_head link;
	short mode;
};

struct file_x *to_file(struct list_head *p)
{
	return container_of(p, struct file_x, link);
}
```

### 2-1. 【預測題】預測：`offsetof(struct file_x, link)`、`offsetof(struct file_x, mode)`、`sizeof(struct file_x)` 各是多少？【筆記[第六節〈`container_of`：從成員退回整個 `struct`〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of從成員退回整個-struct)；[第 10 課〈對齊規則〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)】

**第 1 次（2026-11-29）**
```
offsetof(struct file_x, link): 16byte
offsetof(struct file_x, mode): 32byte
sizeof(struct file_x): 48byte
```

> **批改（2026-11-29）：錯。** 三個值都不對：`link` 是 32（寫 16）、`mode` 是 48（寫 32）、`sizeof` 是 56（寫 48）。三個都差 16，是 `link` 一開始就算錯、後面跟著錯。實測：
>
> ```text
> 32 48 56
> ```
>
> （印的是 `offsetof(struct file_x, link)`、`offsetof(struct file_x, mode)`、`sizeof(struct file_x)`。）
>
> **參考答案**【[筆記第六節〈`container_of`：從成員退回整個 `struct`〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of從成員退回整個-struct)；[第 10 課〈對齊規則〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)】
>
> 核心關鍵：
> 1. `offsetof(struct file_x, link)` ＝ 32、`offsetof(struct file_x, mode)` ＝ 48、`sizeof(struct file_x)` ＝ 56。
>
> **詳細說明**：照對齊規則一個欄位一個欄位放：
>
> ```text
> 偏移  0～7    long size        8 byte，放在 0
> 偏移  8～27   char name[20]    char 對齊 1，接在 8，佔 20 byte → 結束在 28
> 偏移 28～31   int flags        要 4 的倍數，28 可以 → 結束在 32
> 偏移 32～47   struct list_head link   兩個指標 16 byte，要 8 的倍數，32 可以 → 結束在 48
> 偏移 48～49   short mode       要 2 的倍數，48 可以 → 結束在 50
> 偏移 50～55   （尾巴 padding）  整個 struct 對齊 8，50 補到 56
> ```
>
> 寫成 16，像是 `size` 之後只算了 8 byte，漏了 `name[20]` 和 `flags` 的 24 byte（8＋24＝32）。陣列成員佔「元素大小 × 個數」，`char name[20]` 就是 20 byte。

**自我練習**（不批改）

```
我把char name當成1byte所以出錯了
重新計算成20byte
offsetof(struct file_x, link): 32byte
offsetof(struct file_x, mode): 48byte
sizeof(struct file_x): 56byte
```

### 2-2. 【預測題】預測：`to_file((struct list_head *)0x55550000a0d0)` 回傳的位址是多少（十六進位）？`to_file` 用 `gcc -O2 -S` 編譯，組合語言是哪幾行？【筆記[第六節〈`container_of` 編出來是一條減法〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of-編出來是一條減法)】

**第 1 次（2026-11-29）**
```
1. 0x55550000a0c0
2. 
leaq -16(rdi), eax
ret
```

> **批改（2026-11-29）：錯。** 方法對（`container_of` 就是「成員位址 − 成員偏移」，編成一條 `leaq`），但偏移照 2-1 的 16 算，所以位址和指令裡的數字都錯：回傳 `0x55550000a0b0`（寫 `0x55550000a0c0`），指令是 `leaq -32(%rdi), %rax`（寫 `-16`）。另外暫存器要寫 `%rax`：回傳的是 8 byte 的指標，`%eax` 只有低 32 位元，寫 `%eax` 會把位址的高 32 位元清掉；AT&T 語法的暫存器名稱前面也要有 `%`。實測：
>
> ```text
> $ gcc -O2 -S fx.c -o -
> to_file:
> 	leaq	-32(%rdi), %rax
> 	ret
> ```
>
> 程式印出的 `to_file((struct list_head *)0x55550000a0d0)` 是 `0x55550000a0b0`。
>
> **參考答案**【[筆記第六節〈`container_of` 編出來是一條減法〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of-編出來是一條減法)】
>
> 核心關鍵：
> 1. 回傳 `0x55550000a0d0 − 32 ＝ 0x55550000a0b0`。
> 2. 組合語言：`leaq -32(%rdi), %rax`、`ret`。
>
> **詳細說明**：`offsetof(struct file_x, link)` 是 32（見 2-1），十六進位 `0x20`；`0xa0d0 − 0x20 ＝ 0xa0b0`。參數 `p` 在 `%rdi`、回傳值放 `%rax`；`lea` 只算位址不讀記憶體，所以 `container_of` 在執行時就是一條減法。

**自我練習**（不批改）

```
0x55550000a0b0: 要減32byte

leaq -32(%rdi), %rax
ret
```

### 2-3. 【預測題】只改一個地方：把 `struct list_head link;` 移到 `struct file_x` 的**第一個**欄位，其他不變。`to_file` 的組合語言變成哪幾行？【筆記[第六節〈`container_of` 編出來是一條減法〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of-編出來是一條減法)】

**第 1 次（2026-11-29）**
```
leaq (rdi), eax
ret
```

> **批改（2026-11-29）：對。** 重點抓到了：`link` 移到第一個，偏移變 0，不用減，回傳值就是傳進來的 `p`。gcc 實際編出的是 `movq %rdi, %rax`；你寫的 `leaq (%rdi)` 算出來一樣（`%rdi + 0`），這兩個都算對——gcc 挑 `mov` 是它自己的選擇，筆記沒教過。**但暫存器寫錯了**，跟 2-2 一樣：要寫 `%rax`、不是 `eax`，而且要加 `%`。寫成 `%eax` 的話，回傳值只剩位址的低 32 位元。實測：
>
> ```text
> to_fy:
> 	movq	%rdi, %rax
> 	ret
> ```
>
> **參考答案**【[筆記第六節〈`container_of` 編出來是一條減法〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of-編出來是一條減法)】
>
> 核心關鍵：
> 1. 偏移 0，不用減：`movq %rdi, %rax`、`ret`（寫 `leaq (%rdi), %rax` 也算）。
>
> **詳細說明**：`container_of(p, struct file_x, link)` 算的是 `(char *)p - 0`，編譯器直接把參數當回傳值。這也是為什麼很多 kernel 結構把最常用的 `list_head` 放第一個：轉換完全不花指令（但 `container_of` 本來就只有一條指令，差別很小）。

## 3. 寫錯一個字的 `**pp`

不用寫程式。下面的 `remove_val` 是照筆記第五節的 `remove_pp` 寫的，但 `while` 裡有一行寫錯了。

`badpp.c`（編譯：`gcc -Wall -Wextra -g badpp.c -o badpp`）：

```c
#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

static void push_front(struct node **headp, int val)
{
	struct node *n = malloc(sizeof(*n));

	if (!n)
		exit(1);
	n->val = val;
	n->next = *headp;
	*headp = n;
}

static void remove_val(struct node **headp, int val)
{
	struct node **pp = headp;

	while (*pp && (*pp)->val != val)
		*pp = (*pp)->next;
	if (*pp) {
		struct node *victim = *pp;

		*pp = victim->next;
		free(victim);
	}
}

static void print(const struct node *n)
{
	for (; n; n = n->next)
		printf(" %d", n->val);
	printf("\n");
}

int main(void)
{
	struct node *head = NULL;

	for (int v = 5; v >= 1; v--)
		push_front(&head, v);
	remove_val(&head, 4);
	print(head);
	while (head) {
		struct node *next = head->next;

		free(head);
		head = next;
	}
	return 0;
}
```

### 3-1. 【預測題】預測：在終端機執行，印出什麼？改用 `-fsanitize=address` 編譯執行，ASan 會報哪一種錯、一共幾 byte？【筆記[第五節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)；[第三節〈① 洩漏〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#①-洩漏leakc)】

**第 1 次（2026-11-29）**
```
5
use after free
4byte
```

> **批改（2026-11-29）：不完整。** 印出 ` 5`（前面有一個空白）對；ASan 的部分錯了：報的是**洩漏**（LeakSanitizer），不是釋放後使用，一共 **48 byte**（3 個節點），不是 4 byte。實測：
>
> ```text
> $ ./badpp
>  5
> $ ./badpp_asan 2>&1 | grep -E "ERROR|leak of|SUMMARY"
> ==18185==ERROR: LeakSanitizer: detected memory leaks
> Direct leak of 16 byte(s) in 1 object(s) allocated from:
> Indirect leak of 32 byte(s) in 2 object(s) allocated from:
> SUMMARY: AddressSanitizer: 48 byte(s) leaked in 3 allocation(s).
> ```
>
> **參考答案**【[筆記第五節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)；[第三節〈① 洩漏〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#①-洩漏leakc)】
>
> 核心關鍵：
> 1. 印出 ` 5`。
> 2. ASan 報**記憶體洩漏**，共 48 byte（3 個節點各 16 byte）。
>
> **詳細說明**：`pp` 一開始是 `headp`，也就是 `&head`。`*pp = (*pp)->next;` 寫的是 `*pp`——就是 `head` 本身，所以每走一步，**`head` 就被往後改一格**：
>
> ```text
> 開始          head → [1] → [2] → [3] → [4] → [5]
> 1 ≠ 4         head ─────→ [2]          （[1] 沒人指了）
> 2 ≠ 4         head ───────────→ [3]
> 3 ≠ 4         head ─────────────────→ [4]   停：*pp 指向 [4]
> 刪掉 [4]      head ───────────────────────→ [5]，free([4])
> ```
>
> 所以 `print(head)` 只剩 ` 5`；`main` 最後的 `while` 也只 `free` 了 [5]。[1]、[2]、[3] 沒被 `free`、也沒有變數記得 → 洩漏。每個節點 `int val`（4）＋ padding（4）＋ `next`（8）＝ 16 byte。ASan 把 [1] 算「直接洩漏」16 byte（沒有任何指標指向它），[2]、[3] 算「間接洩漏」32 byte（只被已經洩漏的節點指著）。[3] 的 `next` 指向已經 `free` 的 [4]，但沒有人再去讀它，所以不會有釋放後使用。

**自我練習**（不批改）

```
5
是leak
共 3* 16= 48byte

因爲remove_val, head也不斷移動,最後1,2,3 都被泄漏掉
```

### 3-2. 【預測題】只改一行，讓 `remove_val` 變成正確的版本。寫出改好的那一行。【筆記[第五節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)】

**第 1 次（2026-11-29）**
```
想不出如何只改一行, 不能添加嗎?
		
```

> **批改（2026-11-30）：未作答。** 作答框寫「想不出如何只改一行」，11-30 在對話裡回覆「我想不出來」，照規則判未作答；直接給參考答案，要在自我練習框寫到過關。實測（改好那一行，加 `-fsanitize=address`）：
>
> ```text
> $ ./goodpp; echo exit=$?
>  1 2 3 5
> exit=0
> ```
>
> （ASan 沒有任何報告：4 被刪掉、`free` 了，其他 4 個節點在 `main` 最後的 `while` 都被 `free`。）
>
> **參考答案**【[筆記第五節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)】
>
> 核心關鍵：
> 1. `while` 裡那行改成 `pp = &(*pp)->next;`。
>
> **詳細說明**：原本的 `*pp = (*pp)->next;` 是**寫進 `pp` 指著的那一格**——第一圈那一格就是 `main` 的 `head`，所以 `head` 被一路往後改（3-1 的洩漏）。要的是「往下走一格」：讓 `pp` **自己**改去指下一格，也就是目前節點的 `next` 欄位那一格。由內往外讀：`*pp` 是目前節點的位址，`(*pp)->next` 是它的 `next` 欄位，`&` 取那個欄位的位址，存回 `pp`。`head` 一次都沒被寫，走到 4 時 `pp` 指著 3 的 `next`，`*pp = victim->next;` 把 3 的 `next` 改成指向 5。
>
> ```text
> 開始        pp ──▶ head ──▶ [1|next] ──▶ [2|next] ──▶ [3|next] ──▶ [4|next] ──▶ [5|NULL]
> 1 ≠ 4       pp ─────────────────▲
>                         （指著 1 的 next 那一格）
> 2 ≠ 4       pp ──────────────────────────────▲
> 3 ≠ 4       pp ───────────────────────────────────────────▲   *pp 是 4，停
> 刪掉 4      3 的 next 改成指向 5，free(4)；head 從頭到尾沒變
> ```
>
> 「只改一行」的線索：錯的那行跟正確那行只差在**左邊寫的是 `*pp` 還是 `pp`**（`pp = …` 移動 `pp`、`*pp = …` 改寫它指著的那一格），右邊因為 `pp` 要裝「一格的位址」，所以要多一個 `&`。

**自我練習**（不批改）

```
爲了讓head不移動
所以
pp = &(*pp)->next;
```

## 4. 標籤排錯順序

不用寫程式。下面是筆記第七節 `copy.c` 的 `copy_file`，但尾端兩個標籤的順序被調換了（其他完全一樣）：

`copy2.c`（編譯：`gcc -Wall -Wextra -g copy2.c -o copy2`）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSZ 4096

/* 把 src 複製到 dst；成功回傳 0，失敗回傳 -1 */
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
out_close_in:
	close(in);
out_free:
	free(buf);
out:
	return ret;
}

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "usage: %s src dst\n", argv[0]);
		return 2;
	}
	return copy_file(argv[1], argv[2]) ? 1 : 0;
}
```

### 4-1. 【預測題】預測：四種失敗（`open(src)` 失敗、`malloc` 失敗、`open(dst)` 失敗、`write` 失敗）和成功，哪一種情況會漏還資源？漏還的是哪一個？【筆記[第七節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源)】

**第 1 次（2026-11-30）**
```
open(dst): 漏了close(in)
```

> **批改（2026-11-30）：對。** 只有 `open(dst)` 失敗會漏，漏的是 `in`（`close(in)` 沒做）。實測（`dst` 放在不存在的資料夾，讓 `open(dst)` 失敗；`strace` 只看 `openat` 和 `close`，程式啟動時 `ld.so` 的那幾行省略）：
>
> ```text
> $ strace -e trace=openat,close ./copy2 in.txt nodir/out.txt
> openat(AT_FDCWD, "in.txt", O_RDONLY)    = 3
> openat(AT_FDCWD, "nodir/out.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644) = -1 ENOENT (No such file or directory)
> close(4)                                = 0
> nodir/out.txt: No such file or directory
> +++ exited with 1 +++
> ```
>
> `in` 是 fd 3，從頭到尾沒有 `close(3)`。`close(4)` 不是 `copy_file` 做的，是 `perror` 自己 `dup` 了一份 fd 2 再關掉（[第 8 課課後討論第 6 章〈`perror` 為什麼有時寫到 fd 3〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)）。
>
> **參考答案**【[筆記第七節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源)】
>
> 核心關鍵：
> 1. 只有 `open(dst)` 失敗會漏，漏的是 `in`（沒有 `close(in)`）。
>
> **詳細說明**：`open(dst)` 失敗跳到 `out_free`，標籤從那裡往下執行 `free(buf)` → `return`；`close(in)` 排在 `out_free` **上面**，跳不到。其他情況都沒漏：`open(src)` 失敗跳 `out`，什麼都還沒拿；`malloc` 失敗跳 `out_close_in`，`close(in)`、`free(NULL)` 都做到（見 4-2）；`write` 失敗與成功從 `out_close_out` 一路往下，三樣都還。標籤要照「拿的相反順序」排：最後拿的 `out` 最先還，接著 `buf`，最後 `in`——對調後 `in` 和 `buf` 的順序反了。

### 4-2. 【預測題】預測：`malloc` 失敗時，依序執行了哪幾個清理動作？有沒有哪一個是多餘但無害的？【筆記[第七節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源)；[第二節〈文法：四個函式〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#文法四個函式)】

**第 1 次（2026-11-30）**
```
1. close(int)
2. free(buf)
free(buf)多餘,但free(NULL)不會造成錯誤
```

> **批改（2026-11-30）：對。** 依序 `close(in)`（你寫成 `close(int)`，是筆誤）→ `free(buf)`；`free(buf)` 是多餘的，因為這時 `buf` 是 `NULL`，`free(NULL)` 什麼都不做。實測用一個 `LD_PRELOAD` 的假 `malloc` 讓 4096 byte 那次回傳 `NULL`，`strace` 看到 `openat("in.txt") = 3` 之後有 `close(3)`，結束狀態 1。
>
> **參考答案**【[筆記第七節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源)；[第二節〈文法：四個函式〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#文法四個函式)】
>
> 核心關鍵：
> 1. 依序 `close(in)` → `free(buf)`（然後 `return -1`）。
> 2. `free(buf)` 多餘但無害：`buf` 是 `NULL`，`free(NULL)` 什麼都不做。
>
> **詳細說明**：`malloc` 失敗跳到 `out_close_in`，從那裡往下掉：`close(in)`，再經過 `out_free` 的 `free(buf)`，最後 `out` 的 `return ret`（`ret` 還是 -1）。在正確的 `copy.c` 裡 `malloc` 失敗只會 `close(in)`，不會碰 `free`；這裡多做的 `free(NULL)` 是標籤順序錯了的副作用，只是剛好無害。

## 5. `tasks`：用嵌入式串列寫一個任務排程器

在 `hw5/` 寫 `tasks.c`，編譯：`gcc -Wall -Wextra tasks.c -o tasks`。

**用法**：`./tasks`，從 `stdin` 一行讀一個指令，管理一組任務（task）：「全部的任務」依加入順序排；另有一個「執行佇列」，`next` 每次從佇列最前面拿一個出來執行、再放回佇列尾巴（輪流執行，round-robin）。

**規格**：

1. 每行一個指令，欄位用空白（空格或 tab，可以連續好幾個）分隔，行首行尾的空白不算。每行最多 100 個字元。**空行（或只有空白）忽略**。
2. 指令共 5 種：

   | 指令 | 做什麼 |
   |---|---|
   | `add ID NAME` | 新增一個任務，放在「全部」的最後面；**不**放進執行佇列 |
   | `run ID` | 把這個任務放到執行佇列的最後面；已經在佇列裡就什麼都不做（不算錯誤） |
   | `del ID` | 把這個任務從「全部」和執行佇列（如果在裡面）拿掉並釋放 |
   | `next` | 執行佇列是空的：印 `idle`；不是空的：印 `next ID NAME`（佇列最前面那個），再把它移到佇列的最後面 |
   | `list` | 印兩行：`all:` 後面依加入順序接每個任務的 ` ID`；`run:` 後面依佇列順序接 ` ID`（沒有任何任務就是 `all:`、`run:` 兩行，冒號後面沒有空白） |

3. `ID` 是 1～5 位的十進位數字（只能是 `0`～`9`，不能有正負號），值在 1～99999；`NAME` 是 1～15 個字元、不含空白的字串。
4. 錯誤（都印到 `stderr`，印完**繼續處理下一行**）：
   - 指令名不是上面 5 種、欄位個數不對、`ID` 或 `NAME` 不合法：印 `bad: <原本那一行>`（原本那一行就是讀到的那一行，去掉結尾的換行，前後的空白保留）。
   - `add` 的 `ID` 已經存在：印 `dup ID`。
   - `run`、`del` 的 `ID` 不存在：印 `no ID`。
5. 讀到 `EOF` 結束：釋放所有任務；中間印過任何錯誤就回傳 1，否則回傳 0。
6. 以 `printf 'add 1 init\nadd 2 sshd\nadd 3 bash\nrun 2\nrun 3\nlist\nnext\nnext\nnext\nlist\n' | ./tasks` 為例，`stdout` 是：

   ```text
   all: 1 2 3
   run: 2 3
   next 2 sshd
   next 3 bash
   next 2 sshd
   all: 1 2 3
   run: 3 2
   ```

7. **結構要求**（這一題要練的就是這個）：
   - 任務用一個 `struct task` 表示，**每個任務 `malloc` 一次**；任務的數量沒有上限（不能用固定大小的陣列存任務）。
   - `struct task` 裡嵌**兩個** `struct list_head`（一個掛在「全部」、一個掛在執行佇列），兩條串列各有一個 `struct list_head` 當頭。
   - 從串列節點拿到任務時，**一律用 `container_of`**（或建立在它之上的 `list_entry`、`list_for_each_entry`）。可以把筆記的 [`mylist.h`](./examples/klist/mylist.h) 複製到 `hw5/` 使用，缺的函式自己加進去。
   - 用 ASan 編譯（`-fsanitize=address`），題目的驗證指令全部跑完都不能有任何 ASan 報告（包括洩漏）。

### 5-1. 【實測題】寫好 `tasks.c`。【規格；筆記[第六節〈`list_head` 與 `container_of`〉](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#六kernel-的串列list_head-與-container_of)、[第二節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#二malloccallocreallocfree)、[第三節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#三五種記憶體錯誤用-asan-抓)】

驗證由 Claude 執行，會跑的指令（你也可以自己跑跑看，不用貼輸出）：

```sh
cd hw5
gcc -Wall -Wextra -g -fsanitize=address,undefined tasks.c -o tasks
printf 'add 1 init\nadd 2 sshd\nadd 3 bash\nrun 2\nrun 3\nrun 2\nlist\nnext\nnext\nnext\nlist\n' | ./tasks; echo "exit=$?"
printf 'add 1 init\nadd 1 again\nrun 7\ndel 7\nfoo\nadd x y\nadd 0 z\nadd 100000 big\nadd 5 abcdefghijklmnop\nadd 5 abcdefghijklmno\nlist\n' | ./tasks; echo "exit=$?"
printf 'add 1 a\nadd 2 b\nadd 3 c\nrun 1\nrun 2\nrun 3\ndel 2\nlist\nnext\nnext\nnext\ndel 1\ndel 3\nlist\nnext\n' | ./tasks; echo "exit=$?"
printf '' | ./tasks; echo "exit=$?"
printf '\n\nnext\nlist\n' | ./tasks; echo "exit=$?"
printf '  add   3   x  \nadd 4 y z\nrun\nlist extra\nlist\n' | ./tasks; echo "exit=$?"
```

**第 1 次（YYYY-MM-DD）**
```
（程式寫在 hw5/tasks.c）
```
