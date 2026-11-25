# 寫自己的 `wc` 與 `cat`：命令列參數、讀到 `EOF`，以及 `errno` 錯誤處理

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 8 課
> 建立日期：2026-10-31
> 情境：第 ① 站的畢業專案是「用 C 寫幾個小工具（`wc`、`cat` 的簡化版）」。前七課學的是程式**怎麼變成**能跑的東西；這一課要寫一支**真正的命令列工具**，
> 所以要先學它跟外界打交道的四個介面：命令列參數（`argc`／`argv`）、讀資料直到 `EOF`、錯誤回報（`errno`、`perror`）、輸出到 `stdout`／`stderr` 與結束狀態。
> 對應教材：K&R《The C Programming Language》第 1.5 節（字元輸入與輸出）、第 5.10 節（命令列參數）、第 7 章（輸入與輸出）、附錄 B1（`<stdio.h>`）；
> CS:APP 第 8.5 節之前的「系統呼叫錯誤處理」小節（`errno` 慣例）。
> 對應檔案：範例原始碼在 [`small-project/s1-08-wc-cat/examples/`](../small-project/s1-08-wc-cat/examples/)（會進 git）；作業寫在 `small-project/s1-08-wc-cat/hw1/`～`hw3/`（使用者自己寫，會進 git）。
> 適用範圍：Ubuntu 24.04、x86-64、gcc 13.3、glibc 2.39、GNU coreutils 9.4（`wc`、`cat`）、strace 6.8；本課的輸出都是本機實測。

**一句話結論：命令列工具只靠四個介面跟外界溝通——`argv` 是 shell 先展開好、交給 `execve` 的字串陣列；資料用 `getc` 一個 byte 一個 byte 讀到 `EOF`（所以接收的變數一定要是 `int`）；失敗時函式用回傳值（`NULL`、`EOF`）告訴你「失敗了」，`errno` 才告訴你「為什麼」；錯誤訊息寫 `stderr`、結果寫 `stdout`，最後用結束狀態告訴呼叫者成功與否。**

---

## 目錄

- [零、開課複習：第 7 課卡住的觀念](#零開課複習第-7-課卡住的觀念)
- [一、本課在做什麼：一支命令列工具的四個介面](#一本課在做什麼一支命令列工具的四個介面)
- [二、命令列參數：`argc` 與 `argv`](#二命令列參數argc-與-argv)
- [三、讀到 `EOF`：`getc` 為什麼回傳 `int`](#三讀到-eofgetc-為什麼回傳-int)
- [四、開檔與錯誤：`fopen`、`errno`、`perror`、`strerror`](#四開檔與錯誤fopenerrnoperrorstrerror)
- [五、`stdout` 與 `stderr`，以及結束狀態](#五stdout-與-stderr以及結束狀態)
- [六、接起來：`countch` 與用 `strace` 看它做了哪些系統呼叫](#六接起來countch-與用-strace-看它做了哪些系統呼叫)
- [七、`wc` 與 `cat` 的精確行為：作業的規格](#七wc-與-cat-的精確行為作業的規格)
- [八、本課用到的函式、工具與完整清單在哪](#八本課用到的函式工具與完整清單在哪)
- [九、動手作業](#九動手作業)
- [十、課後討論](#十課後討論)
- [自我測驗](#自我測驗)

---

## 零、開課複習：第 7 課卡住的觀念

第 7 課的作業與自我測驗批改後，記成「第 8 課開頭先複習」的觀念如下。這些題目 11-01 的複習（[`review/2026-11-01-函式庫-組語.md`](../review/2026-11-01-函式庫-組語.md)）都會考，這裡只講解、不另外出題。

1. **`mov D(%rip),%rax` 是「讀」那格，不是拿那格的位址**：`%rip` 加 `D` 算出 GOT 那格的位址，`mov` 把那格**裡面裝的值**（變數的位址）讀進 `%rax`；要拿格子本身的位址才用 `lea`。
   出處：[第 7 課第九節第 1 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#1-0x2ec8-和-0x3fd0-各是什麼mov-0x2ec8riprax-的兩個數字)。
2. **變數不能延遲綁定**：函式第一次呼叫會先經過 PLT 跳板，跳板有機會叫 `ld.so` 去查；讀變數就是一條 `mov`，中間沒有任何可以插手的地方，所以變數的 GOT 那格一定要在**載入時**就填好。
   出處：[第九節第 4 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#4-plt-存函式位址got-存變數位址嗎plt-是跳板以及延遲綁定)。
3. **複製重定位（`R_X86_64_COPY`）**：只在**主程式自己**用到 `.so` 的變數時才發生；`ld` 在執行檔的 `.bss` 留一格（大小照連結時那份 `.so`），`ld.so` 載入時把初值複製進來，之後 `.so` 自己也改讀主程式那份。`.so` 換版後大小不合，`ld.so` 會警告 `has different size`。
   出處：[第九節第 3 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#3-主程式只寫-extern-int-counter變數放進執行檔複製重定位)。
4. **填 GOT 的是執行時的 `ld.so`，不是連結時的 `ld`**：`ld` 只在檔案裡寫下「這格要填誰」的重定位紀錄。
5. **`.got.plt` 裡的位址 ＝ 這個行程的載入基底 ＋ 檔案內位置**：兩個行程的基底因 ASLR 不同，所以數字不同；檔案裡看到的值只是初值。
   出處：[第九節第 8 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#8-ldso-填進格子的是什麼這個行程裡的虛擬位址)。
6. **寫入時複製讓 `.text` 不能被改**：如果 `ld.so` 把位址直接寫進 `.text`，被寫到的那一頁就會被複製成這個行程自己的一份，不再共用——所以才要把「會變的東西」集中到 GOT。
7. **`--as-needed`**：讀到 `.so` 那一刻，此刻的未定義符號清單裡沒人需要它就丟掉；`-l` 一定要寫在用到它的檔案後面。
   出處：[第九節第 15 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#15-ld-還沒讀到-maino怎麼知道誰需要什麼未定義符號清單與---as-needed)。
8. **錯誤出在哪個階段，從第一個會失敗的階段看**：找不到 `.h` 是前處理（`fatal error: xxx.h`），沒給 `-l` 是連結（`undefined reference`），找不到 `.so` 是執行（`error while loading shared libraries`）。
   出處：[第九節第 11 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#11-做-so-需要-h-嗎include-管編譯-l-管連結)。

---

## 一、本課在做什麼：一支命令列工具的四個介面

前七課一直在用 `wc`、`cat`、`nm`、`readelf` 這些工具，但都把它們當黑盒子。這一課要自己寫兩支：`mywc`（數行、字、byte）與 `mycat`（把檔案依序印出來）。
寫之前先看一支命令列工具**只透過哪幾個地方**跟外界溝通——寫對這四個介面，你的工具就能像 `wc` 一樣被 shell、管線、腳本使用：

```mermaid
flowchart LR
    U["使用者在 shell 打<br/>mywc a.txt b.txt"] -->|"① 命令列參數<br/>shell 展開後交給 execve"| P["你的程式<br/>main(argc, argv)"]
    F["檔案 a.txt、b.txt<br/>或 stdin（fd 0）"] -->|"② 讀資料<br/>fopen + getc 讀到 EOF"| P
    P -->|"③-1 結果<br/>stdout（fd 1）"| O["終端機、檔案、管線"]
    P -->|"③-2 錯誤訊息<br/>stderr（fd 2）"| E["終端機"]
    P -->|"④ 結束狀態<br/>return 0／1"| S["shell 的 $?"]
```

圖要看的重點：程式本身不知道「使用者打了什麼字」「輸出接到哪裡」——它只拿到 ① 一個字串陣列、② 一個可以讀的資料流、③ 兩個可以寫的資料流、④ 回傳一個數字。

| 介面 | 本課的哪一節 | 已經在哪裡學過一部分 |
|---|---|---|
| ① 命令列參數 | [第二節](#二命令列參數argc-與-argv) | 第 5 課在 gdb 裡看過 `main` 的 `%rdi`＝`argc`、`%rsi`＝`argv`（[第 5 課第三節](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#三call-與-ret用-gdb-一條一條走)） |
| ② 讀資料 | [第三節](#三讀到-eofgetc-為什麼回傳-int)、[第四節](#四開檔與錯誤fopenerrnoperrorstrerror) | `char` 是 1 byte 的整數、有號（[字元是什麼](./字元是什麼-char就是1byte的整數與ASCII和UTF-8.md#跟第-2-課的連結char-有號讀到中文會變負數)） |
| ③ 輸出與錯誤 | [第五節](#五stdout-與-stderr以及結束狀態) | fd 0／1／2 與重新導向（[輸出重新導向與dev-null](../linux/輸出重新導向與dev-null.md#一三個標準檔案描述符)）、`stdout` 的緩衝（[第 7 課第九節第 14 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#14-fflushstdout-是什麼printf-先寫進緩衝區)） |
| ④ 結束狀態 | [第五節](#五stdout-與-stderr以及結束狀態) | `return` 的值變成 `$?`（[分號與結束狀態](../linux/分號與結束狀態-命令串接與錢字號問號.md#三結束狀態0255-這個數字從哪來)） |

**跟主線的位置**：第 ① 站的最後一塊。下一站 ② 行程會把這張圖的每個箭頭拆開——`execve` 怎麼把 `argv` 放上堆疊、fd 是什麼、`$?` 是怎麼從子行程傳回 shell 的。這一課先從「程式這一邊」把它們用對。

---

## 二、命令列參數：`argc` 與 `argv`

### `main` 的兩個參數

```c
int main(int argc, char *argv[])
```

| 位置 | 型別 | 是什麼 |
|---|---|---|
| `argc` | `int` | argument count，參數的**個數**，**包含程式名稱本身**，所以至少是 1 |
| `argv` | `char *argv[]`（等於 `char **argv`） | argument vector，一個陣列，每一格是一個指向字串的指標；`argv[0]` 是程式名稱，`argv[1]`～`argv[argc-1]` 是使用者給的參數，**`argv[argc]` 固定是 `NULL`** |

`char *argv[]` 寫在參數列裡時就是 `char **argv`（陣列當參數會退化成指標，[第 3 課第三節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉），兩種寫法完全一樣。名字 `argc`／`argv` 只是慣例，叫別的也可以，但大家都這樣寫。

### 實驗：把 `argv` 一格一格印出來

`args.c`（檔案：[`args.c`](../small-project/s1-08-wc-cat/examples/args/args.c)）完整原始碼：

```c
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

編譯與執行（資料夾裡先放兩個空檔 `a.txt`、`b.txt`）：

```text
$ gcc -Wall args.c -o args
$ touch a.txt b.txt
$ ./args
argc = 1
argv[0] = "./args"
argv[1] = (nil)
$ ./args hello "two words" '*.txt' *.txt -
argc = 7
argv[0] = "./args"
argv[1] = "hello"
argv[2] = "two words"
argv[3] = "*.txt"
argv[4] = "a.txt"
argv[5] = "b.txt"
argv[6] = "-"
argv[7] = (nil)
$ ./args ""
argc = 2
argv[0] = "./args"
argv[1] = ""
argv[2] = (nil)
```

逐行看：

- **不帶參數時 `argc` 是 1**：`argv[0]` 是 `"./args"`，就是你在 shell 打的那個字串（用完整路徑執行，`argv[0]` 就是完整路徑）。`argv[1]` 已經是 `NULL`（印成 `(nil)`）。
- **`"two words"` 是一格**：shell 用空白切參數，引號裡的空白不切。程式拿到的字串裡**沒有引號**——引號是給 shell 看的，shell 用完就拿掉了。
- **`'*.txt'` 和 `*.txt` 不一樣**：單引號裡的 `*.txt` 原樣傳進來；沒加引號的 `*.txt` 被 shell **換成**符合的檔名 `a.txt`、`b.txt`，程式拿到的是兩格，根本看不到 `*`。
- **`-` 只是一個普通字串**：`wc -`、`cat -` 的「`-` 代表標準輸入」是**程式自己**看到 `argv[i]` 是 `"-"` 才決定的慣例，shell 不管。作業要自己處理。
- **`""` 也算一格**：空字串的參數，`argc` 照樣加 1。

### 誰把 `*.txt` 換成檔名：shell，在 `execve` 之前

用 `strace` 只看 `execve`（第 1 課用過的「啟動一支程式」的系統呼叫，見[第 1 課第六節〈執行：從 `execve` 到 `write`〉](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#六執行從-execve-到-write)與[第十節〈實驗三：編譯時跑了哪些程式、執行時又跑了哪些〉](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#4-實驗三編譯時跑了哪些程式執行時又跑了哪些)）：

```text
$ strace -e trace=execve ./args '*.txt' *.txt
execve("./args", ["./args", "*.txt", "a.txt", "b.txt"], 0x7fff540f5dc8 /* 91 vars */) = 0
```

`execve` 的第二個參數就是**已經展開好的字串陣列**——shell 先展開萬用字元（glob）、處理引號、切好每一格，再把這個陣列交給 kernel，kernel 放到新程式的堆疊上，C 的啟動程式碼再把它交給 `main` 當 `argv`。所以**程式沒有辦法知道使用者原本打的是 `*.txt` 還是 `a.txt b.txt`**。

沒有任何檔案符合時，bash 和 zsh 的處理不一樣（在一個空資料夾裡跑）：

```text
$ bash -c '../args *.txt; echo "exit=$?"'
argc = 2
argv[0] = "../args"
argv[1] = "*.txt"
argv[2] = (nil)
exit=0
$ zsh -c '../args *.txt; echo "exit=$?"'
zsh:1: no matches found: *.txt
exit=1
```

- **bash**：沒有符合的就把 `*.txt` 原樣傳進去，程式會收到一個叫 `*.txt` 的參數（`wc *.txt` 因此會說 `wc: '*.txt': No such file or directory`）。
- **zsh**（本機的登入 shell 是 `/usr/bin/zsh`）：預設直接報錯 `no matches found`，**程式根本沒有被執行**，`exit=1` 是 zsh 自己給的。

圖：`./args hello "two words"` 時 `argv` 在記憶體裡的樣子（位址是通用名字，不是實測值）：

```text
argv ──▶ ┌──────────┐
         │ argv[0] ─┼──▶ "./args\0"
         ├──────────┤
         │ argv[1] ─┼──▶ "hello\0"
         ├──────────┤
         │ argv[2] ─┼──▶ "two words\0"
         ├──────────┤
         │ argv[3]  │  = NULL   ← argv[argc]，迴圈也可以用「走到 NULL 為止」來停
         └──────────┘
  每一格是 8 byte 的指標（char *），字串本身在別的地方，各自以 '\0' 結尾
```

圖要看的重點：`argv` 是「指標的陣列」，不是一大串字；每個參數是獨立的 C 字串，所以 `argv[2][0]` 是 `'t'`、`argv[2][3]` 是 `' '`。

---

## 三、讀到 `EOF`：`getc` 為什麼回傳 `int`

### 一次讀一個 byte：`getchar`、`getc`

| 函式 | 宣告（`<stdio.h>`） | 做什麼 |
|---|---|---|
| `getchar` | `int getchar(void);` | 從標準輸入（`stdin`）讀一個 byte |
| `getc` | `int getc(FILE *stream);` | 從指定的 `FILE`（例如 `fopen` 打開的檔案）讀一個 byte；`getc(stdin)` 等於 `getchar()` |
| `fgetc` | `int fgetc(FILE *stream);` | 跟 `getc` 一樣；差別是 `getc` 允許被實作成巨集（macro），`fgetc` 一定是真的函式 |
| `putchar` | `int putchar(int c);` | 把一個 byte 寫到 `stdout` |
| `putc`／`fputc` | `int putc(int c, FILE *stream);` | 把一個 byte 寫到指定的 `FILE`（例如 `stdout`、`stderr`）；兩者的差別同 `getc`／`fgetc` |

**回傳值**：讀到東西時回傳那個 byte 的值，範圍 **0～255**（當成 `unsigned char` 再轉成 `int`）；**沒有東西可讀了**（讀完、或出錯）回傳 `EOF`。
`EOF`（End Of File）是 `<stdio.h>` 定義的巨集，glibc 是 **−1**。

所以 `getchar` 有 **257 種**可能的回傳值：256 種 byte ＋ 1 個 `EOF`。`char` 只有 256 種值，**裝不下**——這就是它回傳 `int` 的原因。

### 實驗：數 `stdin` 有幾個 byte

`getbytes.c`（檔案：[`getbytes.c`](../small-project/s1-08-wc-cat/examples/eof/getbytes.c)）完整原始碼：

```c
#include <stdio.h>

int main(void)
{
    int c;                 /* 一定要用 int：要裝得下 0～255 再加上 EOF */
    long n = 0;

    while ((c = getchar()) != EOF)
        n++;
    printf("讀到 %ld 個 byte，EOF = %d\n", n, EOF);
    return 0;
}
```

`while ((c = getchar()) != EOF)` 拆開讀：先呼叫 `getchar()`，把回傳值存進 `c`，整個 `(c = getchar())` 的值就是剛存進去的值，再拿它跟 `EOF` 比。**外層括號不能省**：`c = getchar() != EOF` 會因為 `!=` 優先順序比 `=` 高，變成把「比較的結果（0 或 1）」存進 `c`。

準備一個 5 byte 的檔案，中間有一個 `0xff`（`printf` 的 `\xff` 寫出一個值是 255 的 byte）：

```text
$ gcc -Wall getbytes.c -o getbytes
$ printf 'AB\xffCD' > ff.bin
$ od -An -tx1 ff.bin
 41 42 ff 43 44
$ ./getbytes < ff.bin
讀到 5 個 byte，EOF = -1
$ printf 'hello\n' | ./getbytes
讀到 6 個 byte，EOF = -1
$ ./getbytes < /dev/null
讀到 0 個 byte，EOF = -1
```

- `< ff.bin`：shell 把檔案接到程式的 `stdin`（fd 0），程式完全不知道檔名，只是從 `stdin` 讀。
- `printf 'hello\n' |`：管線把前一個程式的輸出接到 `stdin`，`\n` 也是 1 byte，所以是 6。
- `/dev/null`：讀它立刻就是檔案結尾，第一次 `getchar()` 就回傳 `EOF`。
- 從鍵盤輸入時，在一行開頭按 **Ctrl-D**，終端機會讓這次 `read` 回傳 0 個 byte，`getchar` 因此回傳 `EOF`（這裡需要互動的終端機，**未實測**；終端機的行為在 [PTY是什麼](../linux/PTY是什麼-終端機模擬器與虛擬終端.md) 有講）。

> 課後討論：[第十節第 2 章〈`od`：把檔案的每個 byte 印出來〉](#2-od把檔案的每個-byte-印出來)

### 錯誤示範：用 `char` 接 `getchar()`

`charbug.c`（檔案：[`charbug.c`](../small-project/s1-08-wc-cat/examples/eof/charbug.c)）只差一個型別：

```c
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

分別用預設（x86-64 上 `char` 是**有號**的）和 `-funsigned-char`（讓 `char` 變成無號，ARM 上的 Linux 預設就是這樣）編：

```text
$ gcc -Wall charbug.c -o charbug
$ gcc -Wall -funsigned-char charbug.c -o charbug_u
$ ./charbug < ff.bin
讀到 2 個 byte
$ timeout 2 ./charbug_u < ff.bin; echo "exit=$?"
exit=124
```

（兩個都沒有警告：`-Wall` 抓不到這個錯。`timeout 2` 是 2 秒後砍掉程式，被砍時 `timeout` 回傳 124。）

| 版本 | 讀到 `0xff` 時 | 讀到檔案結尾時 | 結果 |
|---|---|---|---|
| `int c`（`getbytes`） | `c` ＝ 255，≠ −1，繼續 | `c` ＝ −1，＝ `EOF`，停 | 正確：5 個 |
| 有號 `char c`（`charbug`） | 255 存進有號 `char` 變成 **−1**；比較時 `c` 升成 `int` 還是 −1，**＝ `EOF`，提早停** | （到不了） | 錯：只數到 `A`、`B` 兩個 |
| 無號 `char c`（`charbug_u`） | 255 存進無號 `char` 還是 255，繼續 | `EOF`（−1）存進無號 `char` 變成 **255**；比較時是 255 ≠ −1，**永遠不等於 `EOF`** | 錯：無窮迴圈，`getchar` 一直回傳 `EOF`、一直被當成 255 |

為什麼 255 存進有號 `char` 會變 −1：`char` 只有 8 位元，255 的位元是 `11111111`，當有號數讀就是 −1（二補數，[第 2 課第五節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#五有號整數二補數)；存進比較小的型別只留低位元，[第 2 課第六節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#六有號與無號之間的轉換位元不變換個讀法)）。`EOF` 的 −1 存進 8 位元也是 `11111111`——**一旦存進 `char`，「byte 255」和「`EOF`」就變成同一個位元樣式，再也分不出來**。用 `int` 接，兩者是 `0x000000ff` 和 `0xffffffff`，不會混。

這個錯在純文字（ASCII）檔案上不會出現，因為 ASCII 的值都 ≤ 127；但中文的 UTF-8 會出現 0x80～0xff 的 byte（[字元是什麼〈`char` 有號，讀到中文會變負數〉](./字元是什麼-char就是1byte的整數與ASCII和UTF-8.md#跟第-2-課的連結char-有號讀到中文會變負數)），二進位檔更是什麼值都有。

---

## 四、開檔與錯誤：`fopen`、`errno`、`perror`、`strerror`

### `fopen`：打開檔案，拿到一個 `FILE *`

```c
FILE *fopen(const char *pathname, const char *mode);
int fclose(FILE *stream);
```

| 位置 | 是什麼 |
|---|---|
| `pathname` | 檔案路徑字串，例如 `argv[1]` |
| `mode` | 開啟模式字串，本課只用 `"r"`（讀）；全部的模式見[第八節](#八本課用到的函式工具與完整清單在哪)〈`fopen` 的模式〉 |
| 回傳值 | 成功：一個 `FILE *`，之後傳給 `getc`、`fclose`；**失敗：`NULL`，並且設定 `errno`** |

`FILE` 是 stdio 用來記住「這個檔案讀到哪、緩衝區在哪」的結構；`stdin`、`stdout`、`stderr` 也是 `FILE *`，程式開始時就已經打開好了，不用 `fopen`。用完的檔案要 `fclose`：它會把還沒寫出去的緩衝區寫出去、釋放 `FILE`，並關掉底下的檔案描述符（fd）。

### 錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」

C 函式庫與系統呼叫幾乎都用同一套慣例（`man 3 errno`）：

1. **函式用回傳值表示失敗**：`fopen` 回傳 `NULL`、`getc` 回傳 `EOF`、系統呼叫回傳 −1。每個函式的失敗回傳值不同，要看它的 man page 的 RETURN VALUE 一節。
2. **失敗時把原因寫進 `errno`**：`errno` 是 `<errno.h>` 宣告的一個整數（glibc 裡每個執行緒各一份），值是 `ENOENT`（2）、`EACCES`（13）這種錯誤碼。
3. **成功時不保證動 `errno`**：所以 `errno` 只有在「回傳值說失敗了」之後**馬上**讀才有意義。

把錯誤碼翻成文字的兩個函式：

| 函式 | 宣告 | 做什麼 |
|---|---|---|
| `strerror` | `char *strerror(int errnum);`（`<string.h>`） | 回傳錯誤碼對應的說明字串，例如 `strerror(2)` → `"No such file or directory"`；**不印**，要自己印 |
| `perror` | `void perror(const char *s);`（`<stdio.h>`） | 把 `s`、`": "`、`strerror(errno)`、換行**印到 `stderr`**；`s` 是 `NULL` 或空字串時只印說明字串 |

### 實驗：四種開檔結果

`openfail.c`（檔案：[`openfail.c`](../small-project/s1-08-wc-cat/examples/errno/openfail.c)）完整原始碼：

```c
#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "用法：%s 檔名\n", argv[0]);
        return 2;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        int saved = errno;                       /* 先存起來：之後呼叫的函式可能改掉 errno */
        printf("fopen 失敗：errno = %d\n", saved);
        printf("strerror(errno) = \"%s\"\n", strerror(saved));
        errno = saved;
        perror(argv[1]);                         /* 印到 stderr：「<參數>: <strerror 的字串>」 */
        return 1;
    }

    int c = getc(fp);
    if (c == EOF && ferror(fp))                  /* EOF 有兩種原因：讀完了，或出錯了 */
        perror("getc");
    else
        printf("第一個 byte 讀到了：%d\n", c);
    fclose(fp);
    return 0;
}
```

準備四種情況：不存在的檔案、沒有讀取權限的檔案（`chmod 000`，**用一般使用者跑**；root 不受權限限制，會讀得到）、一個目錄、一個正常檔案：

```sh
gcc -Wall openfail.c -o openfail
echo hi > ok.txt
echo secret > locked.txt && chmod 000 locked.txt
mkdir adir
```

在終端機上執行（輸出直接顯示在終端機）：

```text
$ ./openfail nofile.txt; echo "exit=$?"
fopen 失敗：errno = 2
strerror(errno) = "No such file or directory"
nofile.txt: No such file or directory
exit=1
$ ./openfail locked.txt; echo "exit=$?"
fopen 失敗：errno = 13
strerror(errno) = "Permission denied"
locked.txt: Permission denied
exit=1
$ ./openfail adir; echo "exit=$?"
getc: Is a directory
exit=0
$ ./openfail ok.txt; echo "exit=$?"
第一個 byte 讀到了：104
exit=0
$ ./openfail ''; echo "exit=$?"
fopen 失敗：errno = 2
strerror(errno) = "No such file or directory"
No such file or directory
exit=1
$ ./openfail; echo "exit=$?"
用法：./openfail 檔名
exit=2
```

逐個看：

- **`nofile.txt`**：`errno` ＝ 2，名字是 `ENOENT`（Error NO ENTry，沒有這個目錄項目）。`perror(argv[1])` 印出「`nofile.txt: No such file or directory`」——**把檔名放在前面**，使用者才知道是哪個檔案出錯；`wc`、`cat` 的錯誤訊息也是這個格式，只是前面再加程式名稱（`wc: nofile.txt: …`）。
- **`locked.txt`**：`errno` ＝ 13，`EACCES`（ACCESS denied）。檔案存在，但沒有讀取權限。
- **`adir`**：**`fopen` 成功了**——打開目錄來讀，kernel 允許；是第一次真的讀（`getc` 底下的 `read` 系統呼叫）才失敗，`errno` ＝ 21，`EISDIR`（Is a directory）。所以**錯誤不一定發生在開檔，讀的時候也要檢查**。這支程式在這裡印了訊息卻回傳 0，是範例偷懶，作業不能這樣。
- **`ok.txt`**：第一個 byte 是 `'h'` ＝ 104。
- **`''`（空字串）**：空的路徑一樣是 `ENOENT`；`perror` 的參數是空字串，所以只印說明，前面沒有「`: `」。
- **沒給參數**：程式自己檢查 `argc`，用法錯誤印到 `stderr`、回傳 2（命令列工具常用 2 表示「用法錯誤」，跟「執行失敗」的 1 分開）。

`errno` 的值是 kernel 給的。用 `strace` 看 `nofile.txt` 那次的系統呼叫（`openat` 是 `fopen` 底下真正開檔的系統呼叫，下一節再看）：

```text
$ strace ./countch nofile.txt n 2>&1 | grep -E 'nofile|write'
openat(AT_FDCWD, "nofile.txt", O_RDONLY) = -1 ENOENT (No such file or directory)
write(2, "nofile.txt: No such file or dire"..., 38) = 38
```

kernel 讓 `openat` 回傳 −1 並帶回 `ENOENT`；glibc 把 `ENOENT` 存進 `errno`、讓 `fopen` 回傳 `NULL`；`perror` 讀 `errno`，用 `write(2, …)` 寫到 fd 2，也就是 `stderr`。（`countch` 是[第六節](#六接起來countch-與用-strace-看它做了哪些系統呼叫)的範例，開檔失敗的處理跟 `openfail` 一樣。）

> 課後討論：[第十節第 6 章〈`perror` 為什麼有時寫到 fd 3：`dup(2)` 與 fd 2 的開檔模式〉](#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)

### 實驗：成功的呼叫不會把 `errno` 清成 0

`stale.c`（檔案：[`stale.c`](../small-project/s1-08-wc-cat/examples/errno/stale.c)，跟 `openfail` 放在同一個資料夾，用到同一個 `ok.txt`）完整原始碼：

```c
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

```text
$ gcc -Wall stale.c -o stale && ./stale
失敗之後：bad = (nil), errno = 2
成功之後：good = 0x612d78eab2a0, errno = 2 (No such file or directory)
先清 0 再成功：errno = 0
```

第二行是重點：`good` 明明開成功了，`errno` 卻還是 2——那是**上一次失敗留下來的**。如果寫成「`fopen` 之後看 `errno` 是不是 0 來判斷成功」，這裡就會誤判成失敗。所以：

- **先看回傳值**（`NULL`、`EOF`、−1）判斷有沒有失敗，失敗了才去讀 `errno`；
- 讀 `errno` 要**緊接在**失敗的呼叫後面。中間呼叫的任何函式（包括 `printf`）都可能在內部失敗又成功、改掉 `errno`。`openfail.c` 先把 `errno` 存進 `saved`、印完再放回去給 `perror` 用，就是這個原因；只呼叫一次 `perror` 的話，直接緊接著呼叫就好。
- 少數函式只能靠 `errno` 判斷（回傳值沒有專門表示失敗的值），這時才要先 `errno = 0` 再呼叫——第三行示範的就是這個寫法。本課的函式都不需要。

### `EOF` 有兩種意思：讀完了，或出錯了

`getc` 回傳 `EOF` 時有兩種可能：**真的讀到檔案結尾**，或者**讀的時候出錯**（例如上面的目錄 `EISDIR`、磁碟讀取錯誤 `EIO`）。迴圈 `while ((c = getc(fp)) != EOF)` 兩種情況都會停，停下來之後要問 `FILE` 自己：

| 函式 | 宣告 | 回傳 |
|---|---|---|
| `ferror` | `int ferror(FILE *stream);` | 這個 `FILE` 發生過讀寫錯誤 → 非 0 |
| `feof` | `int feof(FILE *stream);` | 這個 `FILE` 讀到過檔案結尾 → 非 0 |
| `clearerr` | `void clearerr(FILE *stream);` | 把上面兩個記號都清掉 |

所以讀檔迴圈的標準寫法是：迴圈照常用 `!= EOF` 停，**停下來之後用 `ferror` 檢查**，是錯誤就回報、算失敗。`openfail.c` 的 `if (c == EOF && ferror(fp))` 就是這樣分辨出「目錄讀不了」和「空檔案」。

### 本課會遇到的錯誤碼

本機 glibc 定義了 **131 個**錯誤碼，下表只列本課（開檔、讀寫檔）會遇到的 9 個。全部 131 個可以用下面的 `errlist.c` 印出來，或看 `man 3 errno`。

| 錯誤碼 | 值 | `strerror` 的字串 | 什麼時候會遇到 |
|---|---|---|---|
| `ENOENT` | 2 | No such file or directory | 檔案或路徑中的某個目錄不存在、空字串路徑 |
| `EIO` | 5 | Input/output error | 硬體讀寫錯誤 |
| `EBADF` | 9 | Bad file descriptor | 對已經關掉的 fd 讀寫 |
| `EACCES` | 13 | Permission denied | 沒有讀取（或路徑上目錄的進入）權限 |
| `ENOTDIR` | 20 | Not a directory | 路徑中間有一段不是目錄，例如 `ok.txt/x` |
| `EISDIR` | 21 | Is a directory | 對目錄 `read` |
| `EMFILE` | 24 | Too many open files | 這個行程打開的檔案太多（忘了 `fclose` 會累積） |
| `ENOSPC` | 28 | No space left on device | 寫入時磁碟滿了 |
| `EPIPE` | 32 | Broken pipe | 寫到一個讀的那端已經關掉的管線（第 ② 站會遇到） |

`errlist.c`（檔案：[`errlist.c`](../small-project/s1-08-wc-cat/examples/errno/errlist.c)）完整原始碼：

```c
#define _GNU_SOURCE            /* strerrorname_np 是 GNU 擴充 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (int e = 1; e < 200; e++) {
        const char *name = strerrorname_np(e);
        if (name != NULL)
            printf("%3d  %-16s %s\n", e, name, strerror(e));
    }
    return 0;
}
```

```text
$ gcc -Wall errlist.c -o errlist && ./errlist | wc -l
131
$ ./errlist | head -5
  1  EPERM            Operation not permitted
  2  ENOENT           No such file or directory
  3  ESRCH            No such process
  4  EINTR            Interrupted system call
  5  EIO              Input/output error
```

（`strerrorname_np` 回傳錯誤碼的**名字**，`np` 是 non-portable，只有 glibc 有；`#define _GNU_SOURCE` 要寫在所有 `#include` 前面才能用 GNU 擴充。）

---

## 五、`stdout` 與 `stderr`，以及結束狀態

### 結果寫 `stdout`，錯誤寫 `stderr`

`perror` 固定寫到 `stderr`；自己印錯誤訊息時用 `fprintf(stderr, ...)`（`fprintf` 跟 `printf` 一樣，只是第一個參數指定寫到哪個 `FILE`）。分開的理由是**使用者重新導向時，兩者會被分到不同地方**：

```text
$ ./openfail nofile.txt > out.txt 2> err.txt
$ cat out.txt
fopen 失敗：errno = 2
strerror(errno) = "No such file or directory"
$ cat err.txt
nofile.txt: No such file or directory
$ ./openfail nofile.txt 2>/dev/null; echo "exit=$?"
fopen 失敗：errno = 2
strerror(errno) = "No such file or directory"
exit=1
```

- `> out.txt` 只導 fd 1（`stdout`），`2> err.txt` 導 fd 2（`stderr`）。語法逐字拆解見 [輸出重新導向與dev-null](../linux/輸出重新導向與dev-null.md#三重新導向語法逐字拆解)。
- 想像 `mywc *.txt > report.txt`：如果錯誤訊息也寫 `stdout`，`report.txt` 裡就會混進「`nofile.txt: No such file or directory`」，下一個讀 `report.txt` 的程式會把它當成資料；使用者自己反而在終端機上看不到出錯。錯誤寫 `stderr`，報告乾淨、錯誤照樣顯示在終端機上。

### 輸出順序為什麼會變：`stdout` 有緩衝、`stderr` 沒有

同一個 `./openfail nofile.txt`，輸出接到管線時順序不一樣：

```text
$ ./openfail nofile.txt 2>&1 | cat
nofile.txt: No such file or directory
fopen 失敗：errno = 2
strerror(errno) = "No such file or directory"
```

`stderr` 那行跑到最前面了。原因是第 7 課課後討論學過的緩衝（[第 7 課第九節第 14 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#14-fflushstdout-是什麼printf-先寫進緩衝區)）：`stdout` 接到管線時是**全緩衝**，兩行 `printf` 先存在緩衝區，`return` 時才寫出去；`stderr` **不緩衝**，`perror` 馬上寫。接到終端機時 `stdout` 是行緩衝，每遇到 `\n` 就寫，所以看到的是程式裡的順序。
這不影響正確性（各自的內容都對），只是提醒：**不要靠兩個資料流的相對順序**，作業比對輸出時要分開比。

### 結束狀態：`return` 的值

`main` 回傳的數字就是結束狀態，shell 用 `$?` 看得到（[分號與結束狀態〈程式自己決定〉](../linux/分號與結束狀態-命令串接與錢字號問號.md#程式自己決定return-或-exit-的值)）。命令列工具的慣例：

| 結束狀態 | 意思 | 例子 |
|---|---|---|
| 0 | 全部成功 | `wc one.txt` |
| 1 | 執行時有失敗（但可能已經處理了一部分） | `wc one.txt nofile.txt`：印了 `one.txt` 的結果，結束狀態仍是 1 |
| 2 | 用法錯誤（參數不對），通常什麼都沒做 | `openfail` 沒給檔名；`ls --bogus`、`grep --bogus x` 都回傳 2 |

「用法錯誤回 2」只是慣例，不是每個工具都遵守：本機 `wc --bogus`、`cat --bogus` 印出 `unrecognized option` 後回傳的是 **1**（GNU coreutils 的 `wc`、`cat` 不分「用法錯誤」和「執行失敗」）。所以判斷別人的工具時要看它的 man page 的 EXIT STATUS 一節；自己寫的工具則照自己的規格（作業的規格寫在題目裡）。

`<stdlib.h>` 另外定義了 `EXIT_SUCCESS`（0）和 `EXIT_FAILURE`（1），寫 `return EXIT_FAILURE;` 跟 `return 1;` 在 Linux 上一樣。在 `main` 以外的函式裡要直接結束程式，用 `exit(1)`——它跟 `main` 裡的 `return 1` 一樣會先把緩衝區寫出去。

**為什麼 `wc`、`cat` 遇到一個壞檔案不馬上停**：使用者打 `wc *.txt`，其中一個檔案沒有權限，他要的還是其他檔案的結果。所以這些工具的做法是：**每個檔案各自處理，壞的印錯誤到 `stderr`、記下「有失敗過」，繼續下一個；全部做完，有失敗過就回傳 1**。腳本用 `if wc ... ; then` 判斷時，才知道結果不完整。第七節的實測會看到 `wc` 和 `cat` 都是這樣。

---

## 六、接起來：`countch` 與用 `strace` 看它做了哪些系統呼叫

把前三節組合成一支完整的小工具：數一個檔案裡某個字元出現幾次。它**只處理一個檔案、一個字元**，作業的 `mywc`、`mycat` 要處理多個檔案、標準輸入、總計，比它多很多。

`countch.c`（檔案：[`countch.c`](../small-project/s1-08-wc-cat/examples/countch/countch.c)）完整原始碼：

```c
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

幾個細節：

- `argv[2][0] == '\0' || argv[2][1] != '\0'`：第二個參數要**剛好一個字元**——第 0 個不是結尾（不是空字串）、第 1 個是結尾。
- `(unsigned char)argv[2][0]`：`getc` 回傳的是 0～255，`argv` 的 `char` 卻是有號的；要比較就先把它轉成同一個範圍，不然搜中文的 byte（≥ 0x80）會變成負數，永遠比不到。
- 讀完先檢查 `ferror`，再 `fclose`；錯誤路徑也要 `fclose`。

```text
$ gcc -Wall countch.c -o countch
$ printf 'banana\nbandana\n' > fruit.txt
$ ./countch fruit.txt a; echo "exit=$?"
6 fruit.txt
exit=0
$ ./countch nofile.txt a; echo "exit=$?"
nofile.txt: No such file or directory
exit=1
$ ./countch fruit.txt ab; echo "exit=$?"
用法：./countch 檔名 單一字元
exit=2
$ ./countch adir a; echo "exit=$?"
adir: Is a directory
exit=1
```

（`adir` 是上一節建的目錄；這次 `fopen` 成功、`getc` 失敗，靠 `ferror` 抓到，回傳 1。）

### 用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫

`strace -o tr.txt` 把追蹤結果寫進檔案（不跟程式的輸出混在一起），再挑出跟這個檔案有關的那幾行（前面還有幾十行是 `ld.so` 載入 `libc.so.6`，見[第 1 課第六節〈執行：從 `execve` 到 `write`〉](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#六執行從-execve-到-write)的 `strace ./hello` 輸出 ②～⑤，這裡略過）：

```text
$ strace -o tr.txt ./countch fruit.txt n
4 fruit.txt
$ sed -n '1p;33,41p' tr.txt
execve("./countch", ["./countch", "fruit.txt", "n"], 0x7fff17e93a30 /* 91 vars */) = 0
openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
fstat(3, {st_mode=S_IFREG|0664, st_size=15, ...}) = 0
read(3, "banana\nbandana\n", 4096)      = 15
read(3, "", 4096)                       = 0
close(3)                                = 0
fstat(1, {st_mode=S_IFREG|0664, st_size=0, ...}) = 0
write(1, "4 fruit.txt\n", 12)           = 12
exit_group(0)                           = ?
+++ exited with 0 +++
```

| C 這邊 | 系統呼叫 | 說明 |
|---|---|---|
| shell 執行程式 | `execve(..., ["./countch", "fruit.txt", "n"], ...)` | 第二節講的 `argv` 陣列 |
| `fopen(argv[1], "r")` | `openat(..., "fruit.txt", O_RDONLY) = 3` | kernel 回傳 **fd 3**（0、1、2 已經被 `stdin`、`stdout`、`stderr` 用掉）；`"r"` 變成 `O_RDONLY` |
| 第一次 `getc` | `fstat(3, ...)`、`read(3, ..., 4096) = 15` | stdio 先問檔案資訊來決定緩衝區大小，然後**一次讀 4096 byte** 進緩衝區；這個檔案只有 15 byte，全部讀進來 |
| 之後 14 次 `getc` | （沒有系統呼叫） | 直接從緩衝區拿，不進 kernel |
| 第 16 次 `getc` | `read(3, ..., 4096) = 0` | 緩衝區用完再讀，`read` 回傳 **0 表示檔案結尾** → `getc` 回傳 `EOF` |
| `fclose(fp)` | `close(3)` | |
| `printf` → `return 0` | `fstat(1, ...)`、`write(1, "4 fruit.txt\n", 12)` | 第一次寫 `stdout` 時 stdio 先 `fstat(1)` 看它接到什麼；這次實測是在不是終端機的環境跑（`S_IFREG`：一般檔案），所以是全緩衝、`return` 時才寫出去。在終端機上跑會看到 `S_IFCHR`（字元裝置），行緩衝，遇到 `\n` 就寫 |

（`n` 在 `banana` 裡 2 個、`bandana` 裡 2 個，所以是 4。）

> 課後討論：[第十節第 1 章〈`strace` 輸出逐行讀：格式、7 個系統呼叫的參數、`ld.so` 那 30 行〉](#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)、[第十節第 3 章〈系統呼叫是 kernel 的介面：C 的包裝函式、`syscall` 指令、其他語言也一樣〉](#3-系統呼叫是-kernel-的介面c-的包裝函式syscall-指令其他語言也一樣)

圖：`countch` 讀檔時誰呼叫誰（位址、大小對應上面的 `strace` 輸出）：

```mermaid
sequenceDiagram
    autonumber
    participant M as countch 的 main
    participant S as glibc stdio（FILE 與緩衝區）
    participant K as kernel
    M->>S: fopen("fruit.txt", "r")
    S->>K: openat("fruit.txt", O_RDONLY)
    K-->>S: fd 3
    M->>S: getc(fp)，第 1 次
    S->>K: read(3, 緩衝區, 4096)
    K-->>S: 15 byte
    S-->>M: 'b'
    M->>S: getc(fp)，第 2～15 次
    S-->>M: 直接從緩衝區拿，不進 kernel
    M->>S: getc(fp)，第 16 次
    S->>K: read(3, 緩衝區, 4096)
    K-->>S: 0（檔案結尾）
    S-->>M: EOF
```

圖要看的重點：`getc` 是「一次一個 byte」的**介面**，但底下的系統呼叫是「一次一大塊」。所以作業用 `getc` 一個一個讀，速度不會因為呼叫次數多而慢到哪去。讀一個 10000 byte 的檔案，`read` 只會被呼叫 4 次（4096 ＋ 4096 ＋ 1808 ＋ 0）：

```text
$ head -c 10000 /dev/zero > big.bin
$ strace -e trace=read ./countch big.bin x 2>&1 | grep -v ELF
read(3, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"..., 4096) = 4096
read(3, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"..., 4096) = 4096
read(3, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"..., 4096) = 1808
read(3, "", 4096)                       = 0
0 big.bin
+++ exited with 0 +++
```

（`grep -v ELF` 去掉 `ld.so` 讀 `libc.so.6` 檔頭的那一行。）緩衝區該多大、不經過 stdio 直接用 `read`／`write` 會怎樣，是第 ⑤ 站（檔案與 I/O）的主題；這一課只要知道 `getc` 底下有緩衝區、`read` 回傳 0 就是檔案結尾。

---

## 七、`wc` 與 `cat` 的精確行為：作業的規格

作業要寫出跟 GNU `wc`、`cat` 行為一致的簡化版。這一節用實測把「一致」講清楚。

**這一節的定位：作業的規格書，不用背。** 第二～六節教的是[第一節](#一本課在做什麼一支命令列工具的四個介面)那四個介面的**機制**；這一節把它們套到兩支真的工具上，記下 `wc`、`cat` 在每個介面上**具體**怎麼做——哪些情況算一行、什麼算一個字、錯誤印什麼格式、壞檔案要不要繼續、結束狀態是幾。這些細節靠直覺猜不到（例如最後沒有 `\n` 的那行不算一行），作業 README 每題的「規格」都連到這裡，作業 2-1、3-1 要你逐行比對的標準也是這裡。讀法：先看過一遍，知道有哪些邊界情況；寫 `mywc`、`mycat` 時再回來逐條對照。節末 `wc`、`cat` 的全部選項是查詢用的，作業只用到其中幾個。

這一節的做法本身也是寫「相容工具」的標準流程：用 `printf` 造出邊界情況的測試檔、用 `od` 確認檔案裡的 byte、拿參考實作（GNU `wc`）實際跑、把結果記成規格——規格是量出來的，不是憑印象寫的。第 ① 站第 9 課用 Rust 重寫 `wc` 時，照的也是這一份。

測試檔都用 `printf` 建，每行後面的 `#` 註解說明這個檔案要測什麼：

```text
$ printf 'hello world\n' > one.txt                          # 一行字、結尾有換行
$ printf 'no newline at end' > nonl.txt                     # 一行字、結尾沒有換行
$ printf '  lots   of\t\tspace  \n\n\nend\n' > spaces.txt     # 多餘的空白、tab、空行
$ : > empty.txt                                             # 0 byte 的空檔案
```

（`: > empty.txt`：`:` 是什麼都不做的命令，`>` 把檔案截成 0 byte。）

用 `od -c` 確認 `spaces.txt` 裡實際有哪些 byte（`\n` 是換行、`\t` 是 tab）：

```text
$ od -c spaces.txt
0000000           l   o   t   s               o   f  \t  \t   s   p   a
0000020   c   e          \n  \n  \n   e   n   d  \n
0000033
```

- 共 27 byte（最後一行的位移 `0000033` 是八進位 27）；第二行連續 3 個 `\n`：`space  ` 那行的結尾，加上兩個空行。

> 課後討論：[第十節第 2 章〈`od`：把檔案的每個 byte 印出來〉](#2-od把檔案的每個-byte-印出來)

### `wc` 數的三個數字

**`one.txt`：一般的一行**

```text
$ wc one.txt
 1  2 12 one.txt
```

- 1 行（1 個 `\n`）、2 個字（`hello`、`world`）、12 byte（11 個字元加 `\n`）。

**`nonl.txt`：最後沒有換行**

```text
$ wc nonl.txt
 0  4 17 nonl.txt
```

- **0 行**：行數數的是 `\n`，這個檔案一個都沒有；4 個字；17 byte。

> 課後討論：[第十節第 4 章〈數行的規則：最後一行沒有換行時要多判斷什麼〉](#4-數行的規則最後一行沒有換行時要多判斷什麼)

**`spaces.txt`：多餘的空白與空行**

```text
$ wc spaces.txt
 4  4 27 spaces.txt
```

- 4 行：4 個 `\n`，兩個空行也算；4 個字（`lots`、`of`、`space`、`end`），多餘的空白不影響；27 byte。

**`empty.txt`：空檔案**

```text
$ wc empty.txt
0 0 0 empty.txt
```

- 三欄都是 0。欄寬變成 1，因為 GNU `wc` 照「總 byte 數有幾位數」決定欄寬（見下面〈多個檔案、標準輸入、錯誤〉的 ⑥）。

整理成定義——三欄依序是**行數、字數、byte 數**，最後是檔名：

| 欄 | `wc --help` 的定義 | 精確地說 | 例子 |
|---|---|---|---|
| 行數（`-l`） | print the **newline** counts | 數 **`\n` 這個 byte 出現幾次**，不是「有幾行字」 | `nonl.txt` 有一行字但沒有 `\n` → **0**；`spaces.txt` 有 4 個 `\n`（中間兩個空行也算）→ 4 |
| 字數（`-w`） | a word is a non-zero-length sequence of **printable** characters delimited by white space | 被空白隔開的一段、**裡面至少有一個可印字元**，算一個字；空白連續好幾個也只是分隔。不可印又不是空白的 byte（控制字元、0x7f 以上）**不算字、也不切字**，細節見下面〈第三種 byte〉 | `spaces.txt`：`lots`、`of`、`space`、`end` → 4；開頭、中間、結尾多餘的空白不影響 |
| byte 數（`-c`） | print the byte counts | 檔案總共幾個 byte，`\n` 也算 | `one.txt`：`hello world` 11 個＋`\n` ＝ 12 |

「空白」是哪些 byte：C 的 `<ctype.h>` 有 `isspace(int c)`，在預設的 C 語系下，它對下面 6 個值回傳非 0。`spaces.c`（檔案：[`spaces.c`](../small-project/s1-08-wc-cat/examples/ctype/spaces.c)）完整原始碼：

```c
#include <ctype.h>
#include <stdio.h>

int main(void)
{
    for (int c = 0; c <= 255; c++)          /* isspace 只能吃 0～255 或 EOF */
        if (isspace(c))
            printf("%3d  0x%02x\n", c, c);
    return 0;
}
```

```text
$ gcc -Wall spaces.c -o spaces && ./spaces
  9  0x09
 10  0x0a
 11  0x0b
 12  0x0c
 13  0x0d
 32  0x20
```

依序是 `\t`（tab）、`\n`（換行）、`\v`（垂直 tab）、`\f`（換頁）、`\r`（歸位）、空格。`isspace` 的參數**只能是 0～255 或 `EOF`**，傳負數是未定義行為——所以傳 `getc` 的回傳值（`int`，0～255）沒問題，傳有號的 `char` 就可能出事，理由同第三節。

`wc` 跟 `isspace` 的判斷一致，`\v`、`\f`、`\r` 也會切字：

```text
$ printf 'a\vb\fc\rd\n' | wc -w     # 用 \v、\f、\r 把 a、b、c、d 隔開
4
```

- 4 個字：`\v`、`\f`、`\r` 都算空白，都會切字。

#### 第三種 byte：不是空白、也不可印

`wc --help` 說的是「**可印**字元（printable characters）組成的一段」。C 語系下每個 byte 可以分成三類，`<ctype.h>` 的 `isprint(int c)` 判斷可不可印（參數規定跟 `isspace` 一樣：0～255 或 `EOF`）。`classes.c`（檔案：[`classes.c`](../small-project/s1-08-wc-cat/examples/ctype/classes.c)）把 0～255 分類、印出每一類的範圍：

```c
#include <ctype.h>
#include <stdio.h>

/* 把 0～255 分成三類：空白、可印（不含空白）、其他；印出每一類的範圍 */
int main(void)
{
    const char *name[] = { "空白（isspace）", "可印、不是空白（isprint 且非 isspace）", "其他（兩者都不是）" };
    int prev = -1, start = 0;

    for (int c = 0; c <= 256; c++) {
        int kind = -1;
        if (c <= 255)
            kind = isspace(c) ? 0 : isprint(c) ? 1 : 2;
        if (kind != prev) {
            if (prev != -1)
                printf("0x%02x～0x%02x  %s\n", start, c - 1, name[prev]);
            prev = kind;
            start = c;
        }
    }
    return 0;
}
```

```text
$ gcc -Wall -Wextra classes.c -o classes && ./classes
0x00～0x08  其他（兩者都不是）
0x09～0x0d  空白（isspace）
0x0e～0x1f  其他（兩者都不是）
0x20～0x20  空白（isspace）
0x21～0x7e  可印、不是空白（isprint 且非 isspace）
0x7f～0xff  其他（兩者都不是）
```

注意空格 0x20 **同時**是 `isspace` 和 `isprint`（空格印得出來，只是看不見），所以分類時要**先判斷 `isspace`**。

「其他」那一類（控制字元 0x00～0x08、0x0e～0x1f，以及 0x7f～0xff，包含 UTF-8 中文的每一個 byte）在 `wc` 裡的行為，用 `LC_ALL=C` 實測（`printf` 的 `\x01` 寫出值是 1 的 byte）：

| 輸入 | `LC_ALL=C wc -w` | 讀法 |
|---|---|---|
| `\x01\n` | 0 | 只有「其他」byte，沒有可印字元 → 不算字 |
| `\xff\n` | 0 | 同上 |
| `\x01a\n` | 1 | `a` 開始一個字 |
| `a\x01b\n` | 1 | `\x01` **不切字**：`a`、`\x01`、`b` 是同一個字 |
| `a\x01 b\n` | 2 | 切字的是空格，不是 `\x01` |
| `\xff a\n` | 1 | `\xff` 不算字，`a` 算一個 |
| `a\xffb\n` | 1 | 同 `a\x01b` |
| `\x01\x02 a\n` | 1 | 前兩個 byte 不算字 |

所以 `wc` 判斷字數，可以想成每個 byte 依類別做一件事：**空白** → 「現在不在字裡」；**可印** → 如果現在不在字裡，字數加 1、變成「在字裡」；**其他** → 什麼都不改。
所以內容全是 0x80 以上 byte 的時候，C 語系下一個字都數不到。下面的輸入前 6 個 byte 是「中文」兩個字的 UTF-8，接一個空格，再接 `\xff\xfe`（不是合法的 UTF-8）：

**C 語系：0 個字**

```text
$ printf '\xe4\xb8\xad\xe6\x96\x87 \xff\xfe\n' | LC_ALL=C wc -w
0
```

- 8 個非空白的 byte 都 ≥ 0x80，全是「其他」類，沒有一個可印字元 → 不算字。

**UTF-8 語系（本機預設）：1 個字**

```text
$ printf '\xe4\xb8\xad\xe6\x96\x87 \xff\xfe\n' | wc -w
1
```

- `wc` 先把 3 個 byte 合成一個字元再判斷：「中」「文」是可印字元 → 1 個字；`\xff\xfe` 合不成合法字元，不算。

同一份輸入、只換語系，字數就不同——這就是下一段的語系問題。

**語系（locale）的例外**：`wc` 會照目前的語系判斷，本機是 `LANG=en_US.UTF-8`。UTF-8 的「不換行空格」（U+00A0，byte 是 `c2 a0`）在 UTF-8 語系下算空白，在 C 語系下不算：

**UTF-8 語系：2 個字**

```text
$ printf 'a\xc2\xa0b\n' | wc -w
2
```

- `c2 a0` 合成 U+00A0（不換行空格），算空白 → 切成 `a`、`b` 兩個字。

**C 語系：1 個字**

```text
$ printf 'a\xc2\xa0b\n' | LC_ALL=C wc -w
1
```

- `c2`、`a0` 各自是「其他」類的 byte，不切字 → `a`…`b` 是同一個字。

C 程式沒呼叫 `setlocale` 時固定是 C 語系，所以作業的 `mywc` 會跟 **`LC_ALL=C wc`** 一致。同樣的理由，`wc -m`（字元數）在 UTF-8 下把一個中文字算 1 個、C 語系下等於 byte 數；作業不用做 `-m`。

### 多個檔案、標準輸入、錯誤

**① 兩個以上的檔案：最後多一行 `total`**

```text
$ wc one.txt nonl.txt spaces.txt; echo "exit=$?"     # 三個檔案都正常
 1  2 12 one.txt
 0  4 17 nonl.txt
 4  4 27 spaces.txt
 5 10 56 total
exit=0
```

- 每個檔案一行：行數、字數、byte 數、檔名。
- 最後一行 `total` 是三欄各自加總（1＋0＋4＝5、2＋4＋4＝10、12＋17＋27＝56）。只有一個檔案時不印 `total`。

**② 中間有壞檔案：印錯誤、繼續、最後回傳 1**

```text
$ wc one.txt nofile.txt nonl.txt; echo "exit=$?"     # nofile.txt 不存在
 1  2 12 one.txt
wc: nofile.txt: No such file or directory
 0  4 17 nonl.txt
 1  6 29 total
exit=1
```

- 第 2 行是錯誤訊息，印到 `stderr`，格式「`wc: <檔名>: <strerror>`」（第四節 `perror` 的格式）。
- `wc` 沒有停，**繼續處理** `nonl.txt`。
- `total` 不含壞檔案（1＋0＝1、2＋4＝6、12＋17＝29）；有檔案失敗，結束狀態是 **1**。

**③ 沒有參數：讀 `stdin`，不印檔名**

```text
$ printf 'a b\nc\n' | wc     # 資料從管線進來
      2       3       6
```

- 沒有檔名欄：資料不是從檔案來的。
- 欄寬是 7，見 ⑥。

**④ 參數是 `-`：也讀 `stdin`，檔名印成 `-`**

```text
$ printf 'a b\nc\n' | wc - one.txt     # - 和一般檔案混用
      2       3       6 -
      1       2      12 one.txt
      3       5      18 total
```

- `-` 那一行是 `stdin` 的結果，檔名欄印成 `-`。
- 兩個參數 → 有 `total`。

**⑤ 參數是目錄：讀的時候 `EISDIR`**

```text
$ wc /tmp; echo "exit=$?"     # /tmp 是目錄
wc: /tmp: Is a directory
      0       0       0 /tmp
exit=1
```

- `fopen` 開得起來，讀的時候才失敗（`EISDIR`），錯誤印到 `stderr`、結束狀態 1。
- GNU `wc` 還是印了一行 0——這是它的細節，作業不要求印那行 0。

**⑥ 欄寬為什麼有時是 2、有時是 7**：比較 ① 與 ③。GNU `wc` 讀檔案時先用 `fstat` 拿檔案大小，用「總 byte 數有幾位數」決定欄寬——① 的總數 56 是兩位數，所以寬 2；讀 `stdin`（③、④）或參數不是一般檔案（⑤ 的目錄）時，拿不到可用的大小，固定寬 7。作業**一律用寬 7**（`printf("%7ld %7ld %7ld %s\n", ...)`），比對時只比數字。

### `cat`：依序把每個檔案的 byte 原樣寫到 `stdout`

**① 依序原樣輸出**

```text
$ cat one.txt nonl.txt one.txt     # 中間的 nonl.txt 結尾沒有換行
hello world
no newline at endhello world
```

- `cat` 不加、不改任何 byte。
- `nonl.txt` 沒有 `\n`，所以下一個檔案的 `hello world` 直接接在同一行。

**② 中間有壞檔案：印錯誤、繼續、最後回傳 1**

```text
$ cat one.txt nofile.txt one.txt; echo "exit=$?"     # nofile.txt 不存在
hello world
cat: nofile.txt: No such file or directory
hello world
exit=1
```

- 錯誤處理跟 `wc` 同一套：錯誤印到 `stderr`（格式「`cat: <檔名>: <strerror>`」）、繼續印下一個檔案、結束狀態 1。

**③ `-` 讀 `stdin`，可以放在中間**

```text
$ printf 'from stdin\n' | cat one.txt - one.txt     # - 夾在兩個檔案中間
hello world
from stdin
hello world
```

- 照參數順序：先 `one.txt`、再 `stdin`、再 `one.txt`（`cat --help` 的 Examples 就是這個）。沒有參數時也讀 `stdin`。

**④ 參數是目錄**

```text
$ cat /tmp; echo "exit=$?"     # /tmp 是目錄
cat: /tmp: Is a directory
exit=1
```

- 印錯誤、結束狀態 1；跟 `wc` 不同，`cat` 沒有多印任何東西。

**緩衝區大小**：`cat` 底下一次 `read` 131072 byte（`strace -o tr.txt cat one.txt nonl.txt` 可以看到 `read(3, "hello world\n", 131072) = 12`），比 stdio 的 4096 大——GNU `cat` 不用 stdio，自己管緩衝區。作業用 `getc`／`putc` 就好，結果一樣。

另外 GNU `cat` 會擋一件事：

```text
$ cp one.txt self.txt; cat self.txt >> self.txt; echo "exit=$?"     # 把檔案附加到自己後面
cat: self.txt: input file is output file
exit=1
```

輸入和輸出是同一個檔案、又是附加（`>>`）時，`cat` 讀到的永遠是自己剛寫進去的東西，會一直讀不到結尾；GNU `cat` 先比對兩邊是不是同一個檔案，是就拒絕。作業**不要求**做這個檢查，也**不要**用自己的 `mycat` 試 `>>` 同一個檔案（會一直寫到磁碟滿）。

### `wc` 的全部選項

`wc --help`（coreutils 9.4）一共 **9 個**選項（長短兩種寫法算一個），全部列出：

| 選項 | 做什麼 |
|---|---|
| `-c`, `--bytes` | 只印 byte 數 |
| `-m`, `--chars` | 只印字元數（照語系，UTF-8 下一個中文字算 1） |
| `-l`, `--lines` | 只印換行數 |
| `-w`, `--words` | 只印字數 |
| `-L`, `--max-line-length` | 印最長那一行的**顯示寬度** |
| `--files0-from=F` | 從檔案 `F` 讀要處理的檔名清單（檔名之間用 `\0` 分隔，不是換行，所以檔名裡有空白、換行也不怕）；`F` 是 `-` 就從 `stdin` 讀清單 |
| `--total=WHEN` | 什麼時候印 `total` 那行：`auto`（預設，兩個以上的檔案才印）、`always`、`only`（只印 total）、`never` |
| `--help` | 印說明 |
| `--version` | 印版本 |

**選項的順序不影響輸出的順序**：不管怎麼寫，欄位固定照「行、字、字元、byte、最長行」排。只給部分選項就只印那幾欄：

**`-l`：只印行數**

```text
$ wc -l one.txt
1 one.txt
```

- 只有一欄。

**`-w -l`：兩個選項**

```text
$ wc -w -l one.txt
 1  2 one.txt
```

- 寫的是「先字、後行」，印出來還是「行、字」：欄位順序固定。

**`-lc`：合併寫**

```text
$ wc -lc one.txt
 1 12 one.txt
```

- `-lc` 就是 `-l -c`：單一字母的選項可以合在一起寫。

**`< one.txt`：從 `stdin` 讀**

```text
$ wc -c < one.txt
12
```

- 資料從 `stdin` 來，沒有檔名欄。

> 課後討論：[第十節第 5 章〈檔名以 `-` 開頭：`./-l`、`< -l` 與選項結束記號 `--`〉](#5-檔名以---開頭-l--l-與選項結束記號---)

### `cat` 的全部選項

`cat --help`（coreutils 9.4）一共 **12 個**選項（長短兩種寫法算一個），全部列出：

| 選項 | 做什麼 |
|---|---|
| `-A`, `--show-all` | 等於 `-vET` |
| `-b`, `--number-nonblank` | 只替非空的行編號；跟 `-n` 一起給時以 `-b` 為準 |
| `-e` | 等於 `-vE` |
| `-E`, `--show-ends` | 在每行結尾（`\n` 前面）印 `$` |
| `-n`, `--number` | 替所有輸出的行編號 |
| `-s`, `--squeeze-blank` | 連續好幾個空行壓成一個 |
| `-t` | 等於 `-vT` |
| `-T`, `--show-tabs` | tab 印成 `^I` |
| `-u` | 被忽略（POSIX 要求的「不緩衝」選項，GNU `cat` 本來就不用 stdio 緩衝） |
| `-v`, `--show-nonprinting` | 不可見的字元用 `^` 和 `M-` 表示（換行和 tab 除外） |
| `--help` | 印說明 |
| `--version` | 印版本 |

用同一個檔案試每個選項（內容：`a`、tab、`b`、換行，三個空行，`c`、byte `0x01`、byte `0xe4`、換行），先建檔：

```text
$ printf 'a\tb\n\n\n\nc\x01\xe4\n' > opt.txt     # a、tab、b；三個空行；c、0x01、0xe4
```

**`-n`：每一行編號**

```text
$ cat -n opt.txt
     1	a	b
     2	
     3	
     4	
     5	c�
```

- 空行也編號；編號後面接一個 tab。
- `c` 後面的 `�`：`0x01` 印出來看不見，`0xe4` 單獨一個不是合法的 UTF-8，終端機畫成 `�`。

**`-b`：只替非空的行編號**

```text
$ cat -b opt.txt
     1	a	b



     2	c�
```

- 三個空行沒有編號，`c` 那行是第 2 行。

**`-s`：連續空行壓成一個**

```text
$ cat -s opt.txt
a	b

c�
```

- 三個空行只剩一個。

**`-E`：行尾印 `$`**

```text
$ cat -E opt.txt
a	b$
$
$
$
c�$
```

- 每個 `\n` 前面印 `$`，空行變成單獨一個 `$`，行尾有沒有空白也看得出來。

**`-T`：tab 印成 `^I`**

```text
$ cat -T opt.txt
a^Ib



c�
```

- `a` 和 `b` 中間的 tab 變成 `^I`。

**`-v`：看得見不可見的字元**

```text
$ cat -v opt.txt
a	b



c^AM-d
```

- `0x01` 印成 `^A`（Ctrl-A，`A` 是第 1 個字母）。
- `0xe4` 印成 `M-d`：`M-` 表示最高位元是 1，`0xe4 − 0x80 = 0x64` ＝ `'d'`。
- tab 和換行不受 `-v` 影響。

**`-A`：等於 `-vET`**

```text
$ cat -A opt.txt
a^Ib$
$
$
$
c^AM-d$
```

- 三個合起來：`^I`、`^A`、`M-d`、行尾的 `$` 都出現。

`-e`、`-t` 分別等於 `-vE`、`-vT`，`-u` 的輸出跟不加一樣，就不重貼。

作業的 `mycat` 不做任何選項，只做「依序原樣輸出」。

---

## 八、本課用到的函式、工具與完整清單在哪

### 本課用到的 C 函式

| 標頭檔 | 函式 | 在哪一節 |
|---|---|---|
| `<stdio.h>` | `getchar`、`getc`、`fgetc`、`putchar`、`putc`、`fputc`、`fopen`、`fclose`、`printf`、`fprintf`、`perror`、`ferror`、`feof`、`clearerr` | 第三、四、五節 |
| `<string.h>` | `strerror`、`strerrorname_np`（GNU） | 第四節 |
| `<errno.h>` | `errno`（變數）、`ENOENT` 等錯誤碼巨集 | 第四節 |
| `<ctype.h>` | `isspace`、`isprint` | 第七節 |
| `<stdlib.h>` | `exit`、`EXIT_SUCCESS`、`EXIT_FAILURE` | 第五節 |

### `<stdio.h>` 的完整清單在哪

`man 3 stdio` 的〈List of functions〉列了 stdio 的 **59 個**函式，本課用到其中 14 個（上表第一列）。這是**參考**，不用背；寫程式時需要某個功能再查：

| 類別 | 函式（`man 3 stdio` 列的全部 59 個，依用途分組） |
|---|---|
| 開關檔 | `fopen`、`fdopen`、`freopen`、`fclose`、`fmemopen`、`fopencookie`、`open_memstream`、`open_wmemstream`、`tmpfile` |
| 一次一個字元／字 | `fgetc`、`getc`、`getchar`、`getw`、`ungetc`、`fputc`、`putc`、`putchar`、`putw` |
| 一次一行 | `fgets`、`gets`（已從 C11 移除，絕對不要用：不知道緩衝區多大，會越界）、`fputs`、`puts` |
| 一次一塊 | `fread`、`fwrite` |
| 格式化輸出 | `printf`、`fprintf`、`sprintf`、`vprintf`、`vfprintf`、`vsprintf` |
| 格式化輸入 | `scanf`、`fscanf`、`sscanf`、`vscanf`、`vfscanf`、`vsscanf` |
| 狀態 | `feof`、`ferror`、`clearerr`、`fileno`（取出底下的 fd） |
| 錯誤訊息 | `perror`、`strerror`、`sys_errlist`、`sys_nerr`（後兩個是舊介面，glibc 已不提供） |
| 位置 | `fseek`、`ftell`、`rewind`、`fgetpos`、`fsetpos` |
| 緩衝 | `fflush`、`fpurge`、`setbuf`、`setbuffer`、`setlinebuf`、`setvbuf` |
| 檔名與暫存檔 | `remove`、`mktemp`、`tempnam`、`tmpnam` |

每個函式的細節看 `man 3 <函式名>`（例如 `man 3 fopen`）；同一個 man page 常常講好幾個函式（`man 3 fgetc` 同時講 `fgetc`、`getc`、`getchar`、`ungetc`）。

### `fopen` 的模式

`man 3 fopen` 定義的 6 種基本模式，加上 glibc 的擴充字母，全部列出：

| 模式 | 做什麼 | 檔案不存在時 |
|---|---|---|
| `"r"` | 讀，從頭開始 | 失敗（`ENOENT`） |
| `"r+"` | 讀和寫，從頭開始 | 失敗 |
| `"w"` | 寫；檔案已存在就**截成 0 byte** | 建立 |
| `"w+"` | 讀和寫；已存在就截成 0 | 建立 |
| `"a"` | 附加：每次寫都寫到結尾 | 建立 |
| `"a+"` | 讀和附加；glibc 的讀取位置從頭開始（BSD、macOS 從結尾） | 建立 |
| 加 `b`（例如 `"rb"`） | 只為了跟 ISO C 相容，在 Linux 等 POSIX 系統上**沒有作用** | — |
| 加 `e`（glibc） | 用 `O_CLOEXEC` 開檔：執行別的程式（`execve`）時自動關掉這個 fd（第 ② 站） | — |
| 加 `x`（glibc） | 獨佔建立：檔案已存在就失敗（`EEXIST`） | — |
| 加 `m`（glibc） | 讀檔時嘗試用 `mmap` 取代 `read`（第 ③ 站） | — |
| 加 `c`（glibc） | 開檔與之後的讀寫不當作執行緒取消點（第 ④ 站） | — |
| 加 `,ccs=字元集` | 把資料流設成寬字元，讀寫時轉換字元集 | — |

### `strace`

本課用到的 `strace` 選項是 `-e trace=<系統呼叫>`（只追蹤指定的系統呼叫）與 `-o <檔案>`（追蹤結果寫進檔案，不跟程式的 `stderr` 混在一起）。`strace -h` 列了 **72 個**選項，這裡只用 2 個；完整見 `man strace` 或 `strace -h`。

### `wc`、`cat`

兩個工具的全部選項在第七節〈`wc` 的全部選項〉〈`cat` 的全部選項〉；完整文件 `info '(coreutils) wc invocation'`、`info '(coreutils) cat invocation'`。

---

## 九、動手作業

作業在 [`small-project/s1-08-wc-cat/`](../small-project/s1-08-wc-cat/README.md)：`hw1/` 寫 `mycat`、`hw2/` 寫 `mywc`、`hw3/` 替 `mywc` 加上 `-l`／`-w`／`-c` 選項。程式自己寫，題目附了測試指令與要貼的輸出。

## 十、課後討論

課堂中的追問與延伸討論集中在這一節，正文被問到的地方放一行連結指過來。

- [第 1 章](#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)：`strace` 輸出逐行讀：格式、7 個系統呼叫的參數、`ld.so` 那 30 行
- [第 2 章](#2-od把檔案的每個-byte-印出來)：`od`：把檔案的每個 byte 印出來
- [第 3 章](#3-系統呼叫是-kernel-的介面c-的包裝函式syscall-指令其他語言也一樣)：系統呼叫是 kernel 的介面：C 的包裝函式、`syscall` 指令、其他語言也一樣
- [第 4 章](#4-數行的規則最後一行沒有換行時要多判斷什麼)：數行的規則：最後一行沒有換行時要多判斷什麼
- [第 5 章](#5-檔名以---開頭-l--l-與選項結束記號---)：檔名以 `-` 開頭：`./-l`、`< -l` 與選項結束記號 `--`
- [第 6 章](#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)：`perror` 為什麼有時寫到 fd 3：`dup(2)` 與 fd 2 的開檔模式

### 1. `strace` 輸出逐行讀：格式、7 個系統呼叫的參數、`ld.so` 那 30 行

> 2026-11-04 課後提問：
> - 「請問系統呼叫會有課程講解嗎?未來?」
> - 「我比較在意的是系統呼叫裏面很多指令你都沒有解釋」
>
> 正文出處：[第六節〈用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫〉](#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)。正文的表只寫了「C 的哪個呼叫對到哪個系統呼叫」，沒解釋每個系統呼叫的參數與回傳值，也把 `ld.so` 那 30 幾行略過了。

**系統呼叫的課程安排**：「怎麼用」散在每一站——第 ② 站 `fork`／`execve`／`waitpid`／`pipe`、第 ③ 站 `mmap`／`brk`、第 ⑤ 站 `stat` 與系統呼叫的成本、第 ⑥ 站 `socket`（見[學習路線第二節〈主線：六站〉](../learning/Linux與系統程式的系統化學習路線.md#二主線六站)）；「系統呼叫本身怎麼運作」（`syscall` 指令、號碼放 `%rax`、核心回傳負數怎麼變成 `errno`）目前還沒排課。這一章只講**讀懂 `strace` 輸出**需要的部分。

#### 實驗：完整的 41 行

程式是正文第六節的 `countch.c`（完整原始碼在[第六節開頭](#六接起來countch-與用-strace-看它做了哪些系統呼叫)，檔案：[`countch.c`](../small-project/s1-08-wc-cat/examples/countch/countch.c)）。2026-11-04 重跑一次、這次不挑行（位址每次執行都不同，跟正文那次對不上是正常的）：

```text
$ gcc -Wall countch.c -o countch
$ printf 'banana\nbandana\n' > fruit.txt
$ strace -o tr.txt ./countch fruit.txt n
4 fruit.txt
$ cat -n tr.txt
     1	execve("./countch", ["./countch", "fruit.txt", "n"], 0x7ffe7e807870 /* 91 vars */) = 0
     2	brk(NULL)                               = 0x602395eeb000
     3	mmap(NULL, 8192, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0) = 0x76ab84eb5000
     4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
     5	openat(AT_FDCWD, "/etc/ld.so.cache", O_RDONLY|O_CLOEXEC) = 3
     6	fstat(3, {st_mode=S_IFREG|0644, st_size=104899, ...}) = 0
     7	mmap(NULL, 104899, PROT_READ, MAP_PRIVATE, 3, 0) = 0x76ab84e9b000
     8	close(3)                                = 0
     9	openat(AT_FDCWD, "/lib/x86_64-linux-gnu/libc.so.6", O_RDONLY|O_CLOEXEC) = 3
    10	read(3, "\177ELF\2\1\1\3\0\0\0\0\0\0\0\0\3\0>\0\1\0\0\0\220\243\2\0\0\0\0\0"..., 832) = 832
    11	pread64(3, "\6\0\0\0\4\0\0\0@\0\0\0\0\0\0\0@\0\0\0\0\0\0\0@\0\0\0\0\0\0\0"..., 784, 64) = 784
    12	fstat(3, {st_mode=S_IFREG|0755, st_size=2129424, ...}) = 0
    13	pread64(3, "\6\0\0\0\4\0\0\0@\0\0\0\0\0\0\0@\0\0\0\0\0\0\0@\0\0\0\0\0\0\0"..., 784, 64) = 784
    14	mmap(NULL, 2174352, PROT_READ, MAP_PRIVATE|MAP_DENYWRITE, 3, 0) = 0x76ab84c00000
    15	mmap(0x76ab84c28000, 1609728, PROT_READ|PROT_EXEC, MAP_PRIVATE|MAP_FIXED|MAP_DENYWRITE, 3, 0x28000) = 0x76ab84c28000
    16	mmap(0x76ab84db1000, 323584, PROT_READ, MAP_PRIVATE|MAP_FIXED|MAP_DENYWRITE, 3, 0x1b1000) = 0x76ab84db1000
    17	mmap(0x76ab84e00000, 24576, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_FIXED|MAP_DENYWRITE, 3, 0x1ff000) = 0x76ab84e00000
    18	mmap(0x76ab84e06000, 52624, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_FIXED|MAP_ANONYMOUS, -1, 0) = 0x76ab84e06000
    19	close(3)                                = 0
    20	mmap(NULL, 12288, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0) = 0x76ab84e98000
    21	arch_prctl(ARCH_SET_FS, 0x76ab84e98740) = 0
    22	set_tid_address(0x76ab84e98a10)         = 37705
    23	set_robust_list(0x76ab84e98a20, 24)     = 0
    24	rseq(0x76ab84e99060, 0x20, 0, 0x53053053) = 0
    25	mprotect(0x76ab84e00000, 16384, PROT_READ) = 0
    26	mprotect(0x6023762fc000, 4096, PROT_READ) = 0
    27	mprotect(0x76ab84ef5000, 8192, PROT_READ) = 0
    28	prlimit64(0, RLIMIT_STACK, NULL, {rlim_cur=8192*1024, rlim_max=RLIM64_INFINITY}) = 0
    29	munmap(0x76ab84e9b000, 104899)          = 0
    30	getrandom("\xb4\x53\xa4\x84\x5b\x09\xc0\xcf", 8, GRND_NONBLOCK) = 8
    31	brk(NULL)                               = 0x602395eeb000
    32	brk(0x602395f0c000)                     = 0x602395f0c000
    33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
    34	fstat(3, {st_mode=S_IFREG|0664, st_size=15, ...}) = 0
    35	read(3, "banana\nbandana\n", 4096)      = 15
    36	read(3, "", 4096)                       = 0
    37	close(3)                                = 0
    38	fstat(1, {st_mode=S_IFREG|0664, st_size=0, ...}) = 0
    39	write(1, "4 fruit.txt\n", 12)           = 12
    40	exit_group(0)                           = ?
    41	+++ exited with 0 +++
```

分三段：第 1 行是 shell 啟動程式；第 2～32 行是 `main` 開始前 `ld.so` 與 libc 的初始化；第 33～40 行才是 `countch` 自己（`fopen`、`getc`、`fclose`、`printf`、`return 0`）。

#### 一行的格式：`名稱(參數…) = 回傳值`

| 寫法 | 例子（行號） | 意思 |
|---|---|---|
| `= 數字` | `openat(…) = 3`（33） | 系統呼叫的回傳值；成功時的意義看是哪個呼叫（fd、byte 數、位址……） |
| `= -1 錯誤碼 (說明)` | `access(…) = -1 ENOENT (…)`（4） | 失敗：核心回傳錯誤，glibc 讓函式回傳 −1、把 `ENOENT` 存進 `errno`（正文[第四節〈錯誤回報的慣例〉](#錯誤回報的慣例回傳值說失敗了errno-說為什麼)） |
| `= ?` | `exit_group(0) = ?`（40） | 這個呼叫不會返回，沒有回傳值 |
| `"…"...` | `read(3, "\177ELF…"..., 832)`（10） | 字串只印前 32 byte，後面用 `...` 表示（`strace -s 數字` 改長度） |
| `{…}` | `fstat(3, {st_mode=…, st_size=15, ...})`（34） | 結構：`strace` 把核心填好的欄位挑幾個印出來，其餘用 `...` |
| `位址 /* 91 vars */` | `execve(…, 0x7ffe7e807870 /* 91 vars */)`（1） | 環境變數陣列，不展開，只說有 91 個 |
| `A\|B` | `O_RDONLY\|O_CLOEXEC`（5） | 旗標（flag）的位元 OR，`strace` 把數字翻回巨集名字 |
| `+++ exited with 0 +++` | （41） | **不是系統呼叫**，是 `strace` 自己報告行程結束、結束狀態 0 |

`read`、`fstat` 這種「核心把結果寫進你給的緩衝區」的參數，`strace` 印的是**呼叫完之後**緩衝區的內容（第 35 行的 `"banana\nbandana\n"` 是讀進來的資料，不是傳進去的）。

#### `countch` 自己用到的 7 個系統呼叫

原型照 `man 2 <名稱>`；括號裡的數字是 x86-64 的系統呼叫號碼（`/usr/include/x86_64-linux-gnu/asm/unistd_64.h` 的 `__NR_<名稱>`）。

| 系統呼叫（號碼） | 原型 | 參數逐個說明 | 回傳值 | 本例（行號） |
|---|---|---|---|---|
| `execve`（59） | `execve(pathname, argv, envp)` | 要執行的檔案路徑；新程式的 `argv` 陣列；環境變數陣列 | 成功**不返回**（行程換成新程式）；失敗回傳 −1 | 1：載入 `./countch`，`argv` 就是正文第二節講的陣列；`strace` 印的 `= 0` 是它記下的成功 |
| `openat`（257） | `openat(dirfd, pathname, flags, ...)` | 相對路徑從哪個目錄算（`AT_FDCWD`：目前工作目錄）；路徑；開檔方式旗標；旗標有 `O_CREAT`（可能建立新檔，例如 `fopen` 的 `"w"`）時才有第 4 個參數：新檔的權限 | 新的 fd；失敗 −1 | 33：`O_RDONLY`（只讀，就是 `fopen` 的 `"r"`）→ fd 3。glibc 的 `open()`、`fopen()` 底下都是 `openat`。第 5、9 行多了 `O_CLOEXEC`：之後 `execve` 別的程式時自動關掉這個 fd |
| `fstat`（5） | `fstat(fd, statbuf)` | 哪個 fd；核心把檔案資訊填進這個 `struct stat` | 0；失敗 −1 | 34：`st_mode=S_IFREG\|0664` ＝ 一般檔案、權限 `664`；`st_size=15` ＝ 15 byte。stdio 用結構裡的區塊大小（`stat -c %o fruit.txt` 實測 4096）決定緩衝區大小。38：`fstat(1)` 看 `stdout` 接到什麼（正文那段講的緩衝方式） |
| `read`（0） | `read(fd, buf, count)` | 從哪個 fd；讀到哪塊記憶體；**最多**讀幾 byte | 實際讀到的 byte 數；**0 ＝ 檔案結尾**；失敗 −1 | 35：要 4096、只有 15 → 回傳 15。36：再讀 → 0，`getc` 因此回傳 `EOF` |
| `close`（3） | `close(fd)` | 要釋放的 fd | 0；失敗 −1 | 37：`fclose` 底下。釋放後 3 這個號碼可以再被下一次 `openat` 拿到 |
| `write`（1） | `write(fd, buf, count)` | 寫到哪個 fd；資料在哪；寫幾 byte | 實際寫了幾 byte；失敗 −1 | 39：`printf` 的結果先在 stdio 緩衝區，`return` 時一次寫 12 byte 到 fd 1 |
| `exit_group`（231） | `exit_group(status)` | 結束狀態 | 不返回 | 40：`return 0` → libc 的 `exit(0)` → 結束整個行程（所有執行緒）；`$?` 就是這個 0 |

#### `ld.so` 與 libc 初始化的那 30 行

這段大多是後面幾站的主題，這裡每個只講它在這份輸出裡做什麼：

| 系統呼叫（行號） | 在這裡做什麼 | 正式在哪教 |
|---|---|---|
| `access("/etc/ld.so.preload", R_OK)`（4） | 檢查有沒有「每支程式都強制預先載入」的函式庫設定檔；`ENOENT` ＝ 沒有 | — |
| `openat`／`fstat`／`mmap`／`close` `/etc/ld.so.cache`（5～8） | 把 `ldconfig` 建好的「函式庫名 → 路徑」快取映射進來查 | 已教：[第 7 課第五節〈`ld.so` 去了哪些地方找〉](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#ldso-去了哪些地方找)、[〈方法三：裝到系統目錄，跑 `ldconfig`〉](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#方法三裝到系統目錄跑-ldconfig) |
| `openat` `libc.so.6`、`read(…, 832)`（9、10） | 打開 libc、讀 ELF 標頭（開頭 `\177ELF`） | 已教：[第 1 課第六節〈執行：從 `execve` 到 `write`〉](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#六執行從-execve-到-write)的 ②～④ |
| `pread64`（11、13） | `pread64(fd, buf, count, offset)`：從**指定位移**（64）讀，不移動檔案目前的位置；讀的是 libc 的程式標頭 | — |
| `mmap`（3、7、14～18、20） | 把檔案的一段（或一塊不對應檔案的匿名記憶體 `MAP_ANONYMOUS`）映射進位址空間；14～17 是 libc 的四段，權限各不同（15 那段 `PROT_EXEC` 是程式碼） | 第 ③ 站（虛擬記憶體） |
| `mprotect`（25～27） | 改一段記憶體的權限；這裡是重定位做完後把 GOT 那幾頁改成唯讀（RELRO，見[第 7 課第九節第 6 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#6-兩支程式都用-libcountso記憶體裡是同一份嗎)表裡的 `.got`（RELRO）） | 第 ③ 站 |
| `munmap`（29） | 取消映射：`ld.so.cache` 查完了，把第 7 行映射的那塊還回去 | 第 ③ 站 |
| `brk`（2、31、32） | 查詢／移動 heap 的頂端：`brk(NULL)` 問目前在哪，32 行把它往上推 `0x21000` byte——`fopen` 第一次 `malloc`（配 `FILE` 結構）時 | 第 ③ 站（自己寫 `malloc`） |
| `arch_prctl(ARCH_SET_FS, …)`（21） | 設定 `%fs` 暫存器指向**執行緒區域儲存**（TLS，thread-local storage）；`errno` 就放在這裡，所以每個執行緒各有一個 `errno` | 第 ④ 站（執行緒） |
| `set_tid_address`、`set_robust_list`、`rseq`（22～24） | 替主執行緒向核心登記：結束時要清哪個位址並喚醒等待者、持有中的鎖清單、可重新啟動序列（rseq，restartable sequences）的資料區。22 回傳 37705 是這個執行緒的 ID | 第 ④ 站 |
| `prlimit64(0, RLIMIT_STACK, NULL, …)`（28） | 查詢（第 3 個參數 `NULL` ＝ 不設定）本行程的堆疊大小上限：8 MiB | 第 ② 站（行程） |
| `getrandom(…, 8, GRND_NONBLOCK)`（30） | 向核心要 8 byte 亂數；這裡是 `malloc` 初始化時拿來當內部保護用的鍵 | 第 ③ 站 |

#### 全部有多少個系統呼叫

這份輸出出現 **19 個**不同的系統呼叫：上面第一張表 7 個、第二張表 12 個，全部都講了。x86-64 一共定義 **373** 個系統呼叫號碼（`grep -c __NR_ /usr/include/x86_64-linux-gnu/asm/unistd_64.h`），不在這裡逐一列：大部分要到用得到的那一站才有意義。查法：

- `man 2 syscalls`：全部系統呼叫的清單（含從哪個核心版本開始有）；
- `man 2 <名稱>`：單一個的原型、參數、回傳值、錯誤碼（例如 `man 2 openat`）；
- `strace -e trace=<名稱,…>`：只看某幾個，例如正文的 `strace -e trace=read`。

**一句話**：讀 `strace` 只要先抓「名稱、參數、`=` 後的回傳值」；`countch` 自己的部分只有 7 個系統呼叫，前面 30 行是 `ld.so` 與 libc 替 `main` 準備環境。

### 2. `od`：把檔案的每個 byte 印出來

> 2026-11-04 課後提問：
> - 「這一課有用到od這個命令,可以稍微針對本課提到的例子解釋一下od在做什麼嗎?」
> - 「爲什麼od -c 每個byte之間空格這麼大」「377是什麼」「od 什麼時候斷行」（寫在〈`od -c` 的版面〉小節）
> - 「printf '\x421' | od -Ax -tx1 我看不懂這個的打印」「那要如何打印出0x421?」（寫在〈`printf` 怎麼造出指定的 byte〉小節）
>
> 正文出處：[第三節〈實驗：數 `stdin` 有幾個 byte〉](#實驗數-stdin-有幾個-byte)的 `od -An -tx1 ff.bin`、[第七節開頭](#七wc-與-cat-的精確行為作業的規格)的 `od -c spaces.txt`；作業 1-1、1-3 的 `./mycat ff.bin | od -c`、4-4 的 `printf 'é' | od -An -tx1` 也用到。正文只寫了一句「把每個 byte 印出來」。

本章的輸出都是本機 GNU coreutils 9.4 的 `od` 實測。

#### `od` 在做什麼

`od`（octal dump，八進位傾印）把檔案裡的**每一個 byte 用看得見的方式印出來**。`cat` 把 byte 原樣交給終端機，`\n`、`\t`、空白、`0xff` 都被終端機「解釋掉」了，看不出檔案裡到底是什麼；`od` 一個 byte 一格列出來，所以拿來檢查 `printf` 建的測試檔、`mycat` 的輸出有沒有一 byte 不差。

文法骨架：

```text
od [選項…] [檔案…]        沒給檔案、或檔案寫 - → 讀標準輸入（所以能接在 | 後面）
```

#### 用法一：`od -c`——印成字元，看空白和換行

`-c` 的意思是：能印的字元直接印，不能印的用跳脫寫法（`\n`、`\t`）或**八進位**數字表示。

```text
$ printf '  lots   of\t\tspace  \n\n\nend\n' > spaces.txt
$ od -c spaces.txt
0000000           l   o   t   s               o   f  \t  \t   s   p   a
0000020   c   e          \n  \n  \n   e   n   d  \n
0000033
```

- **最左欄是位移（offset）**：這一行第一個 byte 是檔案的第幾個（從 0 數），**預設用八進位**。`0000020` 是八進位 20 ＝ 十進位 16，所以第二行從第 16 個 byte 開始；每行 16 byte。
- **每個 byte 佔 4 格**：空白 byte 就是一片空白（開頭那 8 格是兩個空白），`\t` 是 tab、`\n` 是換行。一眼就看得出 `spaces.txt` 有連續 3 個 `\n`——`wc -l` 數成 3 行就是它們。
- **最後一行只有位移**：`0000033`（八進位 33 ＝ 27）表示檔案在這裡結束，共 27 byte，跟 `wc -c` 一致。

不能印的 byte 怎麼顯示：

```text
$ printf 'AB\xffCD' > ff.bin
$ od -c ff.bin
0000000   A   B 377   C   D
0000005
```

`377` 是**八進位**的 255，也就是 `0xff`。作業 1-1、1-3 用 `./mycat ff.bin | od -c` 檢查輸出，看的就是這 5 格：`od` 讀管線傳來的 `stdout`，少了 `377` 那格（用 `char` 接 `getc` 時）就一眼看出來。

#### 用法二：`od -An -tx1`——印成十六進位，一個 byte 一組

```text
$ od -An -tx1 ff.bin
 41 42 ff 43 44
$ od -tx1 ff.bin
0000000 41 42 ff 43 44
0000005
```

- `-t x1`（可以黏成 `-tx1`）：`x` ＝ 十六進位，`1` ＝ 每組 1 byte。`'A'` 是 `41`、`0xff` 就是 `ff`——對上第 2 課講的「`char` 就是 1 byte 的整數」。
- `-An`：`-A` 選位移欄用什麼進位，`n` ＝ none，不印位移欄。只想看 byte 值的時候用它，輸出比較乾淨（比較上面兩個指令的輸出）。

作業 4-4 的 `printf 'é' | od -An -tx1` 印出 `c3 a9`：`é` 在 UTF-8 是 2 個 byte（[字元筆記第四節〈中文字：一個 byte 裝不下，UTF-8 用 3 個 byte〉](./字元是什麼-char就是1byte的整數與ASCII和UTF-8.md#四中文字一個-byte-裝不下utf-8-用-3-個-byte)）。

#### 陷阱：不加選項的預設格式

```text
$ od ff.bin
0000000 041101 041777 000104
0000005
```

預設是 `-t o2`：**每 2 byte 拼成一個數字、用八進位印**，而且照本機的**小端序**拼。`041101`（八進位）＝ `0x4241`：`'A'`（`0x41`）是低位、`'B'`（`0x42`）是高位，跟[第 2 課第三節〈位元組順序（endianness）〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)講的一樣；`041777` ＝ `0x43ff`（`0xff` 在低位）、`000104` ＝ `0x0044`（最後落單的 `D`，高位補 0）。所以要看「一個一個 byte」，**一定要加 `-c` 或 `-tx1`**，否則順序跟檔案裡的不一樣。

#### 全部選項（`od --help` 實測，GNU coreutils 9.4）

| 分組 | 選項 | 作用 |
|---|---|---|
| 位移欄 | `-A d`／`o`／`x`／`n` | 位移用十／八／十六進位，或不印（預設八進位） |
| 範圍 | `-j N` | 先跳過 N byte |
| | `-N N` | 最多只印 N byte |
| 格式 | `-t TYPE` | 選格式；可以給好幾個，每 16 byte 會印好幾列（見下表） |
| | `-w[N]` | 每行印 N byte（預設 16；只寫 `-w` 是 32） |
| | `-v` | 連續相同的行也全部印（預設把重複的行縮成一個 `*`） |
| | `-S [N]` | 只印至少 N 個（預設 3）可印字元、以 `\0` 結尾的字串 |
| | `--endian=big`／`little` | 好幾 byte 一組時，照指定的位元組順序拼 |
| 相容 | `--traditional` | 接受舊式的位置參數寫法（`od 檔案 +位移 +標籤`） |
| 一般 | `--help`、`--version` | 說明、版本 |

`-t TYPE` 的 7 種類型：`a`（具名字元，例如 `nl`、`sp`，忽略最高位元）、`c`（字元或跳脫寫法）、`d`（有號十進位）、`u`（無號十進位）、`o`（八進位）、`x`（十六進位）、`f`（浮點數）。後面接每組幾 byte：數字（`x1`、`d4`），或 `C`／`S`／`I`／`L`（`char`／`short`／`int`／`long` 的大小），浮點數用 `F`／`D`／`L`（`float`／`double`／`long double`）。任何類型後面加 `z`，每行右邊多印一欄可讀文字：

```text
$ od -Ax -tx1z spaces.txt
000000 20 20 6c 6f 74 73 20 20 20 6f 66 09 09 73 70 61  >  lots   of..spa<
000010 63 65 20 20 0a 0a 0a 65 6e 64 0a                 >ce  ...end.<
00001b
```

（`-Ax` 讓位移改用十六進位：`0x1b` ＝ 27 byte。）

舊式的單字母選項是 `-t` 的簡寫，全部 10 個：`-a` ＝ `-t a`、`-b` ＝ `-t o1`、`-c` ＝ `-t c`、`-d` ＝ `-t u2`、`-f` ＝ `-t fF`、`-i` ＝ `-t dI`、`-l` ＝ `-t dL`、`-o` ＝ `-t o2`、`-s` ＝ `-t d2`、`-x` ＝ `-t x2`。`-j`、`-N`、`-w` 的數字預設十進位，`0x` 開頭是十六進位，可加 `b`（×512）、`K`（×1024）、`KB`（×1000）、`M` 等字尾。完整說明：`info '(coreutils) od invocation'`。

#### `od -c` 的版面：欄寬、八進位、什麼時候換行

**每個 byte 佔一樣寬的欄，寬度以這種格式最長的寫法為準。** `-c` 下一個 byte 可能印成 1 個字元（`A`）、2 個（`\n`）或 3 個（`377`），所以每格給 3 個字元寬、再加 1 個空白隔開＝ 4 格，短的靠右、左邊補空白。對齊之後每行固定 16 格，數第幾格就知道是第幾個 byte：

```text
$ printf 'A\n\377' > w.bin
$ od -c w.bin
0000000   A  \n 377
0000003
```

換格式，欄寬跟著換；給兩種格式時取寬的那個，讓上下兩列對齊同一個 byte：

```text
$ od -An -tx1 w.bin          十六進位最多 2 位 → 每格 3
 41 0a ff
$ od -An -to1 w.bin          八進位最多 3 位 → 每格 4
 101 012 377
$ od -An -td1 w.bin          有號十進位最長是 -128 → 每格 5
   65   10   -1
$ od -An -tx1 -c w.bin       兩種一起：撐到 4 格，41 在 A 正上方
  41  0a  ff
   A  \n 377
```

**`377` 是八進位的 255。** 八進位每一位的權重是 8 的次方：`377` ＝ 3×64 ＋ 7×8 ＋ 7 ＝ 255 ＝ `0xff` ＝ 二進位 `11111111`。三位八進位最大就是 `377`，剛好是一個 byte 的最大值，所以 `-c` 用 3 位就寫得出任何 byte。用八進位是 `od`（octal dump）從早期 Unix 留下的習慣，也跟 C 的八進位跳脫 `'\377'` 同一種寫法（[字元筆記第三節〈跳脫序列（escape sequence）：全部列出〉](./字元是什麼-char就是1byte的整數與ASCII和UTF-8.md#跳脫序列escape-sequence全部列出)）。

**`od` 只照 byte 數換行，預設每 16 byte 一行**，跟檔案內容無關——檔案裡的 `\n` 只會印成 `\n` 兩個字，不會讓 `od` 換行。上面的 `spaces.txt`（共 27 byte）就是第一行 16 個、第二行剩下 11 個，`space` 被切成兩半（`s p a` ／ `c e`）。用 `-w` 改每行幾個 byte：

```text
$ od -w8 -c spaces.txt
0000000           l   o   t   s        
0000010       o   f  \t  \t   s   p   a
0000020   c   e          \n  \n  \n   e
0000030   n   d  \n
0000033
```

（位移每行加 8，八進位寫成 `10`。）

**例外：跟上一行一模一樣的行縮成 `*`。** 位移會直接跳過去，省略了多少要靠位移推算；加 `-v` 才全部印。檢查 `mycat` 的輸出時，一大片相同的內容（例如全是 `0x00`）會被縮掉，不是不見了：

```text
$ printf 'aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaxyz' > rep.txt     （48 個 a 加 xyz，共 51 byte）
$ od -c rep.txt
0000000   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a
*
0000060   x   y   z
0000063
$ od -v -c rep.txt
0000000   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a
0000020   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a
0000040   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a   a
0000060   x   y   z
0000063
```

（`*` 之後的位移 `0000060` ＝ 48：第 16～47 個 byte 跟第一行一樣，被省略了。）

#### `printf` 怎麼造出指定的 byte：`\x` 最多 2 位、`0x421` 要幾個 byte

**shell 的 `printf` 裡，`\x` 後面最多只吃 2 個十六進位數字。** 所以 `'\x421'` 是 `\x42`（`'B'`）接一個普通字元 `1`，共 2 個 byte：

```text
$ printf '\x421' | od -Ax -tx1
000000 42 31
000002
$ printf '\x421' | od -c
0000000   B   1
0000002
```

`-Ax` 讓位移欄用十六進位：第一行 `000000` 是從第 0 個 byte 開始，`42` 是第 0 個（`'B'`）、`31` 是第 1 個（字元 `'1'`）；第二行 `000002` 只有位移，表示共 2 byte。規則可以問工具：`/usr/bin/printf --help` 與 bash 的 `help printf` 都寫 `\xHH  byte with hexadecimal value HH (1 to 2 digits)`。

**C 的字串不一樣：`\x` 會把後面「所有」十六進位數字都吃掉。** `hexesc.c`（檔案：[`hexesc.c`](../small-project/s1-08-wc-cat/examples/od/hexesc.c)）：

```c
/* hexesc.c：C 字串裡的 \x 會把後面「所有」十六進位數字都當成同一個跳脫 */
#include <stdio.h>

int main(void)
{
    const char s[] = "\x421";          /* 想要 0x42 '1'，C 卻讀成 \x421 一整個 */
    const char t[] = "\x42" "1";       /* 拆成兩個字串字面值，編譯器再接起來 */

    printf("sizeof s = %zu, s[0] = 0x%02x\n", sizeof s, (unsigned char)s[0]);
    printf("sizeof t = %zu, t = \"%s\"\n", sizeof t, t);
    return 0;
}
```

```text
$ gcc -Wall hexesc.c -o hexesc
hexesc.c: In function ‘main’:
hexesc.c:6:29: warning: hex escape sequence out of range
    6 |     const char s[] = "\x421";          /* 想要 0x42 '1'，C 卻讀成 \x421 一整個 */
      |                             ^
$ ./hexesc
sizeof s = 2, s[0] = 0x21
sizeof t = 3, t = "B1"
```

C 把 `\x421` 當成一個值 `0x421` 的字元，一個 `char` 裝不下（警告 `out of range`），只留下低 8 位 `0x21`；`s` 只有 1 個字元加結尾的 `\0`，所以 `sizeof s` 是 2。要在 `\x42` 後面接字元 `1`，就把字串拆開寫（`"\x42" "1"`，相鄰的字串字面值編譯時會接成一個）。

**`0x421` 不是一個 byte 裝得下的值**（1057 ＞ 255）。「印出 `0x421`」依你要的東西有三種意思：

| 你要的 | 寫法 | 得到的 byte |
|---|---|---|
| 整數 `0x421` 在記憶體／檔案裡的樣子（2 byte，小端序） | `printf '\x21\x04'` | `21 04` |
| 文字「0x421」 | `printf '%#x' 0x421` | `30 78 34 32 31`（5 個字元） |
| Unicode 編號 U+0421 的字元（西里爾字母 `С`） | `bash -c "printf '\u0421'"` | `d0 a1`（UTF-8） |

```text
$ printf '\x21\x04' | od -An -tx1          一個一個 byte：檔案裡的順序
 21 04
$ printf '\x21\x04' | od -An -tx2          2 byte 拼成一個數（照本機小端序）
 0421
$ printf '\x04\x21' | od -An -tx2          反過來寫，本機拼成 2104
 2104
$ printf '\x04\x21' | od -An -tx2 --endian=big    指定照大端序拼
 0421
$ printf '%#x %d\n' 0x421 0x421            印文字：%x 十六進位、# 加 0x、%d 十進位
0x421 1057
$ bash -c "printf '\u0421\n'"
С
$ bash -c "printf '\u0421'" | od -An -tx1
 d0 a1
```

- 第一列就是[第 2 課第三節〈位元組順序（endianness）〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)：x86-64 低位 byte 放前面，C 的 `short x = 0x421;` 在記憶體裡就是 `21 04`（`int` 是 `21 04 00 00`）。`od -tx2` 照本機順序把 2 byte 拼回 `0421`。
- 第二列是**文字**，跟第一列的兩個 byte 完全不同：`'0'`、`'x'`、`'4'`、`'2'`、`'1'` 各一個 byte。
- 第三列：**`\x` 給的是一個 byte 的值，`\u` 給的是一個字元的編號**；編號超過 `0x7f` 的字元在 UTF-8 要好幾個 byte（[字元筆記第四節〈中文字：一個 byte 裝不下，UTF-8 用 3 個 byte〉](./字元是什麼-char就是1byte的整數與ASCII和UTF-8.md#四中文字一個-byte-裝不下utf-8-用-3-個-byte)）。`\u` 是 bash 與 GNU `printf` 的寫法，所以明確用 `bash -c` 跑。

**一句話**：本課只要兩個——看字元、空白、換行用 `od -c`；看 byte 的值用 `od -An -tx1`；不加選項的預設格式是 2 byte 一組的八進位，別拿它看 byte。

### 3. 系統呼叫是 kernel 的介面：C 的包裝函式、`syscall` 指令、其他語言也一樣

> 2026-11-04 課後提問：「另外我在這些例子看到的系統呼叫,實際上是不是代表C有很多系統呼叫的函式?例如OPENat?如果是,其他語言也有系統呼叫的功能嗎?」
>
> 正文出處：[第六節〈用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫〉](#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)；系統呼叫的參數與 `strace` 的讀法見[第 1 章](#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)。

**範圍**：系統呼叫「本身的機制」（`syscall` 指令怎麼切進 kernel、kernel 那一側做什麼）還沒排課，這一章只講回答提問需要的部分。

**結論先講**：系統呼叫不是 C 的函式，是 **kernel 提供的介面**——用**號碼**區分（x86-64 共 373 個，`write` 是 1、`openat` 是 257），任何語言最後都靠 CPU 的 `syscall` 指令進 kernel。C 只是剛好有一組名字幾乎一樣的「包裝函式」（wrapper）。

#### glibc 的 `write()` 裡面：放號碼、`syscall`、檢查錯誤

用 `objdump -T` 在 `libc.so.6` 的動態符號表找到 `write` 的位址，再反組譯那一段：

```text
$ objdump -T /lib/x86_64-linux-gnu/libc.so.6 | awk '$NF=="write"'
000000000011c830  w   DF .text	000000000000009d  GLIBC_2.2.5 write
$ objdump -d --no-show-raw-insn --start-address=0x11c830 --stop-address=0x11c850 /lib/x86_64-linux-gnu/libc.so.6
```

```asm
  11c830:	endbr64                                  # 控制流程保護標記，不影響功能
  11c834:	cmpb   $0x0,0xef805(%rip)  # <__libc_single_threaded>  看這個行程是不是單執行緒
  11c83b:	je     11c850                            # 多執行緒走另一條路（不展開）
  11c83d:	mov    $0x1,%eax                         # 系統呼叫號碼 1 ＝ write，放進 %eax
  11c842:	syscall                                  # 進 kernel；參數 fd、buf、count 已經在 %rdi、%rsi、%rdx
  11c844:	cmp    $0xfffffffffffff000,%rax          # kernel 回傳 −1～−4095 代表錯誤
  11c84a:	ja     11c8a0                            # 是錯誤 → 跳去把錯誤碼存進 errno、回傳 −1
  11c84c:	ret                                      # 成功：%rax 是寫了幾 byte，直接回傳
```

參數為什麼已經在 `%rdi`、`%rsi`、`%rdx`？呼叫 `write(fd, buf, count)` 時，[第 5 課第五節〈參數與回傳值放哪裡〉](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#五參數與回傳值放哪裡)的呼叫慣例已經把三個參數放好了，包裝函式只要再放號碼、執行 `syscall`。`ja` 那一行就是正文[第四節〈錯誤回報的慣例〉](#錯誤回報的慣例回傳值說失敗了errno-說為什麼)說的「回傳 −1、原因放 `errno`」在機器碼裡的樣子。

#### C 的三層：stdio → 包裝函式 → `syscall` 指令

`rawio.c`（檔案：[`rawio.c`](../small-project/s1-08-wc-cat/examples/syscall/rawio.c)）不用 stdio，直接呼叫包裝函式，最後一行用通用的 `syscall()` 直接給號碼：

```c
/* rawio.c：不用 stdio，直接呼叫 glibc 的系統呼叫包裝函式 */
#include <fcntl.h>       /* open、O_RDONLY */
#include <unistd.h>      /* read、write、close、syscall */
#include <sys/syscall.h> /* SYS_write */

int main(void)
{
    char buf[16];
    int fd = open("in.txt", O_RDONLY);          /* 包裝函式叫 open */
    ssize_t n = read(fd, buf, sizeof buf);
    close(fd);
    write(1, buf, n);                           /* 包裝函式 write */
    syscall(SYS_write, 1, "raw\n", 4);          /* 不靠專用包裝，直接給號碼 */
    return 0;
}
```

```text
$ printf 'hi\n' > in.txt
$ gcc -Wall rawio.c -o rawio
$ strace -o t.txt -e trace=openat,read,write,close ./rawio > /dev/null
$ grep -A10 '"in.txt"' t.txt            （只看 in.txt 以後；前面是 ld.so 開 libc 的那幾行）
openat(AT_FDCWD, "in.txt", O_RDONLY)    = 3
read(3, "hi\n", 16)                     = 3
close(3)                                = 0
write(1, "hi\n", 3)                     = 3
write(1, "raw\n", 4)                    = 4
+++ exited with 0 +++
```

- C 寫的是 `open()`，kernel 收到的是 **`openat`**：glibc 的 `open()` 用 `openat(AT_FDCWD, …)` 實作，名字不一定對得上。
- `syscall(SYS_write, …)` 跟 `write()` 產生**一模一樣**的系統呼叫。

| 層 | 例子 | 是不是系統呼叫 |
|---|---|---|
| stdio（有緩衝） | `fopen`、`getc`、`printf` | 不是，是 C 函式庫；需要時才呼叫下一層（正文第六節：16 次 `getc` 只有 2 次 `read`） |
| 系統呼叫包裝函式 | `open`、`read`、`write`、`close` | 大致一個函式對一個系統呼叫，名字可能不同（`open` → `openat`）；文件在 `man 2` |
| `syscall` 指令 | `syscall(SYS_write, …)`、上面的 `syscall` 那行 | 真正進 kernel 的一步 |

#### 其他語言：最後都是同一組系統呼叫

同一件事（讀 `in.txt`、印到 `stdout`）用 Python、Go、Rust 各寫一次（檔案：[`io.py`](../small-project/s1-08-wc-cat/examples/syscall/io.py)、[`io.go`](../small-project/s1-08-wc-cat/examples/syscall/io.go)、[`io.rs`](../small-project/s1-08-wc-cat/examples/syscall/io.rs)）：

```python
# io.py：Python 的 os 模組，讀 in.txt 印到 stdout
import os
fd = os.open("in.txt", os.O_RDONLY)
data = os.read(fd, 16)
os.close(fd)
os.write(1, data)
```

```go
// io.go：Go 讀 in.txt 印到 stdout
package main

import "os"

func main() {
	data, _ := os.ReadFile("in.txt")
	os.Stdout.Write(data)
}
```

```rust
// io.rs：Rust 讀 in.txt 印到 stdout
use std::fs;
use std::io::Write;

fn main() {
    let data = fs::read("in.txt").unwrap();
    std::io::stdout().write_all(&data).unwrap();
}
```

```text
$ strace -o t.txt -e trace=openat,read,write,close python3 io.py > /dev/null      （Python 3.12.9）
$ grep -A3 '"in.txt"' t.txt
openat(AT_FDCWD, "in.txt", O_RDONLY|O_CLOEXEC) = 3
read(3, "hi\n", 16)                     = 3
close(3)                                = 0
write(1, "hi\n", 3)                     = 3

$ go build -o goio io.go                                                           （go1.24.2）
$ ldd ./goio
	not a dynamic executable
$ strace -f -o t.txt -e trace=openat,read,write,close ./goio > /dev/null
$ grep -E '"in.txt"|read\(3|close\(3|write\(1' t.txt | sed 's/^[0-9]* *//'   （去掉 -f 加的執行緒編號；最前面還有 Go runtime 自己讀設定的幾行，略）
openat(AT_FDCWD, "in.txt", O_RDONLY|O_CLOEXEC) = 3
read(3, "hi\n", 512)              = 3
read(3, "", 509)                  = 0
close(3)                          = 0
write(1, "hi\n", 3)               = 3

$ rustc -O io.rs -o rsio                                                           （rustc 1.93.1）
$ ldd ./rsio | grep libc
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x0000743c62800000)
$ strace -o t.txt -e trace=openat,read,write,close ./rsio > /dev/null
$ grep -A3 '"in.txt"' t.txt; grep 'write(1' t.txt
openat(AT_FDCWD, "in.txt", O_RDONLY|O_CLOEXEC) = 3
read(3, "hi\n", 3)                      = 3
read(3, "", 32)                         = 0
close(3)                                = 0
write(1, "hi\n", 3)                     = 3
```

| 語言 | 怎麼進 kernel | 看得出來的地方 |
|---|---|---|
| C | glibc 的包裝函式 | `rawio.c` 的 `strace` |
| Python | 直譯器是 C 寫的，`os.open` 呼叫 glibc 的 `open` | 跟 C 一樣是 `openat`；Python 自動加上 `O_CLOEXEC` |
| Go | **不用 libc**：`ldd` 說 `not a dynamic executable`，Go 的 runtime 自己放號碼、執行 `syscall` 指令 | 系統呼叫跟 C 的一樣 |
| Rust | 標準函式庫呼叫 glibc 的包裝函式（`ldd` 看得到 `libc.so.6`） | 系統呼叫跟 C 的一樣 |

`read` 一次要幾 byte（16、512、3）是各語言的函式庫自己決定的（Go、Rust 讀到 0 才停，所以多一次 `read`），但**系統呼叫的種類、參數的意義完全相同**。所以學系統呼叫學的是 kernel 的介面，換到哪個語言都通用，`strace` 也照樣看得懂；`man 2` 用 C 寫，只是因為 kernel 的介面是用 C 的型別與呼叫慣例定義的。

**一句話**：`openat` 是 kernel 的系統呼叫（號碼 257），C 的 `open()`、Python 的 `os.open`、Go 的 `os.ReadFile`、Rust 的 `fs::read` 都只是通往它的不同入口。

### 4. 數行的規則：最後一行沒有換行時要多判斷什麼

> 2026-11-06 作業 2-2 批改補教：題目問「想讓 `nonl.txt` 算成 1 行，要多判斷什麼情況」（新觀念，先猜），作答猜「只要讀到第一個 byte 行數就 +1，其他還是一個 `\n` +1」。
> 正文出處：[第七節〈`wc` 數的三個數字〉](#wc-數的三個數字)的 `nonl.txt`（0 行）。

**結論**：要把沒換行的最後一行也算進去，條件是「**檔案不是空的，而且最後一個 byte 不是 `\n`**」，這時才額外加 1。「第一個 byte 就加 1」會在最後一行有換行時多算。

**為什麼 `wc` 只數 `\n`**：POSIX 把「行」（line）定義成「零個以上的字元，加上結尾的 `\n`」；沒有 `\n` 結尾的最後一段叫「不完整的行」（incomplete line），不算一行。所以 `wc -l` 的行數就是 `\n` 的個數，`nonl.txt` 是 0。`git diff` 遇到這種檔案會印 `\ No newline at end of file`，編輯器預設在檔尾補換行，都是因為這個定義。

**三種規則實際數一次**

`lines.c`（檔案：[`lines.c`](../small-project/s1-08-wc-cat/examples/lines/lines.c)）對每個檔案同時用三種規則數：

- `wc`：數 `\n`；
- `guess`：作答的規則，「讀到第一個 byte 就 +1，其他照樣數 `\n`」，等於 `\n` 的個數加上「檔案不是空的」；
- `starts`：數**行的開頭**——一個 byte 前面是 `\n`（或它是檔案第一個 byte），它就開始新的一行。`prev` 一開始設成 `'\n'`，第一個 byte 就自然被當成行首，不必特判。

```c
#include <stdio.h>

/* 三種數行的規則，對同一個檔案各數一次 */
int main(int argc, char *argv[])
{
	for (int i = 1; i < argc; i++) {
		FILE *fp = fopen(argv[i], "r");
		if (!fp) {
			perror(argv[i]);
			continue;
		}
		long nl = 0, guess = 0, starts = 0;
		int c, prev = '\n';	/* 開頭當成「剛換完行」 */

		while ((c = getc(fp)) != EOF) {
			if (c == '\n')
				nl++;
			if (prev == '\n')	/* 這個 byte 是一行的開頭 */
				starts++;
			prev = c;
		}
		/* 作答的規則：讀到第一個 byte 就 +1，其他照樣每個 \n +1 */
		guess = nl + (ftell(fp) > 0);
		printf("%-11s wc=%ld  guess=%ld  starts=%ld\n", argv[i], nl, guess, starts);
		fclose(fp);
	}
	return 0;
}
```

```sh
gcc -Wall -Wextra lines.c -o lines
printf 'hello world\n' > one.txt                          # 一行、結尾有換行
printf 'no newline at end' > nonl.txt                     # 一行、結尾沒有換行
printf '  lots   of\t\tspace  \n\n\nend\n' > spaces.txt   # 有兩個空行
: > empty.txt                                             # 0 byte
printf 'a\nb' > ab.txt                                    # 兩行、第二行沒有換行
./lines one.txt nonl.txt spaces.txt empty.txt ab.txt
```

```text
one.txt     wc=1  guess=2  starts=1
nonl.txt    wc=0  guess=1  starts=1
spaces.txt  wc=4  guess=5  starts=4
empty.txt   wc=0  guess=0  starts=0
ab.txt      wc=1  guess=2  starts=2
```

- `guess` 只有 `nonl.txt` 對了；`one.txt` 變 2、`spaces.txt` 變 5：第一行在開頭被「第一個 byte」算一次，結尾的 `\n` 又算一次。錯在**混用兩種記號**——在行首加 1，又在行尾加 1。只能選一種。
- `starts` 選的是「行首」：最後一行不論有沒有換行都算 1，空檔案沒有任何 byte 所以是 0。`one.txt`、`spaces.txt` 跟 `wc` 一樣，只有「最後沒換行」的 `nonl.txt`、`ab.txt` 比 `wc` 多 1。
- 換成「行尾」的寫法也一樣：數 `\n`，讀完後 `if (prev != '\n') lines++`。`prev` 初值是 `'\n'`，空檔案讀不到任何 byte、`prev` 不變，就不會加——「不是空的」這個條件被初值吸收掉了，不用另外寫 `if`。

**現成的工具用哪一種**

```text
$ for f in one.txt nonl.txt spaces.txt empty.txt ab.txt; do printf '%-11s grep -c=%s  awk=%s\n' $f "$(grep -c '' $f)" "$(awk 'END{print NR}' $f)"; done
one.txt     grep -c=1  awk=1
nonl.txt    grep -c=1  awk=1
spaces.txt  grep -c=4  awk=4
empty.txt   grep -c=0  awk=0
ab.txt      grep -c=2  awk=2
```

- `grep -c ''`（數符合空字串的行，每一行都符合）與 `awk` 的 `NR`（讀到第幾筆）都把沒換行的最後一段當成一行，結果跟 `starts` 一樣。
- 所以「這個檔案有幾行」沒有唯一答案，看工具怎麼定義：要跟 `wc -l` 一致就只數 `\n`；`mywc` 的規格要求跟 `LC_ALL=C wc` 一樣，所以不能改。

### 5. 檔名以 `-` 開頭：`./-l`、`< -l` 與選項結束記號 `--`

> 2026-11-07 作業 3-2 批改補教：題目問名字叫 `-l` 的檔案要怎麼數、`--` 是什麼意思、為什麼需要它（`--` 是新觀念，先猜）。作答答出 `./-l` 一種寫法，`--` 猜成「指定後面的是檔案」（對），沒想到第二種寫法，也沒猜為什麼需要 `--`。
> 正文出處：[第七節〈`wc` 的全部選項〉](#wc-的全部選項)的 `< one.txt`：從 `stdin` 讀。

**結論**：程式只拿到字串（[第二節〈誰把 `*.txt` 換成檔名〉](#誰把-txt-換成檔名shell在-execve-之前)），它判斷「是不是選項」只看字串是不是 `-` 開頭，**分不出 `-l` 其實是一個檔名**。要讓它數這個檔，有兩條路：

1. **換一個不以 `-` 開頭的寫法指到同一個檔**：`./-l`（目前目錄底下的 `-l`），或絕對路徑 `"$PWD/-l"`。對 kernel 來說是同一個檔，對程式來說字串不是 `-` 開頭，就不會被當成選項。
2. **根本不把檔名交給程式**：`./mywc < -l`。`<` 是 shell 處理的，shell 在 `execve` 之前就把 `-l` 打開、接到 fd 0，程式的 `argv` 裡沒有 `-l`，它只是讀 `stdin`（所以也不印檔名）。

GNU 工具另外支援第三條路：**`--` 代表「選項到此結束」**，它後面的參數就算 `-` 開頭也一律當成檔名。這是 POSIX 規定的慣例（`man 3 getopt`：「The special argument "--" forces an end of option-scanning」），GNU 的 `getopt` 會處理它，所以幾乎所有 coreutils 都認得。我們的 `mywc` 自己解析選項、沒處理 `--`，會把它當成一個裡面字母是 `-` 的選項：

```text
$ ./mywc -- -l; echo "exit=$?"
mywc: invalid option -- '-'
exit=1
```

#### 為什麼需要 `--`：寫指令的人常常不知道參數是什麼

自己打 `wc -l` 時當然知道 `-l` 是選項。麻煩的是參數**不是自己打的**：萬用字元由 shell 展開、變數的值從別處來，寫指令的人事先不知道會不會有 `-` 開頭的檔名。實驗（`LC_ALL=C`，coreutils 9.4）：

```sh
mkdir dd && cd dd
printf 'x\n' > ./-l              # 名字叫 -l 的檔案，2 byte
printf 'hello world\n' > a.txt   # 一般檔案，12 byte
```

**① `*` 展開後，`-l` 變成了選項**

```text
$ echo wc *
wc -l a.txt
$ wc *; echo "exit=$?"
1 a.txt
exit=0
```

- `echo` 先讓你看到 shell 交給 `wc` 的是什麼：`*` 依字母順序展開成 `-l a.txt`（`-` 排在字母前面）。
- `wc` 收到 `-l a.txt`，把 `-l` 當成「只數行」，結果**只印 `a.txt` 的行數**，`-l` 這個檔根本沒被數，而且 `exit=0`、沒有任何錯誤——安靜地出錯。

**② 加 `--` 或改寫成 `./*`：兩個檔都數到**

```text
$ wc -- *; echo "exit=$?"
 1  1  2 -l
 1  2 12 a.txt
 2  3 14 total
exit=0
$ wc ./*; echo "exit=$?"
 1  1  2 ./-l
 1  2 12 ./a.txt
 2  3 14 total
exit=0
```

- `--` 讓 `wc` 停止找選項，`-l` 就是檔名。
- `./*` 展開成 `./-l ./a.txt`，每個字串都不是 `-` 開頭，不需要 `--` 也安全。

**③ 變數也一樣**

```text
$ f=-l; wc "$f"; echo "exit=$?"
0
exit=0
$ f=-l; wc -- "$f"; echo "exit=$?"
1 1 2 -l
exit=0
```

- 沒有 `--` 時，`wc "$f"` 等於 `wc -l`：`-l` 當成選項，沒有檔名就去讀 `stdin`（這裡接的是 `/dev/null`，所以印 `0`）。
- 腳本處理別人給的檔名時，慣例是一律寫 `cmd -- "$f"`。

**④ `--` 後面的全部都是檔名，連 `-w` 也是**

```text
$ wc -- -l -w; echo "exit=$?"
1 1 2 -l
wc: -w: No such file or directory
1 1 2 total
exit=1
```

- `-w` 也在 `--` 後面，所以被當成檔名去開，沒有這個檔就報錯。

最危險的例子是 `rm`：目錄裡有一個叫 `-rf` 的檔案時，`rm *` 會把它當成選項。所以刪檔的腳本要寫 `rm -- *` 或 `rm ./*`。

### 6. `perror` 為什麼有時寫到 fd 3：`dup(2)` 與 fd 2 的開檔模式

> 2026-11-10 課後提問（寫自我測驗 7-3 時）：「你的實驗跟我的結果不同,我是寫在fd3」
> 正文出處：[第四節〈實驗：四種開檔結果〉](#實驗四種開檔結果)最後一段（「`perror` 讀 `errno`，用 `write(2, …)` 寫到 fd 2」）；自我測驗第 7 題原本給的輸出。
> 這一章碰到的 `dup`、檔案描述符表是**第 ② 站**（行程與檔案 I/O）的內容，這裡只講到看得懂 `strace` 輸出為止。

**結論：`perror` 的訊息一定寫到 fd 2 指向的地方，但走哪個 fd 號碼要看 fd 2 是怎麼打開的。** fd 2 可讀可寫（`O_RDWR`，終端機通常是這樣）時，glibc 先複製一份 fd 2 變成 fd 3，從 fd 3 寫；fd 2 只能寫（`O_WRONLY`，例如 `2> 檔案`、接管線）時，直接寫 fd 2。自我測驗第 7 題原本附的輸出是在 Claude 的環境跑的（fd 2 不是終端機），又省略了中間三行，跟使用者在終端機看到的不一樣，是出題的錯；題目已改成 `2>err.txt` 的版本（2026-11-10）。

#### 實驗：同一個指令，fd 2 接到三種地方

用的程式是 `savemsg.c`（檔案：[`savemsg.c`](../small-project/s1-08-wc-cat/examples/savemsg/savemsg.c)）：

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

編譯：`gcc -Wall savemsg.c -o savemsg`。三次都用一般使用者跑（寫 `/etc/passwd` 一定 `EACCES`），只看 `tr.txt` 第 33 行以後。

**① fd 2 是終端機：經過 fd 3 寫**

```text
$ strace -o tr.txt ./savemsg /etc/passwd hi     # 直接在終端機跑
/etc/passwd: Permission denied
$ cat -n tr.txt | sed -n '33,40p'
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x2 (flags O_RDWR)
    36	fstat(3, {st_mode=S_IFCHR|0620, st_rdev=makedev(0x88, 0x5), ...}) = 0
    37	write(3, "/etc/passwd: Permission denied\n", 31) = 31
    38	close(3)                                = 0
    39	exit_group(1)                           = ?
    40	+++ exited with 1 +++
```

- 第 34 行 `dup(2)`：**複製**一個 fd。新的號碼照「最小沒用到的」給，`openat` 剛失敗、3 還空著，所以是 3。fd 3 跟 fd 2 指向**同一個打開的檔案**（這裡是同一個終端機），寫哪一個都到同一個地方。
- 第 35 行 `fcntl(3, F_GETFL)`：問這個 fd 是用什麼模式打開的。回答 `O_RDWR`：可讀可寫。終端機在登入時就以讀寫模式打開，0、1、2 都指向它。
- 第 36～38 行：`fstat` 看它是字元裝置（`S_IFCHR`，終端機），從 fd 3 寫出訊息，寫完 `close(3)` 把複製的那份還回去。
- 終端機上看到的訊息跟 fd 2 直接寫一模一樣。

**② `2> 檔案`：fd 2 只能寫，直接寫 fd 2**

```text
$ strace -o tr.txt ./savemsg /etc/passwd hi 2>err.txt
$ cat -n tr.txt | sed -n '33,38p'
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x8001 (flags O_WRONLY|O_LARGEFILE)
    36	close(3)                                = 0
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
    38	exit_group(1)                           = ?
$ cat err.txt
/etc/passwd: Permission denied
```

- shell 處理 `2>err.txt` 時用**只寫**（`O_WRONLY`）打開 `err.txt` 當 fd 2。
- `perror` 一樣先 `dup(2)`、問模式；這次是 `O_WRONLY`，就把 fd 3 關掉，改成直接 `write(2, …)`。
- 原本題目附的 `write(2, …)` 就是這種情況（Claude 跑實驗的環境裡 fd 2 不是終端機）。

**③ `2<> 檔案`：同樣是檔案，但用讀寫打開，又走 fd 3**

```text
$ strace -o tr.txt ./savemsg /etc/passwd hi 2<>err2.txt
$ cat -n tr.txt | sed -n '33,38p'
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x8002 (flags O_RDWR|O_LARGEFILE)
    36	fstat(3, {st_mode=S_IFREG|0664, st_size=0, ...}) = 0
    37	write(3, "/etc/passwd: Permission denied\n", 31) = 31
    38	close(3)                                = 0
```

- `<>` 是 shell 的「讀寫打開」重新導向。fd 2 一樣接到檔案，但模式是 `O_RDWR`，`perror` 就又走 fd 3。
- 這證明決定走哪條路的是 **fd 2 的開檔模式**，不是「是不是終端機」。

#### 為什麼 glibc 要繞這一圈

上面三個實驗只看得到「行為」：先 `dup(2)`、檢查模式，可讀寫就用複製的 fd 寫。**原因是我記得的 glibc 原始碼（`perror` 的實作與註解），這次沒有在本機對照原始碼驗證**：C 標準規定 `perror` 不能改變 `stderr` 這個串流的「寬窄方向」（orientation：之後要用一般字元還是寬字元 `wchar_t` 輸出）。`stderr` 還沒被用過、方向還沒定時，glibc 不直接用它，而是在複製出來的 fd 上另外開一個臨時串流（`fdopen` 的模式是要求可讀寫的 `"w+"`，所以 fd 2 只能寫時開不成）來寫，寫完關掉；開不成就退回直接用 `stderr`（fd 2）。寬字元是後面的主題，現在只要記得：**不管走哪條，訊息都到 fd 2 指向的地方**。

---

## 自我測驗

> 參考答案寫在每題下面（第一次作答、批改完才會補上）；作答時先遮住答案。作答寫在 [`small-project/s1-08-wc-cat/quiz.md`](../small-project/s1-08-wc-cat/quiz.md)。

1. 下面的 `charbug.c` 用 `char` 接 `getchar()` 的回傳值。用 `printf 'AB\xffCD' > ff.bin` 做一個 5 byte 的檔案（第 3 個 byte 是 `0xff`），在 x86-64 Ubuntu 上 `gcc -Wall charbug.c -o charbug && ./charbug < ff.bin`，只印出「讀到 2 個 byte」；改用 `gcc -Wall -funsigned-char charbug.c -o charbug_u` 編，`./charbug_u < ff.bin` 卻永遠停不下來。(1) 預測：預設版讀到第 3 個 byte（`0xff`）時，`c` 是多少（十進位）？`(c = getchar()) != EOF` 這次是真還是假？(2) 預測：`-funsigned-char` 版讀到檔尾時，`getchar()` 回傳多少？存進 `c` 之後 `c` 是多少？`!= EOF` 是真還是假？（2026-11-21 依新題型改寫：原題是「為什麼預設版只數到 2？」「為什麼 `-funsigned-char` 版停不下來？」）(3) `getchar` 為什麼要回傳 `int`，不能直接回傳 `char`？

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

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **1-1**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】核心關鍵：
   >
   > 1. `c` ＝ −1；`!= EOF` 是**假**（迴圈在第 3 個 byte 停下）。
   >
   > （2026-11-21 依新題型改題，原本的核心關鍵改成說明：`0xff`（255）存進有號 `char` 變成 **−1**（8 位元 `11111111` 用二補數讀）；比較時 `c` 升成 `int` 還是 −1，跟 `EOF`（−1）相等，迴圈在第 3 個 byte 停下，只數到 `A`、`B`。本機實測：`r=255 c=-1 c!=EOF:0`。）
   >
   > **詳細說明**：`-Wall` 不會警告這個錯。純 ASCII 檔不會出事（值都 ≤ 127），中文的 UTF-8 與二進位檔才會出現 ≥ `0x80` 的 byte。
   >
   > **1-2**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】核心關鍵：
   >
   > 1. `getchar()` 回傳 −1（`EOF`）；`c` ＝ 255；`!= EOF` 是**真**（所以迴圈停不下來）。
   >
   > （2026-11-21 依新題型改題，原本的核心關鍵改成說明：`EOF`（−1）存進**無號** `char` 變成 **255**；比較時 `c` 升成 `int` 是 255（0～255 之間），永遠不等於 −1，迴圈停不下來；`getchar` 之後一直回傳 `EOF`、一直被當成 255。本機 `-funsigned-char` 實測：`EOF: r=-1 c=255 c!=EOF:1`。）
   >
   > **詳細說明**：讀到 `0xff` 時反而沒事（255 存進無號 `char` 還是 255）；壞掉的是檔尾那一刻：`EOF` 一存進 `char` 就消失了。ARM 上的 Linux 預設 `char` 就是無號，所以同一支程式換平台會從「提早停」變成「停不下來」。
   >
   > **1-3**【[筆記第三節〈一次讀一個 byte：`getchar`、`getc`〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#一次讀一個-bytegetchargetc)】核心關鍵：
   >
   > 1. `getchar` 要能回傳 **257 種**值：256 種 byte（0～255）＋ 1 個跟它們都不一樣的 `EOF`（−1）。
   > 2. `char` 只有 8 位元、256 種值，不管有號或無號都裝不下第 257 種；一旦存進 `char`，「byte 255」和 `EOF` 是同一個位元樣式 `11111111`，分不出來。`int` 放得下 0～255 再加 −1（`0x000000ff` 與 `0xffffffff`）。
   >
   > **詳細說明**：有號 `char` 的症狀是 1-1（`0xff` 被當成 `EOF`，提早停），無號 `char` 的症狀是 1-2（`EOF` 被當成 255，停不下來）——兩種都錯，原因是同一個：值的種類比 `char` 多一個。所以接 `getchar`／`getc` 的變數一定要用 `int`。

2. 下面的 `stale.c` 在同一個資料夾執行（`ok.txt` 存在、`nofile.txt` 不存在：`echo hi > ok.txt`），編譯 `gcc -Wall stale.c -o stale && ./stale`，第二行印出「成功之後：good = 0x612d78eab2a0, errno = 2 (No such file or directory)」。(1) `good` 開成功了，`errno` 為什麼還是 2？(2) 所以要怎麼判斷一個函式有沒有失敗？什麼時候讀 `errno` 才有意義？(3) 同學把錯誤處理寫成下面第二段那樣：`fopen` 失敗後先 `printf("開檔失敗\n");` 再 `perror(argv[1]);`。這樣寫有什麼風險？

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

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **2-1**【[筆記第四節〈實驗：成功的呼叫不會把 `errno` 清成 0〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗成功的呼叫不會把-errno-清成-0)】核心關鍵：
   >
   > 1. 成功的呼叫**不會**把 `errno` 清成 0（`errno` 只在失敗時被設定）。
   > 2. 所以那個 2（`ENOENT`）是**前一個** `fopen("nofile.txt")` 失敗時留下的舊值，跟 `good` 無關。
   >
   > **詳細說明**：如果寫成「`fopen` 之後看 `errno` 是不是 0 來判斷成功」，這裡就會把成功的 `good` 誤判成失敗。
   >
   > **2-2**【[筆記第四節〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)與〈實驗：成功的呼叫不會把 `errno` 清成 0〉】核心關鍵：
   >
   > 1. 看**回傳值**判斷有沒有失敗：`fopen` 回 `NULL`、`getc` 回 `EOF`、系統呼叫回 −1（每個函式的失敗值看 man page 的 RETURN VALUE）。
   > 2. 只有回傳值說失敗了，**之後馬上**讀 `errno` 才有意義（中間不能再呼叫其他可能改動 `errno` 的函式）；成功時的 `errno` 是沒有意義的舊值。
   >
   > **詳細說明**：`errno` 是「失敗的原因」，不是「有沒有失敗」。少數函式的回傳值沒有專門表示失敗的值（`strtol` 回 0 可能是真的 0、`LONG_MAX` 可能是真的最大值），這時才要先 `errno = 0` 再呼叫、事後看 `errno`——本課的 `fopen`、`getc` 都不是這種。
   >
   > **2-3**【[筆記第四節〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)與〈實驗：成功的呼叫不會把 `errno` 清成 0〉】核心關鍵：
   >
   > 1. `printf` 夾在 `fopen` 失敗和 `perror` 中間，它（或它內部呼叫的函式）可能改掉 `errno`。
   > 2. `perror` 讀的是**當下**的 `errno`，所以可能印出錯的原因，不再是 `fopen` 的錯誤；修法是 `perror` 緊接在失敗後面，或先把 `errno` 存進變數再用。
   >
   > **詳細說明**：成功的函式也可能動 `errno`（標準只保證「失敗時會設」，沒保證「成功時不動」）。本機 glibc 實測（`stdout` 接檔案、`/dev/null`、管線、終端機）`perror` 都還是印 `No such file or directory`，沒有重現；但不能依賴這一點。筆記的 `openfail.c` 先把 `errno` 存進 `saved`、印完再放回去，就是這個原因。另一個問題：`開檔失敗` 印到 `stdout`、`perror` 印到 `stderr`，`stdout` 被重導向時兩行會分開（第五節）——錯誤訊息應該都寫 `stderr`。

3. 下面的 `countch.c` 數一個檔案裡某個字元有幾個。`mkdir adir && ./countch adir a` 印出「`adir: Is a directory`」、結束狀態 1。(1) 錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？(2) 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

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

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **3-1**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉、[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯誤發生在 `fopen` **之後**：`fopen` 成功（kernel 允許用唯讀打開目錄，`openat(…, O_RDONLY) = 3`）。
   > 2. 錯誤發生在迴圈裡**第一次 `getc`** 讀內容的時候：目錄能打開，但不能當一般檔案讀內容。
   >
   > **詳細說明**：本機 `strace -e trace=openat,read ./countch adir a`：`openat(AT_FDCWD, "adir", O_RDONLY) = 3`、`read(3, …, 4096) = -1 EISDIR (Is a directory)`，接著 `perror` 印出 `adir: Is a directory`、`exited with 1`。所以 `fopen` 回傳的不是 `NULL`；`errno` 是 `read` 失敗時設成 21 的。（2026-11-15 依使用者意見兩次改寫核心關鍵 2：題目只問「錯誤在哪一步發生、為什麼」，沒問出錯的過程。原本列在核心關鍵的「底下是 `read` 失敗（`EISDIR`）」「`getc` 回傳 `EOF`、在 `fp` 上記下錯誤」「`ferror(fp)` 事後檢查錯誤記號、`perror` 印出訊息」都移到這裡當補充：`getc` 出錯時回傳 `EOF`、在 `fp` 上記下錯誤記號，`ferror` 事後檢查這個記號，`perror` 再印出訊息。）
   >
   > **3-2**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉、[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 印出 `0 adir`，結束狀態 0。
   > 2. 錯在：錯誤被靜靜吞掉——輸出 `0 adir` 看起來像正常結果（「這個檔案裡沒有 `a`」），結束狀態 0 又告訴呼叫者（shell 的 `&&`、腳本）成功了。
   >
   > **詳細說明**：`getc` 出錯和讀到檔尾都回傳 `EOF`，不檢查 `ferror` 就分不出來，讀取錯誤因此被當成「正常讀完」（這是「為什麼會印 0」的機制，題目沒問，2026-11-11 依使用者意見從核心關鍵移到這裡）。本機實測刪掉 `if (ferror(fp)) { … }` 那段後：`./noferr adir a` 印 `0 adir`、`exit=0`，什麼錯誤訊息都沒有。對照空檔案或沒有 `a` 的檔案，輸出一模一樣，使用者和腳本都分不出來。
4. 情境題：用第 3 題的 `countch`（`./countch 檔名 字元` 把「次數 檔名」用 `printf` 印到 `stdout`、回傳 0；開檔失敗時用 `perror(檔名)` 印到 `stderr`、回傳 1；完整原始碼在第 3 題），`printf 'banana\n' > fruit.txt` 之後執行 `./countch fruit.txt a > result.txt; ./countch nofile.txt a >> result.txt; echo "exit=$?"`。(1) 終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？(2) 用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在）。GNU `wc` 遇到 `nofile.txt` 不會馬上停：兩個好檔案的結果、一行錯誤、`total` 都會印。預測：執行 `wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出`，終端機上會看到哪幾行？`report.txt` 有幾行？決定「寄出」印不印的是哪一個機制？寫一句。（2026-11-22 依新題型改寫：原題是「為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？」）

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **4-1**【[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結果寫-stdout錯誤寫-stderr)〈結果寫 `stdout`，錯誤寫 `stderr`〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 終端機上：`nofile.txt: No such file or directory` 和 `exit=1`；`result.txt` 裡**只有一行**，是第一次執行印的「次數 檔名」（照題目的 `fruit.txt` 是 `3 fruit.txt`）；第二次開檔失敗，`stdout` 沒有輸出，`>>` 沒有附加任何東西。（2026-11-13 改寫：核心是「只有一行、第二次沒附加」，數字依 `fruit.txt` 的內容而定）
   > 2. `>`、`>>` 只把 fd 1（`stdout`）導進檔案；`perror` 寫的是 fd 2（`stderr`），沒被導走，所以還是出現在終端機上。
   >
   > **詳細說明**：本機實測：終端機印 `nofile.txt: No such file or directory`、`exit=1`；`cat result.txt` 是 `3 fruit.txt`。`>>` 是附加，但第二個 `countch` 開檔失敗，沒有寫任何東西到 `stdout`，所以檔案沒有多一行。`exit=1` 是 `$?`，也就是**最後一個**指令（第二個 `countch`）的結束狀態；第一個成功的 0 被蓋掉了。
   >
   > **4-2**【[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉的「為什麼 `wc`、`cat` 遇到一個壞檔案不馬上停」】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 終端機上只有一行 `wc: nofile.txt: No such file or directory`（沒有「寄出」）；`report.txt` 有 3 行（`one.txt`、`nonl.txt`、`total`）。
   > 2. 機制：`wc` 有一個檔案失敗，最後就回傳 1；`&&` 只在左邊的結束狀態是 0 時才執行右邊，所以「寄出」不印。
   >
   > （2026-11-22 依新題型改題，原本的核心關鍵改成說明：不馬上停，是因為使用者要的還是其他檔案的結果，一個壞檔案不該讓好檔案的結果拿不到，所以每個檔案各自處理，壞的印錯誤到 `stderr`、繼續下一個；最後回傳 1，是因為結束狀態是給**呼叫者**（腳本的 `if`、`&&`）判斷的，有一個失敗就回傳 1，呼叫者才知道結果不完整，錯誤不會被吞掉。）
   >
   > **詳細說明**：本機實測 `wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出; echo "exit=$?"`：終端機只印 `wc: nofile.txt: No such file or directory`、`exit=1`；`cat report.txt` 是 ` 1  2 12 one.txt`、` 0  4 17 nonl.txt`、` 1  6 29 total`。錯誤訊息寫 `stderr`（fd 2），沒被 `>` 導進 `report.txt`；`total` 只算讀得到的兩個檔案。如果 `wc` 回傳 0，`&&` 就會把不完整的報告「寄出」——跟第 3-2 題「刪掉 `ferror` 後回傳 0」是同一種錯。
5. 情境題：資料夾裡有 `a.txt`、`b.txt` 兩個檔案，用下面的 `args.c`。(1) `./args '*.txt' *.txt` 的 `argc` 是多少？`argv[1]`～`argv[argc]` 各是什麼？為什麼 `'*.txt'` 和 `*.txt` 的結果不一樣？(2) 誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？(3) 換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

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

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **5-1**【[第二節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗把-argv-一格一格印出來)〈實驗：把 `argv` 一格一格印出來〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `argc` ＝ 4：`argv[0]` ＝ `"./args"`、`argv[1]` ＝ `"*.txt"`、`argv[2]` ＝ `"a.txt"`、`argv[3]` ＝ `"b.txt"`、`argv[4]` ＝ `NULL`（`printf` 的 `%p` 印成 `(nil)`）。
   > 2. 單引號告訴 shell「不要展開」，`*.txt` 原樣變成一格（引號被 shell 拿掉）；沒加引號的 `*.txt` 被 shell 換成符合的檔名，變成兩格。
   >
   > **詳細說明**：本機實測輸出跟上面一樣。程式拿到的字串裡沒有引號：引號是給 shell 看的，shell 用完就拿掉了。
   >
   > **5-2**【[第二節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)〈誰把 `*.txt` 換成檔名：shell，在 `execve` 之前〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. **shell**（bash、zsh）展開的，時間是在呼叫 `execve` **之前**。
   > 2. 程式沒辦法知道：`execve` 交給 kernel 的就是已經展開好的字串陣列，原本打的 `*.txt` 根本沒傳進來，`argv` 只有展開後的結果。
   >
   > **詳細說明**：shell 先展開萬用字元、處理引號、切好每一格，再把陣列交給 `execve`；kernel 把它放到新程式的堆疊上，C 的啟動程式碼再交給 `main` 當 `argv`。
   >
   > **5-3**【[第二節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)〈誰把 `*.txt` 換成檔名：shell，在 `execve` 之前〉的「沒有任何檔案符合時」】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. bash：沒有符合的就把 `*.txt` 原樣傳進去，`argc` ＝ 2、`argv[1]` ＝ `"*.txt"`。
   > 2. zsh：預設報錯 `zsh: no matches found: *.txt`，**程式根本沒有執行**。
   >
   > **詳細說明**：本機實測：`bash -c '../args *.txt'` 印 `argc = 2`、`argv[1] = "*.txt"`、`exit=0`；`zsh -c '../args *.txt'` 印 `zsh:1: no matches found: *.txt`、`exit=1`——這個 1 是 zsh 自己給的，不是 `args` 回傳的。bash 的行為讓 `wc *.txt` 在空資料夾會說 `wc: '*.txt': No such file or directory`。
6. （2026-11-04 課後討論第 1 章延伸）用第 3 題的 `countch.c` 跑 `strace -o tr.txt ./countch fruit.txt n`（`fruit.txt` 用 `printf 'banana\nbandana\n' > fruit.txt` 建、`gcc -Wall countch.c -o countch` 編），`cat -n tr.txt` 裡有下面幾行（行號是 `cat -n` 加的）：(1) 第 4 行和第 36 行各代表什麼結果？為什麼第 36 行不算錯誤？(2) 第 35 行的 `4096` 和 `15` 各是什麼？為什麼兩個數字不一樣？引號裡的字串是傳進去的，還是讀出來的？(3) 第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？(4) 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

   ```text
        4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
       33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
       35	read(3, "banana\nbandana\n", 4096)      = 15
       36	read(3, "", 4096)                       = 0
       40	exit_group(0)                           = ?
       41	+++ exited with 0 +++
   ```

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **6-1**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、〈`countch` 自己用到的 7 個系統呼叫〉、〈`ld.so` 與 libc 初始化的那 30 行〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 第 4 行：`access` **失敗**（`-1 ENOENT`）——`ld.so` 檢查有沒有 `/etc/ld.so.preload` 這個「每支程式都強制預先載入函式庫」的設定檔，`ENOENT` ＝ 沒有這個檔，所以不用預先載入任何東西。
   > 2. 第 36 行：`read` 回傳 **0** ＝ 讀到檔案結尾。
   > 3. 不算錯誤：0 不是代表失敗的回傳值，而是規定好的「沒有資料了」（檔尾），`getc` 因此回傳 `EOF`、迴圈正常結束。
   >
   > **詳細說明**：`strace` 一行的格式是 `名稱(參數…) = 回傳值`；失敗的寫成 `= -1 錯誤碼 (說明)`（glibc 讓函式回傳 −1、把錯誤碼存進 `errno`）。失敗時具體回傳什麼（`read` 是 −1 加錯誤碼）查 `man 2 read` 的 RETURN VALUE 就有，題目只問為什麼 0 不算錯誤，不必寫出 −1（2026-11-12 使用者意見，從核心關鍵移到這裡）。第 4 行雖然是失敗，但對程式沒有影響：這個檔本來就不一定存在。
   >
   > **6-2**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈`countch` 自己用到的 7 個系統呼叫〉`read` 那一列、〈一行的格式〉後面那段】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `4096` 是 `read(fd, buf, count)` 的第 3 個參數 `count`：呼叫者（stdio）要求**最多**讀幾 byte，也就是它的緩衝區大小。
   > 2. `15` 是回傳值：**實際讀到**幾 byte。不一樣是因為檔案只有 15 byte，要 4096 也只給得出 15。
   > 3. 引號裡的字串是**讀出來的**：`strace` 印的是呼叫**完之後**緩衝區的內容，呼叫前那塊記憶體是空的。
   >
   > **詳細說明**：4096 是 stdio 自己決定的：它先 `fstat`（第 34 行）拿檔案的區塊大小（`stat -c %o fruit.txt` 實測 4096），照這個大小配緩衝區。跟「kernel 開一個分頁」無關，`read` 不配記憶體，只把資料複製到呼叫者給的 `buf`。第 36 行再要 4096、拿到 0，就是檔尾。
   >
   > **6-3**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列；正文[第六節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)〈用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `AT_FDCWD` 是 `openat` 的第 1 個參數 `dirfd`：相對路徑（`"fruit.txt"`）從**目前工作目錄**算起。
   > 2. `3` 是 `openat` 回傳的**檔案描述符**（fd），之後 `read`、`close` 都用這個號碼指這個檔。
   > 3. 剛好是 3：0、1、2 已經被 `stdin`、`stdout`、`stderr` 佔了，kernel 給的是**目前沒用到的最小號碼**。
   >
   > **詳細說明**：`openat` 可以給一個目錄的 fd 當起點；給 `AT_FDCWD` 就等於舊的 `open()`。本機實測：在子資料夾裡跑 `../countch fruit.txt n`，`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = -1 ENOENT`——路徑是從目前目錄（子資料夾）算的，那裡沒有 `fruit.txt`。`close(3)` 之後，下一次 `openat` 又可以拿到 3。
   >
   > **6-4**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、`exit_group` 那一列】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `exit_group` **不會返回**（行程直接結束），所以沒有回傳值，`strace` 印 `?`。
   > 2. 第 41 行**不是**系統呼叫，是 **`strace` 自己**報告行程結束、結束狀態 0。
   >
   > **詳細說明**：`exit_group(0)` 的參數 0 才是結束狀態，shell 的 `$?` 拿到的就是它；`?` 跟 shell 的 `$?` 沒有關係，只是 `strace` 表示「沒有回傳值」的寫法。第 41 行是 `strace` 從 kernel 收到「被追蹤的行程結束了」的通知後印的，寫在 `-o tr.txt` 的檔案裡，跟 zsh 無關。
7. （2026-11-04 課後討論第 1 章延伸）情境題：下面的 `savemsg.c` 用 `fopen(…, "w")` 把一行訊息寫進檔案（檔案：[`savemsg.c`](../small-project/s1-08-wc-cat/examples/savemsg/savemsg.c)，編譯：`gcc -Wall savemsg.c -o savemsg`）。執行前 `note.txt` 不存在，`strace -o tr.txt ./savemsg note.txt hello` 裡跟這個檔案有關的是：(1) （2026-11-25 依新題型改寫）第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有。決定 `openat` 要不要第 4 個參數的是哪一個旗標？第 4 個參數是什麼？（原題：「…沒有，為什麼？」）(2) 第一次的 `write` 第一個參數是 `3`，`countch` 最後印結果的 `write(1, "4 fruit.txt\n", 12)` 是 `1`，為什麼不一樣？各寫到哪裡？(3) 預測：一般使用者執行 `./savemsg /etc/passwd hi > out.txt 2> err.txt; echo "exit=$?"`，`out.txt`、`err.txt` 各有幾 byte？`exit=` 多少？`"Permission denied"` 這段字是哪一個函式、根據什麼產生的？寫一句。（2026-11-22 依新題型改寫：原題是「第二次從 `openat` 失敗到第 37 行的 `write`，中間發生了什麼（誰把錯誤碼交給誰、誰印出訊息、為什麼寫到 fd 2）？為什麼程式不必自己寫 `"Permission denied"` 這段字？」）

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

   > **參考答案**（核心關鍵＋詳細說明；7-3 題目 2026-11-10 修正後重出）
   >
   > **7-1**【[第八節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#fopen-的模式)〈`fopen` 的模式〉、[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 旗標是 **`O_CREAT`**；第 4 個參數是**新檔的權限**（`0666`）。
   >
   > **詳細說明**：`"w"` 在檔案不存在時要建立新檔，所以旗標有 `O_CREAT`；`countch` 用 `"r"`（`O_RDONLY`）只讀既有的檔案、不建檔，用不到權限，所以沒有第 4 個參數（2026-11-25 依新題型改寫：這一點從核心關鍵移到詳細說明）。`"w"` 變成 `O_WRONLY|O_CREAT|O_TRUNC`：只寫、不存在就建立、存在就截成 0 byte。`0666` 是「建立時要給的權限」，對已經存在的檔案沒有作用。第 34 行 `fstat` 看到新檔是 `0664` 而不是 `0666`，差在 umask（這裡沒教，題目也不考）。
   >
   > **7-2**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat`、`write` 那兩列】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `write` 的第 1 個參數是 fd：`3` 是 `openat` 開 `note.txt` 回傳的 fd，寫到 `note.txt`。
   > 2. `1` 是 `stdout`，寫到標準輸出（沒有重新導向時是終端機）。
   >
   > **詳細說明**：fd 3 是 0、1、2 之後最小沒用到的號碼；`fprintf(fp, …)` 寫的是 `fp` 底下的 fd 3，`printf` 寫的是 `stdout` 底下的 fd 1。兩者都先進 stdio 緩衝區，`fclose`／`return` 時才一次 `write`。
   >
   > **7-3**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉、[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉最後一段】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `out.txt` 0 byte、`err.txt` 31 byte（`/etc/passwd: Permission denied` 加換行）、`exit=1`。
   > 2. 是 **`perror`** 根據 **`errno`**（`EACCES`，13）查出來的說明字串（查表的是 `strerror`，答 `strerror` 也算對；2026-11-22 補）。
   >
   > （2026-11-22 依新題型改題，原本的核心關鍵改成說明：**kernel** 讓 `openat` 回傳 −1、帶回錯誤碼 `EACCES`；**glibc** 把 `EACCES` 存進 `errno`，讓 `fopen` 回傳 `NULL`；程式看到 `NULL`，呼叫 `perror`，`perror` 讀 `errno`、用 `strerror` 查出說明字串，前面加上參數（檔名）和 `": "`，寫到 `stderr`（fd 2），所以第 37 行是 `write(2, …)`；程式不必自己寫 `"Permission denied"`，因為 kernel 只給一個數字，翻成文字是 `perror`／`strerror` 做的。）
   >
   > **詳細說明**：本機實測：`exit=1`、`wc -c out.txt` 是 `0 out.txt`（`>` 先建好空檔，程式沒寫 `stdout`）、`err.txt` 是 31 byte（跟第 37 行 `write(2, …, 31)` 一樣）。寫到 `stderr` 是 `perror` 固定的行為（錯誤訊息的慣例：結果寫 `stdout`、錯誤寫 `stderr`），跟錯誤是不是 kernel 發出的無關。`strerror(13)` 就是 `"Permission denied"`。第 34～36 行的 `dup`／`fcntl`／`close` 是 `perror` 先檢查 fd 2 的開檔模式（第十節第 6 章），跟這題的主線無關。
