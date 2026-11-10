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
| [第 8 課：寫自己的 `wc` 與 `cat`](#未答第-8-課寫自己的-wc-與-cat) | [寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#自我測驗) | 作答中：第 1～3 題已批改（對 4、大致對 3、錯 1），第 4 題起待作答 |

---

## 未答：第 8 課：寫自己的 `wc` 與 `cat`

> 題目來自 [寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)。
> 每題拆成小題（`N-M`），每個小題各有一個作答框；題目用到的程式碼附在每個大題的開頭。批改寫在該小題的作答框正下方。
> 2026-11-04 追加第 6、7 題（筆記第十節〈課後討論〉第 1 章：`strace` 輸出逐行讀），跟第 1～5 題一起作答。

**成績表**（2026-11-09 批改第 1、2 題；2026-11-10 批改第 3 題；其餘待批改）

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

#### 4-2. GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果和一行錯誤，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

**第 1 次（2026-11-10）**
```
不讓壞的結果影響到好的結果,但是整個過程並不是全對的,所以還是要回傳1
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

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-2. 誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-3. 換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

**第 1 次（YYYY-MM-DD）**
```
```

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-2. 第 35 行的 `4096` 和 `15` 各是什麼？為什麼兩個數字不一樣？引號裡的字串是傳進去的，還是讀出來的？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-3. 第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-4. 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

**第 1 次（YYYY-MM-DD）**
```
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

**第 1 次（YYYY-MM-DD）**
```
```

#### 7-2. 第一次的 `write` 第一個參數是 `3`，`countch` 最後印結果的 `write(1, "4 fruit.txt\n", 12)` 是 `1`，為什麼不一樣？各寫到哪裡？

**第 1 次（YYYY-MM-DD）**
```
```

#### 7-3. 第二次從 `openat` 失敗到第 37 行的 `write`，中間發生了什麼（誰把錯誤碼交給誰、誰印出訊息、為什麼寫到 fd 2）？為什麼程式不必自己寫 `"Permission denied"` 這段字？

**第 1 次（YYYY-MM-DD）**
```
```
