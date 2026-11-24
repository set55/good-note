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
| [第 10 課：`struct`、`union`、`enum`、`const` 與函式指標](#已答第-10-課structunionenumconst-與函式指標) | [struct與函式指標-記憶體版面與對齊、union、enum、const與操作表](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#自我測驗) | 已答（2026-11-24 批改 21 小題，對 11；不對的 10 小題 11-24 全部過關，進複習排程） |

---

## 已答：第 10 課：`struct`、`union`、`enum`、`const` 與函式指標

> 題目來自 [struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)。
> 每題拆成小題（`N-M`），每個小題各有一個作答框；題目只寫一次，寫在小題的 `####` 標題裡（2026-11-24 照 11-21 的規則改版）。整題共用的程式碼附在大題開頭；只給某幾個小題用的程式寫在大題的題幹裡，標明「3-1、3-2 用的…」；只給一個小題用的程式放在那個小題的標題下面。批改寫在該小題的作答框正下方。
>
> 2026-11-18 照新題型重出：大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好，不用附理由；寫著「哪一個機制？寫一句」的小題才寫理由，而且只要一句。

### 成績表

| 題目 | 結果 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|
| 1-1 | 對 | 8、5、不是 4 的倍數 | — |
| 1-2 | 大致對 | 抓到「x86 允許、有些架構擋」；但機制寫成「跨分頁」，決定的是 CPU 支不支援沒對齊的存取，同一頁內一樣會被擋 | ✅ 過關（11-24） |
| 1-3 | 對 | 16、10；順序漏寫，對話補答 `long b; char a; char c;` 判對 | — |
| 2-1 | 錯 | 寫成 `r[i].score`（抄 C 那一行）；要的是位址算式 `r + 12i + 8` | ✅ 過關（11-24） |
| 2-2 | 對 | 16、12 | — |
| 2-3 | 對 | 只剩 `movl %edi, %eax`、沒有 `shrq`（漏寫 `ret` 不扣） | — |
| 3-1 | 錯 | 以為 `local` 寫不進去、沒有結束狀態；`local` 在可寫的堆疊上，印出兩行後寫 `limit`（唯讀分頁）才 segfault，結束狀態 139 | ✅ 過關（11-24） |
| 3-2 | 大致對 | 「常數摺疊」只解釋了 `local` 印 5；缺「改 const 物件是 UB，編譯器假設它不會被改」，寫 `limit` 被刪也是因為這個 | ✅ 過關（11-24） |
| 3-3 | 不完整 | `jmp .L3` 對；改宣告要加 `volatile`（不是改成指標），kernel 寫法要轉成 `volatile` 指標（`READ_ONCE`），而且漏了 `!` | ✅ 過關（11-24） |
| 3-4 | 對 | 錯；兩邊讀到同一個值，加 1 遺失、不到 200 萬 | — |
| 4-1 | 對 | `00 00 10 41`、4 | — |
| 4-2 | 對 | `v.kind = K_FLOAT;` | — |
| 4-3 | 不完整 | 有 `default` 沒警告對；沒 `default` 時警告指出的是「`PURPLE` 沒處理」，不是「沒有 default」 | ✅ 過關（11-24） |
| 5-1 | 對 | 函式指標 vs 回傳 `int *` 的函式 | — |
| 5-2 | 錯 | 錯的是相減那一行，不是陣列型別；改成 `long` 照樣錯（`qsort` 只看回傳的 `int`），要改成只比較不相減 | ✅ 過關（11-24） |
| 5-3 | 對 | 表加一列（用到 `random_read`）；對話補答 `main`、`find_dev` 不用改，判對 | — |
| 5-4 | 不完整 | 「外部不能修改」沒講到決定性的一點：放在唯讀記憶體，執行時改不掉 | ✅ 過關（11-24） |
| 5-5 | 對 | `ops`、`read` 的偏移；`jmp *16(%rax)` | — |
| 6-1 | 對 | 都是 `0x78` | — |
| 6-2 | 錯 | `b` = `0x12` 對；`a` 不隨端序變，還是 `0x78` | ✅ 過關（11-24） |
| 6-3 | 未作答 | 寫「不確定」；位元欄位的位置由編譯器決定，遮罩把位置寫死 | ✅ 過關（11-24） |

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

#### 1-1. 預測：`struct tail t[2];` 的 `(char *)&t[1].i - (char *)&t[0]` 是多少？假設 `struct tail` 尾巴不補、大小是 5，`t[1].i` 從陣列開頭 `&t[0]` 算起的偏移會是多少？它是不是 4 的倍數？

**第 1 次（2026-11-24）**
```
1. 8byte
2. 5byte
3. 不是
```

> **批改**：**對**。8、5、不是 4 的倍數，兩點都答到。
>
> **參考答案**【[第二節〈尾巴的 padding 是為了陣列〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)】
>
> **核心關鍵**：
>
> 1. 8。
> 2. 5，不是 4 的倍數（沒對齊）。
>
> **詳細說明**：陣列元素緊緊相鄰，`t[1]` 從 `t[0]` 加 `sizeof` 的地方開始，所以差的就是 `sizeof(struct tail)` ＝ 8（本機實測 8）。大小補到 `struct` 對齊（4）的倍數，**每一個**元素的 `i` 才會落在 4 的倍數上；尾巴的 padding 完全是為了陣列。

#### 1-2. `struct tight p[2];` 之後寫 `int *ip = &p[1].i;`，gcc 會警告。同一支程式在 x86 上跑得出正確結果，換到某些架構卻會當掉——決定這個差別的是哪一個機制？寫一句。

**第 1 次（2026-11-24）**
```
記憶體映射的分頁是4096, 是4or8的倍數,那5的倍數就有可能被切到不同區塊
x86 沒關係 但arm會擋掉
```

> **批改**：**大致對**。主線對：差別在硬體（x86 允許、有些架構不允許），而且跟位址不是 4 的倍數有關。但你寫的機制「被切到不同**分頁**」是錯的：跨不跨 4096 的分頁不是決定因素。`p[1].i` 在本機的位址是 `…cb`，跟它前後的 byte 在同一頁裡；在不允許沒對齊存取的 CPU 上，**只要位址不是 4 的倍數**，4 byte 的讀寫就會觸發例外，跟有沒有跨頁無關。正確的說法是「CPU 對沒對齊的存取有沒有支援」。另外，現在的 ARMv8（arm64）一般的讀寫其實允許沒對齊；會擋的是舊的 ARM、SPARC，以及某些特殊指令（例如原子操作）。
>
> **參考答案**【[第二節〈尾巴的 padding 是為了陣列〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)、〈對齊規則〉後面的「為什麼要對齊」】
>
> **核心關鍵**：
>
> 1. 硬體對「沒對齊的存取」的規定不同：x86 允許（只是可能變慢），有些架構（舊 ARM、SPARC）不允許、會觸發例外。
>
> **詳細說明**：`packed` 讓對齊變 1，`p[1].i` 的位址（本機 `…cb`）不是 4 的倍數。把它存進一般的 `int *` 之後，透過這個指標存取的程式碼會假設它對齊，所以 gcc 用 `-Waddress-of-packed-member` 警告。直接寫 `p[1].i = 7` 不會警告：編譯器知道它是 packed 欄位，會在需要的架構上產生逐 byte 的存取。拿出位址後，這個資訊就丟了。跨分頁、跨快取列（cache line）只影響**速度**，x86 照樣做得到。

**自我練習**（不批改）

```
struct tight 沒有對齊4, 有些cpu架構會報錯
```

#### 1-3. 下面這個 `struct` 是 24 byte。只能調整欄位順序（不准用 `packed`），`sizeof` 最小能到多少？寫出一個順序。原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？

```c
struct s {
	char a;
	long b;
	char c;
};
```

**第 1 次（2026-11-24）**
```
1. 16byte
2. 10byte
```

> **批改**：**對**（對話補答）。16、10 對；作答漏寫順序，11-24 在對話補答「`b a c`」，也就是 `long b; char a; char c;`：兩個 `char` 相鄰，正確，判對。
>
> **參考答案**【[第二節〈實驗：同樣四個欄位，換個順序就差 8 byte〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#實驗同樣四個欄位換個順序就差-8-byte)、〈尾巴的 padding 是為了陣列〉】
>
> **核心關鍵**：
>
> 1. 最小 16，順序要讓兩個 `char` 相鄰，例如 `long b; char a; char c;`（`char a; char c; long b;` 也是 16）。
> 2. `packed` 是 10。
>
> **詳細說明**：原本 `a` 在 0、`b` 在 8（補 7）、`c` 在 16、尾巴補 7，共 24；重排後 `b` 0、`a` 8、`c` 9、尾巴補 6，共 16（本機實測 24、10）。`packed` 比 16 小，但每次讀 `b` 都沒對齊，所以 kernel 選重排；`packed` 只用在版面是外面規定的時候（網路封包標頭、檔案格式、硬體暫存器）。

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

**第 1 次（2026-11-24）**
```
r[i].score
```

> **批改**：**錯**。題目問的是 `movl` 讀的**位址**，要用 `r`、`i` 寫成算式；`r[i].score` 只是把 C 那一行抄回來，沒有拆成「起點＋第幾個元素×大小＋欄位偏移」。正確是 `r + 12i + 8`。
>
> **參考答案**【[第三節〈`nth_score`：`struct` 的陣列〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)】
>
> **核心關鍵**：
>
> 1. `r + 12i + 8`（寫成 `r + 3i × 4 + 8` 也對）。
>
> **詳細說明**：`r[i]` 在 `r + i × sizeof(struct rec)`，`sizeof` 是 12（`tag` 1＋padding 3＋`id` 4＋`score` 4）；`8` 是 `score` 的偏移。對照組合語言：`%rdi` 是 `r`，`%rsi` 是 `i`，`leaq (%rsi,%rsi,2)` 算出 `3i`，`8(%rdi,%rax,4)` 是 `r + 3i×4 + 8`。定址模式的比例只能是 1、2、4、8，不能是 12，所以拆成「先乘 3、再乘 4」。

**自我練習**（不批改）

```
r + 12*i + 8 是score的位址
r是 r[0]的起點位址 , 因爲rec一個元素佔12byte, 所以+12 *i i就看第幾個元素
還需要+8 是因爲score 對於單一元素而言 偏移8byte
```

#### 2-2. 預測：把 `struct rec` 的 `char tag;` 改成 `long tag;`，其他不變。`sizeof(struct rec)` 變成多少？`score` 的偏移變成多少？

**第 1 次（2026-11-24）**
```
1. 16byte
2. 12byte
```

> **批改**：**對**。16、12。
>
> **參考答案**【[第二節〈對齊規則〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)、第三節】
>
> **核心關鍵**：
>
> 1. `sizeof` 是 16。
> 2. `score` 的偏移是 12。
>
> **詳細說明**：`tag` 0～7、`id` 8～11、`score` 12～15，`struct` 對齊 8，16 剛好是 8 的倍數、尾巴不用補。本機實測 `-O2` 的 `nth_score` 變成 `salq $4, %rsi`（`i × 16`，直接左移）接 `movl 12(%rsi,%rdi), %eax`，連 `leaq` 都不用了。

#### 2-3. 預測：再寫一個 `int get_x_val(struct point p) { return p.x; }`，同樣用 `-O2` 編譯，它的組合語言是哪幾行？

**第 1 次（2026-11-24）**
```
movl %edi %eax
```

> **批改**：**對**。重點是只剩 `movl %edi, %eax`、沒有 `shrq`。完整寫要補上 `ret`，`movl` 的兩個運算元之間要有逗號。
>
> **參考答案**【[第三節〈`get_y_val`：`struct` 整個傳值〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)】
>
> **核心關鍵**：
>
> 1. `movl %edi, %eax` 接 `ret`，沒有 `shrq`。
>
> **詳細說明**：8 byte 的 `struct point` 傳值時整個放在 `%rdi`：`x`（偏移 0）在低 32 位、`y`（偏移 4）在高 32 位。`y` 要右移 32 才到低位，`x` 本來就在低 32 位，`movl` 取低 4 byte 就是它（本機實測）。

### 3. `const` 與 `volatile`

3-1、3-2 用的 `castaway.c`（檔案：[`castaway.c`](./examples/const/castaway.c)，下面省略了字串常數那兩行）：用轉型拿掉 `const` 再寫。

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

#### 3-1. 預測：`gcc -Wall -Wextra -O0 castaway.c -o castaway` 編譯執行，會印出哪幾行？結束狀態是多少？

**第 1 次（2026-11-24）**
```
一行都印不出來, local不能寫
沒有結束狀態, segfault
```

> **批改**：**錯**。`local` 寫得進去：它在**堆疊**上，堆疊的分頁可寫，`const` 只是編譯時的檢查，轉型騙過檢查以後，CPU 不會擋。真正被擋的是寫 `limit`：它是全域的 `const`，放在 `.rodata`，載入後是唯讀分頁。結束狀態也有：被 SIGSEGV 殺掉，shell 看到的是 139（128＋11）。本機實測（第 2 行是題目省略的字串常數那段印的）：
>
> ```text
> local = 6, *p = 6
> s = hello
> about to write limit
> exit=139
> ```
>
> **參考答案**【[第六節〈`const` 是編譯時的檢查：硬拿掉會怎樣〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const-是編譯時的檢查硬拿掉會怎樣)】
>
> **核心關鍵**：
>
> 1. 印出 `local = 6, *p = 6` 與 `about to write limit`，沒有 `limit = …` 那行。
> 2. 寫 `limit` 時 segfault，結束狀態 139。
>
> **詳細說明**：有沒有真的被擋，取決於那塊記憶體的**分頁權限**，不是 `const` 這個字。兩個寫入都是未定義行為，只是 `-O0` 照字面產生了存取指令。`fflush` 讓 `about to write limit` 在當掉前就寫出去。

**自我練習**（不批改）

```
local = 6, *p = 6  local在stack, const只在編譯的時候會檢查, 轉型騙過編譯 實際執行就可以改了
about to write limit

limit 會在.rodata 不可寫
所以*q = 200會segfault, 狀態是139這個數字我沒有記,但原因是記憶體權限錯誤
```

#### 3-2. （承上）改用 `-O2` 編譯，印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。同一個位址印出兩個不同的值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。

**第 1 次（2026-11-24）**
```
常數摺疊
```

> **批改**：**大致對**。`local` 印 5 確實是編譯器把它當常數 5 直接用（常數摺疊）。但只講到一半：**為什麼**編譯器敢這樣做、為什麼對 `limit` 的寫入整個被刪掉，答案是同一句——修改定義成 `const` 的物件是未定義行為，編譯器假設它不會被改。寫入被刪掉不是常數摺疊，是編譯器照這個假設把它當成不存在。
>
> **參考答案**【[第六節〈`const` 是編譯時的檢查：硬拿掉會怎樣〉②](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const-是編譯時的檢查硬拿掉會怎樣)】
>
> **核心關鍵**：
>
> 1. 修改定義成 const 的物件是未定義行為，編譯器假設它不會被改，所以 `local` 直接當常數 5 用、對 `limit` 的寫入整個刪掉。
>
> **詳細說明**：`-O2` 的組合語言裡是 `movl $5, %edx`、`movl $6, %ecx`、`movl $100, %edx`，沒有任何對 `limit` 的寫入，連 `limit` 符號都沒有。跟第 2 課的有號溢位一樣：UB 的結果隨最佳化等級變。

**自我練習**（不批改）

```
常數摺疊, 因爲對const的寫入屬於ub
所以編譯器認爲修改limits, local不會發生
```

#### 3-3. `volatile.c`（檔案：[`volatile.c`](./examples/volatile/volatile.c)）的 `wait_flag` 在 `-O2` 編成下面的組合語言。`flag` 是 0 時，`wait_flag` 永遠卡住，即使別的執行緒後來把 `flag` 設成 1。指出組合語言裡讓它卡住的那一行；再寫兩種 C 的改法：一種改宣告、一種是 kernel 的寫法，只改迴圈裡那一次讀。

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

**第 1 次（2026-11-24）**
```
1. jmp .L3
2.
a. 
int *flag;

void wait_flag(void) { while (!*flag) ; }

b. 
int flag;

void wait_flag(void) { while (*((int *)(&flag))) ; }
```

> **批改**：**不完整**。第 1 點對：`.L3: jmp .L3`。兩種改法都錯：
>
> - a. 改成 `int *flag` 只是多繞一層指標，編譯器一樣假設迴圈裡沒人改 `*flag`，照樣讀一次就卡死。本機 `-O2` 實測：`movq flag(%rip), %rax`、`movl (%rax), %eax`、`testl`，接著還是跳回自己的 `jmp`。要改的是**加 `volatile`**：`volatile int flag;`。
> - b. 轉型成 `(int *)` 等於沒轉，型別本來就是 `int`，編譯器照樣只讀一次（本機實測同樣變成跳回自己）。kernel 的 `READ_ONCE` 關鍵就在轉成 **`volatile`** 指標：`*(volatile int *)&flag`。另外你漏了 `!`，條件反了：原本是「`flag` 是 0 就繼續等」。正確是 `while (!READ_ONCE(flag)) ;`。
>
> **參考答案**【[第六節〈`volatile`：每一次讀寫都要真的去碰記憶體〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#volatile每一次讀寫都要真的去碰記憶體)】
>
> **核心關鍵**：
>
> 1. 卡住的是 `.L3: jmp .L3`：跳回自己，再也不讀 `flag`。
> 2. 改宣告：`volatile int flag;`。
> 3. kernel 的寫法：`while (!READ_ONCE(flag)) ;`。
>
> **詳細說明**：迴圈裡沒有東西會改 `flag`，編譯器推論讀一次就夠（它只保證「這支程式自己」看起來結果一樣）。`volatile` 要求每一次讀寫都照原樣產生記憶體存取。kernel 不鼓勵把變數整個宣告成 `volatile`，而是用 `READ_ONCE()`／`WRITE_ONCE()` 標在需要的那一次存取上，它們內部就是轉型成 `volatile` 指標。

**自我練習**（不批改）

```
1. violatile int flag; 這樣每次讀flag都一定要去讀記憶體
2. !READ_ONCE(flag): 這是kernel的寫法, 只有在這裏纔會去讀記憶體
```

#### 3-4. 對或錯？「把共用的計數器宣告成 `volatile int`，兩條執行緒各做 `count++` 100 萬次，結果一定是 200 萬。」錯的話，用一句話寫出結果會怎樣、是哪一步出事。

**第 1 次（2026-11-24）**
```
錯, volatile int, 每次count++前一定會先讀一次,兩條執行緒並行執行,讀有可能讀到同一筆, 明明兩個一起加了2次
實際值只加了一次
```

> **批改**：**對**。錯；兩條執行緒讀到同一個值、各自加 1 寫回，兩次加 1 只留下一次，所以結果會少於 200 萬。`volatile` 只保證真的去讀寫記憶體，不保證「讀、加 1、寫回」這三步不被打斷。
>
> **參考答案**【[第十節第 3 章〈3-2〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)】
>
> **核心關鍵**：
>
> 1. 錯。
> 2. 結果會少於 200 萬：`count++` 是「讀、加 1、寫回」三步，兩條執行緒交錯時，一邊的寫回蓋掉另一邊的，加 1 就遺失了；`volatile` 不保證這三步不被打斷（不是原子操作）。
>
> **詳細說明**：筆記的 `lostinc.c` 實測結果不到 200 萬，而且每次跑都不一樣。要正確就要用原子操作（kernel 的 `atomic_t`／`atomic_inc()`）或鎖。

### 4. `union` 與 `enum`

#### 4-1. 寫 `w.f = 9.0f;` 之後，用 `w.u` 讀是 `0x41100000`。在 x86 上用 `w.b[0]`～`w.b[3]` 讀，依序是哪四個 byte？`sizeof(union word)` 是多少？

```c
union word {
	uint32_t u;
	float f;
	unsigned char b[4];
};
```

**第 1 次（2026-11-24）**
```
1. 00 00 10 41
2. 4byte
```

> **批改**：**對**。`00 00 10 41`、4。
>
> **參考答案**【[第四節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)】
>
> **核心關鍵**：
>
> 1. `00 00 10 41`。
> 2. `sizeof` 是 4。
>
> **詳細說明**：`union` 的所有成員都從偏移 0 開始、重疊在同一段 byte，大小是最大的成員（4）。x86 是小端序：`u` 的最低位 byte `00` 放在最低位址（`b[0]`），最高位 byte `41` 放在 `b[3]`。

#### 4-2. 下面的程式想印出 `float 1.5`，實際印出 `int 1069547520`。指出錯的那一行，寫出改好的那一行。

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

**第 1 次（2026-11-24）**
```
v.kind = K_INT 不對
改成v.kind = K_FLOAT
```

> **批改**：**對**。
>
> **參考答案**【[第四節〈tagged union〉段落](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)】
>
> **核心關鍵**：
>
> 1. 錯在 `v.kind = K_INT;`：最後寫的是 `f`，`kind` 卻說是 `int`。
> 2. 改成 `v.kind = K_FLOAT;`。
>
> **詳細說明**：`union` 自己不記得最後寫的是哪個成員，`kind` 就是用來記這件事的；對不上時 `print_value` 拿 `1.5f` 的位元 `0x3fc00000` 當 `int` 讀，得到 1069547520（本機實測）。

#### 4-3. 下面的 `name` 原本只有 `RED`、`GREEN`、`BLUE` 三個值，後來有人在 `enum` 加了 `PURPLE`，`switch` 沒有改。`gcc -Wall -Wextra sw.c -o sw` 編譯會不會有警告？有的話，警告指出什麼？如果 `switch` 裡原本就有 `default: return "?";`，編譯會不會有警告？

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

**第 1 次（2026-11-24）**
```
應該會警告沒有default

如果有default應該就沒有
```

> **批改**：**不完整**。第 2 點對：有 `default` 就沒有警告。第 1 點錯：gcc **不會**要求你寫 `default`，警告指的是「`enum` 裡有一個值 `switch` 沒處理」，而且點名是哪一個。本機實測：
>
> ```text
> warning: enumeration value ‘PURPLE’ not handled in switch [-Wswitch]
> ```
>
> 正因為警告點名的是漏掉的值，kernel 對 `enum` 做 `switch` 時才**故意不寫** `default`：寫了 `default`，`PURPLE` 就安靜地掉進去，這個警告就沒了。
>
> **參考答案**【[第五節〈`enum`：一組有名字的 `int` 常數〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#enum一組有名字的-int-常數)】
>
> **核心關鍵**：
>
> 1. 沒有 `default`：有警告，指出 `PURPLE` 沒有在 `switch` 裡處理（`-Wswitch`）。
> 2. 有 `default`：沒有警告，`PURPLE` 安靜地掉進 `default`。
>
> **詳細說明**：`-Wswitch` 只在 `switch` 的對象是 `enum` 型別、而且沒有 `default` 時檢查。以後加新值，所有沒處理到它的 `switch` 都會被點名。

**自我練習**（不批改）

```
會, 會警告少了purple
如果加入default則不會警告
```

### 5. 函式指標與操作表

#### 5-1. `int (*op)(int, int);` 和 `int *op(int, int);` 各宣告了什麼？各用一句話寫。

**第 1 次（2026-11-24）**
```
int (*op)(int, int): 函式指標, 其參數爲 int, int 返回值也是int
int *op(int, int): 函式, 其參數爲 int, int , 返回值爲int *
```

> **批改**：**對**。
>
> **參考答案**【[第七節〈函式也有位址〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#函式也有位址)】
>
> **核心關鍵**：
>
> 1. `int (*op)(int, int);`：`op` 是指標，指向「收兩個 `int`、回傳 `int`」的函式。
> 2. `int *op(int, int);`：`op` 是函式（的宣告），回傳 `int *`。
>
> **詳細說明**：函式呼叫的 `()` 比 `*` 優先，沒括號時 `op` 先跟 `(int, int)` 結合成函式，`*` 就變成回傳型別的一部分。

#### 5-2. 下面的程式（檔案：[`badcmp.c`](./examples/fnptr/badcmp.c)，編譯：`gcc -Wall -Wextra badcmp.c -o badcmp`）執行結果是 `-7 0 5 42 2147483647 -2147483648`，把 −2147483648 排到最後。指出錯的那一行，寫出改好的那一行。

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

**第 1 次（2026-11-24）**
```
int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 }; 不該用int, 用 long
long v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
static long cmp_sub(const void *a, const void *b)
{
	return *(const long *)a - *(const long *)b;
}
```

> **批改**：**錯**。錯的那一行是 `cmp_sub` 裡的相減 `return *(const int *)a - *(const int *)b;`，不是陣列的型別：陣列裡的值都放得進 `int`，出事的是「兩個 `int` 相減」超出 `int`。你的改法也修不好，本機實測照樣把 −2147483648 排到最後，還多一個警告：
>
> ```text
> bad.c:14:35: warning: passing argument 4 of ‘qsort’ from incompatible pointer type [-Wincompatible-pointer-types]
> -7 0 5 42 2147483647 -2147483648
> ```
>
> 原因：`qsort` 規定比較函式回傳 `int`（`int (*)(const void *, const void *)`），它只拿 `%eax`（回傳值的低 32 位）看正負。`long` 相減得到 4294967295（`0xffffffff`），低 32 位當 `int` 是 −1，結果跟原本一樣。改法是**只比較、不相減**。
>
> **參考答案**【[第七節〈callback：`qsort` 不知道怎麼比，讓你告訴它〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#callbackqsort-不知道怎麼比讓你告訴它)】
>
> **核心關鍵**：
>
> 1. 錯在 `return *(const int *)a - *(const int *)b;`：相減遇到極端值會有號溢位。
> 2. 改成只比較不相減，例如 `return (x > y) - (x < y);`（先把兩個值取到 `int x`、`int y`），或用 `if` 分別回傳 1、0、−1。
>
> **詳細說明**：2147483647 − (−2147483648) 超出 `int`，本機實際算出 −1，`qsort` 只看回傳值的正負，就以為大的比較小。有號溢位是未定義行為（第 2 課第八節）。

**自我練習**（不批改）

```
出錯的:  *(const int *)a - *(const int *)b 遇到如題目的極端會有問題
改成用比較的 
static int cmp_sub(const void *a, const void *b)
{
        int x = *(const int *)a;
        int y = *(const int *)b;
	return (x > y) - (x < y);
}
```

5-3、5-4 用的 `devread.c`（筆記第七節，檔案：[`devread.c`](./examples/devops/devread.c)）：有一張操作表，`main` 用 `find_dev` 在 `devices[]` 裡用 `strcmp` 找名字，找到那一列再呼叫 `dev->read(buf, sizeof(buf))`；`main` 和 `find_dev` 裡沒有任何裝置的名字。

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

#### 5-3. 要加一個新裝置 `random`，要改哪幾個地方？列出來就好（不用寫程式碼）。

**第 1 次（2026-11-24）**
```
static const struct dev_ops devices[] = {
	{ .name = "zero",  .read = zero_read },
	{ .name = "count", .read = count_read },
	{ .name = "null",  .read = null_read },
        { .name = "random",  .read = random_read },
};
```

> **批改**：**對**（對話補答）。作答的那一列已經用到 `random_read`，表示要寫這個函式；11-24 在對話補答「`main` 跟 `find_dev` 都不用改」，兩點都到了，判對。
>
> **參考答案**【[第七節〈操作表：裝滿函式指標的 `struct`〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)】
>
> **核心關鍵**：
>
> 1. 寫一個 `random_read` 函式。
> 2. 在 `devices[]` 加一列 `{ .name = "random", .read = random_read }`；`main`、`find_dev` 都不用改。
>
> **詳細說明**：`main` 只透過表格的形狀（查表、`dev->read` 呼叫）工作，不認得任何一個具體的裝置。這是 good taste 的「資料結構優先」：把選擇放進資料，程式碼只剩一條路徑。kernel 的 `file_operations` 是同一個形狀。

#### 5-4. （承上）`devices[]` 宣告成 `const`，決定性的好處是什麼？寫一句。

**第 1 次（2026-11-24）**
```
外部不能修改
```

> **批改**：**不完整**。方向對（不能改），但沒講到決定性的那一點：表放進**唯讀記憶體**，**執行時**改不掉。「外部不能修改」聽起來是編譯時的檢查：別的程式碼透過名字寫它會編譯錯誤。但 3-1 剛看過，編譯時的檢查用一個轉型就騙過去了。操作表真正的價值在執行時：就算有越界寫入的 bug，或攻擊者想把函式指標換成別的位址，那一頁是唯讀的，寫下去就 segfault。
>
> **參考答案**【[第七節〈操作表：裝滿函式指標的 `struct`〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)、[第十節第 4 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)】
>
> **核心關鍵**：
>
> 1. 表放進唯讀記憶體，裡面的函式指標在執行時改不掉（就算有越界寫入的 bug 或攻擊，也不能把它換成別的位址去執行）。
>
> **詳細說明**：PIE 下這張表放在 `.data.rel.ro`：載入時 `ld.so` 先填好函式位址，再由 RELRO 把那頁改成唯讀；筆記的 `poke.c` 硬改它會 segfault，拿掉 `const` 就被改掉。kernel 的 `file_operations` 也幾乎都宣告成 `static const`。

**自我練習**（不批改）

```
全域變數的const會存在.rodata,這樣任何想改動的人都會發生錯誤(139)
```

#### 5-5. `indirect.c`（檔案：[`indirect.c`](./examples/fnptr/indirect.c)）的 `dev_read`，`-O2` 編成下面的組合語言。兩個 `8` 各是哪個欄位的偏移？如果在 `struct ops` 的 `open` **前面**再加一個 `int (*close)(void);`，`jmp` 那一行會變成什麼？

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

**第 1 次（2026-11-24）**
```
1.
movq 的 8 是ops的偏移, 指標8byte, 所以rax是存着 ops指標的位址
jmp的 8 是 *read的偏移, 

2. *16(%rax)
```

> **批改**：**對**。第一個 `8` 是 `ops` 在 `struct dev` 的偏移，第二個是 `read` 在 `struct ops` 的偏移；加了 `close` 變成 `jmp *16(%rax)`。小地方：`movq 8(%rax), %rax` 之後，`%rax` 存的是 `ops` 這個指標的**值**（`struct ops` 的位址），不是「`ops` 指標的位址」。
>
> **參考答案**【[第七節〈組合語言：間接呼叫 `call *`〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#組合語言間接呼叫-call-)】
>
> **核心關鍵**：
>
> 1. 第一個 `8` 是 `ops` 在 `struct dev` 的偏移；第二個 `8` 是 `read` 在 `struct ops` 的偏移。
> 2. 加了 `close` 之後變成 `jmp *16(%rax)`。
>
> **詳細說明**：`name` 佔 0～7，所以 `ops` 在 8；`open` 佔 0～7，所以 `read` 在 8；`close` 加在最前面後，`open` 在 8、`read` 在 16（本機實測）。`-O2` 用 `jmp` 不用 `call` 是尾呼叫。

### 6. 位元的位置與端序

```c
unsigned int x = 0x12345678;
unsigned int a = x & 0xff;
unsigned int b = *(unsigned char *)&x;
```

#### 6-1. 預測：在 x86（小端序）上，`a`、`b` 各是多少？

**第 1 次（2026-11-24）**
```
a = 120
b = 120
```

> **批改**：**對**。120 就是 `0x78`。
>
> **參考答案**【[第十節第 1 章〈1-2〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-2-第幾位是值的概念低位址是記憶體的概念)】
>
> **核心關鍵**：
>
> 1. `a` = `0x78`，`b` = `0x78`。
>
> **詳細說明**：`a` 是取值的最低 8 位；`b` 是讀 `x` 最低位址的那個 byte，x86 是小端序，最低位址放的剛好是最低位 byte，所以兩者在 x86 上碰巧一樣。

#### 6-2. 預測：換到大端序的機器，`a`、`b` 各是多少？

**第 1 次（2026-11-24）**
```
a = 18
b = 18
```

> **批改**：**錯**。`b` = 18（`0x12`）對，`a` 錯：`a` 還是 `0x78`（120）。`x & 0xff` 是對**值**運算，`0xff` 指的是值的 bit 0～7（最低位的那 8 位），跟位址無關。值從記憶體載入暫存器時，端序就處理掉了：大端序機器讀出來的 `x` 一樣是 `0x12345678`。只有拿 `&x` 去讀某個位址的 byte（`b` 那行），才看得到端序。
>
> **參考答案**【[第十節第 1 章〈1-2〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-2-第幾位是值的概念低位址是記憶體的概念)〈1-3〉】
>
> **核心關鍵**：
>
> 1. `a` 還是 `0x78`，`b` 變成 `0x12`。
>
> **詳細說明**：組合語言上，`x & 0xff` 是先 `movl` 讀 4 byte 拼成值、再在暫存器裡取低 8 位；`*(unsigned char *)&x` 是 `movzbl (位址)` 直接讀 1 byte。所以寫「取最低位 byte」時用 `& 0xff`，在哪個架構上都一樣。

**自我練習**（不批改）

```
a: 120 因爲這是值的計算, 數值被放到暫存器,端序就被處理掉了 剩下就是做0x12345678 & 0xff的純數值計算
b: 18 去記憶體位址,要考慮端序
```

#### 6-3. 驅動程式要描述裝置暫存器（例如「第 4～7 位是鮑率除數」）時用遮罩、不用位元欄位。決定這件事的是哪一個機制？寫一句。

**第 1 次（2026-11-24）**
```
不確定
```

> **批改**：**未作答**（寫「不確定」）。決定的機制是：位元欄位放在第幾位**由編譯器決定**（implementation-defined，gcc 會隨端序改），硬體暫存器每一位的意義卻是寫死的。用遮罩是你自己在程式碼裡寫死「第 4～7 位」，換到哪個架構、哪個編譯器都一樣。
>
> **參考答案**【[第二節〈位元欄位〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#位元欄位讓編譯器替你做位移與遮罩)最後一點、[第十節第 1 章〈1-1〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-1-兩種暫存器cpu-的與裝置的)】
>
> **核心關鍵**：
>
> 1. 位元欄位放在第幾位由編譯器決定（implementation-defined，gcc 會隨端序改），硬體暫存器每一位的意義卻是寫死的；遮罩把第幾位寫死在程式碼裡，在哪個架構上都一樣。
>
> **詳細說明**：另一個理由是存取寬度與次數：位元欄位的寫入會變成編譯器決定的「讀－改－寫」，遮罩讓你明確控制（K 站）。只在 kernel 內部用的旗標不受這個限制，位元欄位很常見。

**自我練習**（不批改）

```
因爲C沒有規定位元欄位是從高位元開始算,還是低位元,這是實作定義的
爲了避免在不同的硬體上情況不一樣,一般用遮罩取代
```
