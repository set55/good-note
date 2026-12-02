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

**第 1 次（2026-12-02）**

```
```

#### malloc 1-2. 【預測題】對或錯？「`malloc` 拿到的記憶體一定是 0，因為 kernel 給的新分頁都清成 0。」錯的話給一個反例（寫出會拿到非 0 內容的幾行程式）。

**第 1 次（2026-12-02）**

```
```

#### malloc 1-3. 【預測題】預測：`size_t n = SIZE_MAX / 4 + 2;` 之後，`malloc(n * 4)` 實際要了幾 byte？`calloc(n, 4)` 回傳什麼？

**第 1 次（2026-12-02）**

```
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

**第 1 次（2026-12-02）**

```
```

#### malloc 2-2. 【預測題】對或錯？「程式用 `-fsanitize=address` 跑過、ASan 沒有報任何錯，就代表程式沒有讀到未初始化的記憶體。」錯的話給一個反例。

**第 1 次（2026-12-02）**

```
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

**第 1 次（2026-12-02）**

```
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

**第 1 次（2026-12-02）**

```
```

#### malloc 3-2. 【預測題】預測：`main` 的 `head` 指向串列 `1 2 3`，呼叫 `remove_pp(&head, 1)`，`while` 結束時 `pp` 指向哪一格記憶體？改成呼叫 `remove_pp(&head, 3)` 呢？

**第 1 次（2026-12-02）**

```
```

#### malloc 3-3. 【回想題】筆記第五節的 `remove_special` 要 `if (!prev)` 特判刪第一個，`remove_pp` 不用。決定這件事的是哪一個機制？寫一句。

**第 1 次（2026-12-02）**

```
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

**第 1 次（2026-12-02）**

```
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

**第 1 次（2026-12-02）**

```
```

#### malloc 4-3. 【預測題】對或錯？「用 `LIST_HEAD(head);` 宣告的空串列，`head.next` 是 `NULL`。」錯的話寫出它實際的值。

**第 1 次（2026-12-02）**

```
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

**第 1 次（2026-12-02）**

```
```

#### malloc 5-2. 【預測題】抓錯：有人把 `malloc` 失敗那裡的 `goto out_close_in;` 寫成 `goto out_close_out;`。`malloc` 失敗時，哪一行出事、出什麼事？

**第 1 次（2026-12-02）**

```
```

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
```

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
```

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
```

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 5. 情境題：當掉的那一行

> 盒子 1｜過去的作答：[12-01 複習](./2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#陣列-5-情境題當掉的那一行)（更早的作答見那裡的連結）

> 5-1、5-2 下次 12-18，今天不考。

同事的程式偶爾 segfault，gdb 的 `bt` 顯示當在 `parse()` 裡 `x = buf[k];` 這一行，`k` 的值是 523871，而 `buf` 只有 256 個元素。

#### 陣列 5-3. 【回想題】同上的 `x = buf[k];` segfault。要在「第一次越界的當下」就抓到它，寫出重新編譯的 `gcc` 指令（要加哪些選項）。決定它抓得到第一次越界、原本的程式卻要等到碰到不能碰的分頁才當掉的，是哪一個機制？寫一句。

```
```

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
```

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
```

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
```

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
```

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
```

#### 位元 4-3. 【預測題】下面五個運算，哪幾個是未定義行為（`int`、`unsigned int` 是 32 位元，`unsigned long` 是 64 位元）：`1 << 31`、`1U << 31`、`-1 << 1`、`1U << 40`、`1UL << 40`？

```
```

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
```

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
```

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
```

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
```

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
```
