# s1-11 自我測驗作答

> ⚠️ **2026-11-30 起的新規則：這份測驗不在這裡寫。** 作業全部作答完、不對的小題全部過關的那天，這份測驗的 14 個小題會整份排進[複習排程](../../learning/複習排程.md)（盒子 1，隔天考），第一次作答就在 [`review/`](../../review/README.md) 當天的複習檔裡。下面的題目留著當目錄。
>
> 第 ① 站第 11 課的自我測驗寫在這裡。題目從筆記複製過來；參考答案寫在筆記每題下面（HTML 版預設收起，寫完再打開）。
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
| [第 11 課：動態記憶體與鏈結串列](#未答第-11-課動態記憶體與鏈結串列) | [動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#自我測驗) | 未答 |

---

## 未答：第 11 課：動態記憶體與鏈結串列

> 題目來自 [動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html)。
> 每題拆成小題（`N-M`），每個小題各有一個作答框；題目只寫一次，寫在小題的 `####` 標題裡。整題共用的程式碼附在大題開頭；只給某幾個小題用的程式寫在大題的題幹裡，標明「X-1、X-2 用的…」；只給一個小題用的程式放在那個小題的標題下面。批改寫在該小題的作答框正下方。
>
> **題目標籤**（2026-11-24 使用者指定）：每個小題的標題開頭標明能不能用終端機——【預測題】看程式推出結果（值、輸出、哪一行錯、對錯與反例），**不准**實際編譯執行；【回想題】寫出筆記教過的事實或機制，**不准**用終端機、闔上筆記寫；【實測題】可以（或必須）到終端機實際操作、寫程式，看輸出回答。
>
> 大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好，不用附理由；寫著「哪一個機制？寫一句」的小題才寫理由，而且只要一句。

### 1. `malloc` 家族

#### 1-1. 【預測題】預測：下面的程式在本機（glibc，程式一開始的三次配置）執行，`b - a`、`c - b` 各是多少？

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-2. 【預測題】對或錯？「`malloc` 拿到的記憶體一定是 0，因為 kernel 給的新分頁都清成 0。」錯的話給一個反例（寫出會拿到非 0 內容的幾行程式）。

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-3. 【預測題】預測：`size_t n = SIZE_MAX / 4 + 2;`（本機 `SIZE_MAX` ＝ 2⁶⁴ − 1 ＝ 18446744073709551615 ＝ `0xffffffffffffffff`）之後，`malloc(n * 4)` 實際要了幾 byte？`calloc(n, 4)` 回傳什麼？

**第 1 次（YYYY-MM-DD）**
```
```

### 2. 記憶體錯誤

#### 2-1. 【預測題】預測：下面三段各自放進 `int main(void) { … return 0; }`（`#include` 了 `<stdio.h>`、`<stdlib.h>`、`<string.h>`），用 `gcc -g -fsanitize=address` 編譯執行，ASan 報告第一行 `ERROR: AddressSanitizer:` 後面接的錯誤種類各是什麼？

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-2. 【預測題】對或錯？「程式用 `-fsanitize=address` 跑過、ASan 沒有報任何錯，就代表程式沒有讀到未初始化的記憶體。」錯的話給一個反例。

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-3. 【回想題】下面的 `dfree.c`（同一塊 `free` 兩次）不開 ASan 執行，印出 `free(): double free detected in tcache 2`，結束狀態 134。決定「程式自己停下來、而且是 134」的是哪一個機制？寫一句。（訊號編號對照，不用背：`SIGINT` 2、`SIGABRT` 6、`SIGKILL` 9、`SIGSEGV` 11、`SIGTERM` 15；完整的見[〈實用 C 工具〉第七節](../../html/c/實用C工具-常查的表放在同一頁.html#七結束狀態與訊號編號01125126127128n)）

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

**第 1 次（YYYY-MM-DD）**
```
```

### 3. 指標的指標與 `**pp`

3-2、3-3 用的 `remove_pp`（筆記第五節）：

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

3-2 用的完整程式（`head` 是指標變數、串列 `1 2 3`、沒有頭節點；檔案：[`rm123.c`](./examples/pp/rm123.c)，編譯：`gcc -Wall -Wextra rm123.c -o rm123`）：

```c
/* rm123.c：自我測驗 3-2 用；head 是指標變數，串列 1 2 3，沒有頭節點 */
#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

static int push_front(struct node **headp, int val)
{
	struct node *n = malloc(sizeof(*n));

	if (!n)
		return -1;
	n->val = val;
	n->next = *headp;
	*headp = n;
	return 0;
}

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

int main(void)
{
	struct node *head = NULL;	/* 指標變數，不是頭節點 */

	for (int v = 3; v >= 1; v--)	/* 串成 head → 1 → 2 → 3 → NULL */
		if (push_front(&head, v))
			return 1;

	remove_pp(&head, 1);		/* 3-2 的第二問改成 remove_pp(&head, 3) */

	for (struct node *n = head; n; n = n->next)
		printf("%d ", n->val);
	printf("\n");
	while (head) {
		struct node *next = head->next;

		free(head);
		head = next;
	}
	return 0;
}
```

#### 3-1. 【預測題】預測：下面的程式在終端機執行，印出哪一行？用 `-fsanitize=address` 編譯，ASan 會報哪一種錯？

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-2. 【預測題】預測：`main` 的 `head`（`struct node *head;`，第五節 `remove.c` 那樣，不是 `list_head` 那種頭節點）指向串列 `1 2 3`，呼叫 `remove_pp(&head, 1)`，`while` 結束時 `pp` 指向哪一格記憶體？改成呼叫 `remove_pp(&head, 3)` 呢？

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-3. 【回想題】筆記第五節的 `remove_special` 要 `if (!prev)` 特判刪第一個，`remove_pp` 不用。決定這件事的是哪一個機制？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

### 4. `list_head` 與 `container_of`

#### 4-1. 【預測題】預測：下面的 `offsetof(struct conn, node)` 是多少？`to_conn((struct list_head *)0x7f0000001238)` 回傳的位址是多少？`to_conn` 用 `-O2` 編譯，組合語言是哪兩行？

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-2. 【預測題】抓錯：下面想把串列上的每個 `item` 拿下來並釋放，用 ASan 跑會報 `heap-use-after-free`。指出錯的那一行，寫出改好的那一行（可以多宣告一個變數）。

（`list_for_each_entry`、`list_for_each_entry_safe`、`list_del` 是筆記第六節 [`mylist.h`](./examples/klist/mylist.h) 的定義。）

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

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-3. 【回想題】對或錯？「用 `LIST_HEAD(head);` 宣告的空串列，`head.next` 是 `NULL`。」錯的話寫出它實際的值。

**第 1 次（YYYY-MM-DD）**
```
```

### 5. `goto` 集中清理

5-1、5-2 用的 `copy_file`（筆記第七節 `copy.c`，檔案：[`copy.c`](./examples/cleanup/copy.c)）：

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

#### 5-1. 【預測題】預測：`in` 開成功、`malloc` 成功、`open(dst, …)` 失敗。從 `perror(dst)` 之後，依序執行了哪幾行？回傳值是多少？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-2. 【預測題】抓錯：有人把 `malloc` 失敗那裡的 `goto out_close_in;` 寫成 `goto out_close_out;`。`malloc` 失敗時，哪一行出事、出什麼事？

**第 1 次（YYYY-MM-DD）**
```
```
