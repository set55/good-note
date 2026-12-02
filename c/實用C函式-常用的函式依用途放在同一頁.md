# 實用 C 函式：常用的函式依用途放在同一頁

> 建立日期：2026-12-01
> 情境：跟[實用 C 工具](./實用C工具-常查的表放在同一頁.md)一樣，使用者想把寫 C 時常用的**函式**依用途集中在一頁，要用的時候直接查；第一個用途是「從標準輸入（stdin）讀資料」（2026-12-01 使用者指定），第二個是「把一塊記憶體填成同一個值：`memset`」、第三個是「一次讀寫一塊：`fread`／`fwrite`」（都是 2026-12-02 使用者指定）。之後使用者指定哪一類實用，再加進來。
> 性質：**參考型，用來查、不是拿來背的**；不出自我測驗、不排複習。
> 對應檔案：本檔，會進 git。每一節是一個用途；課程教過的部分，節開頭的「出處」連回原筆記（**原筆記才是原稿**，原筆記改了這裡要跟著改）；課程還沒教的部分是這一頁新寫的，實驗都在本機（Ubuntu 24.04、x86-64、gcc 13.3、glibc 2.39）跑過。

**一句話結論：先決定「一次要讀多少」——一個 byte 用 `getchar`、一行用 `getline`（或 `fgets`）、一塊用 `fread`、要繞過緩衝直接跟 kernel 要就用 `read(0, …)`；每一種「讀完了」的回傳值都不一樣，對照下面的總表。清記憶體用 `memset(p, 0, 長度)`，長度是 byte 數；要新的一塊全 0 用 `calloc`；清密碼用 `explicit_bzero`。`fread`／`fwrite` 的回傳值是**元素個數**、不是 byte 數，要數 byte 就讓 `size` 是 1；`fwrite` 成功只代表進了緩衝區，`fclose` 的回傳值也要檢查。**

---

## 一、讀標準輸入（stdin）

> 出處：`getchar`／`getc` 與 `EOF` 在[第 8 課第三節〈一次讀一個 byte：`getchar`、`getc`〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#一次讀一個-bytegetchargetc)；「`EOF` 是讀完了還是出錯」在[第 8 課第四節〈`EOF` 有兩種意思：讀完了，或出錯了〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#eof-有兩種意思讀完了或出錯了)；`getc` 底下其實是 `read(0, …)` 在[第 8 課第六節〈用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)。
> `fgets`、`getline`、`scanf`、`fread`、`ungetc`、直接呼叫 `read` 這幾個，**課程還沒教**，下面的說明與實驗是這一頁新寫的。

### 速查總表

| 方法 | 標頭檔 | 原型 | 一次讀多少 | 讀完了（檔案結尾）回傳 | 出錯回傳 | 什麼時候用 |
|---|---|---|---|---|---|---|
| `getchar()`（＝`getc(stdin)`＝`fgetc(stdin)`） | `<stdio.h>` | `int getchar(void);` | 1 個 byte | `EOF`（−1） | `EOF`（−1），另外設 `errno` | 一個字元一個字元處理（`wc`、`cat`） |
| `fgets` | `<stdio.h>` | `char *fgets(char *s, int size, FILE *stream);` | 一行，但**最多 `size − 1` 個 byte**（一行太長就分好幾次） | `NULL`（一個 byte 都沒讀到時） | `NULL` | 一行一行讀、行長有上限、緩衝區想放在堆疊上 |
| `getline` | `<stdio.h>`（POSIX 2008） | `ssize_t getline(char **lineptr, size_t *n, FILE *stream);` | 完整的一行，不管多長（緩衝區不夠它自己 `realloc`） | −1 | −1，另外設 `errno` | 一行一行讀、行長沒上限（**一般首選**） |
| `scanf` | `<stdio.h>` | `int scanf(const char *format, ...);` | 照格式，例如 `%d` 讀一個整數（會跳過前面的空白、換行） | `EOF`（−1，第一個轉換之前就讀完了） | `EOF`（−1）；格式對不上時回傳**成功轉換的個數**（可能是 0） | 讀格式很固定的數字（練習題、競程） |
| `fread` | `<stdio.h>` | `size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);` | 一塊：盡量讀滿 `nmemb` 個（不夠才少） | 比要求的少（最後是 0），用 `feof` 分辨 | 比要求的少，用 `ferror` 分辨 | 二進位資料、整塊讀進來 |
| `read(STDIN_FILENO, …)` | `<unistd.h>`（系統呼叫） | `ssize_t read(int fd, void *buf, size_t count);` | 一塊：**最多** `count` 個，現在有多少就給多少 | 0 | −1，另外設 `errno` | 不要 stdio 的緩衝、要知道每次 kernel 給了多少（pipe、socket） |
| `ungetc` | `<stdio.h>` | `int ungetc(int c, FILE *stream);` | 不讀：把剛讀的 1 個 byte **放回去**，下次再讀到它 | — | `EOF` | 先偷看一個字元再決定怎麼讀（例如判斷是不是數字） |

讀表的方法：拿「讀完了回傳」那一欄寫迴圈的條件。例如 `getline` 那一列寫 −1，迴圈就是 `while ((n = getline(&line, &cap, stdin)) != -1)`；`read` 那一列寫 0、出錯 −1，迴圈就是 `while ((n = read(0, buf, sizeof(buf))) > 0)`，跳出來之後再看 `n` 是 0 還是 −1。

- `STDIN_FILENO` 是 `<unistd.h>` 定義的 0，就是標準輸入的檔案描述元（file descriptor）；`stdin` 是 stdio 包在 fd 0 外面的 `FILE *`。前五種都經過 stdio 的緩衝區，`read` 直接是系統呼叫。
- 回傳 `EOF`／`NULL`／−1 時，「讀完了」和「出錯了」是同一個值，要分辨就照[第 8 課第四節](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#eof-有兩種意思讀完了或出錯了)用 `ferror(stdin)`（或 `feof(stdin)`）；`read` 不經過 stdio，看回傳 0 還是 −1 就分得出來。

### 實驗：同一份輸入，用 7 種方法讀（9 個情境）

`readin.c`（檔案：[`readin.c`](../small-project/s1-08-wc-cat/examples/readin/readin.c)）用第一個參數選讀法，把每一次讀到的內容用雙引號框起來印出（換行印成 `\n`），看得出「一次拿到多少」：

```c
/* readin.c：同一份 stdin，用 7 種方法讀，印出每次讀到什麼 */
#define _GNU_SOURCE		/* 讓 getline 的宣告出現（glibc） */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void show(const char *buf, size_t n)	/* 把讀到的 n 個 byte 印成 "a\n" 的樣子 */
{
	putchar('"');
	for (size_t i = 0; i < n; i++) {
		if (buf[i] == '\n')
			fputs("\\n", stdout);
		else
			putchar(buf[i]);
	}
	putchar('"');
}

static void by_getchar(void)
{
	int c;		/* 一定是 int：要裝 256 種 byte 再加 EOF */

	while ((c = getchar()) != EOF) {
		char ch = (char)c;

		show(&ch, 1);
		putchar(' ');
	}
	putchar('\n');
}

static void by_fgets(void)
{
	char line[4];	/* 故意很小：一行太長會分好幾次讀 */

	while (fgets(line, sizeof(line), stdin) != NULL) {
		show(line, strlen(line));
		putchar(' ');
	}
	putchar('\n');
}

static void by_getline(void)
{
	char *line = NULL;	/* 交給 getline 用 malloc 配置、不夠就 realloc */
	size_t cap = 0;
	ssize_t n;

	while ((n = getline(&line, &cap, stdin)) != -1) {
		show(line, (size_t)n);
		printf("(n=%zd cap=%zu) ", n, cap);
	}
	putchar('\n');
	free(line);
}

static void by_scanf(void)
{
	int x;
	int r;

	while ((r = scanf("%d", &x)) == 1)
		printf("%d ", x);
	printf("(最後回傳 %d)\n", r);
}

static void by_fread(void)
{
	char buf[3];
	size_t n;

	while ((n = fread(buf, 1, sizeof(buf), stdin)) > 0) {
		show(buf, n);
		printf("(n=%zu) ", n);
	}
	putchar('\n');
}

static void by_read(void)
{
	char buf[3];
	ssize_t n;

	while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0) {
		show(buf, (size_t)n);
		printf("(n=%zd) ", n);
	}
	printf("(最後回傳 %zd)\n", n);
}

static void by_ungetc(void)
{
	int c = getchar();

	printf("先讀到 '%c'，放回去；", c);
	ungetc(c, stdin);
	printf("再讀一次是 '%c'\n", getchar());
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "用法：%s getchar|fgets|getline|scanf|fread|read|ungetc\n", argv[0]);
		return 2;
	}
	if (strcmp(argv[1], "getchar") == 0)
		by_getchar();
	else if (strcmp(argv[1], "fgets") == 0)
		by_fgets();
	else if (strcmp(argv[1], "getline") == 0)
		by_getline();
	else if (strcmp(argv[1], "scanf") == 0)
		by_scanf();
	else if (strcmp(argv[1], "fread") == 0)
		by_fread();
	else if (strcmp(argv[1], "read") == 0)
		by_read();
	else if (strcmp(argv[1], "ungetc") == 0)
		by_ungetc();
	else
		return 2;
	return 0;
}
```

```sh
gcc -Wall -Wextra readin.c -o readin
```

下面的輸入大多是 `printf 'ab\ncdefg\n'`：兩行，第一行 `ab`、第二行 `cdefg`，共 9 個 byte。

**① `getchar`：一次 1 個 byte，換行也是一個 byte**

```sh
printf 'ab\ncdefg\n' | ./readin getchar
```

```text
"a" "b" "\n" "c" "d" "e" "f" "g" "\n" 
```

- 9 個 byte 讀了 9 次，`\n` 跟一般字元一樣是一個 byte。
- 看起來一次一個 byte，其實 stdio 底下是一次 `read` 一大塊（4096 byte）進緩衝區，`getchar` 再從緩衝區一個一個拿（[第 8 課第六節](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)用 `strace` 看過）。

**② `fgets`：一次一行，但緩衝區只有 4 byte 時一行會被切開**

```sh
printf 'ab\ncdefg\n' | ./readin fgets
```

```text
"ab\n" "cde" "fg\n" 
```

- `line` 是 4 byte，`fgets` 最多讀 3 個 byte（留 1 格放結尾的 `'\0'`）：第一行 `ab\n` 剛好 3 個，一次讀完；第二行 `cdefg\n` 有 6 個，被切成 `cde` 和 `fg\n` 兩次。
- 判斷「這一行讀完了沒」要看讀到的最後一個字元是不是 `\n`：`cde` 沒有，表示這一行還沒完。
- `fgets` 會把 `\n` 留在字串裡；要去掉常見寫法是 `line[strcspn(line, "\n")] = '\0';`。

**③ `getline`：一次完整的一行，長度它自己顧**

```sh
printf 'ab\ncdefg\n' | ./readin getline
```

```text
"ab\n"(n=3 cap=120) "cdefg\n"(n=6 cap=120) 
```

- 每次都是完整的一行（含 `\n`），回傳值 `n` 是這一行的 byte 數。
- `line` 一開始是 `NULL`、`cap` 是 0，`getline` 自己 `malloc`；`cap=120` 是 glibc 第一次配置的大小（實作細節，不保證）。行比 `cap` 長時它會 `realloc` 變大，所以**用完要 `free(line)`**，而且只需要在迴圈結束後 `free` 一次。

**④ `fgets` 和 `getline` 遇到資料裡有 `'\0'`：只有 `getline` 數得對**

```sh
printf 'a\0b\n' | ./readin fgets | od -c
```

```text
0000000   "   a   "       "   \   n   "      \n
0000012
```

```sh
printf 'a\0b\n' | ./readin getline | od -c
```

```text
0000000   "   a  \0   b   \   n   "   (   n   =   4       c   a   p   =
0000020   1   2   0   )      \n
0000026
```

- 輸入是 `a`、`\0`、`b`、`\n` 4 個 byte。`fgets` 其實讀進了 `a\0b`，但它不回報讀了幾個，只能用 `strlen` 算，`strlen` 碰到 `\0` 就停，所以第一次只印出 `"a"`，`b` 不見了。
- `getline` 回傳 `n=4`，照長度印，4 個 byte 一個不少（`od -c` 第 1 行的 `\0`）。讀的可能是二進位資料時，用回傳值，不要用 `strlen`。

**⑤ `scanf("%d")`：回傳成功轉換的個數，碰到不是數字的就停**

```sh
printf '12 34\n56 x 78\n' | ./readin scanf
```

```text
12 34 56 (最後回傳 0)
```

```sh
printf '12 34\n' | ./readin scanf
```

```text
12 34 (最後回傳 -1)
```

- 第一個：`%d` 會跳過空白和換行，讀到 12、34、56；碰到 `x` 轉不成整數，回傳 **0**（格式對不上），迴圈停在這裡，`x` 和後面的 `78` 還留在 stdin 裡沒讀。
- 第二個：讀完 12、34 之後已經到檔案結尾，回傳 **−1**（`EOF`）。
- 所以迴圈條件要寫 `== 1`（期望轉換的個數），不要寫 `!= EOF`：寫 `!= EOF` 的話，碰到 `x` 會一直回傳 0、`x` 一直沒被讀走，變成無窮迴圈。

**⑥ `fread` 和 `read`：資料一次全到時，兩個看起來一樣**

```sh
printf 'ab\ncdefg\n' | ./readin fread
```

```text
"ab\n"(n=3) "cde"(n=3) "fg\n"(n=3) 
```

```sh
printf 'ab\ncdefg\n' | ./readin read
```

```text
"ab\n"(n=3) "cde"(n=3) "fg\n"(n=3) (最後回傳 0)
```

- `buf` 是 3 byte，兩個都是每 3 個 byte 一塊，不管換行（`fread`、`read` 不認行）。
- `read` 讀完最後一塊後再呼叫一次，回傳 **0** 表示檔案結尾。

**⑦ `fread` 和 `read`：資料分兩次到，差別就出來了**

```sh
(printf 'ab'; sleep 1; printf 'cd\n') | ./readin read    # 先送 ab，隔 1 秒再送 cd\n
```

```text
"ab"(n=2) "cd\n"(n=3) (最後回傳 0)
```

```sh
(printf 'ab'; sleep 1; printf 'cd\n') | ./readin fread
```

```text
"abc"(n=3) "d\n"(n=2) 
```

- `read` 是「現在有多少就給多少」：第一次呼叫時 pipe 裡只有 `ab`，就回傳 2（**短讀**，short read），不會等湊滿 3 個。這不是錯誤，所以用 `read` 一定要看回傳值，不能假設讀滿了。
- `fread` 會替你重複呼叫 `read`，直到湊滿 `nmemb` 個或碰到結尾：第一次等到 `cd\n` 來了，湊出 `abc`；最後只剩 `d\n` 2 個 byte，回傳 2。

**⑧ `ungetc`：把讀到的 byte 放回去**

```sh
printf 'ab\ncdefg\n' | ./readin ungetc
```

```text
先讀到 'a'，放回去；再讀一次是 'a'
```

- 放回去的是 stdio 緩衝區，不是 pipe 或檔案；C 標準只保證能連續放回 **1 個** byte。

**⑨ 空的輸入：每一種第一次就是「讀完了」**

```sh
./readin read < /dev/null
```

```text
(最後回傳 0)
```

- `/dev/null` 一讀就是檔案結尾：`read` 第一次就回傳 0；換成 `getchar` 是 `EOF`、`fgets` 是 `NULL`、`getline` 是 −1（`./readin fgets < /dev/null` 只印一個空行）。

### 不要用的寫法

| 寫法 | 為什麼不能用 | 改用 |
|---|---|---|
| `gets(buf)` | 不知道 `buf` 多大，一行太長就越界寫；C11 已經把它從標準移除，glibc 的標頭檔也不再宣告它（gcc 報 `implicit declaration of function ‘gets’; did you mean ‘fgets’?`） | `fgets(buf, sizeof(buf), stdin)` 或 `getline` |
| `scanf("%s", buf)` | `%s` 沒寫寬度，跟 `gets` 一樣不知道 `buf` 多大 | 寫寬度：`char buf[16]; scanf("%15s", buf);`（留 1 格給 `'\0'`），或整行用 `getline` 讀進來再處理 |
| `char c = getchar();` | `char` 裝不下 257 種值（256 種 byte＋`EOF`），見[第 8 課第三節〈錯誤示範：用 `char` 接 `getchar()`〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#錯誤示範用-char-接-getchar) | `int c = getchar();` |
| `while (!feof(stdin)) { fgets(…); … }` | `feof` 要等**讀過頭**才變真：最後一行讀完時它還是假，迴圈多跑一次，`fgets` 回傳 `NULL`，`line` 卻還是上一行的內容，最後一行被處理兩次 | 用讀取函式自己的回傳值當迴圈條件：`while (fgets(…) != NULL)` |
| `fflush(stdin)` | C 標準只定義 `fflush` 用在**輸出**；用在輸入是未定義行為，glibc 的行為跟 Windows 的不一樣 | 要丟掉這一行剩下的字：`while ((c = getchar()) != '\n' && c != EOF);` |

### 能讀 stdin 的函式完整有哪些

上面的總表與實驗涵蓋 9 個（`getchar`、`getc`、`fgetc` 是同一組，加上 `fgets`、`getline`、`scanf`、`fread`、`read`、`ungetc`）。全部列出來：

| 來源 | 函式 | 這一頁 |
|---|---|---|
| `man 3 stdio` 的 59 個裡（清單在[第 8 課第八節〈`<stdio.h>` 的完整清單在哪〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#stdioh-的完整清單在哪)），12 個 | `fgetc`、`getc`、`getchar`、`ungetc`、`fgets`、`fread`、`scanf`、`fscanf`、`vscanf`、`vfscanf`，加上 `getw`（讀一個 `int` 的二進位，舊介面）、`gets`（不能用） | `fscanf(stdin, …)` 等於 `scanf`；`vscanf`、`vfscanf` 是收 `va_list` 的版本，寫自己的包裝函式才用到 |
| POSIX 2008，不在 `man 3 stdio` 的清單裡，2 個 | `getline`、`getdelim`（`getdelim(&line, &cap, ',', stdin)`：用 `,` 代替 `\n` 當一行的結尾） | `getline` 有實驗 |
| 系統呼叫，2 個 | `read`，以及一次讀進好幾個緩衝區的 `readv`（`man 2 readv`） | `read` 有實驗 |
| 寬字元（`wchar_t`）版本 | `getwchar`、`fgetwc`、`getwc`、`ungetwc`、`fgetws`、`wscanf`、`fwscanf`（`man 3 getwchar`、`man 3 fgetws`、`man 3 wscanf`） | 沒有實驗；kernel 與系統程式幾乎不用 |

每個函式的細節看 man page：stdio 的是 `man 3 <函式名>`（`man 3 fgetc` 一頁講 `fgetc`、`fgets`、`getc`、`getchar`、`ungetc`），系統呼叫是 `man 2 read`。

---

## 二、把一塊記憶體填成同一個值（清 0）：`memset`

> 出處：`memset` 在[第 10 課第二節〈實驗：同樣四個欄位，換個順序就差 8 byte〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#實驗同樣四個欄位換個順序就差-8-byte)用過（先填成 `0xaa` 才看得出 padding），[第 11 課第二節](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#二malloccallocreallocfree)教了 `calloc`「全部清成 0」（實驗在[〈`malloc` 不清 0、`calloc` 清 0〉](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#實驗malloc-不清-0calloc-清-0realloc-會搬家)）。
> `memset` 自己的規則（一次填一個 byte）、`explicit_bzero` 與「清 0 被最佳化掉」，**課程還沒教**，下面的說明與實驗是這一頁新寫的。

### 速查總表

| 方法 | 標頭檔 | 原型 | 填什麼 | 回傳 | 什麼時候用 |
|---|---|---|---|---|---|
| `memset` | `<string.h>` | `void *memset(void *s, int c, size_t n);` | 從 `s` 開始的 `n` 個 **byte**，每個 byte 都填 `(unsigned char)c` | `s` | 清 0（最常見），或把 `char` 陣列填成同一個字元 |
| `calloc` | `<stdlib.h>` | `void *calloc(size_t n, size_t size);` | 新配置的 `n * size` 個 byte 全部是 0 | 新位址；失敗或 `n * size` 溢位回傳 `NULL` | 要一塊**新的、全 0** 的記憶體（＝ `malloc` ＋ `memset(…, 0, …)`，還多檢查溢位） |
| `= {0}` 初始化 | （語法） | `struct x v = {0};`、`int a[8] = {0};` | 宣告時：寫出的成員照給的值，**沒寫到的成員都是 0** | — | 宣告區域變數時順便清 0 |
| `explicit_bzero` | `<string.h>`（glibc 2.25 起） | `void explicit_bzero(void *s, size_t n);` | `n` 個 byte 填 0 | 沒有 | 清掉密碼、金鑰：**保證不會被最佳化掉** |
| `bzero` | `<strings.h>` | `void bzero(void *s, size_t n);` | `n` 個 byte 填 0 | 沒有 | **不要用**：POSIX 2008 已經刪掉，用 `memset(s, 0, n)` |
| `wmemset` | `<wchar.h>` | `wchar_t *wmemset(wchar_t *s, wchar_t c, size_t n);` | `n` 個 `wchar_t`（本機一個 4 byte），每個填 `c` | `s` | 寬字元字串；kernel 與系統程式幾乎不用 |

讀表的方法：`memset` 那一列寫的是「**每個 byte** 填 `(unsigned char)c`」，所以 `c` 只有最低 8 位有用，而且拿它填 `int` 陣列時，每個 `int` 的 4 個 byte 都是同一個值（下面實驗的第 2 行）。

- `memset` 的第三個參數是 **byte 數**，不是元素個數：清 `int a[4]` 要寫 `memset(a, 0, sizeof(a))`（16），不是 4。
- 全部 byte 都是 0 的 `double` 是 0.0、指標是 `NULL`：C 標準沒有保證這兩件事，但 x86-64 Linux 上都成立（實驗第 6 行），kernel 也依賴這一點（`kzalloc` 給的 `struct` 裡的指標直接當 `NULL` 用）。

### 實驗：`memset` 一次填一個 byte（7 個情境）

`memfill.c`（檔案：[`memfill.c`](../small-project/s1-11-malloc-list/examples/memset/memfill.c)）完整原始碼：

```c
/* memfill.c：memset 一次填一個 byte；填 0 以外的值、指標的 sizeof */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void show(const char *what, const int *a)
{
	printf("%-24s %d %d %d %d  (a[0] = %#x)\n", what, a[0], a[1], a[2], a[3],
	       (unsigned int)a[0]);
}

int main(void)
{
	int a[4];
	double d[2];
	int *ptrs[2];
	char *p = malloc(16);

	if (!p)
		return 1;

	memset(a, 0, sizeof(a));
	show("memset(a, 0, ...)", a);
	memset(a, 1, sizeof(a));
	show("memset(a, 1, ...)", a);
	memset(a, -1, sizeof(a));
	show("memset(a, -1, ...)", a);
	memset(a, 0x1ff, sizeof(a));
	show("memset(a, 0x1ff, ...)", a);
	memset(a, 0, 2 * sizeof(a[0]));
	show("memset(a, 0, 2 * 4)", a);

	memset(d, 0, sizeof(d));
	memset(ptrs, 0, sizeof(ptrs));
	printf("double 全 0 byte = %g，指標全 0 byte == NULL：%d\n", d[0], ptrs[0] == NULL);

	memset(p, '.', 16);
	memset(p, 'A', sizeof(p));	/* 錯：sizeof(p) 是指標的大小 */
	printf("sizeof(p) = %zu，p = %.16s\n", sizeof(p), p);

	free(p);
	return 0;
}
```

```sh
gcc -Wall -Wextra memfill.c -o memfill && ./memfill
```

```text
memfill.c: In function ‘main’:
memfill.c:38:30: warning: argument to ‘sizeof’ in ‘memset’ call is the same expression as the destination; did you mean to provide an explicit length? [-Wsizeof-pointer-memaccess]
   38 |         memset(p, 'A', sizeof(p));      /* 錯：sizeof(p) 是指標的大小 */
memset(a, 0, ...)        0 0 0 0  (a[0] = 0)
memset(a, 1, ...)        16843009 16843009 16843009 16843009  (a[0] = 0x1010101)
memset(a, -1, ...)       -1 -1 -1 -1  (a[0] = 0xffffffff)
memset(a, 0x1ff, ...)    -1 -1 -1 -1  (a[0] = 0xffffffff)
memset(a, 0, 2 * 4)      0 0 -1 -1  (a[0] = 0)
double 全 0 byte = 0，指標全 0 byte == NULL：1
sizeof(p) = 8，p = AAAAAAAA........
```

- 第 1～3 行是編譯時的警告：gcc 看到 `memset(p, 'A', sizeof(p))` 的長度是「目的地自己的 `sizeof`」，而 `p` 是指標，猜你寫錯了。
- `memset(a, 1, …)` 得到 16843009，不是 1：每個 byte 都是 `0x01`，一個 `int` 是 `0x01010101`。**想把 `int` 陣列填成 1，`memset` 做不到，要寫迴圈**。
- `memset(a, -1, …)` 得到 −1：每個 byte 是 `0xff`，4 個 `0xff` 剛好是 −1（二補數）。所以「填 0」和「填 −1」是 `memset` 對 `int` 唯二能直接用的值。
- `memset(a, 0x1ff, …)` 跟 −1 一樣：`c` 先轉成 `unsigned char`，只留最低 8 位 `0xff`。
- `memset(a, 0, 2 * 4)` 只清了前 2 個 `int`（8 個 byte），後面兩個還是上一行的 −1：長度是 byte 數。
- 最後一行：`sizeof(p)` 是 8（指標的大小），只填了 8 個 `A`，後面 8 個還是 `.`。要填 16 個就寫 16，或用陣列的 `sizeof`（陣列和指標的差別見[第 3 課第三節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#三陣列名稱什麼時候變成指標什麼時候不會)）。

### 實驗：清掉密碼的 `memset` 被 `-O2` 刪掉了

`wipe.c`（檔案：[`wipe.c`](../small-project/s1-11-malloc-list/examples/memset/wipe.c)）完整原始碼。兩個函式一模一樣，只差最後清掉 `pw` 用的是 `memset` 還是 `explicit_bzero`：

```c
/* wipe.c：用完的密碼要清掉；-O2 會把最後那個 memset 刪掉，explicit_bzero 不會 */
#include <stdio.h>
#include <string.h>

int check_memset(const char *input)
{
	char pw[32];
	int ok;

	snprintf(pw, sizeof(pw), "%s", "hunter2");	/* 假裝從檔案讀到密碼 */
	ok = strcmp(input, pw) == 0;
	memset(pw, 0, sizeof(pw));	/* 想清掉堆疊上的密碼 */
	return ok;
}

int check_explicit(const char *input)
{
	char pw[32];
	int ok;

	snprintf(pw, sizeof(pw), "%s", "hunter2");
	ok = strcmp(input, pw) == 0;
	explicit_bzero(pw, sizeof(pw));	/* 保證不會被最佳化掉 */
	return ok;
}

int main(int argc, char *argv[])
{
	const char *in = argc > 1 ? argv[1] : "";

	printf("%d %d\n", check_memset(in), check_explicit(in));
	return 0;
}
```

```sh
gcc -Wall -Wextra -O2 -c wipe.c -o wipe.o && objdump -dr --no-show-raw-insn wipe.o | grep -A1 "call" | grep "R_X86"
```

```text
			2a: R_X86_64_PLT32	strcmp-0x4
			4c: R_X86_64_PLT32	__stack_chk_fail-0x4
			7f: R_X86_64_PLT32	strcmp-0x4
			93: R_X86_64_PLT32	__explicit_bzero_chk-0x4
			b7: R_X86_64_PLT32	__stack_chk_fail-0x4
			1e: R_X86_64_PLT32	check_explicit-0x4
			28: R_X86_64_PLT32	check_memset-0x4
			3f: R_X86_64_PLT32	__printf_chk-0x4
```

- 前兩行是 `check_memset`（位址 `0x0`～`0x4f`）呼叫的函式：只有 `strcmp` 和堆疊保護的 `__stack_chk_fail`，**沒有 `memset`**。
- 第 3～5 行是 `check_explicit`：多了 `__explicit_bzero_chk`（`explicit_bzero` 加上 FORTIFY 檢查的版本，FORTIFY 見[第 12 課第七節](./前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.md#七字串函式的陷阱)）。
- 最後三行是 `main`（`-O2` 把它放在另一個區段 `.text.startup`，位址從 0 重新算）：呼叫兩個函式和 `printf`（FORTIFY 版 `__printf_chk`）。
- 原因：`pw` 是區域變數，`memset` 之後函式就 `return`，再也沒有人讀 `pw`。C 標準允許編譯器刪掉「寫了之後沒人讀」的寫入（dead store），所以 `-O2` 把整個 `memset` 刪了，密碼 `hunter2` 留在堆疊上。`explicit_bzero` 的規定就是「不准刪」。
- 同一支程式用 `-O0` 編（`gcc -O0 -c wipe.c` 再同樣看 `objdump -dr`），`check_memset` 裡有 `R_X86_64_PLT32 memset-0x4`，`memset` 還在：只有開最佳化才會刪。
- 一般的清 0（清完之後還會用到那塊記憶體）用 `memset` 沒問題；只有「清完就不再用、但內容不能留著」（密碼、金鑰）才需要 `explicit_bzero`。

### kernel 裡的對應

| kernel | 對應 C 函式庫的 | 說明 |
|---|---|---|
| `memset` | `memset` | 同樣的介面（宣告在 [`include/linux/string.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/string.h)） |
| `memset16`、`memset32`、`memset64` | （沒有） | 一次填一個 2／4／8 byte 的值：要把 `u32` 陣列填成 1，用 `memset32(p, 1, n)`（`n` 是**個數**），解決上面「`memset` 填不出 1」的問題 |
| `memzero_explicit` | `explicit_bzero` | 同一個檔案裡：`memset(s, 0, count)` 之後加一個 `barrier_data(s)`，讓編譯器不能刪掉前面的 `memset`；註解寫明「通常用 `memset()` 就好，只有在作用域結束時清掉**區域**資料才需要它」 |
| `kzalloc` | `calloc` | `kmalloc` 加上 `__GFP_ZERO` 旗標：配置的記憶體先清成 0 |

### 不要用的寫法

| 寫法 | 為什麼不能用 | 改用 |
|---|---|---|
| `memset(a, 1, sizeof(a))` 想把 `int` 陣列填成 1 | 一次填一個 byte，得到 `0x01010101`（16843009） | 寫迴圈；kernel 用 `memset32` |
| `memset(p, 0, sizeof(p))`（`p` 是指標） | 只清了 8 個 byte（指標的大小）；gcc 有 `-Wsizeof-pointer-memaccess` 警告 | 寫出真正的長度：`memset(p, 0, n * sizeof(*p))` |
| `memset(p, 0, n)`，`p` 是 `int *`、`n` 是元素個數 | 第三個參數是 byte 數，只清了四分之一 | `memset(p, 0, n * sizeof(*p))` |
| `memset(p, n, 0)`（第 2、3 個參數寫反） | 長度 0，什麼都沒做；gcc 有 `-Wmemset-transposed-args` 警告（`‘memset’ used with constant zero length parameter; this could be due to transposed parameters`） | `memset(p, 0, n)` |
| `malloc(n * size)` 再 `memset(…, 0, n * size)` | 乘法溢位時配到很小的一塊，`memset` 卻照小的長度清，之後越界用（[第 11 課第二節](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#二malloccallocreallocfree)） | `calloc(n, size)`：會檢查溢位 |
| 用 `memset` 清掉密碼、金鑰後就不再用 | `-O2` 會把它刪掉（上面的實驗） | `explicit_bzero`；kernel 用 `memzero_explicit` |
| `bzero(p, n)` | POSIX 2008 已經刪掉，只為了舊程式還留著 | `memset(p, 0, n)` |

### 填值的函式完整有哪些

上面的總表涵蓋 6 個方法（`memset`、`calloc`、`= {0}`、`explicit_bzero`、`bzero`、`wmemset`）。全部列出來：

| 來源 | 函式 | 這一頁 |
|---|---|---|
| C 標準 `<string.h>`，1 個 | `memset` | 有實驗 |
| C 標準 `<wchar.h>`，1 個 | `wmemset` | 只在總表 |
| C 標準 `<stdlib.h>`，1 個 | `calloc`（配置時就清 0） | 第 11 課有實驗 |
| C23 新增，1 個 | `memset_explicit`（跟 `explicit_bzero` 同目的，可以填任意值）；**本機 glibc 2.39 還沒有**（`gcc -std=gnu2x` 呼叫它得到 `implicit declaration of function ‘memset_explicit’`） | 沒有實驗 |
| glibc／BSD 擴充，2 個 | `explicit_bzero`（`<string.h>`）、`bzero`（`<strings.h>`，已過時） | `explicit_bzero` 有實驗 |

每個函式的細節看 man page：`man 3 memset`、`man 3 bzero`（一頁講 `bzero` 和 `explicit_bzero`）、`man 3 wmemset`、`man 3 calloc`。

---

## 三、一次讀寫一塊：`fread`／`fwrite`

> 出處：`fread`、`fwrite` 在[第 8 課第八節〈`<stdio.h>` 的完整清單在哪〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#stdioh-的完整清單在哪)只列了名字（「一次一塊」那一類）；stdio 有緩衝區在[第 8 課第五節〈輸出順序為什麼會變：`stdout` 有緩衝、`stderr` 沒有〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#輸出順序為什麼會變stdout-有緩衝stderr-沒有)；「回傳值說失敗、要再分是讀完了還是出錯」在[第 8 課第四節〈`EOF` 有兩種意思：讀完了，或出錯了〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#eof-有兩種意思讀完了或出錯了)。
> 從 stdin 用 `fread` 讀、跟 `read` 的差別，在本頁[第一節〈實驗：同一份輸入，用 7 種方法讀（9 個情境）〉](#實驗同一份輸入用-7-種方法讀9-個情境)的 ⑥ ⑦。`fread`／`fwrite` 自己的規則（回傳的是元素個數、最後不滿一個元素、什麼時候才真的 `write`），**課程還沒教**，下面的說明與實驗是這一頁新寫的。

### 速查總表

| 函式 | 標頭檔 | 原型 | 做什麼 | 回傳 | 什麼時候用 |
|---|---|---|---|---|---|
| `fwrite` | `<stdio.h>` | `size_t fwrite(const void *ptr, size_t size, size_t n, FILE *stream);` | 從 `ptr` 起取 `size × n` 個 byte，照記憶體裡的順序**原樣**交給 `stream`（先進 stdio 的緩衝區） | 寫成功的**元素個數**（不是 byte 數）；小於 `n` 就是出錯 | 寫二進位資料（一個 `struct`、一個陣列）、寫不是字串的 byte（裡面可能有 `'\0'`） |
| `fread` | `<stdio.h>` | `size_t fread(void *ptr, size_t size, size_t n, FILE *stream);` | 從 `stream` 讀最多 `size × n` 個 byte，原樣放進從 `ptr` 開始的記憶體 | 讀到的**完整元素個數**；小於 `n` 是讀完了**或**出錯，用 `feof`／`ferror` 分 | 讀二進位資料；`cat` 這種「一塊一塊搬」的程式 |
| `fflush` | `<stdio.h>` | `int fflush(FILE *stream);` | 把緩衝區裡還沒寫出去的立刻 `write` | 0；出錯 `EOF` | 寫完一段、要讓別人（另一個行程、另一個 fd）馬上看到 |
| `feof`／`ferror` | `<stdio.h>` | `int feof(FILE *stream);`、`int ferror(FILE *stream);` | 問這個 `FILE *` 是不是讀到結尾了／是不是出過錯 | 非 0 ＝ 是 | `fread` 回傳小於 `n` 之後，分辨是哪一種 |
| `write`／`read` | `<unistd.h>` | `ssize_t write(int fd, const void *buf, size_t count);`、`ssize_t read(int fd, void *buf, size_t count);` | 系統呼叫：直接跟 kernel 要，沒有緩衝區 | **byte 數**；出錯 −1 並設 `errno`；`read` 讀完了回 0 | 用 fd 而不是 `FILE *` 的時候（第一節 ⑦） |

讀表的方法：`fread`／`fwrite` 的 `size` 和 `n` 只決定「回傳值用什麼當單位」，實際搬的 byte 數永遠是 `size × n`。`man 3 fread`〈RETURN VALUE〉：「This number equals the number of bytes transferred only when size is 1」（只有 `size` 是 1 時，回傳值才等於 byte 數）。

- 檢查有沒有寫成功，拿回傳值跟**同一個 `n`** 比：`if (fwrite(&x, sizeof(x), 1, f) != 1)`。
- `fwrite` 不會轉換任何東西：寫 `int` 不會變成文字（那是 `fprintf` 的事），也不會調整 byte 順序。
- `fwrite` 回傳成功只代表「進了緩衝區」，真正寫進檔案是之後的 `write`；那時出錯要看 `fflush` 或 `fclose` 的回傳值。

### 實驗：回傳值的單位、最後不滿一個元素、寫錯方向、`struct` 的 padding（4 個情境）

`blockio.c`（檔案：[`blockio.c`](../small-project/s1-08-wc-cat/examples/blockio/blockio.c)）完整原始碼：

```c
/* blockio.c：fread／fwrite 的回傳值是「元素個數」；最後不滿一個元素；寫錯方向；struct 連 padding 一起寫 */
#include <errno.h>
#include <stdio.h>
#include <string.h>

struct rec {
	char tag;
	int val;
};

static void dump(const char *path)
{
	FILE *f = fopen(path, "rb");
	int c;

	if (!f)
		return;
	printf("  %s 的內容：", path);
	while ((c = getc(f)) != EOF)
		printf(" %02x", c);
	printf("\n");
	fclose(f);
}

int main(void)
{
	const char *s = "0123456789";
	char buf[24];
	size_t r;
	FILE *f;

	/* ① 同樣寫 10 個 byte，回傳值的單位不同 */
	f = fopen("ten.bin", "wb");
	if (!f)
		return 1;
	printf("① fwrite(s, 1, 10) = %zu\n", fwrite(s, 1, 10, f));
	printf("① fwrite(s, 10, 1) = %zu\n", fwrite(s, 10, 1, f));
	fclose(f);

	/* ② 檔案 20 byte，一個元素 8 byte、要 3 個（24 byte）：只回 2 */
	f = fopen("ten.bin", "rb");
	if (!f)
		return 1;
	memset(buf, '.', sizeof(buf));
	r = fread(buf, 8, 3, f);
	printf("② fread(buf, 8, 3) = %zu，feof = %d，ferror = %d，buf = %.24s\n",
	       r, feof(f) != 0, ferror(f) != 0, buf);
	fclose(f);

	/* ③ 寫錯方向：對 "rb" 的 FILE * 寫、對 "wb" 的讀 */
	f = fopen("ten.bin", "rb");
	if (!f)
		return 1;
	errno = 0;
	r = fwrite(s, 1, 10, f);
	printf("③ 對 \"rb\" 寫：fwrite = %zu，ferror = %d，errno = %s\n",
	       r, ferror(f) != 0, strerror(errno));
	fclose(f);
	f = fopen("out.bin", "wb");
	if (!f)
		return 1;
	errno = 0;
	r = fread(buf, 1, 10, f);
	printf("③ 對 \"wb\" 讀：fread = %zu，ferror = %d，errno = %s\n",
	       r, ferror(f) != 0, strerror(errno));
	fclose(f);

	/* ④ 整個 struct 寫出去：padding 也一起寫 */
	struct rec in, out;

	memset(&out, 0xaa, sizeof(out));	/* 先把 padding 填成 0xaa，看得出來 */
	out.tag = 'A';
	out.val = 0;
	f = fopen("rec.bin", "wb");
	if (!f)
		return 1;
	printf("④ sizeof(struct rec) = %zu，fwrite = %zu\n", sizeof(out),
	       fwrite(&out, sizeof(out), 1, f));
	fclose(f);
	dump("rec.bin");
	f = fopen("rec.bin", "rb");
	if (!f)
		return 1;
	r = fread(&in, sizeof(in), 1, f);
	printf("④ 讀回來：fread = %zu，tag = %c，val = %d\n", r, in.tag, in.val);
	fclose(f);
	return 0;
}
```

```sh
gcc -Wall -Wextra blockio.c -o blockio && ./blockio
```

```text
① fwrite(s, 1, 10) = 10
① fwrite(s, 10, 1) = 1
② fread(buf, 8, 3) = 2，feof = 1，ferror = 0，buf = 01234567890123456789....
③ 對 "rb" 寫：fwrite = 0，ferror = 1，errno = Bad file descriptor
③ 對 "wb" 讀：fread = 0，ferror = 1，errno = Bad file descriptor
④ sizeof(struct rec) = 8，fwrite = 1
  rec.bin 的內容： 41 aa aa aa 00 00 00 00
④ 讀回來：fread = 1，tag = A，val = 0
```

- 第 1、2 行：兩次都寫了 10 個 byte（檔案變成 20 byte），回傳值一個是 10、一個是 1：`size` 是 1 時算 byte，`size` 是 10 時算「幾個 10 byte 的元素」。
- 第 3 行：檔案只有 20 byte，要 3 個 8 byte 的元素（24 byte），回傳 **2**。但 `buf` 裡是 `0123456789…` 整整 20 個 byte：最後那個不滿一個元素的 `6789` **也讀進來了、只是沒算進回傳值**，最後 4 格還是原本的 `.`。所以「最後一塊不滿」的資料要用 `size = 1` 讀才數得到 byte 數（[第一節 ⑥](#實驗同一份輸入用-7-種方法讀9-個情境) 就是這樣寫）。`feof = 1`、`ferror = 0`：回傳值小於 `n` 是因為讀完了，不是出錯。
- 第 4、5 行：`"rb"` 開的檔案底下是 `O_RDONLY` 的 fd，`fwrite` 最後的 `write` 被 kernel 拒絕，`errno` 是 `EBADF`（Bad file descriptor）；反過來對 `"wb"` 的讀也一樣。回傳 0、`ferror` 變成 1。
- 第 6～8 行：`struct rec` 是 `char`＋`int`，`int` 要對齊 4，中間有 3 byte 的 padding（[第 10 課第二節〈實驗：同樣四個欄位，換個順序就差 8 byte〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#實驗同樣四個欄位換個順序就差-8-byte)），所以 `sizeof` 是 8。`fwrite` 整個寫出去時，第 1～3 個 byte 的 `aa aa aa` 就是 padding：**padding 也原樣進了檔案**。同一台機器、同一個編譯器讀回來沒問題（第 8 行）。

### 實驗：`fwrite` 什麼時候才真的呼叫 `write`

`bufio.c`（檔案：[`bufio.c`](../small-project/s1-08-wc-cat/examples/blockio/bufio.c)）完整原始碼：

```c
/* bufio.c：fwrite 先寫進緩衝區；什麼時候才真的呼叫 write */
#include <stdio.h>
#include <string.h>

int main(void)
{
	static char big[10000];
	FILE *f = fopen("buf.bin", "wb");

	if (!f)
		return 1;
	memset(big, 'x', sizeof(big));
	fwrite("abcd", 1, 4, f);	/* ① 小的兩次 */
	fwrite("efgh", 1, 4, f);
	fflush(f);			/* ② 手動清 */
	fwrite("ijkl", 1, 4, f);	/* ③ 小的一次，接著一大塊 */
	fwrite(big, 1, sizeof(big), f);
	fwrite("mnop", 1, 4, f);	/* ④ 留在緩衝區，等 fclose */
	fclose(f);
	return 0;
}
```

```sh
gcc -Wall -Wextra bufio.c -o bufio && strace -e trace=openat,write,close ./bufio 2>&1 | grep -A20 'buf.bin'   # 只看開 buf.bin 之後的系統呼叫
```

```text
openat(AT_FDCWD, "buf.bin", O_WRONLY|O_CREAT|O_TRUNC, 0666) = 3
write(3, "abcdefgh", 8)                 = 8
write(3, "ijklxxxxxxxxxxxxxxxxxxxxxxxxxxxx"..., 4096) = 4096
write(3, "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"..., 4096) = 4096
write(3, "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"..., 1816) = 1816
close(3)                                = 0
+++ exited with 0 +++
```

- 第 2 行：前兩次 `fwrite`（各 4 byte）沒有各自變成一次 `write`，是 `fflush` 才把緩衝區裡的 8 byte 一次寫出去。沒有 `fflush` 的話，它們會留到緩衝區滿或 `fclose`。
- 第 3～5 行：`ijkl` 加 10000 個 `x` 加 `mnop` 一共 10008 byte，分成 4096＋4096＋1816 三次 `write`。4096 是緩衝區的大小：glibc 照檔案所在檔案系統的區塊大小（`stat -c %o buf.bin` 在本機印 `4096`）開緩衝區，滿了就寫一次。
- 第 5 行的 1816 byte 包含最後的 `mnop`，是 `fclose` 寫的：`fclose` 先把剩下的寫出去，再 `close`（第 6 行）。所以 `fclose` 也會失敗（磁碟滿了就是在這時候才知道），要檢查它的回傳值。

### kernel 裡的對應

| kernel | 對應 | 說明 |
|---|---|---|
| `kernel_read`、`kernel_write` | `read`、`write`（沒有 stdio 那層緩衝） | kernel 裡讀寫一個檔案（`struct file *`），宣告在 [`include/linux/fs.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/fs.h)：`ssize_t kernel_read(struct file *, void *, size_t, loff_t *);`，回傳 byte 數、出錯回傳負的錯誤碼（不是 −1 加 `errno`）；最後一個參數是檔案位置，自己傳 |
| （沒有） | `fread`／`fwrite`、`FILE *` | kernel 裡沒有 stdio：`FILE *`、緩衝區都是使用者空間 C 函式庫的東西，kernel 只看到底下的 `read`／`write` 系統呼叫 |

### 不要用的寫法

| 寫法 | 為什麼不能用 | 改用 |
|---|---|---|
| `if (fwrite(p, sizeof(*p), n, f) != n * sizeof(*p))` | 回傳值是元素個數，拿 byte 數比，成功也會被當成失敗 | `!= n` |
| `n = fread(buf, sizeof(buf), 1, f);` 想知道讀到幾個 byte | 最後不滿 `sizeof(buf)` 的那一塊讀進來了、卻回傳 0（實驗第 3 行），會被當成什麼都沒讀到 | `n = fread(buf, 1, sizeof(buf), f);` |
| `while (!feof(f)) { fread(…); … }` | `feof` 是「上一次讀已經碰到結尾」才變 1，迴圈會多跑一圈，處理一塊沒讀到的資料 | 用回傳值當條件：`while ((n = fread(buf, 1, sizeof(buf), f)) > 0)`，迴圈後用 `ferror` 檢查是不是出錯停的 |
| `fwrite` 完不檢查 `fclose`（或 `fflush`）的回傳值 | 資料可能還在緩衝區，真正的 `write` 在 `fclose` 才做，那時的錯誤（例如磁碟滿）只有 `fclose` 的回傳值看得到（第二個實驗） | `if (fclose(f) == EOF) perror(…);` |
| 把含指標的 `struct` 用 `fwrite` 存起來，下次再 `fread` 讀回來 | 存的是指標的**值**（位址），換一次執行位址就不一樣了，讀回來的指標指到不知道哪裡 | 把指標指到的資料一項一項寫出去 |
| 用 `fwrite` 整個 `struct` 當成檔案格式，給別的機器或別的程式讀 | 寫的是記憶體裡的原樣：padding（實驗第 7 行）、整數的 byte 順序（[第 2 課第三節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)）、型別大小都照本機；換機器、換編譯器選項就可能讀錯 | 一個欄位一個欄位、照固定的大小和 byte 順序寫 |
| 字串用 `fwrite(s, sizeof(s), 1, f)`，`s` 是 `char *` | `sizeof(s)` 是指標的大小 8，不是字串長度（跟[第二節〈不要用的寫法〉](#不要用的寫法-1)的 `memset` 同一個坑） | `fwrite(s, 1, strlen(s), f)`，或 `fputs(s, f)` |

### 一次讀寫一塊的函式完整有哪些

上面的總表涵蓋 7 個（`fread`、`fwrite`、`fflush`、`feof`、`ferror`、`read`、`write`）。「一次讀寫一塊」的函式全部列出來：

| 來源 | 函式 | 這一頁 |
|---|---|---|
| C 標準 `<stdio.h>`，2 個 | `fread`、`fwrite` | 有實驗 |
| glibc 擴充 `<stdio.h>`，2 個 | `fread_unlocked`、`fwrite_unlocked`（不上鎖的版本：多執行緒同時用同一個 `FILE *` 時不安全，換一點速度） | 沒有實驗 |
| POSIX 系統呼叫 `<unistd.h>`，4 個 | `read`、`write`、`pread`、`pwrite`（`p` 版多一個參數指定從檔案的哪個位置讀寫，不移動檔案位置） | `read` 在第一節有實驗、`write` 在第二個實驗的 `strace` |
| POSIX／Linux 系統呼叫 `<sys/uio.h>`，4 個 | `readv`、`writev`、`preadv`、`pwritev`（一次讀寫好幾塊不連續的記憶體，傳一個 `struct iovec` 陣列） | 沒有實驗 |

全部 12 個裡涵蓋 4 個有實驗。控制緩衝區的 `setvbuf`、`setbuf`（換緩衝區大小、改成不緩衝）不是讀寫函式，沒有列進來。每個函式的細節看 man page：`man 3 fread`（一頁講 `fread` 和 `fwrite`）、`man 3 unlocked_stdio`、`man 2 read`、`man 2 write`、`man 2 pread`、`man 2 readv`。

---

> 新增用途時，加一個 `## <中文數字>、<用途>` 節（HTML 側欄目錄直接點得到），並在 [`c/README.md`](./README.md)〈速查工具〉那一行的「目前有」補上名字。
