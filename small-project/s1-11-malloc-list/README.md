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
- 【筆記第 X 節】：本課教過，回筆記那一節找。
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
| [`examples/pp/`](./examples/pp/) | [`remove.c`](./examples/pp/remove.c) | [第四、五節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp) | `push_front` 用指標的指標；刪節點的特判版與 `**pp` 版 |
| [`examples/klist/`](./examples/klist/) | [`mylist.h`](./examples/klist/mylist.h)、[`tasks.c`](./examples/klist/tasks.c)、[`to_task.c`](./examples/klist/to_task.c)、[`unsafe.c`](./examples/klist/unsafe.c)、[`null_member.c`](./examples/klist/null_member.c)、[`arrow_dot.c`](./examples/klist/arrow_dot.c) | [第六節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#六kernel-的串列list_head-與-container_of) | 照 kernel 介面寫的簡化 `list.h`；一個物件掛兩條串列；`container_of` 編成 `leaq -16(%rdi)`；邊走邊 `free` 要用 `_safe`；`((struct task *)0)->member` 放進 `sizeof`／`typeof` 只取型別、不讀位址 0；`(&all_tasks)->next` 和 `all_tasks.next` 編出同一條 `movq all_tasks(%rip), %rax`（⑧ 展開的第 3 步） |
| [`examples/cleanup/`](./examples/cleanup/) | [`copy.c`](./examples/cleanup/copy.c)、[`early_return.c`](./examples/cleanup/early_return.c) | [第七節](../../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源) | `goto` 集中清理 vs 每個錯誤直接 `return`（洩漏記憶體與 fd） |

---

## 1. 抓錯：四段程式各錯在哪

不用寫程式。下面四支程式各有一個記憶體錯誤。每個小題：**指出錯的那一行、它是筆記第三節五種錯誤的哪一種，再寫出改好的那一行（或那幾行）**。

### 1-1. 【預測題】下面的程式不帶參數執行正常；帶任何一個參數執行（例如 `./grow x`，讓 `realloc` 要不到記憶體）時有記憶體錯誤。錯的是哪一行、哪一種錯誤？寫出改法。【筆記第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉；第三節】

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

**第 1 次（YYYY-MM-DD）**
```
```

### 1-2. 【預測題】下面的程式一般編譯執行印出 `16`、結束狀態 0。錯的是哪一行、哪一種錯誤？寫出改好的那一行。【筆記第二節〈文法：四個函式〉；第三節〈④ 越界〉】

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

**第 1 次（YYYY-MM-DD）**
```
```

### 1-3. 【預測題】下面的程式想把整條串列釋放掉，一般執行 segfault。錯的是哪一行、哪一種錯誤？寫出改法（可以多宣告一個變數）。【筆記第三節〈② 釋放後使用〉；第六節〈邊走邊 `free`：為什麼要 `_safe`〉】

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

**第 1 次（YYYY-MM-DD）**
```
```

### 1-4. 【預測題】下面的程式一般編譯執行印出 `hi`，`-Wall -Wextra` 沒有警告，但用 ASan 跑會報錯。錯的是哪一行、哪一種錯誤？ASan 會說是在哪一行**寫**出事（寫出行號或那行程式）？寫出改好的那一行。【筆記第二節〈文法：四個函式〉；第三節〈④ 越界〉】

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

**第 1 次（YYYY-MM-DD）**
```
```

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

### 2-1. 【預測題】預測：`offsetof(struct file_x, link)`、`offsetof(struct file_x, mode)`、`sizeof(struct file_x)` 各是多少？【筆記第六節〈`container_of`：從成員退回整個 `struct`〉；第 10 課〈對齊規則〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 2-2. 【預測題】預測：`to_file((struct list_head *)0x55550000a0d0)` 回傳的位址是多少（十六進位）？`to_file` 用 `gcc -O2 -S` 編譯，組合語言是哪幾行？【筆記第六節〈`container_of` 編出來是一條減法〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 2-3. 【預測題】只改一個地方：把 `struct list_head link;` 移到 `struct file_x` 的**第一個**欄位，其他不變。`to_file` 的組合語言變成哪幾行？【筆記第六節〈`container_of` 編出來是一條減法〉】

**第 1 次（YYYY-MM-DD）**
```
```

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

### 3-1. 【預測題】預測：在終端機執行，印出什麼？改用 `-fsanitize=address` 編譯執行，ASan 會報哪一種錯、一共幾 byte？【筆記第五節；第三節〈① 洩漏〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 3-2. 【預測題】只改一行，讓 `remove_val` 變成正確的版本。寫出改好的那一行。【筆記第五節】

**第 1 次（YYYY-MM-DD）**
```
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

### 4-1. 【預測題】預測：四種失敗（`open(src)` 失敗、`malloc` 失敗、`open(dst)` 失敗、`write` 失敗）和成功，哪一種情況會漏還資源？漏還的是哪一個？【筆記第七節】

**第 1 次（YYYY-MM-DD）**
```
```

### 4-2. 【預測題】預測：`malloc` 失敗時，依序執行了哪幾個清理動作？有沒有哪一個是多餘但無害的？【筆記第七節；第二節〈文法：四個函式〉】

**第 1 次（YYYY-MM-DD）**
```
```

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

### 5-1. 【實測題】寫好 `tasks.c`。【規格；筆記第六節〈`list_head` 與 `container_of`〉、第二節、第三節】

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
