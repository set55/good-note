# 實用 C 函式：常用的函式依用途放在同一頁

> 建立日期：2026-12-01
> 情境：跟[實用 C 工具](./實用C工具-常查的表放在同一頁.md)一樣，使用者想把寫 C 時常用的**函式**依用途集中在一頁，要用的時候直接查；第一個用途是「從標準輸入（stdin）讀資料」（2026-12-01 使用者指定）。之後使用者指定哪一類實用，再加進來。
> 性質：**參考型，用來查、不是拿來背的**；不出自我測驗、不排複習。
> 對應檔案：本檔，會進 git。每一節是一個用途；課程教過的部分，節開頭的「出處」連回原筆記（**原筆記才是原稿**，原筆記改了這裡要跟著改）；課程還沒教的部分是這一頁新寫的，實驗都在本機（Ubuntu 24.04、x86-64、gcc 13.3、glibc 2.39）跑過。

**一句話結論：先決定「一次要讀多少」——一個 byte 用 `getchar`、一行用 `getline`（或 `fgets`）、一塊用 `fread`、要繞過緩衝直接跟 kernel 要就用 `read(0, …)`；每一種「讀完了」的回傳值都不一樣，對照下面的總表。**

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

> 新增用途時，加一個 `## <中文數字>、<用途>` 節（HTML 側欄目錄直接點得到），並在 [`c/README.md`](./README.md)〈速查工具〉那一行的「目前有」補上名字。
