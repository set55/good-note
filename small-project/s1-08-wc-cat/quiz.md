# s1-08 自我測驗作答

> 第 ① 站第 8 課的自我測驗寫在這裡。題目從筆記複製過來；批改完後，最新版的參考答案也寫在筆記每題下面。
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
| [第 8 課：寫自己的 `wc` 與 `cat`](#已答第-8-課寫自己的-wc-與-cat) | [寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#自我測驗) | 已答完：第 1～7 題全部批改（對 10、大致對 5、不完整 1、錯 4；7-3 第 1 次題目有誤不計），不對的小題 11-10 全部過關，2026-11-10 進複習排程 |

---

## 已答：第 8 課：寫自己的 `wc` 與 `cat`

> 題目來自 [寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)。
> 每題拆成小題（`N-M`），每個小題各有一個作答框；題目用到的程式碼附在每個大題的開頭。批改寫在該小題的作答框正下方。
> 2026-11-04 追加第 6、7 題（筆記第十節〈課後討論〉第 1 章：`strace` 輸出逐行讀），跟第 1～5 題一起作答。

**成績表**（2026-11-09 批改第 1、2 題；2026-11-10 批改第 3～7 題；7-3 題目有誤，重出後批改）

| 題目 | 結果 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|
| 1-1 | 對 | 抓到：`0xff` 存進有號 `char` 變 −1，等於 `EOF`，提早停 | — |
| 1-2 | 對 | 抓到：無號 `char` 永遠不會是 −1，檔尾的 `EOF` 存進去也變 255 | — |
| 1-3 | 大致對 | 只說 `int` 裝得下 0～255；漏了核心：要 256 種 byte ＋ 1 個 `EOF`＝257 種值，`char`（有號、無號都一樣）只有 256 種 | ✅ 過關（11-09） |
| 2-1 | 對 | 抓到：成功不清 `errno`，2 是前一個失敗留下的 | — |
| 2-2 | 錯 | 用 `errno` 判斷有沒有失敗，方向反了；應該先看**回傳值**（`NULL`／`EOF`／−1），失敗了才馬上讀 `errno`。「每次歸 0」只適用 `strtol` 這類少數函式 | ✅ 過關（11-09） |
| 2-3 | 對 | 抓到：`printf` 夾在中間可能改掉 `errno`，`perror` 印出錯的原因（補：成功的 `printf` 也可能改） | — |
| 3-1 | 大致對 | 「`fopen` 之後」對；但把錯誤發生的地方寫成 `ferror` 那一步——實際是第一次 `getc` 底下的 `read` 回 `EISDIR`，`ferror` 只是事後認出來；也沒講 `fopen` 成功的原因（kernel 允許唯讀打開目錄） | ✅ 過關（11-10） |
| 3-2 | 大致對 | `0 adir`、結束狀態 0 對；「為什麼錯」沒答到：讀取錯誤被當成讀完，結果像「沒有 `a`」、結束狀態 0 讓呼叫者以為成功 | ✅ 過關（11-10） |
| 4-1 | 對 | 抓到：終端機是錯誤訊息和 `exit=1`、檔案裡只有 `3 fruit.txt`；`>>` 只導 `stdout`，`perror` 寫 `stderr` | — |
| 4-2 | 大致對 | 「不讓壞的影響好的」對；回傳 1 的理由只寫「不是全對」，缺：結束狀態是給呼叫者（腳本 `if`／`&&`）判斷的，回 1 呼叫者才知道結果不完整 | ✅ 過關（11-10） |
| 5-1 | 對 | 抓到：`argc` ＝ 4、五格內容（`argv[4]` 是 `NULL`）；單引號不展開、算一格，沒引號的展開成兩格 | — |
| 5-2 | 對 | 抓到：shell 在 `execve` 之前展開；程式拿到的只有展開後的結果，無從得知原本打的 | — |
| 5-3 | 對 | 抓到：zsh `no matches found`、程式不執行；bash 原樣傳入 `*.txt`、`argc` ＝ 2 | — |
| 6-1 | 大致對 | 第 4 行（`ld.so.preload` 不存在）、第 36 行（回傳 0 ＝ 讀完）對；「為什麼不算錯誤」只重述「正常結束」，缺：失敗是 −1，0 是規定的檔尾 | ✅ 過關（11-10） |
| 6-2 | 錯 | `4096` 寫成 kernel 的分頁大小，應是 `count`：stdio 要求最多讀幾 byte；字串寫成傳進去的，應是讀出來的（`strace` 印呼叫後的緩衝區）。只有「15 是實際讀到的」對 | ✅ 過關（11-10） |
| 6-3 | 不完整 | fd 3、0～2 被佔所以是 3 對；`AT_FDCWD` 沒答到：相對路徑從目前工作目錄算 | ✅ 過關（11-10） |
| 6-4 | 錯 | `?` 寫成 shell 的 `$?`，應是 `exit_group` 不返回、沒有回傳值；第 41 行不是系統呼叫對，但是 `strace` 印的，不是 zsh | ✅ 過關（11-10） |
| 7-1 | 對 | 抓到：`"w"` 要建立新檔，`0666` 是新檔的權限；`"r"` 只讀不建立，所以沒有第 4 個參數 | — |
| 7-2 | 對 | 抓到：3 是 `note.txt` 的 fd、1 是 `stdout` | — |
| 7-3 | 錯 | 第 1 次題目有誤不計分；重出後：缺 `errno` 這一站（glibc 把 `EACCES` 存進 `errno`、`fopen` 回傳 `NULL`）、印訊息的是 `perror` 不是 fd 2、寫 fd 2 是因為 `perror` 固定寫 `stderr` 而不是「kernel 發出的錯誤」；「為什麼不用自己寫字串」沒答（`strerror` 依 `errno` 查表） | ✅ 過關（11-10） |

### 1. `EOF` 與 `int`：用 `char` 接 `getchar()`

下面的 `charbug.c` 用 `char` 接 `getchar()` 的回傳值。用 `printf 'AB\xffCD' > ff.bin` 做一個 5 byte 的檔案（第 3 個 byte 是 `0xff`），在 x86-64 Ubuntu 上 `gcc -Wall charbug.c -o charbug && ./charbug < ff.bin`，只印出「讀到 2 個 byte」；改用 `gcc -Wall -funsigned-char charbug.c -o charbug_u` 編，`./charbug_u < ff.bin` 卻永遠停不下來。(1) 為什麼預設版只數到 2？(2) 為什麼 `-funsigned-char` 版停不下來？(3) `getchar` 為什麼要回傳 `int`，不能直接回傳 `char`？

```c
/* charbug.c */
#include <stdio.h>

int main(void)
{
    char c;                /* 錯誤示範：用 char 裝 getchar() 的回傳值 */
    long n = 0;

    while ((c = getchar()) != EOF)
        n++;
    printf("讀到 %ld 個 byte\n", n);
    return 0;
}
```

#### 1-1. 為什麼預設版只數到 2？

**第 1 次（2026-11-09）**
```
因爲c用有號char,到0xff 的時候會讀到-1 = EOF
條件是不等於EOF
```

> **批改（2026-11-09）：對。** 兩個關鍵都抓到：`0xff` 存進有號 `char` 變成 −1，跟 `EOF` 相等，條件 `!= EOF` 不成立就停。
>
> **參考答案**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】
>
> **核心關鍵**：
>
> 1. `0xff`（255）存進有號 `char` 變成 **−1**（8 位元 `11111111` 用二補數讀）。
> 2. 比較時 `c` 升成 `int` 還是 −1，跟 `EOF`（−1）相等，迴圈在第 3 個 byte 停下，只數到 `A`、`B`。
>
> **詳細說明**：`-Wall` 不會警告這個錯。純 ASCII 檔不會出事（值都 ≤ 127），中文的 UTF-8 與二進位檔才會出現 ≥ `0x80` 的 byte。

#### 1-2. 為什麼 `-funsigned-char` 版停不下來？

**第 1 次（2026-11-09）**
```
因爲unsigned版本的char 永遠不可能 == -1,不滿足停下的條件
```

> **批改（2026-11-09）：對。** 「無號 `char` 永遠不可能等於 −1」就是關鍵：連檔尾時 `getchar` 回傳的 `EOF` 存進去也變成 255，所以 `!= EOF` 永遠成立。要寫得完整，可以明講「是檔尾那個 −1 存進去變成 255」——停不下來的是檔尾，不是讀到 `0xff` 那一刻。
>
> **參考答案**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】
>
> **核心關鍵**：
>
> 1. 真的讀到檔尾時，`getchar` 回傳 `EOF`（−1），存進**無號** `char` 變成 **255**。
> 2. 比較時 `c` 升成 `int` 是 255（0～255 之間），永遠不等於 −1，迴圈停不下來；`getchar` 之後一直回傳 `EOF`、一直被當成 255。
>
> **詳細說明**：讀到 `0xff` 時反而沒事（255 存進無號 `char` 還是 255）；壞掉的是檔尾那一刻：`EOF` 一存進 `char` 就消失了。ARM 上的 Linux 預設 `char` 就是無號，所以同一支程式換平台會從「提早停」變成「停不下來」。

#### 1-3. `getchar` 為什麼要回傳 `int`，不能直接回傳 `char`？

**第 1 次（2026-11-09）**
```
因爲char 是-128~127, 那就會遇到0xff停下的問題
int夠大 足以包含0~255的範圍
```

> **批改（2026-11-09）：大致對。** 主線對：有號 `char` 會遇到 `0xff` 提早停、`int` 夠大。但漏了真正的理由：`getchar` 要回傳 **256 種 byte ＋ 1 個 `EOF`＝ 257 種值**，`EOF` 必須是 0～255 以外的值。你只說「`int` 包含 0～255」——如果只要 0～255，`unsigned char` 就夠了；`unsigned char` 不行（1-2 停不下來），正是因為還要多放一個 `EOF`。另外「`char` 是 −128～127」只講到有號的情況。
>
> **參考答案**【[筆記第三節〈一次讀一個 byte：`getchar`、`getc`〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#一次讀一個-bytegetchargetc)】
>
> **核心關鍵**：
>
> 1. `getchar` 要能回傳 **257 種**值：256 種 byte（0～255）＋ 1 個跟它們都不一樣的 `EOF`（−1）。
> 2. `char` 只有 8 位元、256 種值，不管有號或無號都裝不下第 257 種；一旦存進 `char`，「byte 255」和 `EOF` 是同一個位元樣式 `11111111`，分不出來。`int` 放得下 0～255 再加 −1（`0x000000ff` 與 `0xffffffff`）。
>
> **詳細說明**：有號 `char` 的症狀是 1-1（`0xff` 被當成 `EOF`，提早停），無號 `char` 的症狀是 1-2（`EOF` 被當成 255，停不下來）——兩種都錯，原因是同一個：值的種類比 `char` 多一個。所以接 `getchar`／`getc` 的變數一定要用 `int`。

**自我練習**（不批改）

```
因爲int包含了從 -1~255, 而這些不管是有號還是無號的char都不具備
```

### 2. `errno`：成功的呼叫不清 `errno`

下面的 `stale.c` 在同一個資料夾執行（`ok.txt` 存在、`nofile.txt` 不存在：`echo hi > ok.txt`），編譯 `gcc -Wall stale.c -o stale && ./stale`，第二行印出「成功之後：good = 0x612d78eab2a0, errno = 2 (No such file or directory)」。(1) `good` 開成功了，`errno` 為什麼還是 2？(2) 所以要怎麼判斷一個函式有沒有失敗？什麼時候讀 `errno` 才有意義？(3) 同學把錯誤處理寫成下面第二段那樣：`fopen` 失敗後先 `printf("開檔失敗\n");` 再 `perror(argv[1]);`。這樣寫有什麼風險？

```c
/* stale.c */
#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *bad = fopen("nofile.txt", "r");      /* 失敗：設 errno */
    printf("失敗之後：bad = %p, errno = %d\n", (void *)bad, errno);

    FILE *good = fopen("ok.txt", "r");         /* 成功：不會把 errno 清成 0 */
    printf("成功之後：good = %p, errno = %d (%s)\n", (void *)good, errno, strerror(errno));

    errno = 0;                                 /* 要拿 errno 判斷，得自己先清 */
    FILE *good2 = fopen("ok.txt", "r");
    printf("先清 0 再成功：errno = %d\n", errno);

    fclose(good);
    fclose(good2);
    return 0;
}
```

```c
/* 同學的寫法（片段） */
FILE *fp = fopen(argv[1], "r");
if (fp == NULL) {
    printf("開檔失敗\n");
    perror(argv[1]);
    return 1;
}
```

#### 2-1. `good` 開成功了，`errno` 為什麼還是 2？

**第 1 次（2026-11-09）**
```
errno不會自動歸0, 一開始 nofile這個失敗了, 所以good雖然成功,但還是把errno打出來2
```

> **批改（2026-11-09）：對。** 兩點都有：`errno` 不會自動歸 0（成功的呼叫不動它），所以印出來的 2 是前面 `fopen("nofile.txt")` 失敗留下的舊值。
>
> **參考答案**【[筆記第四節〈實驗：成功的呼叫不會把 `errno` 清成 0〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗成功的呼叫不會把-errno-清成-0)】
>
> **核心關鍵**：
>
> 1. 成功的呼叫**不會**把 `errno` 清成 0（`errno` 只在失敗時被設定）。
> 2. 所以那個 2（`ENOENT`）是**前一個** `fopen("nofile.txt")` 失敗時留下的舊值，跟 `good` 無關。
>
> **詳細說明**：如果寫成「`fopen` 之後看 `errno` 是不是 0 來判斷成功」，這裡就會把成功的 `good` 誤判成失敗。

#### 2-2. 所以要怎麼判斷一個函式有沒有失敗？什麼時候讀 `errno` 才有意義？

**第 1 次（2026-11-09）**
```
要在一個函式執行完畢立刻看errno, 而且每次看完要把errno歸0, 下次還有函式執行拿到的纔是準的errno
```

> **批改（2026-11-09）：錯。** 你用 `errno` 判斷有沒有失敗，方向反了，這正是這題要你避開的寫法。判斷失敗要看**回傳值**（`fopen` 回 `NULL`、`getc` 回 `EOF`、系統呼叫回 −1）；`errno` 只負責說明「為什麼」失敗，而且只有在回傳值說失敗了之後才有意義。「用完歸 0、每次呼叫前清乾淨」只適用於少數回傳值沒辦法表示失敗的函式（例如 `strtol`，作業 4-3 做過），不是一般做法；而且 C 標準允許成功的函式把 `errno` 改成非 0，就算先清 0，事後看到非 0 也不代表失敗。「立刻讀」這點是對的，但前提是回傳值先說失敗了。
>
> **參考答案**【[筆記第四節〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)與〈實驗：成功的呼叫不會把 `errno` 清成 0〉】
>
> **核心關鍵**：
>
> 1. 看**回傳值**判斷有沒有失敗：`fopen` 回 `NULL`、`getc` 回 `EOF`、系統呼叫回 −1（每個函式的失敗值看 man page 的 RETURN VALUE）。
> 2. 只有回傳值說失敗了，**之後馬上**讀 `errno` 才有意義（中間不能再呼叫其他可能改動 `errno` 的函式）；成功時的 `errno` 是沒有意義的舊值。
>
> **詳細說明**：`errno` 是「失敗的原因」，不是「有沒有失敗」。少數函式的回傳值沒有專門表示失敗的值（`strtol` 回 0 可能是真的 0、`LONG_MAX` 可能是真的最大值），這時才要先 `errno = 0` 再呼叫、事後看 `errno`——本課的 `fopen`、`getc` 都不是這種。

**自我練習**（不批改）

```
先看函式回傳值,要先研究每個函式回傳值的失敗定義,errno代表的是失敗信息,但也有一些函式沒辦法用回傳值判斷,那才是用
errno,但這是特殊情況

當確定回傳值失敗後, errno在函式執行完後立刻讀纔有意義
```

#### 2-3. 同學把錯誤處理寫成下面第二段那樣：`fopen` 失敗後先 `printf("開檔失敗\n");` 再 `perror(argv[1]);`。這樣寫有什麼風險？

**第 1 次（2026-11-09）**
```
printf如果也錯誤,這個perror顯示的就是printf的錯誤
```

> **批改（2026-11-09）：對。** 抓到核心：`printf` 夾在 `fopen` 和 `perror` 中間，可能改掉 `errno`，`perror` 就會印出不是 `fopen` 的原因。補一點：不只 `printf` 失敗時才會改，C 標準允許**成功的**函式也改 `errno`（`printf` 內部可能呼叫別的函式，先失敗再處理掉）。Claude 在本機用 glibc 把這段寫成程式，`stdout` 接檔案、`/dev/null`、管線、終端機各跑一次，`perror` 都還是印 `No such file or directory`——在這台機器上沒有重現，但規格不保證，所以還是不能這樣寫。修法：`perror` 緊接在 `fopen` 失敗後面先呼叫；一定要先印別的，就先 `int saved = errno;` 存起來，印完再用 `strerror(saved)`。
>
> **參考答案**【[筆記第四節〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)與〈實驗：成功的呼叫不會把 `errno` 清成 0〉】
>
> **核心關鍵**：
>
> 1. `printf` 夾在 `fopen` 失敗和 `perror` 中間，它（或它內部呼叫的函式）可能改掉 `errno`。
> 2. `perror` 讀的是**當下**的 `errno`，所以可能印出錯的原因，不再是 `fopen` 的錯誤；修法是 `perror` 緊接在失敗後面，或先把 `errno` 存進變數再用。
>
> **詳細說明**：成功的函式也可能動 `errno`（標準只保證「失敗時會設」，沒保證「成功時不動」）。本機 glibc 實測（`stdout` 接檔案、`/dev/null`、管線、終端機）`perror` 都還是印 `No such file or directory`，沒有重現；但不能依賴這一點。筆記的 `openfail.c` 先把 `errno` 存進 `saved`、印完再放回去，就是這個原因。另一個問題：`開檔失敗` 印到 `stdout`、`perror` 印到 `stderr`，`stdout` 被重導向時兩行會分開（第五節）——錯誤訊息應該都寫 `stderr`。

### 3. `EOF` 的兩種原因：開目錄、`ferror`

下面的 `countch.c` 數一個檔案裡某個字元有幾個。`mkdir adir && ./countch adir a` 印出「`adir: Is a directory`」、結束狀態 1。(1) 錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？(2) 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

```c
/* countch.c */
#include <stdio.h>

/* 用法：./countch 檔名 字元 —— 數這個檔案裡有幾個該字元 */
int main(int argc, char *argv[])
{
    if (argc != 3 || argv[2][0] == '\0' || argv[2][1] != '\0') {
        fprintf(stderr, "用法：%s 檔名 單一字元\n", argv[0]);
        return 2;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    int target = (unsigned char)argv[2][0];
    long hits = 0;
    int c;
    while ((c = getc(fp)) != EOF)
        if (c == target)
            hits++;

    if (ferror(fp)) {                 /* 迴圈停下來，是讀完了還是出錯？ */
        perror(argv[1]);
        fclose(fp);
        return 1;
    }
    fclose(fp);

    printf("%ld %s\n", hits, argv[1]);
    return 0;
}
```

編譯：`gcc -Wall countch.c -o countch`

#### 3-1. 錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？

**第 1 次（2026-11-10）**
```
是在while後的if(ferror(fp))
因爲adir是各資料夾所以fopen的結果不會是null
但是errno會記住他是各dir
但等到迴圈結束纔有perror
```

> **批改**：**大致對**。結論「在 `fopen` 之後」對，`fopen` 回傳的不是 `NULL` 也對。但兩處不精確：
> - **錯誤發生的地方**：你寫「是在 `while` 後的 `if (ferror(fp))`」。那裡是錯誤被**認出來、回報**的地方，不是發生的地方。真正失敗的是迴圈裡**第一次 `getc`**：它底下呼叫 `read`，kernel 回 `-1 EISDIR`，`errno` 在這時設成 21；`getc` 回傳 `EOF`，迴圈就停了。`ferror` 只是事後去看 `FILE` 裡「出過錯」的記號。
> - **`fopen` 為什麼成功**：「因為 `adir` 是資料夾，所以 `fopen` 不會是 `NULL`」沒講到原因。原因是 kernel **允許用唯讀打開目錄**（`openat(…, O_RDONLY)` 成功拿到 fd 3），不允許的是對目錄 `read`。
>
> 本機實測（`strace -e trace=openat,read ./countch adir a`）：
>
> ```text
> openat(AT_FDCWD, "adir", O_RDONLY)      = 3
> read(3, 0x5696e1bc4480, 4096)           = -1 EISDIR (Is a directory)
> adir: Is a directory
> +++ exited with 1 +++
> ```
>
> **參考答案**【[第四節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉、[第四節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯誤發生在 `fopen` **之後**：`fopen` 成功（kernel 允許用唯讀打開目錄，`openat(…, O_RDONLY) = 3`）。
> 2. 是迴圈裡**第一次 `getc`** 底下的 `read` 系統呼叫失敗（`EISDIR`），`getc` 回傳 `EOF`、迴圈停下；`ferror(fp)` 只是事後檢查這個 `FILE` 的錯誤記號，把它認出來、回報。
>
> **詳細說明**：本機 `strace -e trace=openat,read ./countch adir a`：`openat(AT_FDCWD, "adir", O_RDONLY) = 3`、`read(3, …, 4096) = -1 EISDIR (Is a directory)`，接著 `perror` 印出 `adir: Is a directory`、`exited with 1`。所以 `fopen` 回傳的不是 `NULL`；`errno` 是 `read` 失敗時設成 21 的。

**自我練習**（不批改）

```
fopen之後,
因爲fopen實際上有打開檔案 adir, 在linux dir也算是檔案
然後getc 在從adir拿byte的時候發現他是dir,才報錯誤, 回傳值是eof, 因此跳出迴圈,errno在ferror打印出來
```

#### 3-2. 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

**第 1 次（2026-11-10）**
```
0 adir,結束狀態0
因爲adir不是檔案,errno也不是0,但是沒有可以停住的地方,並且沒有hits,因爲不是檔案
```

> **批改**：**大致對**。輸出 `0 adir`、結束狀態 0 都對（本機實測刪掉那段後：`0 adir`、`exit=0`）。
> 缺的是題目明問的「**為什麼這樣是錯的**」。你寫的是「為什麼會印 0」（讀不到東西、沒有 hits、沒地方停住），沒講出錯在哪：
> - `getc` 出錯和讀到檔尾**都回傳 `EOF`**，不檢查 `ferror` 就把「讀不了」當成「讀完了」；
> - 結果 `0 adir` 看起來就像「這個檔案裡沒有 `a`」，跟空檔案的輸出一模一樣；
> - 結束狀態 0 告訴呼叫者「成功」，`./countch adir a && 下一步` 會繼續往下做，錯誤被靜靜吞掉，使用者和腳本都不知道出事了。
>
> **參考答案**【[第四節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉、[第五節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `0 adir`，結束狀態 0。
> 2. 錯在：讀取錯誤被當成「正常讀完」——`getc` 出錯和讀到檔尾都回傳 `EOF`，不檢查 `ferror` 就分不出來；結果看起來像「這個檔案裡沒有 `a`」，結束狀態 0 又告訴呼叫者（shell 的 `&&`、腳本）成功了，錯誤被靜靜吞掉。
>
> **詳細說明**：本機實測刪掉 `if (ferror(fp)) { … }` 那段後：`./noferr adir a` 印 `0 adir`、`exit=0`，什麼錯誤訊息都沒有。對照空檔案或沒有 `a` 的檔案，輸出一模一樣，使用者和腳本都分不出來。

**自我練習**（不批改）

```
0 adir,結束狀態0
因爲這樣沒有攔截到getc的錯誤,導致最後結束狀態變成成功狀態
```

### 4. 情境：`stdout`／`stderr` 與結束狀態

情境題：用第 3 題的 `countch`（`./countch 檔名 字元` 把「次數 檔名」用 `printf` 印到 `stdout`、回傳 0；開檔失敗時用 `perror(檔名)` 印到 `stderr`、回傳 1；完整原始碼在第 3 題），`printf 'banana\n' > fruit.txt` 之後執行 `./countch fruit.txt a > result.txt; ./countch nofile.txt a >> result.txt; echo "exit=$?"`。(1) 終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？(2) 用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在），GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果、一行錯誤和 `total`，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

#### 4-1. 終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？

**第 1 次（2026-11-10）**
```
nofile.txt: No such file or directory
exit=1

3 fruit.txt

第一個指令有成功./countch fruit.txt a > result.txt 所以有這些
但第二各雖然用了<< append, 但是他的錯誤訊息是到stderr ,沒有到標準輸出,故沒有打印到result.txt
```

> **批改**：**對**。終端機上是 `nofile.txt: No such file or directory` 和 `exit=1`，`result.txt` 裡只有 `3 fruit.txt`；原因也對：錯誤訊息寫到 `stderr`，`>>` 只導 `stdout`，所以沒進檔案。
> 小修（不扣分）：`<<` 應是 `>>`（`<<` 是 here-document，完全不同的東西）。`exit=1` 可以補一句：`$?` 是**最後一個**指令（第二個 `countch`）的結束狀態。
>
> 本機實測：
>
> ```text
> $ ./countch fruit.txt a > result.txt; ./countch nofile.txt a >> result.txt; echo "exit=$?"
> nofile.txt: No such file or directory
> exit=1
> $ cat result.txt
> 3 fruit.txt
> ```
>
> **參考答案**【[第五節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結果寫-stdout錯誤寫-stderr)〈結果寫 `stdout`，錯誤寫 `stderr`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 終端機上：`nofile.txt: No such file or directory` 和 `exit=1`；`result.txt` 裡只有 `3 fruit.txt`。
> 2. `>`、`>>` 只把 fd 1（`stdout`）導進檔案；`perror` 寫的是 fd 2（`stderr`），沒被導走，所以還是出現在終端機上。
>
> **詳細說明**：本機實測：終端機印 `nofile.txt: No such file or directory`、`exit=1`；`cat result.txt` 是 `3 fruit.txt`。`>>` 是附加，但第二個 `countch` 開檔失敗，沒有寫任何東西到 `stdout`，所以檔案沒有多一行。`exit=1` 是 `$?`，也就是**最後一個**指令（第二個 `countch`）的結束狀態；第一個成功的 0 被蓋掉了。

#### 4-2. GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果和一行錯誤，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

**第 1 次（2026-11-10）**
```
不讓壞的結果影響到好的結果,但是整個過程並不是全對的,所以還是要回傳1
```

> **批改**：**大致對**。「不讓壞的影響到好的」對：使用者要的還是其他檔案的結果。
> 「為什麼最後要回傳 1」只答到「因為整個過程不是全對」——這是在重述慣例（1 ＝ 有失敗），沒講出回傳 1 **是給誰看、有什麼用**：結束狀態是給**呼叫者**（腳本的 `if wc …; then`、`&&`）判斷的，回傳 1 呼叫者才知道結果不完整；回傳 0 的話，`wc *.txt > report && 寄出 report` 會把缺了一個檔案的報告寄出去，錯誤被吞掉（跟 3-2 刪掉 `ferror` 是同一種錯）。
>
> 本機實測：
>
> ```text
> $ wc one.txt nofile.txt nonl.txt; echo "exit=$?"
>  1  2 12 one.txt
> wc: nofile.txt: No such file or directory
>  0  4 17 nonl.txt
>  1  6 29 total
> exit=1
> ```
>
> **參考答案**【[第五節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉的「為什麼 `wc`、`cat` 遇到一個壞檔案不馬上停」】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 不馬上停：使用者要的還是其他檔案的結果，一個壞檔案不該讓好檔案的結果拿不到；所以每個檔案各自處理，壞的印錯誤到 `stderr`、繼續下一個。
> 2. 最後回傳 1：結束狀態是給**呼叫者**（腳本的 `if`、`&&`）判斷的；有一個失敗就回傳 1，呼叫者才知道結果不完整，錯誤不會被吞掉。
>
> **詳細說明**：本機實測 `wc one.txt nofile.txt nonl.txt`：印 ` 1  2 12 one.txt`、`wc: nofile.txt: No such file or directory`、` 0  4 17 nonl.txt`、` 1  6 29 total`，`exit=1`。`total` 只算讀得到的兩個檔案。如果回傳 0，`wc *.txt > report && 寄出 report` 就會把不完整的報告寄出去——跟第 3-2 題「刪掉 `ferror` 後回傳 0」是同一種錯。

**自我練習**（不批改）

```
不要讓壞的結果影響到好的結果

最後要把壞的結果 這裏是1 通報給呼叫者, 呼叫者才能正確的處理
```

### 5. 情境：`argv` 與萬用字元

情境題：資料夾裡有 `a.txt`、`b.txt` 兩個檔案，用下面的 `args.c`。(1) `./args '*.txt' *.txt` 的 `argc` 是多少？`argv[1]`～`argv[argc]` 各是什麼？為什麼 `'*.txt'` 和 `*.txt` 的結果不一樣？(2) 誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？(3) 換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

```c
/* args.c */
#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++)
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    printf("argv[%d] = %p\n", argc, (void *)argv[argc]);   /* 最後一格固定是 NULL */
    return 0;
}
```

編譯：`gcc -Wall args.c -o args`

#### 5-1. `./args '*.txt' *.txt` 的 `argc` 是多少？`argv[1]`～`argv[argc]` 各是什麼？為什麼 `'*.txt'` 和 `*.txt` 的結果不一樣？

**第 1 次（2026-11-10）**
```
argc = 4
argv[0] = "./args"
argv[1] = "*.txt"
argv[2] = "a.txt"
argv[3] = "b.txt"
argv[4] = (nil)


'*.txt' 是純字符串 算一個
*.txt 展開就是a.txt, b.txt 算兩個 
```

> **批改**：**對**。`argc` ＝ 4，五格都對（`argv[4]` 是 `NULL`，`%p` 印成 `(nil)`）；單引號裡的是一般字串、算一格，沒加引號的被展開成兩格。
> 小修（不扣分）：講得精確一點是「單引號叫 shell **不要展開**，而且 shell 會把引號拿掉」，所以程式拿到的 `argv[1]` 是 `*.txt`，裡面沒有引號。
>
> 本機實測（資料夾裡有 `a.txt`、`b.txt`）：
>
> ```text
> $ ./args '*.txt' *.txt
> argc = 4
> argv[0] = "./args"
> argv[1] = "*.txt"
> argv[2] = "a.txt"
> argv[3] = "b.txt"
> argv[4] = (nil)
> ```
>
> **參考答案**【[第二節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗把-argv-一格一格印出來)〈實驗：把 `argv` 一格一格印出來〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `argc` ＝ 4：`argv[0]` ＝ `"./args"`、`argv[1]` ＝ `"*.txt"`、`argv[2]` ＝ `"a.txt"`、`argv[3]` ＝ `"b.txt"`、`argv[4]` ＝ `NULL`（`printf` 的 `%p` 印成 `(nil)`）。
> 2. 單引號告訴 shell「不要展開」，`*.txt` 原樣變成一格（引號被 shell 拿掉）；沒加引號的 `*.txt` 被 shell 換成符合的檔名，變成兩格。
>
> **詳細說明**：本機實測輸出跟上面一樣。程式拿到的字串裡沒有引號：引號是給 shell 看的，shell 用完就拿掉了。

#### 5-2. 誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？

**第 1 次（2026-11-10）**
```
我用的是zsh 所以就是 zsh了
在shell 把這個命令送給核心之前,就被展開了
countch沒有辦法, 核心在執行他之前zsh應將展開了
```

> **批改**：**對**。是 shell（你用的是 zsh）在把命令交給 kernel（`execve`）**之前**展開的；程式沒辦法知道，因為 kernel 執行它之前就已經展開好了，交進來的只有展開後的結果。
> 小修：你寫成 `countch`，這題的程式是 `args`。
>
> **參考答案**【[第二節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)〈誰把 `*.txt` 換成檔名：shell，在 `execve` 之前〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. **shell**（bash、zsh）展開的，時間是在呼叫 `execve` **之前**。
> 2. 程式沒辦法知道：`execve` 交給 kernel 的就是已經展開好的字串陣列，原本打的 `*.txt` 根本沒傳進來，`argv` 只有展開後的結果。
>
> **詳細說明**：shell 先展開萬用字元、處理引號、切好每一格，再把陣列交給 `execve`；kernel 把它放到新程式的堆疊上，C 的啟動程式碼再交給 `main` 當 `argv`。

#### 5-3. 換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

**第 1 次（2026-11-10）**
```
zsh 會再送核心之前攔下來, zsh: no matches found: *.txt

bash 不會,他直接不展開了,當成純字符串
argc = 2
argv[0] = "../args"
argv[1] = "*.txt"
argv[2] = (nil)
```

> **批改**：**對**。zsh 報 `no matches found: *.txt`、程式根本沒執行；bash 原樣傳入，`argc = 2`、`argv[1] = "*.txt"`。
>
> 本機實測（空資料夾）：
>
> ```text
> $ bash -c '../args *.txt; echo "exit=$?"'
> argc = 2
> argv[0] = "../args"
> argv[1] = "*.txt"
> argv[2] = (nil)
> exit=0
> $ zsh -c '../args *.txt; echo "exit=$?"'
> zsh:1: no matches found: *.txt
> exit=1
> ```
>
> **參考答案**【[第二節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)〈誰把 `*.txt` 換成檔名：shell，在 `execve` 之前〉的「沒有任何檔案符合時」】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. bash：沒有符合的就把 `*.txt` 原樣傳進去，`argc` ＝ 2、`argv[1]` ＝ `"*.txt"`。
> 2. zsh：預設報錯 `zsh: no matches found: *.txt`，**程式根本沒有執行**。
>
> **詳細說明**：本機實測：`bash -c '../args *.txt'` 印 `argc = 2`、`argv[1] = "*.txt"`、`exit=0`；`zsh -c '../args *.txt'` 印 `zsh:1: no matches found: *.txt`、`exit=1`——這個 1 是 zsh 自己給的，不是 `args` 回傳的。bash 的行為讓 `wc *.txt` 在空資料夾會說 `wc: '*.txt': No such file or directory`。

### 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

用第 3 題的 `countch.c` 跑 `strace -o tr.txt ./countch fruit.txt n`（`fruit.txt` 用 `printf 'banana\nbandana\n' > fruit.txt` 建、`gcc -Wall countch.c -o countch` 編），`cat -n tr.txt` 裡有下面幾行（行號是 `cat -n` 加的）：

```text
     4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
    33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
    35	read(3, "banana\nbandana\n", 4096)      = 15
    36	read(3, "", 4096)                       = 0
    40	exit_group(0)                           = ?
    41	+++ exited with 0 +++
```

（`countch.c` 的完整原始碼見本檔第 3 題。）

#### 6-1. 第 4 行和第 36 行各代表什麼結果？為什麼第 36 行不算錯誤？

**第 1 次（2026-11-10）**
```
4: 找不到預加載的ld.so
36:代表讀不到byte了,所以返回0

36行是正常結束
```

> **批改**：**大致對**。第 36 行「讀不到 byte、回傳 0」對；第 4 行「找不到預加載的」方向對（精確說：`access` 失敗 `-1 ENOENT`，`/etc/ld.so.preload` 這個設定檔不存在，所以沒有要強制預先載入的函式庫）。
> 缺的是題目明問的「**為什麼第 36 行不算錯誤**」：你寫「是正常結束」只是重述結論。理由是 `read` **失敗是回傳 −1**（加錯誤碼，像第 4 行那樣）；**回傳 0 是規定好的「檔案結尾」**，`getc` 因此回傳 `EOF`。
>
> **參考答案**【[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、〈`countch` 自己用到的 7 個系統呼叫〉、〈`ld.so` 與 libc 初始化的那 30 行〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 第 4 行：`access` **失敗**（`-1 ENOENT`）——`ld.so` 檢查有沒有 `/etc/ld.so.preload` 這個「每支程式都強制預先載入函式庫」的設定檔，`ENOENT` ＝ 沒有這個檔，所以不用預先載入任何東西。
> 2. 第 36 行：`read` 回傳 **0** ＝ 讀到檔案結尾。
> 3. 不算錯誤：`read` 失敗是回傳 **−1** 加錯誤碼；0 是規定好的「沒有資料了」，`getc` 因此回傳 `EOF`、迴圈正常結束。
>
> **詳細說明**：`strace` 一行的格式是 `名稱(參數…) = 回傳值`；失敗的寫成 `= -1 錯誤碼 (說明)`（glibc 讓函式回傳 −1、把錯誤碼存進 `errno`）。第 4 行雖然是失敗，但對程式沒有影響：這個檔本來就不一定存在。

**自我練習**（不批改）

```
4: 找不到預加載的ld.so
36:代表讀不到byte了,所以返回0

返回0代表到檔案結尾, -1 纔是錯誤
```

#### 6-2. 第 35 行的 `4096` 和 `15` 各是什麼？為什麼兩個數字不一樣？引號裡的字串是傳進去的，還是讀出來的？

**第 1 次（2026-11-10）**
```
4096是核心在記憶體開的分頁大小, 去加載要讀的內容
15 是實際加載到這個分頁的byte

一個是分頁大小,這是kernel定的, 實際加載的大小則是依檔案內容而定

傳進去的
```

> **批改**：**錯**。三個問句只有「15 是實際讀到的 byte」對：
> - **`4096` 不是 kernel 的分頁大小**：它是 `read(fd, buf, count)` 的第 3 個參數 `count`，是**呼叫者（stdio）要求最多讀幾 byte**——stdio 的緩衝區大小，由它自己先 `fstat`（第 34 行）拿區塊大小決定（`stat -c %o fruit.txt` 本機實測 `4096`）。`read` 不配記憶體，只把資料複製進呼叫者給的 `buf`。
> - **為什麼不一樣**：不是「分頁大小 vs 實際載入」，是「要求最多 4096、檔案只有 15 byte，所以實際只給 15」。
> - **字串是讀出來的，不是傳進去的**：`strace` 印的是呼叫**完之後**緩衝區的內容。呼叫前 `buf` 是空的，`"banana\nbandana\n"` 是 kernel 寫進去的資料。
>
> **參考答案**【[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈`countch` 自己用到的 7 個系統呼叫〉`read` 那一列、〈一行的格式〉後面那段】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `4096` 是 `read(fd, buf, count)` 的第 3 個參數 `count`：呼叫者（stdio）要求**最多**讀幾 byte，也就是它的緩衝區大小。
> 2. `15` 是回傳值：**實際讀到**幾 byte。不一樣是因為檔案只有 15 byte，要 4096 也只給得出 15。
> 3. 引號裡的字串是**讀出來的**：`strace` 印的是呼叫**完之後**緩衝區的內容，呼叫前那塊記憶體是空的。
>
> **詳細說明**：4096 是 stdio 自己決定的：它先 `fstat`（第 34 行）拿檔案的區塊大小（`stat -c %o fruit.txt` 實測 4096），照這個大小配緩衝區。跟「kernel 開一個分頁」無關，`read` 不配記憶體，只把資料複製到呼叫者給的 `buf`。第 36 行再要 4096、拿到 0，就是檔尾。

**自我練習**（不批改）

```
4096 是read第三個參數count, 也就是呼叫着stdio要求最多讀幾byte

15 是實際 存入這個緩衝區的大小, 不一樣是因爲實際上這個檔案只有15byte

是讀出來的,原本的read 第二個參數buf是空的, 但strace 把最後的結果直接印到buf這裏
```

#### 6-3. 第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？

**第 1 次（2026-11-10）**
```
kernel 要開一個檔案標識符給fruit.txt用
3就是這個fd的號碼
因爲0,1,2 分別預設給 stdin, stdout, stderr,所以從3開始,用完在回收
```

> **批改**：**不完整**。`3` 是 fd、因為 0、1、2 被 `stdin`、`stdout`、`stderr` 佔了所以從 3 開始，都對（「用完再回收」也對：`close(3)` 後下次 `openat` 又能拿到 3）。
> 但 **`AT_FDCWD` 沒答到**：你寫的「kernel 要開一個檔案標識符給 `fruit.txt` 用」是整個 `openat` 在做的事，不是 `AT_FDCWD` 的意思。`AT_FDCWD` 是 `openat` 的第 1 個參數 `dirfd`：**相對路徑從目前工作目錄算起**（FD ＋ CWD：current working directory）。
>
> 本機實測，換到子資料夾跑同一個指令，路徑就從子資料夾算，找不到：
>
> ```text
> $ cd sub; strace -e trace=openat ../countch fruit.txt n
> openat(AT_FDCWD, "fruit.txt", O_RDONLY) = -1 ENOENT (No such file or directory)
> fruit.txt: No such file or directory
> +++ exited with 1 +++
> ```
>
> **參考答案**【[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列；正文[第六節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)〈用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `AT_FDCWD` 是 `openat` 的第 1 個參數 `dirfd`：相對路徑（`"fruit.txt"`）從**目前工作目錄**算起。
> 2. `3` 是 `openat` 回傳的**檔案描述符**（fd），之後 `read`、`close` 都用這個號碼指這個檔。
> 3. 剛好是 3：0、1、2 已經被 `stdin`、`stdout`、`stderr` 佔了，kernel 給的是**目前沒用到的最小號碼**。
>
> **詳細說明**：`openat` 可以給一個目錄的 fd 當起點；給 `AT_FDCWD` 就等於舊的 `open()`。本機實測：在子資料夾裡跑 `../countch fruit.txt n`，`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = -1 ENOENT`——路徑是從目前目錄（子資料夾）算的，那裡沒有 `fruit.txt`。`close(3)` 之後，下一次 `openat` 又可以拿到 3。

**自我練習**（不批改）

```
AT_FDCWD 就是當前這個工作目錄

3 是這個檔案的檔案描述符fd

因爲 0, 1, 2都已經被stdin, stdout, stderr佔走, kernel會取當下最小的值分配
```

#### 6-4. 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

**第 1 次（2026-11-10）**
```
這是告訴shell回傳值的結果0寫到?變數
不是,是zsh的打印
```

> **批改**：**錯**。兩個問句都錯：
> - **`?` 不是 shell 的 `$?`**：`exit_group` **不會返回**——行程直接結束了，沒有「回來」這件事，所以沒有回傳值，`strace` 用 `?` 表示。結束狀態 0 是 `exit_group(0)` 的**參數**，shell 的 `$?` 拿到的是它；`= ?` 跟 `$?` 只是剛好都用了問號。
> - **第 41 行不是系統呼叫**對，但它**不是 zsh 印的，是 `strace` 自己印的**：`strace` 收到「被追蹤的行程結束了」的通知後，報告 `exited with 0`。證據：它寫在 `-o tr.txt` 的檔案裡，zsh 不會寫進那個檔。
>
> **參考答案**【[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、`exit_group` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `exit_group` **不會返回**（行程直接結束），所以沒有回傳值，`strace` 印 `?`。
> 2. 第 41 行**不是**系統呼叫，是 **`strace` 自己**報告行程結束、結束狀態 0。
>
> **詳細說明**：`exit_group(0)` 的參數 0 才是結束狀態，shell 的 `$?` 拿到的就是它；`?` 跟 shell 的 `$?` 沒有關係，只是 `strace` 表示「沒有回傳值」的寫法。第 41 行是 `strace` 從 kernel 收到「被追蹤的行程結束了」的通知後印的，寫在 `-o tr.txt` 的檔案裡，跟 zsh 無關。

**自我練習**（不批改）

```
1. 因爲結束行程exit_group(0)沒有回傳值,所以印?

2. 不是,那是strace 收到系統通知 追蹤的行程已結束印的 strace自己印的
```

### 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

情境題：下面的 `savemsg.c` 用 `fopen(…, "w")` 把一行訊息寫進檔案（檔案：[`savemsg.c`](./examples/savemsg/savemsg.c)，編譯：`gcc -Wall savemsg.c -o savemsg`）。執行前 `note.txt` 不存在，`strace -o tr.txt ./savemsg note.txt hello` 裡跟這個檔案有關的是：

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

一般使用者換成執行 `strace -o tr.txt ./savemsg /etc/passwd hi`，則是：

```text
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
```

#### 7-1. 第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有，為什麼？

**第 1 次（2026-11-10）**
```
因爲這次savemsg 要把hello寫入note.txt, 0666是開新檔案的權限.
fruit那只是要讀取檔案並且把內容拿出來數字母,沒有要開新檔案,也不需要寫入的權限
```

> **批改**：**對**。`0666` 是建立新檔時的權限；`savemsg` 用 `"w"` 要建立 `note.txt`，`countch` 用 `"r"` 只讀既有的檔案、不建立，所以沒有這個參數。
> 小修（不扣分）：「也不需要寫入的權限」容易誤會——`0666` 不是「這次開檔要的權限」，而是「**新檔建立後**的權限位元」；決定要不要有第 4 個參數的是有沒有 `O_CREAT`，不是讀或寫。
>
> **參考答案**【[第八節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#fopen-的模式)〈`fopen` 的模式〉、[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `"w"` 在檔案不存在時要**建立新檔**，所以旗標有 `O_CREAT`；有 `O_CREAT` 時 `openat` 才有第 4 個參數：新檔的權限（`0666`）。
> 2. `countch` 用 `"r"`（`O_RDONLY`）只讀既有的檔案，不會建立新檔，用不到權限，所以沒有第 4 個參數。
>
> **詳細說明**：`"w"` 變成 `O_WRONLY|O_CREAT|O_TRUNC`：只寫、不存在就建立、存在就截成 0 byte。`0666` 是「建立時要給的權限」，對已經存在的檔案沒有作用。第 34 行 `fstat` 看到新檔是 `0664` 而不是 `0666`，差在 umask（這裡沒教，題目也不考）。

#### 7-2. 第一次的 `write` 第一個參數是 `3`，`countch` 最後印結果的 `write(1, "4 fruit.txt\n", 12)` 是 `1`，為什麼不一樣？各寫到哪裡？

**第 1 次（2026-11-10）**
```
3是指note.txt的檔案描述符. write(3, "hello\n", 6)的意思就是把hello寫到3(note.txt)裏
而1是stdout write(1, "4 fruit.txt\n", 12)是要把4 fruit.txt\n打印到stdout
```

> **批改**：**對**。`3` 是 `note.txt` 的 fd，寫進 `note.txt`；`1` 是 `stdout`，印到標準輸出。
>
> **參考答案**【[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat`、`write` 那兩列】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `write` 的第 1 個參數是 fd：`3` 是 `openat` 開 `note.txt` 回傳的 fd，寫到 `note.txt`。
> 2. `1` 是 `stdout`，寫到標準輸出（沒有重新導向時是終端機）。
>
> **詳細說明**：fd 3 是 0、1、2 之後最小沒用到的號碼；`fprintf(fp, …)` 寫的是 `fp` 底下的 fd 3，`printf` 寫的是 `stdout` 底下的 fd 1。兩者都先進 stdio 緩衝區，`fclose`／`return` 時才一次 `write`。

#### 7-3. 第二次從 `openat` 失敗到第 37 行的 `write`，中間發生了什麼（誰把錯誤碼交給誰、誰印出訊息、為什麼寫到 fd 2）？為什麼程式不必自己寫 `"Permission denied"` 這段字？

**第 1 次（2026-11-10）**
```
  33  openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34  dup(2)                                  = 3
    35  fcntl(3, F_GETFL)                       = 0x2 (flags O_RDWR)
    36  fstat(3, {st_mode=S_IFCHR|0620, st_rdev=makedev(0x88, 0x2), ...}) = 0
    37  write(3, "/etc/passwd: Permission denied\n", 31) = 31

你的實驗跟我的結果不同,我是寫在fd3
```

> **批改**：**題目有誤，這次不計分**（2026-11-10）。你在終端機跑出的 `dup(2) = 3`、`write(3, …)` 才是真的；題目附的輸出是 Claude 在 fd 2 不是終端機的環境跑的，又省略了第 34～36 行，所以跟你的不一樣——這是出題的錯，不是你的錯。
> 原因已補教在筆記[第十節第 6 章〈`perror` 為什麼有時寫到 fd 3：`dup(2)` 與 fd 2 的開檔模式〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)：`perror` 先 `dup(2)` 複製一份 fd 2（拿到 3），問它的開檔模式；**可讀寫（`O_RDWR`，終端機是這樣）就從 fd 3 寫**，只能寫（`O_WRONLY`，例如 `2>err.txt`）就關掉 fd 3、直接寫 fd 2。兩條路都寫到 fd 2 指向的地方。（`dup` 是第 ② 站的內容，這次只到看得懂輸出為止，不考。）
> 題目已改成 `2>err.txt` 的版本，請在下面重新作答（不算重答，因為上一次是題目錯）。

> 題目（2026-11-10 修正後重出）：一般使用者執行 `strace -o tr.txt ./savemsg /etc/passwd hi 2>err.txt`（錯誤訊息導到 `err.txt`），`tr.txt` 第 33 行以後是下面這樣（第 34～36 行是 `perror` 先檢查 fd 2 的開檔模式，見上面的連結，這題不考）。從 `openat` 失敗到第 37 行的 `write`，中間發生了什麼（誰把錯誤碼交給誰、誰印出訊息、為什麼寫到 fd 2）？為什麼程式不必自己寫 `"Permission denied"` 這段字？

```text
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x8001 (flags O_WRONLY|O_LARGEFILE)
    36	close(3)                                = 0
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
```

**第 2 次（2026-11-10）**
```
錯誤碼應該是回傳給呼叫者
然後要看他的開檔模式,因爲他是只能寫,所以就給fd2, 因此是fd2印出的信息

因爲這個是kernel發出的錯誤,所以直接寫到stderr
```

> **批改**：**錯**。三個核心都沒答到：
> - **錯誤碼怎麼傳**：「回傳給呼叫者」太籠統，缺了關鍵的兩站——kernel 讓 `openat` 回傳 −1、帶 `EACCES`；**glibc 把它存進 `errno`**、`fopen` 回傳 `NULL`。
> - **誰印出訊息**：不是「fd 2 印出」——fd 只是寫的目的地，印的是程式呼叫的 **`perror`**：它讀 `errno`、用 `strerror` 查出字串、前面加檔名，寫到 `stderr`。你把重點放在第 34～36 行的開檔模式檢查，那段題目註明不考，它只決定走 fd 3 還是 fd 2，不是「誰印訊息」。
> - **為什麼寫到 fd 2**：不是「因為是 kernel 發出的錯誤」。`perror` **固定**寫到 `stderr`（錯誤訊息寫 `stderr` 的慣例），`stderr` 就是 fd 2；就算錯誤是程式自己發現的，用 `fprintf(stderr, …)` 一樣寫 fd 2。
> - **為什麼不用自己寫 `"Permission denied"`**：沒有作答。kernel 只給數字 13，翻成文字的是 `perror`（內部用 `strerror`）。
>
> 這些在第 4 題和第 2 題都練過（`errno` 是誰設的、什麼時候讀、`perror` 印到哪裡），這題只是把它們串成一條流程。
>
> **參考答案**【[第四節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉、[第四節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉最後一段】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. **kernel** 讓 `openat` 回傳 −1、帶回錯誤碼 `EACCES`；**glibc** 把 `EACCES` 存進 `errno`，讓 `fopen` 回傳 `NULL`。
> 2. 程式看到 `NULL`，呼叫 **`perror`**；`perror` 讀 `errno`，用 `strerror` 查出說明字串，前面加上參數（檔名）和 `": "`，**寫到 `stderr`**。`stderr` 就是 fd 2，所以第 37 行是 `write(2, …)`。
> 3. 程式不必自己寫 `"Permission denied"`：kernel 只給一個數字（錯誤碼 13），翻成文字是 `perror`／`strerror` 依 `errno` 查表做的。
>
> **詳細說明**：寫到 `stderr` 是 `perror` 固定的行為（錯誤訊息的慣例：結果寫 `stdout`、錯誤寫 `stderr`），跟錯誤是不是 kernel 發出的無關。`strerror(13)` 就是 `"Permission denied"`。這次 fd 2 被 `2>err.txt` 導到檔案，所以訊息進了 `err.txt`；第 34～36 行的 `dup`／`fcntl`／`close` 是 `perror` 先檢查 fd 2 的開檔模式（第十節第 6 章），跟這題的主線無關。

**自我練習**（不批改）

```
kernel 回應EACCES, glibc收到後 fp維持NULL, 並且把錯誤EACCES 寫到errno, perror 用strerr把errno的訊息找出來,並輸入到
stderr(fd2), 可以說是perror印出或glibc印出,寫到fd2 也是因爲perror設定的

因爲strerr可以從errno直接顯示這個信息
```
