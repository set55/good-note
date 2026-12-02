# 執行時才知道要多少記憶體怎麼辦？—— `malloc`／`free`、五種記憶體錯誤與 ASan、指標的指標、kernel 的 `list_head` 與 `container_of`、`goto` 集中清理

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 11 課
> 日期：2026-11-24
> 情境：第 ① 站「C 補完」（第 9～12 課）的第三課。教材 CS:APP 9.9（動態記憶體配置，只到 API 與配置器的基本版面）、9.11（常見的記憶體錯誤）；kernel 的 `include/linux/list.h`、`include/linux/container_of.h`；`Documentation/process/coding-style.rst` 第 7 節。kernel 裡幾乎每個物件都是動態配置、串在串列上的（行程、開啟的檔案、網路連線），而且每個函式都要在錯誤時把拿到的資源一樣一樣還回去；這一課把這三件事在使用者空間先做一次。
> 對應檔案：範例原始碼在 [`small-project/s1-11-malloc-list/examples/`](../small-project/s1-11-malloc-list/examples/)（進 git）；`container_of`、`list_add`、`list_del` 引自本機 `/usr/src/linux-hwe-7.0-headers-7.0.0-43/include/linux/`（kernel 標頭檔，系統檔案，不進 git）。
> 適用範圍：Ubuntu 24.04、x86-64、gcc 13.3、glibc 2.39。`malloc` 的區塊大小、`0x21` 這種標頭值是 glibc 的實作細節，換一套 `malloc`（musl、jemalloc）就不同；API 的行為（失敗回傳 `NULL`、`free(NULL)` 沒事）是 C 標準規定的。

**一句話結論：`malloc` 從堆積（heap）切一塊給你，內容是上一個用過的人留下的垃圾，用完要 `free` 還回去——還早了（use-after-free）、還兩次（double free）、忘了還（leak）、寫超過（overflow）、沒給初值就讀（uninitialized），是 C 的五種記憶體錯誤，平常跑不一定出事，用 `-fsanitize=address` 才抓得到。改呼叫者的指標要傳「指標的指標」，`**pp` 讓刪除串列節點不必特判第一個。kernel 的串列反過來把 `struct list_head` 嵌在物件裡，用 `container_of`（成員位址減掉 `offsetof`）從串列節點退回整個物件，一個物件可以同時掛在好幾條串列上。函式拿了好幾樣資源時，錯誤路徑用 `goto` 跳到結尾，依「拿的相反順序」一樣一樣還。**

---

## 目錄

- [一、本課在做什麼：大小要到執行時才知道](#一本課在做什麼大小要到執行時才知道)
- [二、`malloc`、`calloc`、`realloc`、`free`](#二malloccallocreallocfree)
- [三、五種記憶體錯誤，用 ASan 抓](#三五種記憶體錯誤用-asan-抓)
- [四、指標的指標：要改呼叫者的指標](#四指標的指標要改呼叫者的指標)
- [五、單向鏈結串列：Linus 的 `**pp`](#五單向鏈結串列linus-的-pp)
- [六、kernel 的串列：`list_head` 與 `container_of`](#六kernel-的串列list_head-與-container_of)
- [七、`goto` 集中清理資源](#七goto-集中清理資源)
- [八、本課用到的工具、選項與完整清單](#八本課用到的工具選項與完整清單)
- [九、動手作業](#九動手作業)
- [自我測驗](#自我測驗)

---

## 一、本課在做什麼：大小要到執行時才知道

到第 10 課為止，我們的資料都有固定大小：區域變數放在堆疊（stack），函式回傳就消失；全域變數放在 `.data`／`.bss`，大小在編譯時就定好。可是很多東西要到執行時才知道要多少：

- `wc` 讀一個檔案，不知道有幾行；shell 讀一行指令，不知道多長；
- kernel 每 `fork` 一次就要一個新的 `struct task_struct`，每 `open` 一次就要一個新的 `struct file`，用完就要還，數量隨時在變。

這一課回答四個問題：

1. **執行時怎麼要一塊記憶體、怎麼還？** `malloc` 家族，以及 glibc 實際怎麼切（第二節）。
2. **用錯會怎樣？** 五種記憶體錯誤：平常可能安靜地錯、晚很久才當掉，用 AddressSanitizer（ASan，位址消毒器）當場抓（第三節）。
3. **怎麼把動態配置的物件串起來？** 指標的指標（第四節）、單向串列與 Linus 的 `**pp`（第五節）、kernel 的嵌入式串列 `list_head` 與 `container_of`（第六節）。
4. **拿了好幾樣資源，中途失敗怎麼還乾淨？** `goto` 集中清理（第七節）。

主線位置：[第 3 課〈C 不檢查邊界〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#五c-不檢查邊界越界的三種下場)看過堆疊上的越界；這一課換到堆積上。[第 10 課〈`offsetof` 反過來用〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#offsetof-反過來用下一課的-container_of)預告過的 `container_of`，在第六節正式登場。堆積底下怎麼向 kernel 要分頁（`brk`、`mmap`）、虛擬記憶體怎麼運作，是第 ③ 站的內容，這裡只看一眼系統呼叫。

---

## 二、`malloc`、`calloc`、`realloc`、`free`

### 文法：四個函式

`man 3 malloc` 這一頁一共 5 個函式（下表 4 個，加上 glibc 2.26 起的 `reallocarray`），標頭檔都是 `<stdlib.h>`：

| 函式 | 做什麼 | 失敗時 | 內容 |
|---|---|---|---|
| `void *malloc(size_t size)` | 要 `size` byte | 回傳 `NULL` | **不初始化**（上一個用過的人留下的東西） |
| `void *calloc(size_t n, size_t size)` | 要 `n` 個、每個 `size` byte | 回傳 `NULL`；**`n * size` 溢位也回傳 `NULL`** | 全部清成 0 |
| `void *realloc(void *p, size_t size)` | 把 `p` 那塊改成 `size` byte，**可能搬到別的位址**，舊內容複製過去 | 回傳 `NULL`，**原本那塊還在、還是你的** | 舊的部分保留，多出來的不初始化 |
| `void free(void *p)` | 把 `p` 那塊還回去 | — | `free(NULL)` 什麼都不做 |
| `void *reallocarray(void *p, size_t n, size_t size)` | 等於 `realloc(p, n * size)`，但會檢查乘法溢位 | 回傳 `NULL` | 同 `realloc` |

幾個規則：

- 回傳型別是 `void *`，在 C 裡會自動轉成任何物件指標，**不用（也不該）寫轉型**：`int *p = malloc(n * sizeof(*p));`。寫 `sizeof(*p)` 而不是 `sizeof(int)`，以後 `p` 換型別時不用跟著改——寫成 `sizeof(p)` 就是錯的（那是指標的大小 8，作業第 1 題會看到）。
- `malloc` 回傳的位址對齊到 16（x86-64 glibc），任何型別都能放。
- `realloc(NULL, n)` 等於 `malloc(n)`。
- 只有 `malloc`／`calloc`／`realloc` 給的位址可以交給 `free`，而且只能交一次。

### 實驗：一塊實際佔多少

`heap.c`（檔案：[`heap.c`](../small-project/s1-11-malloc-list/examples/heap/heap.c)）連要三塊，印出位址、`malloc_usable_size`（glibc 專有，`<malloc.h>`，回傳這塊實際可以用幾 byte），再偷看每塊**前面** 8 byte，最後印出自己的 `/proc/self/maps` 裡標 `[heap]` 的那一行（堆積的範圍；`self` 指「正在讀這個檔的行程」，所以要在程式裡、`free` 之前讀）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

static void print_heap_map(void)
{
	char line[256];
	FILE *fp = fopen("/proc/self/maps", "r");

	if (fp == NULL) {
		perror("/proc/self/maps");
		return;
	}
	while (fgets(line, sizeof(line), fp))
		if (strstr(line, "[heap]"))
			fputs(line, stdout);
	fclose(fp);
}

int main(void)
{
	char *a = malloc(10);
	char *b = malloc(10);
	char *c = malloc(100);

	printf("a = %p\nb = %p\nc = %p\n", (void *)a, (void *)b, (void *)c);
	printf("b - a = %td, c - b = %td\n", b - a, c - b);
	printf("usable: a = %zu, c = %zu\n",
	       malloc_usable_size(a), malloc_usable_size(c));
	printf("a 前面 8 byte = %#zx\n", ((size_t *)a)[-1]);
	printf("c 前面 8 byte = %#zx\n", ((size_t *)c)[-1]);
	print_heap_map();

	free(a);
	free(b);
	free(c);
	free(NULL);
	return 0;
}
```

```text
$ gcc -Wall -Wextra heap.c -o heap && ./heap
a = 0x620c766342a0
b = 0x620c766342c0
c = 0x620c766342e0
b - a = 32, c - b = 32
usable: a = 24, c = 104
a 前面 8 byte = 0x21
c 前面 8 byte = 0x71
620c76634000-620c76655000 rw-p 00000000 00:00 0                          [heap]
```

- 要 10 byte，下一塊卻在 32 byte 之後：glibc 把堆積切成**區塊（chunk）**，每塊開頭有 8 byte 的**標頭**記著這塊多大，區塊大小是「要的 byte＋8」往上補到 16 的倍數，最小 32。10＋8＝18 → 32；100＋8＝108 → 112。
  - 補充：堆積（heap）不是堆疊（stack），是兩塊不同的記憶體：

    | | 堆疊（stack） | 堆積（heap） |
    |---|---|---|
    | 放什麼 | 區域變數、參數、返回位址 | `malloc` 要來的區塊 |
    | 誰配、誰收 | 進函式時自動配（`sub $…,%rsp`），`return` 時自動收 | 你呼叫 `malloc` 才配，呼叫 `free` 才收 |
    | 活多久 | 跟著函式，`return` 就沒了 | 由你決定，可以活過建立它的那個函式 |
    | 大小 | 編譯時就定好 | 執行時才決定 |
- 標頭的值：`a` 前面是 `0x21`＝32＋1，`c` 前面是 `0x71`＝112＋1。大小一定是 16 的倍數，最低的幾個位元用不到，glibc 拿最低位元當旗標 `PREV_INUSE`（前一塊正在使用）。
  - 補充：為什麼是 32 ＋ 1：標頭那 8 byte 同時存「大小」和「旗標」。大小一定是 16 的倍數，寫成二進位最低 4 位一定是 0（32 是 `0010 0000`，112 是 `0111 0000`），glibc 就把最低那一位拿來記「我**前面那一塊**正在使用中」。`a` 的前面是 glibc 自己的管理區塊、`c` 的前面是 `b`，都還在用，所以最低位都是 1：32 → `0x21`，112 → `0x71`。所以這不是「大小是 33」，是「大小 32，外加一個旗標位元」；glibc 要讀大小時，先把最低幾位清成 0。
- 可用大小 24 而不是 10：區塊 32 扣掉自己的 8 byte 標頭剩 24（下一塊開頭還有 8 byte 欄位，只在這塊被 `free` 之後才用，所以使用中可以借來放資料）。**但你只能用你要的 10 byte**，多出來的是實作細節。
  - 補充：多出來的會不會不小心寫到？會寫到，而且寫到時什麼事都不會發生，這正是危險的地方：`a[10]`～`a[23]` 還在你自己這一塊裡面，蓋不到 glibc 的標頭，程式照跑、不會當。但照 C 的規則這已經是越界，只是剛好沒出事；換一版 glibc、或你要的是 24 byte，就可能直接寫到下一塊的標頭。ASan 照「你要了 10 byte」來檢查，不看 glibc 實際給了多少，所以寫到這段它照樣抓得到。本機實測 `malloc(10)` 之後寫 `a[12] = 1`（檔案：[`slack.c`](../small-project/s1-11-malloc-list/examples/heap/slack.c)）：不加 ASan 正常結束 `exit=0`；加 `-fsanitize=address` 報 `heap-buffer-overflow`，`located 2 bytes after 10-byte region`。
  - 補充：「下一塊開頭」跟這一塊有什麼關係？兩塊**不是完全分開的**，相鄰的區塊會重疊 8 byte。先說明：這是 glibc 的實作細節，不是 C 的規則，懂了很好，不懂也不影響作業和測驗。筆記的圖簡化了一件事：glibc 真正的區塊開頭有**兩個** 8 byte 欄位，筆記圖裡的「標頭 8 byte」是 `size`，`prev_size` 排在它前面，剛好疊在**前一塊的最後 8 byte** 上：

    | 欄位 | 記什麼 | 什麼時候有效 |
    |---|---|---|
    | `prev_size` | **前一塊**有多大 | 只在前一塊被 `free` 之後 |
    | `size` | 這一塊多大＋旗標（`0x21` 就是它） | 一直有效 |

    用 `heap.c` 那次執行的位址畫出來（`a`、`b` 都是 32 byte 的區塊）：

    ```text
            a 的 size                                   b 的 size
               │                                           │
      ┌────────┼───────────────────────────────────────────┼────────┬──────────
      │ …298   │ …2a0 ～ …2af       │ …2b0 ～ …2b7          │ …2b8   │ …2c0 …
      │ 0x21   │ a 的資料（16）      │ a 的資料（最後 8）     │ 0x21   │ b 的資料
      └────────┴────────────────────┴──────────────────────┴────────┴──────────
                                     ▲
                                     這 8 byte 同時是 b 的 prev_size
               ◀──────────── a 可用 24 byte ──────────────▶
    ```

    - `a` 使用中：`b` 的 `size` 是 `0x21`，最低位元 `PREV_INUSE`＝1，意思是「前一塊（`a`）在用，不要讀 `prev_size`」。所以那 8 byte 歸 `a` 用，算在 `a` 的 24 byte 裡。
    - `a` 被 `free` 之後：glibc 把 `a` 的大小（32）寫進那 8 byte，再把 `b` 的 `PREV_INUSE` 清成 0。之後 `b` 也被 `free` 時，glibc 讀 `prev_size` 就知道「往前 32 byte 是 `a` 的開頭」，可以把 `a` 和 `b` 合併成一塊更大的空閒區塊。（這麼小的區塊通常先放進 tcache，不會馬上合併，但版面是同一套。）

    為什麼要這樣疊：只有 `a` 空閒時才需要記 `a` 的大小，那時 `a` 的資料已經沒用了，正好拿來放；`a` 在用時又不需要這個欄位，就借給 `a`。這 8 byte 輪流給兩種用途，一點都不浪費。所以用筆記的簡化模型算「區塊 32 − 標頭 8 ＝ 24」就對了，不必再扣 `prev_size`：它本來就藏在那 24 byte 的最後 8 byte 裡。這也是為什麼越界只要多寫幾個 byte，就會先蓋到下一塊的 `size`（`…2b8`）：那是 glibc 正在用的欄位，等到 `free` 去讀它，才會出事。
- 第一塊在 `…2a0` 不在 `…000`：堆積開頭 `0x290` byte 是 glibc 自己的管理資料（每條執行緒的快取 tcache）。
  - 補充：`0x290` 是從哪來的：堆積的起點是頁對齊的，位址的最後三位是 `000`。上面輸出的最後一行就是 `heap.c` 自己的 `[heap]`：堆積從 `…634000` 開始，`a` 卻在 `…6342a0`。前面那 `0x290` byte 是程式第一次呼叫 `malloc` 時，glibc 先在堆積最開頭替自己配的一塊，放管理用的資料（tcache：每條執行緒的「最近 `free` 掉的區塊」快取）；`a` 的區塊排在它後面，所以 `a` 的標頭在 `…634298`、回傳給你的是 `…6342a0`。
- 這張版面說明了為什麼越界寫入的後果常常**晚很久才出現**：寫超過你那一塊，蓋到的是**下一塊的標頭**，程式當下照跑，等到 `free` 或下一次 `malloc` 去讀那個標頭，glibc 才發現不對，那時已經離犯錯的那行很遠了（第三節）。

```text
              a                        b                        c
  ┌────────┬────────────────────────┬────────┬───────────────┬────────┬──────────────
  │ 0x21   │ a 的 24 byte           │ 0x21   │ b 的 24 byte  │ 0x71   │ c 的 104 byte
  └────────┴────────────────────────┴────────┴───────────────┴────────┴──────────────
  …298     …2a0                     …2b8     …2c0            …2d8     …2e0
  ◀────── a 的區塊 32 byte ────────▶◀──── b 的區塊 32 ───────▶◀── c 的區塊 112 ──
```

上圖的位址是上面那次執行的值（只寫最後三位）；`malloc` 回傳的位址指向標頭**後面**。

### 實驗：`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家

`alloc.c`（檔案：[`alloc.c`](../small-project/s1-11-malloc-list/examples/heap/alloc.c)）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static void show(const char *tag, const int *p, int n)
{
	printf("%-8s", tag);
	for (int i = 0; i < n; i++)
		printf(" %d", p[i]);
	printf("\n");
}

int main(void)
{
	int *p = malloc(8 * sizeof(*p));
	if (!p)
		return 1;
	for (int i = 0; i < 8; i++)
		p[i] = 100 + i;
	show("p", p, 8);
	free(p);

	int *q = malloc(8 * sizeof(*q));	/* 同樣大小，再要一次 */
	if (!q)
		return 1;
	printf("q == 舊的 p ? %s\n", q == p ? "是" : "不是");
	show("q", q, 8);

	int *z = calloc(8, sizeof(*z));
	if (!z)
		return 1;
	show("z", z, 8);

	/* realloc：長大，內容保留，位址可能換 */
	int *old = q;
	int *tmp = realloc(q, 100000 * sizeof(*q));
	if (!tmp) {
		free(q);
		return 1;
	}
	q = tmp;
	printf("realloc 後位址%s\n", q == old ? "沒變" : "換了");
	show("q", q, 8);

	/* calloc 會檢查乘法溢位，malloc(n * size) 不會 */
	size_t n = SIZE_MAX / 4 + 2;
	printf("n * 4 = %zu\n", n * 4);
	void *x = calloc(n, 4);
	printf("calloc(n, 4) = %p\n", x);

	free(q);
	free(z);
	return 0;
}
```

```text
$ gcc -Wall -Wextra alloc.c -o alloc && ./alloc
p        100 101 102 103 104 105 106 107
q == 舊的 p ? 是
q        1390007189 6 0 0 104 105 106 107
z        0 0 0 0 0 0 0 0
realloc 後位址換了
q        1390007189 6 0 0 104 105 106 107
n * 4 = 4
calloc(n, 4) = (nil)
```

- **`malloc` 不清 0**：`free(p)` 之後馬上要同樣大小，拿到的就是同一塊（`q == p`），後半的 `104 105 106 107` 是 `p` 留下的。「作業系統給的新分頁都是 0」只對**第一次**從 kernel 拿來的記憶體成立；`free` 掉的區塊不會還給 kernel，而是留在 glibc 手上給下一個人用。
- 前 16 byte 被改掉了：`free` 時 glibc 把這塊放進 tcache 的串列，在使用者區的開頭寫進「下一塊的位址」（8 byte，經過一個簡單的編碼保護，所以看起來是亂數 `1390007189 6`）和一個 8 byte 的檢查值；`malloc` 再拿出來時把檢查值清成 0（`0 0`）。**`free` 掉的記憶體會被配置器拿去當自己的資料用**——這是 use-after-free 會搞壞配置器的原因（第三節）。
  - 補充：「使用者區的開頭」在哪：就是 `malloc` 回傳的位址，`q` 指的那裡、`q[0]` 那一格；標頭在它前面 8 byte。「開頭 16 byte」就是 `q[0]`～`q[3]` 這 4 個 `int`：

    ```text
                  標頭（你看不到）   使用者區（malloc 回傳的位址從這裡開始）
                ┌────────────────┬────────┬────────┬────────┬────────┬─────
                │   0x21         │ q[0]   │ q[1]   │ q[2]   │ q[3]   │ q[4] …
                └────────────────┴────────┴────────┴────────┴────────┴─────
                 8 byte           ▲
                                  └── p / q 指在這裡＝使用者區的開頭
    ```

  - 補充：`free` 之後，glibc 借用開頭 16 byte。這就是輸出那行 `q 1390007189 6 0 0 104 105 106 107` 的來源：前 8 byte 是 next，接著 8 byte 是清成 0 的檢查值，後半是 `p` 留下的：

    ```text
      free(p) 之前（你寫進去的）：
      ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┐
      │  100   │  101   │  102   │  103   │  104   │  105   │  106   │  107   │
      └────────┴────────┴────────┴────────┴────────┴────────┴────────┴────────┘

      free(p) 之後（glibc 蓋掉前 16 byte）：
      ┌─────────────────┬─────────────────┬────────┬────────┬────────┬────────┐
      │ next（下一塊）  │ 檢查值           │  104   │  105   │  106   │  107   │
      │ 8 byte，編碼過  │ 8 byte          │        │        │        │        │
      └─────────────────┴─────────────────┴────────┴────────┴────────┴────────┘
         ▲ 印成 int 就是「亂數」             ▲ 後半沒被動，所以還是 p 留下的值

      再 malloc 拿回來時：next 照樣留著，檢查值清成 0
      ┌─────────────────┬─────────────────┬────────┬────────┬────────┬────────┐
      │ 1390007189   6  │   0        0    │  104   │  105   │  106   │  107   │
      └─────────────────┴─────────────────┴────────┴────────┴────────┴────────┘
    ```

  - 補充：「下一塊」是串列裡的下一塊，不是隔壁那塊。glibc 把 `free` 掉、大小相同的區塊串成一條單向串列，每塊的 next 欄位就是上圖那 8 byte，指向串列裡的下一塊；新 `free` 的接在最前面。`r` 和 `p` 在記憶體裡不一定相鄰，串列只看「誰比較晚 `free`」：

    ```text
      alloc.c 的情況：這個大小只 free 了 p 一塊

       tcache（32 byte 這一格）
       ┌──────┐     ┌──────────────┐
       │ 開頭 ├────▶│ p 那塊        │
       └──────┘     │ next ─────────┼──▶ NULL（沒有下一塊）
                    └──────────────┘

      如果先 free(p) 再 free(r)：r 接到最前面

       ┌──────┐     ┌──────────────┐     ┌──────────────┐
       │ 開頭 ├────▶│ r 那塊        │     │ p 那塊        │
       └──────┘     │ next ─────────┼────▶│ next ─────────┼──▶ NULL
                    └──────────────┘     └──────────────┘
       下一次 malloc 同樣大小，先拿到 r（後進先出）
    ```

  - 補充：那串「亂數」：`alloc.c` 裡 `p` 的下一塊是 NULL，照理 next 應該存 0。glibc 存之前會先編碼：把下一塊的位址，跟「這一格自己的位址往右移 12 位」做 XOR。NULL 是 0，跟任何數 XOR 都等於那個數本身，所以存進去的就是位址右移 12 位的結果，看起來像亂數，其實不是。編碼的目的是讓攻擊者很難直接把 next 改成自己想要的位址。
    - 補充：「這一格自己的位址」就是 next 那 8 byte 在記憶體裡的位址。next 放在使用者區的最開頭，所以它的位址剛好就是 `malloc` 回傳的那個 `p`：

      ```text
                    標頭       使用者區
                  ┌────────┬─────────────────┬─────────────────┬──────
                  │ 0x21   │ next（8 byte）  │ 檢查值（8 byte） │ …
                  └────────┴─────────────────┴─────────────────┴──────
                            ▲
                            └── 這一格的位址 ＝ p

        存進 next 的值 ＝ 下一塊的位址  XOR  (p >> 12)
      ```

      在 `alloc.c` 裡，下一塊是 NULL（0），所以存進去的就是 `p >> 12`。為什麼要右移 12 位：位址的最低 12 位是在一頁（4096 byte）裡的位置，前面的實驗看得出來 `a` 每次都落在 `…2a0`，這部分每次都一樣，拿來做 XOR 等於沒混進東西。右移 12 位把這段去掉，只留下每次執行都會變的那部分（ASLR 換掉的位址高位），XOR 之後的結果才猜不到。
      - 補充：`a` 是誰、`p >> 12` 跟 4096 的關係：

        **`a` 是誰**：`a` 是[〈實驗：一塊實際佔多少〉](#實驗一塊實際佔多少)裡 `heap.c` 的第一行 `char *a = malloc(10);`，也就是程式第一次 `malloc` 拿到的那塊。

        **為什麼 `a` 每次都落在 `…2a0`**：`heap.c`（檔案：[`heap.c`](../small-project/s1-11-malloc-list/examples/heap/heap.c)）連跑三次，只看 `a` 和堆積的起點：

        ```text
                    [heap] 起點              a
        第 1 次     0x60e99ffb5 000          0x60e99ffb5 2a0
        第 2 次     0x645614d0e 000          0x645614d0e 2a0
        第 3 次     0x615f23f97 000          0x615f23f97 2a0
                    └── 每次都變 ──┘└固定┘     └── 每次都變 ──┘└固定┘
        ```

        - 堆積的起點一定頁對齊，最後 3 位一定是 `000`。
        - glibc 每次都先在起點放自己的 `0x290` byte（tcache），`a` 的標頭接在後面。所以 `a` 永遠是「起點 ＋ `0x2a0`」。
        - ASLR 每次搬動整個堆積，但只換**前面那段**。最後 3 位每次都一樣，攻擊者事先就知道。

        **12 位跟 4096 的關係**：一個十六進位數字是 4 個位元，3 個數字就是 12 個位元：

        ```text
        a = 0x 620c76634 2a0
               ┌─────────┬───┐
               │620c76634│2a0│
               └─────────┴───┘
                頁號        頁內偏移：3 個十六進位數字 = 12 位元
                （第幾頁）   範圍 0x000～0xfff = 0～4095，共 4096 種
                            → 剛好是一頁（4096 byte）裡的第幾個 byte
        ```

        右移 12 位，就是把右邊這 3 個數字擠掉（等於除以 4096），只剩頁號：

        ```text
        p        = 0x60e99ffb52a0
        p >> 12  = 0x60e99ffb5        ← 固定的 2a0 被丟掉，剩下的是每次執行都會變的頁號
        ```

        所以那段的意思是：拿 `p` 來混淆 next 時，最後 3 位每次都是 `2a0`，混進去等於沒混。glibc 先右移 12 位丟掉它們，只留下 ASLR 會變的頁號，XOR 之後的結果才猜不到。
- **`calloc` 全部是 0**。
- **`realloc` 換了位址**：要 400000 byte 原地長不下，搬到別處、前面的內容複製過去（`q` 前 8 個一樣）。所以 `realloc` 之後**舊指標不能再用**，而且一定要這樣寫：

  ```c
  int *tmp = realloc(q, newsize);
  if (!tmp) {
  	/* q 還有效，自己決定要 free 還是繼續用 */
  }
  q = tmp;
  ```

  寫成 `q = realloc(q, newsize);` 的話，失敗時 `q` 被蓋成 `NULL`，原本那塊再也找不到——洩漏（作業第 1 題）。
  - 補充：成功時 `q = tmp` 會不會洩漏舊的那塊？不會。`realloc` **成功**的時候，舊的那塊已經由 `realloc` 自己處理掉了，`q = tmp` 只是把指標換成唯一還活著的那一塊。分兩種情況：

    ```text
    情況一：原地長得下（tmp == q）
                             realloc 之前               realloc 之後
      q ─────────▶ ┌──────────┐              q ──┐
                   │ 舊的 32 B │                  ├──▶ ┌──────────────────────┐
                   └──────────┘           tmp ──┘    │ 同一塊，往後長大了     │
                                                     └──────────────────────┘
      只有一塊，q = tmp 等於什麼都沒換

    情況二：原地長不下，搬家（alloc.c 就是這種：「realloc 後位址換了」）
                                       realloc 裡面做了三件事：
      q ─────────▶ ┌──────────┐         ① 另外要一塊新的
                   │ 舊的 32 B │──┐      ② 把舊內容複製過去
                   └──────────┘  │      ③ free 掉舊的那塊  ←── 這一步 realloc 自己做了
                         ▲        │
                         │ ③ 已還給 glibc
                                  │ ②
                                  ▼
      tmp ───────▶ ┌──────────────────────┐
                   │ 新的 400000 B         │
                   └──────────────────────┘
      q 還指著舊位址，但那裡已經不是你的了（懸空指標）
    ```

    兩種情況都一樣：**成功之後，屬於你的只剩 `tmp` 指的那一塊**。`q = tmp` 是把指標換成新的那一塊；舊的 `q` 值本來就不能再用（情況一它跟 `tmp` 一樣，情況二它已經懸空）。最後 `free(q)` 釋放的是新的那塊，每一塊剛好釋放一次。讓程式搬家之後故意讀舊的 `q`，ASan 報 `heap-use-after-free`，並寫明是 `freed by … realloc`——搬家時舊塊確實是 `realloc` 自己 `free` 的（檔案：[`realloc_uaf.c`](../small-project/s1-11-malloc-list/examples/heap/realloc_uaf.c)，帶一個參數執行就會去讀舊的那塊）。

    洩漏只發生在失敗那條路：`realloc` 失敗時回傳 `NULL`，**原本那塊沒動、還是你的**（[第二節的表](#二malloccallocreallocfree)「失敗時」那一欄）。所以 `alloc.c` 先把結果放進 `tmp`：失敗時 `q` 還指著原本那塊，可以 `free(q)`；成功時舊塊已經處理掉，`q = tmp` 不會丟掉任何東西。
- **`calloc` 檢查乘法溢位**：`n * 4` 在 64 位元無號整數上回繞成 4（[第 2 課第八節〈溢位〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#八溢位無號回繞有號是未定義行為)），`malloc(n * 4)` 會開心地給你 4 byte，接著你以為有 `n` 個元素、一路寫下去就越界了；`calloc(n, 4)` 發現乘起來超過 `SIZE_MAX`，回傳 `NULL`。kernel 有同樣的設計：`kcalloc()`、`kmalloc_array()`、`array_size()` 都會檢查。

### 大塊的直接跟 kernel 要：`brk` 與 `mmap`

`big.c`（檔案：[`big.c`](../small-project/s1-11-malloc-list/examples/heap/big.c)）要一小塊、一大塊，用 `strace` 看它呼叫了哪些系統呼叫：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	char *small = malloc(1000);
	char *big = malloc(200000);

	printf("small = %p\nbig   = %p\n", (void *)small, (void *)big);
	free(big);
	free(small);
	return 0;
}
```

```text
$ gcc -Wall -Wextra big.c -o big && strace -e trace=brk,mmap,munmap ./big
（載入器與 libc 自己的 mmap 省略）
brk(NULL)                               = 0x5622e049c000
brk(0x5622e04bd000)                     = 0x5622e04bd000
mmap(NULL, 200704, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0) = 0x773bffbcf000
munmap(0x773bffbcf000, 200704)          = 0
small = 0x5622e049c2a0
big   = 0x773bffbcf010
+++ exited with 0 +++
```

- 第一次 `malloc` 時，glibc 用 `brk` 把堆積的尾端往上推 `0x21000`（132 KiB），之後的小區塊都從這一大片切，不必每次進 kernel。`small` 就在這片的 `+0x2a0`。
- 200000 byte 超過門檻（預設 128 KiB，`M_MMAP_THRESHOLD`），glibc 直接用 `mmap` 要一段新的分頁（200000＋8 byte 標頭＋前面空著的 8 byte，補到 4096 的倍數＝200704），`big` 在那段的 `+0x10`；`free(big)` 立刻 `munmap` 還給 kernel。
  - 補充：標頭不是 8 byte 嗎，`big` 怎麼在 `+0x10`？標頭還是 8 byte；`big` 在 `+0x10`，是因為 8 byte 標頭**前面還有 8 byte 空著**。跟堆積裡的區塊並排看（堆積那邊的版面見[〈實驗：一塊實際佔多少〉](#實驗一塊實際佔多少)第 4 條）：

    ```text
    堆積裡（brk 那片）                         mmap 來的那一段（big）

     …前一塊的資料 ┬──────────────┐             0x…000 ┌──────────────┐
                  │ 最後 8 byte  │ ← 借給前一塊用     │ 8 byte 空著  │ ← 沒有前一塊可借，值是 0
                  ├──────────────┤                   ├──────────────┤
                  │ 標頭 8 byte  │ 0x21 這種          │ 標頭 8 byte  │ 0x31002
     a ─────────▶ ├──────────────┤         big ─────▶├──────────────┤ ← 0x…010
                  │ 使用者區     │                    │ 使用者區     │
                  │              │                    │ 200000 byte  │
    ```

    - **堆積裡**：每塊開頭前面那 8 byte 的位置，是借給**前一塊**當資料用的，所以只算自己的 8 byte 標頭（「要的 byte＋8」補到 16 的倍數）。
    - **`mmap` 來的那一段**：全新的分頁，前面沒有區塊可借，glibc 照同樣的版面擺，所以開頭 8 byte 空著、接著 8 byte 標頭，`big` 落在 `+0x10`。偷看 `big` 前面兩格（檔案：[`big_header.c`](../small-project/s1-11-malloc-list/examples/heap/big_header.c)）：`((size_t *)big)[-1]` 是 `0x31002`（標頭：`0x31000`＝200704 是**整段**的大小，最後的 `2` 是旗標「這塊是 `mmap` 來的」，跟 `0x21` 拿最低位當旗標同一招，`free` 看到它就知道要 `munmap`），`((size_t *)big)[-2]` 是 `0`（空著的那 8 byte）。
    - 所以 200704 是 200000＋8（空著的）＋8（標頭）＝200016，補到 4096 的倍數。

    - 補充：每塊的標頭前面都一定有 8 byte 嗎？**位置一定有，但不一定是多花的**——glibc 每塊的版面固定是「8 byte 欄位＋8 byte 標頭＋使用者區」，`malloc` 回傳的永遠是 `+0x10`；那 8 byte 欄位只對「前一塊」有意義，看前一塊的狀態分三種（檔案：[`prevsize.c`](../small-project/s1-11-malloc-list/examples/heap/prevsize.c)）：

      ```text
      ① 前一塊還在用（最常見）
         │ a 的使用者區 ………………… │ 'AAAAAAAA'  │ 0x21 │ b 的使用者區
                                      └─ 這 8 byte ─┘
                                       是 a 的資料（借用）
         本機實測：a=malloc(24) 寫滿 'A'，b[-2] = 0x4141414141414141

      ② 前一塊被 free 成「大的」空閒塊
         │ x（已 free，0x7e0 大）……… │ 0x7e0       │ 0x20 │ y 的使用者區
                                      └─ 這 8 byte ─┘  └─ 最低位變 0：前一塊空了
                                       存「前一塊多大」
         本機實測：x=malloc(2000) 之後 free(x)，y[-2] = 0x7e0，y[-1] = 0x20

      ③ 沒有前一塊（堆積最開頭、mmap 來的一段）
         │ 0           │ 0x291 / 0x31002 │ 使用者區
         └─ 這 8 byte ─┘
          真的空著
         本機實測：堆積起點 [0] = 0、[1] = 0x291；big[-2] = 0
      ```

      - **①**：前一塊在用時，它的資料可以一路寫到這 8 byte，所以 `malloc(10)` 可用 24 而不是 16；這 8 byte 算前一塊的，每塊只多花自己的 8 byte 標頭。
      - **②**：前一塊被 `free` 成大的空閒塊時，glibc 在這 8 byte 記下它的大小（`0x7e0`＝2016），並把這一塊標頭的最低位清成 0。之後這一塊也被 `free` 時，看到最低位是 0，就從這 8 byte 知道往前多遠是前一塊的開頭，把兩塊合併成一大塊——這就是 `PREV_INUSE` 旗標的用途。（用 2000 這麼大，是因為小塊 `free` 後進 tcache，glibc 把它當成還在用，不清旗標、也不寫這 8 byte。）
      - **③**：前面沒有區塊，這 8 byte 沒有用途，就是 0——`big` 就是這種情況，所以 200704 要把它算進去。

      ②的合併、空閒塊怎麼管，正文沒教、也不用背；記住「位置一定在，前一塊在用時是借給它的，只有最開頭才真的浪費」就夠了。
  - 補充：`strace` 看到 `mmap` 切了 200704，gdb `info proc mappings` 卻看到 `0x34000`（212992）？兩個都對，gdb 那一行多出的 12288（`0x3000`）是**旁邊另一段緊貼著的對映被併進同一行**。在 `malloc(200000)` 前後各看一次 `info proc mappings`（`strace` 也對過）：

    ```text
                   malloc(200000) 之前                       malloc(200000) 之後

                                                   0x7ffff7f6d000 ┌──────────────────┐ ─┐
                                                                  │ big 那塊         │  │
                                                                  │ 0x31000 = 200704 │  │ info proc mappings
                                                                  │ （strace 看到的） │  │ 只印一行：
    0x7ffff7f9e000 ┌──────────────────┐            0x7ffff7f9e000 ├──────────────────┤  │ 0x34000 = 212992
                   │ 0x3000 = 12288   │                           │ 0x3000 = 12288   │  │
                   │ ld.so 在 main 前 │                           │ （原本就在）     │  │
                   │ 要的             │                           │                  │  │
    0x7ffff7fa1000 └──────────────────┘            0x7ffff7fa1000 └──────────────────┘ ─┘
                   rw-p、匿名                                     兩段都是 rw-p、匿名
    ```

    - **那 `0x3000` 是誰**：`ld.so` 在 `main` 之前自己 `mmap` 的 12288 byte（這個執行緒自己的區塊，`fs` 暫存器指向裡面）；`malloc` 之前看，它單獨一行、大小 `0x3000`。
    - **為什麼連在一起**：kernel 給新的 `mmap` 找位址，預設從高往低找空位，`big` 的 `0x31000` 就落在它正下方，尾端剛好接上它的開頭。
    - **為什麼只印一行**：kernel 用 VMA（Virtual Memory Area，虛擬記憶體區段）記每一段；兩段相鄰、權限都是 `rw-p`、都是匿名對映，kernel 就把它們併成一個 VMA。`info proc mappings` 讀的是 `/proc/<pid>/maps`，一個 VMA 一行，所以看到合併後的 `0x34000`。

    `strace` 記的是「這次 `mmap` 要了多少」，`maps` 記的是「現在有哪些區段」，兩者不一定相等。要認出 `big` 那段，看起點：`p big` 是 `0x7ffff7f6d010`，減掉 16 byte 標頭就是那一行的開頭 `0x7ffff7f6d000`。VMA 怎麼合併是第 ③ 站的內容，現在知道「`maps` 的一行不一定只是一次 `mmap`」就夠了。
- 小區塊 `free` 之後**不會**還給 kernel，只是回到 glibc 的空閒串列——這就是 `alloc.c` 裡 `q` 拿到舊資料的原因。`brk`／`mmap`、分頁、為什麼新分頁一定是 0，是第 ③ 站的內容。

---

## 三、五種記憶體錯誤，用 ASan 抓

CS:APP 9.11 列了十種常見的記憶體錯誤；跟動態配置直接相關、kernel 的 bug 報告裡最常見的是這五種：

| 錯誤 | 做了什麼 | 不開 ASan 跑起來 | ASan 的報告 |
|---|---|---|---|
| 洩漏（memory leak） | 要了沒還 | 完全正常 | `LeakSanitizer: detected memory leaks` |
| 釋放後使用（use-after-free，UAF） | `free` 之後還讀寫 | 讀到垃圾、照跑 | `heap-use-after-free` |
| 重複釋放（double free） | 同一塊 `free` 兩次 | glibc 有時抓得到（`abort`），有時抓不到 | `attempting double-free` |
| 越界（heap buffer overflow） | 寫或讀超過要的大小 | 常常照跑、結果正確 | `heap-buffer-overflow` |
| 未初始化（uninitialized read） | 沒給值就讀 | 看運氣 | **抓不到**（要用別的工具） |

**ASan 怎麼用**：編譯和連結都加 `-fsanitize=address`，再加 `-g` 讓報告有行號。它在每個記憶體存取前插一段檢查，對照一份「影子記憶體（shadow memory）」：程式的每 8 byte 對應 1 byte 的影子，記著這 8 byte 能不能碰。每塊 `malloc` 的前後多放一段不能碰的**紅區（redzone）**；`free` 掉的區塊不馬上給別人，先放進**隔離區（quarantine）**、標成不能碰。所以越界碰到紅區、UAF 碰到隔離區，都會當場被抓，而且報告裡有「在哪裡配置、在哪裡釋放」。代價是程式變慢約 2 倍、記憶體用量變大，只在測試時開。發現錯誤時 ASan 印報告、結束狀態 1。

- 補充：紅區為什麼不能碰？**不是裡面放了什麼重要的東西，而是 ASan 故意把它設成「正確的程式絕對不會碰到」的空白**，所以只要碰到，就證明程式越界了。拿 `slack.c`（檔案：[`slack.c`](../small-project/s1-11-malloc-list/examples/heap/slack.c)，`malloc(10)` 之後寫 `a[12]`）加 `-fsanitize=address` 跑，報告裡的影子記憶體：

  ```text
  位址      …000 ─ …00f   …010 ─ …017   …018 ─ …01f        …020 之後
           ┌─────────────┬─────────────┬───────────────────┬──────────────┐
  實際記憶體 │ 左紅區       │ a[0]～a[7]  │ a[8] a[9] │ 6 byte │ 右紅區 …     │
           │ （ASan 多配） │             │ 你的  │ 多出來 │ （ASan 多配） │
           └─────────────┴─────────────┴───────────────────┴──────────────┘
  影子      fa fa          00            [02]                fa fa fa …
            不能碰          8 byte 全能碰   只有前 2 byte 能碰    不能碰
                                            ▲
                                    a[12]＝…01c 落在這格的第 5 byte → 當場報錯
  ```

  - **紅區是 ASan 自己多配的**：你要 10 byte，ASan 實際向底下要更大的一塊，把你的 10 byte 放在中間，前後各留一段空白。這兩段空白不屬於任何變數，也不屬於別的區塊，所以照 C 的規則，沒有任何合法的存取會落在那裡。
  - **「不能碰」是 ASan 在影子記憶體裡寫的標記**：紅區的影子是 `fa`，你的 10 byte 是 `00` 加上 `02`（`02`：這 8 byte 只有前 2 byte 能碰）。程式每次讀寫記憶體之前，ASan 都會先查一次影子，標記不允許就印報告、結束程式。
  - **為什麼要特地多配一段**：沒有 ASan 時，照[〈實驗：一塊實際佔多少〉](#實驗一塊實際佔多少)的版面，你那塊後面緊接著的是**下一塊的標頭**，越界寫入會悄悄把它蓋掉，等很久以後 `free` 或 `malloc` 讀到它才出事。紅區把「蓋到鄰居」換成「先踩到一條一定會響的絆線」，錯誤就在犯錯的那一行當場被抓到。
  - **為什麼前後都要放**：最常見的越界是寫超過尾端（`a[10]`、`a[12]`），會落在右紅區；往前寫（`a[-1]`）會落在左紅區。

  紅區有一個限制：越界跳得太遠，直接跳過紅區、落到另一塊「能碰」的區塊裡，ASan 就抓不到。不過大部分的越界都只差一點點，會落在紅區裡。

下面每個實驗都跑兩次：一般編譯、加 ASan。ASan 報告裡呼叫堆疊的 libc 那幾行（`__libc_start_call_main`、`_start`）與路徑前綴省略，其他照原樣。

### ① 洩漏：`leak.c`

`leak.c`（檔案：[`leak.c`](../small-project/s1-11-malloc-list/examples/errors/leak.c)）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *dup_upper(const char *s)
{
	size_t n = strlen(s);
	char *p = malloc(n + 1);

	if (!p)
		return NULL;
	for (size_t i = 0; i <= n; i++)
		p[i] = (s[i] >= 'a' && s[i] <= 'z') ? s[i] - 32 : s[i];
	return p;
}

int main(void)
{
	char *a = dup_upper("hello");
	char *b = dup_upper("world");

	printf("%s %s\n", a, b);
	free(a);			/* 忘了 free(b) */
	return 0;
}
```

```text
$ gcc -Wall -Wextra -g leak.c -o leak && ./leak; echo "exit=$?"
HELLO WORLD
exit=0
```

```text
$ gcc -Wall -Wextra -g -fsanitize=address leak.c -o leak_asan && ./leak_asan; echo "exit=$?"
HELLO WORLD

=================================================================
==21604==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 6 byte(s) in 1 object(s) allocated from:
    #0 0x775050cfd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5b505a8e8298 in dup_upper …/errors/leak.c:8
    #2 0x5b505a8e8464 in main …/errors/leak.c:20

SUMMARY: AddressSanitizer: 6 byte(s) leaked in 1 allocation(s).
exit=1
```

- 一般執行完全正常：程式結束時 kernel 把整個行程的記憶體收回，洩漏看不出來。問題在**跑很久的程式**（伺服器、kernel 本身）：每次洩漏一點，越用越多。kernel 沒有「結束時收回」這回事，洩漏的記憶體一直到關機都拿不回來。
  - 補充：被殺掉也一樣嗎？一樣。行程不管是正常 `exit`，還是被訊號殺掉（`kill -9`、segfault），kernel 都會把它整個位址空間拆掉；heap 連同裡面洩漏的區塊一起收回，不會因為沒 `free` 就少掉：

    ```text
    行程活著的時候                               行程結束（exit 或被殺）
    ┌────────────────── 位址空間 ─────────────┐
    │ .text / .data                           │
    │ heap ┌────────┐┌────────┐┌────────┐     │   kernel 把這整張表拆掉
    │      │ 用中   ││ 洩漏 ✗ ││ 洩漏 ✗ │     │ ──────────────────────▶ 所有分頁還給 kernel
    │      └────────┘└────────┘└────────┘     │   （不管 malloc 的帳上
    │ stack                                   │     哪些區塊沒 free）
    └─────────────────────────────────────────┘
            ↑
      malloc/free 只是行程自己在這塊 heap 裡記帳
    ```

    重點是 `free` 只是在 heap 裡做記帳，kernel 不知道哪一塊沒 `free`，也不需要知道；行程一結束，kernel 收回的是整塊空間，不是一塊一塊收。所以洩漏真正的問題在**不會結束的程式**：伺服器、daemon 每次洩漏一點，越跑越大，最後被 OOM killer（記憶體耗盡時殺行程的機制）殺掉；kernel 本身更嚴重，它沒有「結束」這回事，洩漏的記憶體一直到關機都拿不回來。

    例外：只有屬於這個行程位址空間的東西才會跟著收回。下面這些不屬於位址空間，行程死了還留著：
    - **System V 共享記憶體**（`shmget`）：要有人用 `shmctl(IPC_RMID)` 刪掉才會釋放，`ipcs -m` 看得到殘留的。
    - **`/dev/shm`、`/tmp` 這類 tmpfs 上的檔案**：它們其實放在記憶體裡，檔案不刪就一直佔著。
    - **kernel 自己 `kmalloc` 沒還的記憶體**：這不屬於任何行程，所以 kernel 才需要 kmemleak 這種工具去抓。
- 洩漏檢查（LeakSanitizer，LSan）在程式**結束時**掃一遍：還有哪些區塊沒人指著。報告寫的是**配置的地方**（`leak.c:8`，從 `main` 第 20 行呼叫）——它不知道你「應該在哪裡 `free`」，那要自己想。6 byte 就是 `"WORLD"` 加 `'\0'`。
- 「Direct leak」是指沒有任何指標指著這塊；「Indirect leak」是只被另一塊洩漏的記憶體指著（例如串列的頭洩漏了，後面的節點都算 indirect）。
- **一個陷阱：LSan 報告洩漏時，`stdout` 如果接到管線或檔案，緩衝區裡還沒寫出去的輸出會不見**（`./leak_asan > out.txt` 之後 `out.txt` 是 0 byte，本機實測）。LSan 在結束的收尾階段做檢查，發現洩漏就直接用 `_exit` 結束，`stdout` 的緩衝區沒機會寫出去（`stdout` 的緩衝見 [第 8 課第五節〈輸出順序為什麼會變〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#輸出順序為什麼會變stdout-有緩衝stderr-沒有)）。直接在終端機跑（行緩衝）就看得到。

### ② 釋放後使用：`uaf.c`

`uaf.c`（檔案：[`uaf.c`](../small-project/s1-11-malloc-list/examples/errors/uaf.c)）：

```c
#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

int main(void)
{
	struct node *n = malloc(sizeof(*n));

	if (!n)
		return 1;
	n->val = 42;
	n->next = NULL;
	free(n);
	printf("val = %d\n", n->val);	/* free 之後還在用 */
	return 0;
}
```

```text
$ gcc -Wall -Wextra -g uaf.c -o uaf && ./uaf; echo "exit=$?"
uaf.c: In function ‘main’:
uaf.c:18:9: warning: pointer ‘n’ used after ‘free’ [-Wuse-after-free]
   18 |         printf("val = %d\n", n->val);   /* free 之後還在用 */
      |         ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
uaf.c:17:9: note: call to ‘free’ here
   17 |         free(n);
      |         ^~~~~~~
val = 503047060
exit=0
```

```text
$ gcc -Wall -Wextra -g -fsanitize=address uaf.c -o uaf_asan && ./uaf_asan; echo "exit=$?"
（同樣的編譯警告省略）
=================================================================
==21618==ERROR: AddressSanitizer: heap-use-after-free on address 0x502000000010 at pc 0x564f65404339 bp 0x7ffdce43eaf0 sp 0x7ffdce43eae0
READ of size 4 at 0x502000000010 thread T0
    #0 0x564f65404338 in main …/errors/uaf.c:18

0x502000000010 is located 0 bytes inside of 16-byte region [0x502000000010,0x502000000020)
freed by thread T0 here:
    #0 0x7286d08fc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x564f65404309 in main …/errors/uaf.c:17

previously allocated by thread T0 here:
    #0 0x7286d08fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x564f6540427e in main …/errors/uaf.c:11

SUMMARY: AddressSanitizer: heap-use-after-free …/errors/uaf.c:18 in main
Shadow bytes around the buggy address:
（前面 5 行都是 00，省略）
=>0x502000000000: fa fa[fd]fd fa fa fa fa fa fa fa fa fa fa fa fa
exit=1
```

- 一般執行印出 `503047060` 而不是 42：`free` 時 glibc 在這塊開頭寫了 tcache 的「下一塊」編碼值（第二節〈`malloc` 不清 0〉），`val` 剛好在開頭。如果這時別人 `malloc` 拿到同一塊、寫了自己的資料，你讀到的就是別人的資料；更糟的是**寫入**——你會蓋掉別人的資料或配置器的串列。kernel 的 UAF 是最常見的安全漏洞類型之一。
- gcc 12 起有 `-Wuse-after-free`（包含在 `-Wall`），這種「同一個函式裡、看得出來」的可以在編譯時抓到；指標經過別的函式、存在 `struct` 裡就看不到了，要靠 ASan。
- ASan 報告三段：**哪裡讀**（第 18 行，讀 4 byte）、**在哪裡 `free` 的**（第 17 行）、**在哪裡 `malloc` 的**（第 11 行）。
- 影子位元組：`fd` 是「已釋放」（Freed heap region），`fa` 是紅區（Heap left redzone）；`[ ]` 括起來的是出事的那 8 byte。`16-byte region` 是 `struct node` 的大小（`int` 4＋padding 4＋指標 8，[第 10 課〈對齊規則〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#對齊規則每個欄位放在自己大小的倍數上)）。

### ③ 重複釋放：`dfree.c`

`dfree.c`（檔案：[`dfree.c`](../small-project/s1-11-malloc-list/examples/errors/dfree.c)）：

```c
#include <stdlib.h>

int main(void)
{
	char *p = malloc(32);
	char *alias = p;

	free(p);
	free(alias);			/* 同一塊 free 兩次 */
	return 0;
}
```

```text
$ gcc -Wall -Wextra -g dfree.c -o dfree && ./dfree; echo "exit=$?"
（-Wuse-after-free 警告：pointer ‘alias’ used after ‘free’，省略）
free(): double free detected in tcache 2
exit=134
```

```text
$ gcc -Wall -Wextra -g -fsanitize=address dfree.c -o dfree_asan && ./dfree_asan; echo "exit=$?"
=================================================================
==21641==ERROR: AddressSanitizer: attempting double-free on 0x503000000040 in thread T0:
    #0 0x7cb88b6fc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x607710b421e2 in main …/errors/dfree.c:9

0x503000000040 is located 0 bytes inside of 32-byte region [0x503000000040,0x503000000060)
freed by thread T0 here:
    #1 0x607710b421d6 in main …/errors/dfree.c:8

previously allocated by thread T0 here:
    #1 0x607710b421be in main …/errors/dfree.c:5

SUMMARY: AddressSanitizer: double-free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52 in free
==21641==ABORTING
exit=1
```

- 一般執行這次被抓到了：glibc 的 `free` 會檢查「這塊是不是已經在 tcache 裡」（就是第二節看到的那個檢查值），是的話印 `free(): double free detected in tcache 2` 並呼叫 `abort()`，行程被 `SIGABRT`（6）殺掉，結束狀態 128＋6＝134（[第 3 課〈結束狀態 139 和 134 是什麼〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#結束狀態-139-和-134-是什麼)）。但 glibc 只檢查得到最簡單的情況；中間隔了別的 `free`、`malloc`，就可能抓不到，結果是**同一塊被配給兩個人**。
- 用 `alias` 是故意的：真實的 double free 幾乎都是「兩個指標指著同一塊，兩邊各以為自己負責 `free`」。把 `p` 設成 `NULL` 擋不住 `alias`。解法是講清楚**誰擁有這塊記憶體**（誰負責 `free`），kernel 用參考計數（`kref`）處理「好幾個人共用」的情況。

### ④ 越界：`overflow.c`

`overflow.c`（檔案：[`overflow.c`](../small-project/s1-11-malloc-list/examples/errors/overflow.c)）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
	const char *src = "hello";
	char *p = malloc(strlen(src));	/* 少算了結尾的 '\0' */

	if (!p)
		return 1;
	strcpy(p, src);
	printf("%s\n", p);
	free(p);
	return 0;
}
```

```text
$ gcc -Wall -Wextra -g overflow.c -o overflow && ./overflow; echo "exit=$?"
hello
exit=0
```

```text
$ gcc -Wall -Wextra -g -fsanitize=address overflow.c -o overflow_asan && ./overflow_asan; echo "exit=$?"
=================================================================
==21654==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x502000000015 at pc 0x78d7d92a7923 bp 0x7ffc99e6a2c0 sp 0x7ffc99e69a68
WRITE of size 6 at 0x502000000015 thread T0
    #0 0x78d7d92a7922 in strcpy ../../../../src/libsanitizer/asan/asan_interceptors.cpp:563
    #1 0x5ca75843a298 in main …/errors/overflow.c:12

0x502000000015 is located 0 bytes after 5-byte region [0x502000000010,0x502000000015)
allocated by thread T0 here:
    #0 0x78d7d92fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5ca75843a273 in main …/errors/overflow.c:8

SUMMARY: AddressSanitizer: heap-buffer-overflow ../../../../src/libsanitizer/asan/asan_interceptors.cpp:563 in strcpy
Shadow bytes around the buggy address:
（前面 5 行都是 00，省略）
=>0x502000000000: fa fa[05]fa fa fa fa fa fa fa fa fa fa fa fa fa
（後面都是 fa，省略）
exit=1
```

- 一般執行**結果完全正確**：要 5 byte，glibc 實際給 24 byte（第二節），多寫的 `'\0'` 落在可用範圍內，什麼事都沒有。這就是越界最可怕的地方：測試都過，換個大小（剛好 24、25 byte）或換一套 `malloc` 才出事。
- ASan 不管 glibc 實際給多少，**只認你要的 5 byte**：影子位元組 `05` 表示「這 8 byte 只有前 5 個可以碰」，第 6 個 byte（`0x…15`）就是越界。報告說 `strcpy` 想寫 6 byte，位置是「5-byte region 之後 0 byte」。
- 這也是 `strlen` 和陣列大小差 1 的老問題（[第 3 課第四節〈字串〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#四字串以-0-結尾的-char-陣列)）。

### ⑤ 未初始化：`uninit.c`

`uninit.c`（檔案：[`uninit.c`](../small-project/s1-11-malloc-list/examples/errors/uninit.c)）：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int *sum = malloc(sizeof(*sum));	/* 沒給初值 */

	if (!sum)
		return 1;
	for (int i = 1; i <= 3; i++)
		*sum += i;
	printf("sum = %d\n", *sum);
	free(sum);
	return 0;
}
```

```text
$ gcc -Wall -Wextra -g uninit.c -o uninit && ./uninit; echo "exit=$?"
sum = 6
exit=0
```

```text
$ gcc -Wall -Wextra -g -fsanitize=address uninit.c -o uninit_asan && ./uninit_asan; echo "exit=$?"
sum = -1094795580
exit=0
```

- 一般執行「剛好」是 6：這是程式第一次 `malloc`，拿到的是 kernel 剛給的、全是 0 的分頁。只要前面有人用過再 `free`（第二節的 `q`），就會是垃圾。
- ASan **沒有報錯**，結束狀態 0。ASan 只檢查「這個位址能不能碰」，不追蹤「這個值有沒有被寫過」。它做的是把新配置的記憶體填滿 `0xbe`，讓問題比較容易被看出來：`-1094795580` 就是 `0xbebebebe`＋6。
- 抓未初始化的工具：
  - gcc 的 `-Wmaybe-uninitialized`（`-Wall` 包含，但要 `-O1` 以上才有資料流分析）：`gcc -O2 -Wall` 編這支會警告 `‘*sum’ may be used uninitialized`（本機實測）；
  - gcc 的靜態分析 `-fanalyzer`：`warning: use of uninitialized value ‘*sum’ [CWE-457]`（本機實測）；
  - MemorySanitizer（`-fsanitize=memory`）：只有 clang 有；
  - Valgrind 的 memcheck：不用重新編譯、直接 `valgrind ./uninit`，五種錯誤都抓得到（未初始化要等那個值**影響了分支或輸出**才報）。**本機沒有安裝，未實測**（`sudo apt install valgrind`）。

### 五種錯誤的共同點

除了洩漏，另外四種都是**未定義行為**：C 標準不規定會發生什麼，所以「一般執行結果正確」證明不了什麼。kernel 自己也有同樣的工具：KASAN（kernel 版的 ASan）、kmemleak（洩漏）、KMSAN（未初始化），測試 kernel 都會開；syzbot 這類模糊測試（fuzzing）每天回報的 bug 大多是這幾類。

---

## 四、指標的指標：要改呼叫者的指標

C 的參數都是**傳值**：函式拿到的是呼叫者那個值的**複本**。要讓函式改呼叫者的 `int`，就傳 `int *`；同樣的道理，要讓函式改呼叫者的**指標**，就要傳「指向那個指標的指標」。

最常見的場合是串列的頭：在最前面插一個節點，`main` 的 `head` 就要改成指向新節點。`remove.c`（第五節完整原始碼）裡的 `push_front`：

```c
static int push_front(struct node **headp, int val)
{
	struct node *n = malloc(sizeof(*n));

	if (!n)
		return -1;
	n->val = val;
	n->next = *headp;	/* 新節點接在原本的第一個前面 */
	*headp = n;		/* 改的是 main 的 head */
	return 0;
}
```

呼叫寫 `push_front(&head, v)`。三個名字分清楚：

| 寫法 | 型別 | 是什麼 |
|---|---|---|
| `headp` | `struct node **` | `main` 的 `head` 這個**變數的位址** |
| `*headp` | `struct node *` | `main` 的 `head` 的**值**：第一個節點的位址 |
| `**headp` | `struct node` | 第一個節點本身 |

```text
  main 的堆疊                          堆積
  ┌──────────────┐   *headp       ┌─────┬──────┐     ┌─────┬──────┐
  │ head ────────┼───────────────▶│ 1   │ next ┼────▶│ 2   │ NULL │
  └──────────────┘                └─────┴──────┘     └─────┴──────┘
        ▲
        │ headp（push_front 的參數）
```

如果參數寫成 `struct node *head`，`head = n;` 改的是 `push_front` 自己的那份複本，函式一回傳就沒了，`main` 的 `head` 還是原本的值，新節點也沒人指著——洩漏。

kernel 裡指標的指標隨處可見：`int (*probe)(…, struct foo **out)` 這類「把配置好的物件交回給呼叫者」的介面，以及下一節的串列操作。

---

## 五、單向鏈結串列：Linus 的 `**pp`

[Linus 的 good taste 第 1 條〈消除特殊情況〉](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況)用的經典例子，就是「從單向串列刪掉一個節點」。`remove.c`（檔案：[`remove.c`](../small-project/s1-11-malloc-list/examples/pp/remove.c)）寫了兩個版本：

```c
#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

/* 指標的指標：改的是呼叫者的那個指標變數 */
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

/* 版本一：要特判「刪的是第一個」 */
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

/* 版本二：pp 指向「指向目前節點的那個指標」，第一個節點不必特判 */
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

static void print(const char *tag, const struct node *n)
{
	printf("%-16s", tag);
	for (; n; n = n->next)
		printf(" %d", n->val);
	printf("\n");
}

static void free_all(struct node *n)
{
	while (n) {
		struct node *next = n->next;

		free(n);
		n = next;
	}
}

int main(void)
{
	struct node *head = NULL;

	for (int v = 5; v >= 1; v--)
		if (push_front(&head, v))
			return 1;
	print("start", head);
	remove_special(&head, 1);
	print("special del 1", head);
	remove_special(&head, 4);
	print("special del 4", head);
	remove_pp(&head, 2);
	print("pp del 2", head);
	remove_pp(&head, 5);
	print("pp del 5", head);
	remove_pp(&head, 9);
	print("pp del 9", head);
	free_all(head);
	return 0;
}
```

```text
$ gcc -Wall -Wextra -g -fsanitize=address,undefined remove.c -o remove && ./remove; echo "exit=$?"
start            1 2 3 4 5
special del 1    2 3 4 5
special del 4    2 3 5
pp del 2         3 5
pp del 5         3
pp del 9         3
exit=0
```

兩個版本結果一樣（刪第一個、刪中間、刪最後一個、刪不存在的都對），ASan 和 UBSan 都沒報錯。差別在想法：

- **版本一**想的是「節點」：找到要刪的 `cur`，把**前一個節點**的 `next` 改掉。但第一個節點沒有前一個節點，指著它的是 `head` 這個變數，所以要 `if (!prev)` 特判。
- **版本二**想的是「指著節點的那個指標」：要刪一個節點，就是把**指著它的那個指標**改成指向它的下一個。第一個節點是被 `head` 指著，其他節點是被前一個節點的 `next` 指著——**兩者都是 `struct node *` 型別的一格記憶體**，`pp` 就指向那一格。`*pp = victim->next;` 對兩種情況都成立，特殊情況消失了。

`pp` 怎麼走（刪 4，串列 `1 2 3 4 5`）：

```text
  開始  pp = &head ──────────▶ head ─▶ [1|next] ─▶ [2|next] ─▶ [3|next] ─▶ [4|next] ─▶ [5|NULL]
  第 1 圈 pp = &(1 的 next)                ▲
  第 2 圈 pp = &(2 的 next)                            ▲
  第 3 圈 pp = &(3 的 next)：*pp 是 4，停                           ▲
  *pp = victim->next：3 的 next 改成指向 5，free(4)
```

`while` 的那行 `pp = &(*pp)->next;` 由內往外讀：`*pp` 是目前節點的位址，`(*pp)->next` 是它的 `next` 欄位，`&` 取那個欄位的位址。`->` 比 `&` 優先，所以不用再加括號。

`-O2` 的組合語言（`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none remove.c`，只看 `remove_pp`；`.p2align` 對齊指示詞省略）：

```asm
remove_pp:
	movq	%rdi, %rax            # %rax = pp = headp
	movq	(%rdi), %rdi          # %rdi = *pp（目前節點）
	testq	%rdi, %rdi
	jne	.L19                  # 不是 NULL 就去比較
	ret
.L21:
	leaq	8(%rdi), %rax         # pp = &cur->next（next 在偏移 8）
	movq	8(%rdi), %rdi         # cur = cur->next
	testq	%rdi, %rdi
	je	.L18                  # 走到底了
.L19:
	cmpl	%esi, (%rdi)          # cur->val 跟 val 比
	jne	.L21
	movq	8(%rdi), %rdx         # victim->next
	movq	%rdx, (%rax)          # *pp = victim->next
	jmp	free@PLT              # 尾呼叫 free(victim)
.L18:
	ret
```

`pp` 就是 `%rax` 裡的一個位址，`pp = &(*pp)->next` 只是一條 `leaq 8(%rdi), %rax`——「指標的指標」在機器上沒有什麼特別，就是存著另一格記憶體的位址。

---

## 六、kernel 的串列：`list_head` 與 `container_of`

### 兩種串法

第五節的 `struct node` 把資料（`val`）和串列的指標（`next`）寫在同一個型別裡：要串 `struct task` 就要寫一個 `struct task_node`，要串 `struct file` 再寫一個，每種串列的插入、刪除都要重寫一次。通用的寫法有兩種：

| 寫法 | 長相 | 問題 |
|---|---|---|
| 節點指向資料 | `struct node { void *data; struct node *next; };` | 每個物件要**多配置一個節點**；從物件找不到自己的節點；`void *` 沒有型別檢查 |
| **把節點嵌在資料裡（intrusive list，嵌入式串列）** | `struct task { …; struct list_head all; };` | 沒有額外配置；一個物件可以嵌好幾個節點，**同時掛在好幾條串列上** |

kernel 用的是第二種：`struct list_head` 只有兩個指標，不知道自己嵌在什麼東西裡。

```c
struct list_head {
	struct list_head *next, *prev;
};
```

（本機 [`include/linux/types.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/types.h#L204) 第 204 行。本節 kernel 檔案的連結都指向上游 v7.0 的同一個檔案，行號跟本機一樣。）

### 環狀雙向、帶一個頭

kernel 的串列有三個特點：

1. **雙向**：有 `prev`，從任何一個節點都能直接把自己拿掉，不用像單向串列從頭找前一個。
2. **環狀**：最後一個的 `next` 指回頭，頭的 `prev` 指向最後一個。
3. **有一個不放資料的頭（sentinel，哨兵）**：串列本身就是一個獨立的 `struct list_head`。**空串列是「頭指向自己」**，不是 `NULL`。

```text
  空串列                      三個節點
  ┌──────────┐               ┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐
  │ head     │               │ head     │───▶│ A.all    │───▶│ B.all    │───▶│ C.all    │──┐
  │ next ─┐  │               │          │◀───│          │◀───│          │◀───│          │  │
  │ prev ─┤  │               └──────────┘    └──────────┘    └──────────┘    └──────────┘  │
  └───────┴──┘                  ▲  ▲ C.all.next 指回 head；head.prev 指向 C.all          │
   都指回自己                     │  └──────────────────────────────────────────────────────┘
```

這三點加起來，就是第五節「消除特殊情況」的另一個答案：插入、刪除時，前後一定有節點（最差也是頭自己），**完全沒有 `NULL` 要檢查**。kernel 的 `list_add` 與 `list_add_tail` 是同一個函式，只是給的前後鄰居不同（本機 [`include/linux/list.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/list.h)，`__list_add_valid` 是開了除錯選項才有作用的檢查）：

```c
static __always_inline void __list_add(struct list_head *new,
				       struct list_head *prev,
				       struct list_head *next)
{
	if (!__list_add_valid(new, prev, next))
		return;

	next->prev = new;
	new->next = next;
	new->prev = prev;
	WRITE_ONCE(prev->next, new);
}

static __always_inline void list_add(struct list_head *new,
				     struct list_head *head)
{
	__list_add(new, head, head->next);
}

static inline void list_add_tail(struct list_head *new, struct list_head *head)
{
	__list_add(new, head->prev, head);
}
```

`list_add` 插在頭的後面（變成第一個，當堆疊用）；`list_add_tail` 插在頭的前面，在環狀串列裡就是**最後一個**（當佇列用）。`WRITE_ONCE` 是[第 10 課〈`volatile`〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#volatile每一次讀寫都要真的去碰記憶體)提過的那個，給不拿鎖就讀串列的人（RCU）看的。

- 補充：`WRITE_ONCE(prev->next, new)` 不讀記憶體，它就只是一次寫入。它要求編譯器在這裡用**一條指令**把這一格寫掉，不准省略、延後或拆開。它不是鎖，不會擋住任何人，而且只管這一格。

### `container_of`：從成員退回整個 `struct`

這一段要回答的問題：**走訪串列時手上只有 `all` 欄位的位址，怎麼拿到整個 `struct task`？**

**第 1 步：`struct task` 在記憶體裡長怎樣**

```c
struct list_head {
	struct list_head *next, *prev;      /* 兩個指標，16 byte */
};

struct task {
	int pid;                /* 4 byte  */
	char name[12];          /* 12 byte */
	struct list_head all;   /* 16 byte：掛在「全部的 task」串列上 */
	struct list_head run;   /* 16 byte：掛在「可執行」串列上 */
};
```

`t` 是 `malloc` 拿到的一個 `struct task *`。各欄位的偏移是下面〈實驗：[`mylist.h`](../small-project/s1-11-malloc-list/examples/klist/mylist.h) 與 [`tasks.c`](../small-project/s1-11-malloc-list/examples/klist/tasks.c)〉第一行印出來的實測值（`offsetof(all) = 16, offsetof(run) = 32, sizeof = 48`）：

```text
  t ─────────────▶ ┌──────────────────┐  第 0 byte
                   │ pid   (4 byte)   │
                   ├──────────────────┤  第 4 byte
                   │ name  (12 byte)  │
  &t->all ───────▶ ├──────────────────┤  第 16 byte  ← all 的偏移 = 16
                   │ all.next         │
                   │ all.prev         │
  &t->run ───────▶ ├──────────────────┤  第 32 byte  ← run 的偏移 = 32
                   │ run.next         │
                   │ run.prev         │
                   └──────────────────┘  第 48 byte
```

**第 2 步：串列裡的指標指向 `all`，不是 task 的開頭**

`list_head` 的 `next` 型別是 `struct list_head *`。它不知道自己嵌在 task 裡，只能指向下一個 task 的 `all` 欄位：

```text
  頭 all_tasks          task A                       task B
  ┌────────┐          ┌──────────┐                 ┌──────────┐
  │ next ──┼────┐     │ pid      │                 │ pid      │
  └────────┘    │     │ name     │                 │ name     │
                └────▶│ all.next ┼────────────────▶│ all.next ┼──▶ …
                      │ all.prev │                 │ all.prev │
                      │ run …    │                 │ run …    │
                      └──────────┘                 └──────────┘
                      ▲
                      箭頭打在 all，不在 pid（task 的開頭）
```

所以走訪時拿到的 `p = all_tasks.next` 是 A 的 `all` 的位址（`&A->all`）。可是要讀 `pid`、`name`，得先有 A 的開頭。

**第 3 步：往回退 16 byte 就是開頭**

`all` 在每個 task 裡都固定在第 16 byte（前面是 `pid` 4 byte＋`name` 12 byte），所以：

```text
  task 的開頭 = all 的位址 − 16
```

`container_of(p, struct task, all)` 做的就是這個減法：

```c
#define container_of(ptr, type, member) \
	((type *)((char *)(ptr) - offsetof(type, member)))
```

| 部分 | 套進這個例子 | 做什麼 |
|---|---|---|
| `offsetof(type, member)` | `offsetof(struct task, all)` → 16 | 算出要退幾 byte，編譯時就知道的常數（[第 10 課〈`offsetof` 反過來用〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#offsetof-反過來用下一課的-container_of)） |
| `(char *)(ptr) - …` | `(char *)p - 16` | 先轉成 `char *` 再減，減 16 才是退 16 **byte** |
| `(type *)(…)` | `(struct task *)(…)` | 把結果當成 task 的位址，之後就能寫 `->pid` |

**為什麼一定要先轉 `char *`**：指標減 1，退的是「一個它指的型別」的大小（[第 3 課第二節〈指標運算〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#二指標運算p--1-走一個元素不是一個-byte)）。`p` 的型別是 `struct list_head *`，一個 `list_head` 16 byte；不轉型直接減 16，會退 16 × 16 = 256 byte，退到別人的記憶體。轉成 `char *` 以後一個單位是 1 byte，減 16 就是 16 byte。

**同一個巨集也能從 `run` 退回去**：從 `run` 串列拿到的是 `&t->run`，寫 `container_of(p, struct task, run)`，`offsetof` 換成 32，`&t->run − 32` 一樣回到 `t`。第三個參數就是在告訴巨集「這個指標指的是哪一個欄位」。

**kernel 的真正定義**（本機 [`include/linux/container_of.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/container_of.h#L19-L24) 第 19～24 行）做的事跟上面一樣，只多一個編譯時的檢查：

```c
#define container_of(ptr, type, member) ({				\
	void *__mptr = (void *)(ptr);					\
	static_assert(__same_type(*(ptr), ((type *)0)->member) ||	\
		      __same_type(*(ptr), void),			\
		      "pointer type mismatch in container_of()");	\
	((type *)(__mptr - offsetof(type, member))); })
```

- `static_assert(__same_type(…))`：確認 `ptr` 真的是 `type` 裡 `member` 那個欄位的型別，傳錯欄位就**編譯錯誤**，不會安靜地算出錯的位址。
  - 補充：`((type *)0)->member` 是什麼？它只是拿來**取得型別**的運算式，不會真的去讀記憶體。拆兩段看：

    **第 1 段：`(type *)0`**：套進例子是 `(struct task *)0`，把整數 0 轉型成「指向 `struct task` 的指標」。它的值是 0（就是 NULL），型別是 `struct task *`。

    **第 2 段：`->member`**：套進例子是 `((struct task *)0)->all`，跟平常寫 `t->all` 是同一個語法，只是 `t` 換成上面那個指標。這種運算式的型別，就是那個欄位的型別：

    ```text
      運算式                          型別
      (struct task *)0               struct task *
      ((struct task *)0)->all        struct list_head    ← all 欄位的型別
      ((struct task *)0)->pid        int
      ((struct task *)0)->name       char[12]
    ```

    **0 是 NULL，`->` 不就是對 NULL 取值嗎？** 真的執行的話會去讀位址 0 附近、SIGSEGV。它不出事，是因為它只放在 `typeof` 裡（`__same_type(a, b)` 展開是 `__builtin_types_compatible_p(typeof(a), typeof(b))`，本機 [`include/linux/compiler_types.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler_types.h#L617) 第 617 行）：`typeof` 和 `sizeof` 只在編譯時看運算式的型別，不會為它產生讀記憶體的指令。

    ```text
      一般寫法：    x = ((struct task *)0)->pid;          → 真的去讀，SIGSEGV
      放進 typeof： typeof(((struct task *)0)->pid)       → 編譯時就變成 int，不執行
    ```

    本機實測（檔案：[`null_member.c`](../small-project/s1-11-malloc-list/examples/klist/null_member.c)）完整原始碼：

    ```c
    /* null_member.c：((struct task *)0)->member 放進 sizeof／typeof 只取型別，不會去讀位址 0 */
    #include <stdio.h>

    struct list_head {
    	struct list_head *next, *prev;
    };

    struct task {
    	int pid;
    	char name[12];
    	struct list_head all;
    	struct list_head run;
    };

    int main(void)
    {
    	printf("%zu %zu\n", sizeof(((struct task *)0)->name),
    	       sizeof(((struct task *)0)->all));
    	printf("%d\n", __builtin_types_compatible_p(typeof(((struct task *)0)->all),
    						    struct list_head));
    	printf("%d\n", __builtin_types_compatible_p(typeof(((struct task *)0)->pid),
    						    struct list_head));
    	return 0;
    }
    ```

    ```text
    $ gcc -Wall -Wextra -o null_member null_member.c && ./null_member; echo "exit=$?"
    12 16
    1
    0
    exit=0
    ```

    第 1 行：`name` 12 byte、`all` 16 byte，正常印出、沒有 SIGSEGV（最後 `exit=0`）。第 2、3 行：`all` 的型別跟 `struct list_head` 相同（1），`pid` 不同（0）。

    **為什麼要這樣繞一圈**：`container_of` 要檢查「`ptr` 指的東西，跟 `type` 裡 `member` 那個欄位，是不是同一種型別」。`ptr` 那邊寫 `*(ptr)` 就有；`member` 那邊，巨集手上只有型別名字 `struct task` 和欄位名字 `all`，沒有任何一個 `struct task` 變數可以寫 `t->all`。所以拿 0 當一個假的指標，借它把「`struct task` 的 `all` 欄位」這個運算式寫出來，再用 `typeof` 取型別：

    ```text
      __same_type( *(p),             ((struct task *)0)->all )
                   struct list_head  struct list_head          → 一樣，通過
    ```

    傳錯成 `container_of(p, struct task, pid)`，右邊變成 `int`，兩邊不一樣，`static_assert` 讓編譯失敗。`typeof` 是[第 12 課](./前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.md#文法)的內容，這裡只要知道「它取運算式的型別、不執行」。
- `__mptr - offsetof(…)`：跟上面的 `(char *)(ptr) - …` 一樣是退幾 byte，只是寫成對 `void *` 做減法（GNU 擴充，把 `void *` 當成 1 byte 為單位）。
- `({ … })`（敘述運算式，statement expression）、`__same_type` 都是 GNU C 的語法，[第 12 課](./前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.md#回頭看-container_of-的型別檢查)才教；現在只要知道它「多檢查型別、算法不變」。

### 實驗：`mylist.h` 與 `tasks.c`

這一段要回答兩個問題：**kernel 的串列 API 每個函式到底改了哪幾個指標？實際拿來串 `struct task` 時，程式長什麼樣？**

kernel 的 [`include/linux/list.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/list.h) 會 `#include` 一堆只有 kernel 裡才有的標頭檔，使用者程式沒辦法直接用。所以這裡照它的介面（函式名稱、參數、行為）自己寫一份簡化版 `mylist.h`（檔案：[`mylist.h`](../small-project/s1-11-malloc-list/examples/klist/mylist.h)），拿掉的只有兩樣：開了除錯選項才有作用的檢查（`__list_add_valid` 那類），和 `WRITE_ONCE`（給不拿鎖的讀者看的，單執行緒的程式用不到，見[〈環狀雙向、帶一個頭〉](#環狀雙向帶一個頭)）。

下面把 [`mylist.h`](../small-project/s1-11-malloc-list/examples/klist/mylist.h) 從頭到尾一塊一塊看，每一塊後面接它在做什麼；**各塊依序接起來就是完整的 [`mylist.h`](../small-project/s1-11-malloc-list/examples/klist/mylist.h)**。

**① 檔頭與 `struct list_head`**

```c
/* mylist.h：照 kernel include/linux/list.h 的介面自己寫的簡化版（拿掉除錯檢查與 WRITE_ONCE） */
#ifndef MYLIST_H
#define MYLIST_H

#include <stddef.h>

struct list_head {
	struct list_head *next, *prev;
};
```

- `#ifndef MYLIST_H` … `#endif`（在檔尾）是 include guard，同一個檔案被 `#include` 兩次也只展開一次（[第 6 課〈include guard：同一個標頭檔被貼兩次〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#include-guard同一個標頭檔被貼兩次)）。
- `<stddef.h>` 是為了下面 `container_of` 用的 `offsetof`。
- `struct list_head` 跟 kernel 一模一樣：兩個指標，16 byte。

**② `LIST_HEAD`：宣告一個空串列的頭**

```c
#define LIST_HEAD_INIT(name) { &(name), &(name) }
#define LIST_HEAD(name) struct list_head name = LIST_HEAD_INIT(name)
```

[`tasks.c`](../small-project/s1-11-malloc-list/examples/klist/tasks.c) 裡寫 `static LIST_HEAD(all_tasks);`，前置處理器把它換成：

```c
static struct list_head all_tasks = { &(all_tasks), &(all_tasks) };
```

也就是 `all_tasks.next = &all_tasks`、`all_tasks.prev = &all_tasks`。C 允許在變數自己的初值裡寫 `&變數名`：變數名在 `=` 之前就已經宣告好了，而 `&all_tasks` 是一個固定的位址，可以拿來當全域變數的初值。結果是一個「自己指向自己」的頭，也就是空串列（[〈環狀雙向、帶一個頭〉](#環狀雙向帶一個頭)第 3 點）：

```text
  all_tasks
  ┌──────────┐
  │ next ──┐ │◀─┐
  │ prev ──┼─┼──┤   next、prev 都指向 all_tasks 自己
  └────────┼─┘  │
           └────┘
```

**③ `container_of` 與 `list_entry`**

```c
/* 從成員的位址退回整個 struct 的位址 */
#define container_of(ptr, type, member) \
	((type *)((char *)(ptr) - offsetof(type, member)))

#define list_entry(ptr, type, member) container_of(ptr, type, member)
```

- `container_of` 就是上一段[〈`container_of`：從成員退回整個 `struct`〉](#container_of從成員退回整個-struct)講的那個減法（這裡用的是沒有型別檢查的簡化版）。
- `list_entry` 只是 `container_of` 的另一個名字，一個字都沒改。kernel 也是這樣定義的。走訪串列的巨集習慣用 `list_entry`，意思是「從串列的節點拿到那個物件」。

**④ `INIT_LIST_HEAD`：把一個已經存在的節點設成「自己指向自己」**

```c
static inline void INIT_LIST_HEAD(struct list_head *list)
{
	list->next = list;
	list->prev = list;
}
```

跟 `LIST_HEAD` 的結果一樣，差在使用時機：

| | 什麼時候用 | 例子 |
|---|---|---|
| `LIST_HEAD(name)` | **宣告**一個新的頭變數時，寫在宣告裡 | `static LIST_HEAD(all_tasks);` |
| `INIT_LIST_HEAD(ptr)` | 節點**已經存在**（例如在 `malloc` 來的 `struct` 裡），執行時才設 | `INIT_LIST_HEAD(&t->run);` |

`malloc` 來的記憶體不會清 0（[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](#實驗malloc-不清-0calloc-清-0realloc-會搬家)），`t->run` 的兩個指標一開始是垃圾值。[`tasks.c`](../small-project/s1-11-malloc-list/examples/klist/tasks.c) 的 `task_new` 先用 `INIT_LIST_HEAD(&t->run)` 把它設成指向自己，意思是「這個 task 現在不在可執行串列上」；之後要判斷它在不在串列上，就可以用 `list_empty(&t->run)` 問，不會讀到垃圾。

**⑤ `__list_add`、`list_add`、`list_add_tail`：插入**

```c
static inline void __list_add(struct list_head *new,
			      struct list_head *prev, struct list_head *next)
{
	next->prev = new;
	new->next = next;
	new->prev = prev;
	prev->next = new;
}

/* 插在 head 後面（當堆疊用） */
static inline void list_add(struct list_head *new, struct list_head *head)
{
	__list_add(new, head, head->next);
}

/* 插在 head 前面，也就是串列尾巴（當佇列用） */
static inline void list_add_tail(struct list_head *new, struct list_head *head)
{
	__list_add(new, head->prev, head);
}
```

三個函式真正做事的只有 `__list_add`：把 `new` 插在 `prev` 和 `next` 這兩個**本來相鄰**的節點中間，改四個指標。以「`A` 和 `B` 中間插入 `N`」為例（`prev` = `A`，`next` = `B`）：

```text
  插入前：                    插入後：
  ┌───┐ next  ┌───┐           ┌───┐ next ┌───┐ next ┌───┐
  │ A │──────▶│ B │           │ A │─────▶│ N │─────▶│ B │
  │   │◀──────│   │           │   │◀─────│   │◀─────│   │
  └───┘ prev  └───┘           └───┘ prev └───┘ prev └───┘

  改了哪四格：
  ① next->prev = new;   B.prev  從 A 改成 N
  ② new->next  = next;  N.next  設成 B
  ③ new->prev  = prev;  N.prev  設成 A
  ④ prev->next = new;   A.next  從 B 改成 N
```

`list_add` 和 `list_add_tail` 只是決定 `prev`、`next` 是誰：

| 呼叫 | 傳給 `__list_add` 的 `prev`、`next` | `new` 插在哪 | 用途 |
|---|---|---|---|
| `list_add(new, head)` | `head`、`head->next`（頭和第一個） | 頭的後面：變成**第一個** | 堆疊（後進先出） |
| `list_add_tail(new, head)` | `head->prev`、`head`（最後一個和頭） | 頭的前面：環狀串列裡就是**最後一個** | 佇列（先進先出） |

串列是空的時候，`head->next`、`head->prev` 都是 `head` 自己，所以 `prev` 和 `next` 都是 `head`。四行照樣成立，插完是「頭 ⇄ `new`」兩個節點互指，不用特別判斷空串列。

**⑥ `list_del`：拿掉一個節點**

```c
static inline void list_del(struct list_head *entry)
{
	entry->next->prev = entry->prev;
	entry->prev->next = entry->next;
	entry->next = NULL;
	entry->prev = NULL;
}
```

要拿掉 `entry`（下圖的 `N`），只要讓它前後兩個鄰居直接互指：

```text
  拿掉前：                                 拿掉後：
  ┌───┐ next ┌───┐ next ┌───┐               ┌───┐ next ┌───┐
  │ A │─────▶│ N │─────▶│ B │               │ A │─────▶│ B │
  │   │◀─────│   │◀─────│   │               │   │◀─────│   │
  └───┘ prev └───┘ prev └───┘               └───┘ prev └───┘
                                             N.next = NULL、N.prev = NULL
  ① entry->next->prev = entry->prev;   B.prev 從 N 改成 A
  ② entry->prev->next = entry->next;   A.next 從 N 改成 B
  ③④ N 自己的兩個指標設成 NULL
```

- `entry` 自己就帶著前後鄰居的位址（`entry->prev`、`entry->next`），所以不用從頭找前一個節點，也不用知道頭在哪。這是雙向串列的好處（[〈環狀雙向、帶一個頭〉](#環狀雙向帶一個頭)第 1 點）。
- ③④ 不是拿掉節點的必要步驟，是為了讓誤用現形：拿掉之後還有人透過 `N` 走下去，就是對 `NULL` 取值，馬上 segfault，不會安靜地走回串列裡。kernel 的 `list_del` 設的不是 `NULL`，而是 `LIST_POISON1`、`LIST_POISON2`（`0x100`、`0x122` 再加一個偏移，本機 [`include/linux/poison.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/poison.h)），oops 訊息裡看到 `0x…100`、`0x…122` 這種位址，就知道是「刪掉之後還在用」的 bug。
- `list_del` 不會 `free`：它只把節點從串列上拿下來，物件本身還在，要不要 `free` 由呼叫的人決定。

**⑦ `list_empty`、`list_for_each`**

```c
static inline int list_empty(const struct list_head *head)
{
	return head->next == head;
}

#define list_for_each(pos, head) \
	for (pos = (head)->next; pos != (head); pos = pos->next)
```

- `list_empty`：頭的 `next` 指回自己，就是空的（② 的圖）。
- `list_for_each(pos, head)`：`pos` 從第一個節點走到頭為止，每一步 `pos = pos->next`。`pos` 是 `struct list_head *`，拿到的是節點，不是物件。這個巨集本課沒用到，列出來是要跟下一個對照。

**⑧ `list_for_each_entry`：直接拿物件走訪**

```c
#define list_for_each_entry(pos, head, member)				\
	for (pos = list_entry((head)->next, typeof(*pos), member);	\
	     &pos->member != (head);					\
	     pos = list_entry(pos->member.next, typeof(*pos), member))
```

這是最常用、也最難讀的一個。這一段要回答：**[`tasks.c`](../small-project/s1-11-malloc-list/examples/klist/tasks.c) 的 `list_for_each_entry(t, &all_tasks, all)`（第 43 行）實際變成什麼程式碼？**做法是先看前置處理器真正產生的東西，再一步一步化簡成好讀的樣子；每一步都標出改了什麼、為什麼意思不變。（2026-11-28 照使用者意見重寫：原本只寫化簡後的版本、叫它「展開後」，讀的人找不到 `&all_tasks` 的 `&` 去哪了。）

**第 0 步：前置處理器的原樣輸出**

巨集只做文字替換：定義裡的 `pos` 換成 `t`、`head` 換成 `&all_tasks`、`member` 換成 `all`，連 `(head)` 外面的括號一起保留；裡面用到的 `list_entry` 也是巨集，再換成 `container_of`、`container_of` 再換成它的定義。用 `gcc -E` 看實際結果（`-E` 只做前置處理、`-P` 不印 `# 行號` 標記；在 [`examples/klist/`](../small-project/s1-11-malloc-list/examples/klist/) 底下執行）：

```sh
# 前置處理 tasks.c，找出第 43 行展開的那個 for
gcc -E -P tasks.c | grep 'for (t = ((typeof' | head -1
```

```text
 for (t = ((typeof(*t) *)((char *)((&all_tasks)->next) - __builtin_offsetof (typeof(*t), all))); &t->all != (&all_tasks); t = ((typeof(*t) *)((char *)(t->all.next) - __builtin_offsetof (typeof(*t), all))))
```

- 整個 `for` 擠在一行；照兩個 `;` 拆開，就是 `for` 的三段。
- `&all_tasks` 出現兩次，`&` 都還在：第一段是 `(&all_tasks)->next`，第二段是 `(&all_tasks)`。
- `offsetof` 變成 `__builtin_offsetof`：`<stddef.h>` 的 `offsetof` 在 gcc 上就是定義成這個內建功能，意思一樣，算「`all` 在 `struct task` 裡的偏移」（16）。
- `typeof(*t)` 沒有被換掉：前置處理器只換文字、不懂型別，`typeof` 是**編譯器**在編譯時才算出來的。

把三段各放一行（只加換行與空白，字一個沒改）：

```c
for (t = ((typeof(*t) *)((char *)((&all_tasks)->next) - __builtin_offsetof (typeof(*t), all)));   /* 第一段 */
     &t->all != (&all_tasks);                                                                     /* 第二段 */
     t = ((typeof(*t) *)((char *)(t->all.next) - __builtin_offsetof (typeof(*t), all))))          /* 第三段 */
```

**第 1 步：`typeof(*t)` → `struct task`**

`t` 的型別是 `struct task *`，`*t` 是 `struct task`，所以 `typeof(*t)` 就是 `struct task`。`typeof` 是 GNU C 的擴充，[第 12 課](./前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.md#文法)講；這裡只要知道它的用途：讓巨集不用另外傳型別名字。換掉後：

```c
for (t = ((struct task *)((char *)((&all_tasks)->next) - __builtin_offsetof (struct task, all)));
     &t->all != (&all_tasks);
     t = ((struct task *)((char *)(t->all.next) - __builtin_offsetof (struct task, all))))
```

**第 2 步：整串 `container_of` 寫回 `list_entry`**

第一段、第三段的 `((struct task *)((char *)(X) - __builtin_offsetof (struct task, all)))`，就是 `list_entry(X, struct task, all)` 換出來的樣子：把節點的位址 `X` 轉成 `char *`、減掉 `all` 的偏移 16、再轉回 `struct task *`（[〈`container_of`：從成員退回整個 `struct`〉](#container_of從成員退回整個-struct)）。寫回 `list_entry`，三段的形狀才看得出來：

```c
for (t = list_entry((&all_tasks)->next, struct task, all);
     &t->all != (&all_tasks);
     t = list_entry(t->all.next, struct task, all))
```

**第 3 步：`(&all_tasks)->next` → `all_tasks.next`**

`p->m` 的定義就是 `(*p).m`。代入 `p = &all_tasks`：`(*(&all_tasks)).next`，`*` 和 `&` 互相抵銷（先取位址、再照位址拿回來，還是 `all_tasks` 本身），得到 `all_tasks.next`。用圖看，兩種寫法讀的是同一格：

```text
  &all_tasks ──▶ ┌────────────────┐  ← all_tasks（全域變數，一個 struct list_head）
                 │ next  ─────────┼──▶ &init->all
                 │ prev           │
                 └────────────────┘

  (&all_tasks)->next ：拿著位址 &all_tasks，用 -> 走過去讀 next
  all_tasks.next     ：直接用變數名字讀 next
```

第二段的 `(&all_tasks)` 不能這樣化簡：那裡沒有 `->`，比的就是位址本身，只能拿掉多餘的括號，寫成 `&all_tasks`。

這一步編出來確實一樣：[`arrow_dot.c`](../small-project/s1-11-malloc-list/examples/klist/arrow_dot.c)（檔案：[`arrow_dot.c`](../small-project/s1-11-malloc-list/examples/klist/arrow_dot.c)）把兩種寫法各寫成一個函式。完整原始碼：

```c
/* arrow_dot.c：(&all_tasks)->next 和 all_tasks.next 讀的是不是同一格 */
struct list_head {
	struct list_head *next, *prev;
};

struct list_head all_tasks;

struct list_head *by_arrow(void)
{
	return (&all_tasks)->next;
}

struct list_head *by_dot(void)
{
	return all_tasks.next;
}
```

```sh
# 編成組合語言，濾掉 . 開頭的組譯器指示
gcc -O0 -S -fno-asynchronous-unwind-tables -fcf-protection=none arrow_dot.c -o - | grep -v '^\s*\.\|^all_tasks:'
```

```text
by_arrow:
	pushq	%rbp
	movq	%rsp, %rbp
	movq	all_tasks(%rip), %rax
	popq	%rbp
	ret
by_dot:
	pushq	%rbp
	movq	%rsp, %rbp
	movq	all_tasks(%rip), %rax
	popq	%rbp
	ret
```

- 兩個函式一模一樣，中間那行 `movq all_tasks(%rip), %rax` 是「讀全域變數 `all_tasks` 開頭的 8 byte」，也就是 `next` 那一格（`next` 是第一個欄位，偏移 0）。
- 連 `-O0`（照字面翻譯、不最佳化）都一樣：`(&x)->next` 跟 `x.next` 在 C 裡本來就是同一個運算式的兩種寫法，不是最佳化做掉的。

**化簡後**（三步做完，下面的逐步表都用這個樣子）：

```c
for (t = list_entry(all_tasks.next, struct task, all);   /* 第一段：從第一個節點退回第一個 task */
     &t->all != &all_tasks;                              /* 第二段：t 裡的節點就是頭，就停 */
     t = list_entry(t->all.next, struct task, all))      /* 第三段：從下一個節點退回下一個 task */
```

串列上有 `init`、`sshd`、`bash`、`vim` 四個 task 時，每一步是這樣：

| 時機 | 這一步算的 `t` | `&t->all` | 跟 `&all_tasks` 比 |
|---|---|---|---|
| 第一段 | `all_tasks.next` 是 `&init->all`，減 16 → `init` | `&init->all` | 不同 → 進迴圈 |
| 第三段（第 1 圈後） | `init->all.next` 是 `&sshd->all`，減 16 → `sshd` | `&sshd->all` | 不同 → 進迴圈 |
| 第三段（第 2 圈後） | → `bash` | `&bash->all` | 不同 → 進迴圈 |
| 第三段（第 3 圈後） | → `vim` | `&vim->all` | 不同 → 進迴圈 |
| 第三段（第 4 圈後） | `vim->all.next` 是 `&all_tasks`（環狀，最後一個指回頭），減 16 → `(char *)&all_tasks - 16` | `&all_tasks` | **相同 → 停** |

最後一列要特別看：`all_tasks` 是一個獨立的 `struct list_head` 全域變數，不在任何 `struct task` 裡。拿它去減 16，得到的位址前面根本沒有 task：

```text
  全域變數區
               ┌────────────────┐ ◀── 最後的 t = &all_tasks − 16
               │ 不知道是什麼    │      （別的變數或空白，不是 task）
               │ （16 byte）     │
  &all_tasks ─▶├────────────────┤ ◀── &t->all = t + 16 = &all_tasks
               │ all_tasks.next │
               │ all_tasks.prev │
               └────────────────┘
```

第二段只算 `&t->all`，也就是 `t + 16`，又加回 `&all_tasks`，剛好等於頭，所以停下來。整個過程沒有讀那個假 `t` 的任何欄位，所以不會出事。**迴圈結束後的 `t` 不能拿來讀欄位**（`t->pid` 讀到的是頭前面的不知道什麼東西）。

**⑨ `list_for_each_entry_safe`：邊走邊刪的版本**

```c
/* 邊走邊刪：先把下一個存進 n */
#define list_for_each_entry_safe(pos, n, head, member)			\
	for (pos = list_entry((head)->next, typeof(*pos), member),	\
	     n = list_entry(pos->member.next, typeof(*pos), member);	\
	     &pos->member != (head);					\
	     pos = n, n = list_entry(n->member.next, typeof(*n), member))

#endif
```

多一個同型別的變數 `n`，永遠比 `pos` 早一步：

- 第一段：`pos` 設成第一個，`n` 立刻設成第二個。
- 迴圈體：這時就算把 `pos` 刪掉、`free` 掉也沒關係，下一個已經存在 `n` 裡了。
- 第三段：`pos = n`，`n` 再往前一步。這一步讀的是 `n->member.next`，不碰 `pos`。

普通版的第三段要讀 `pos->member.next`，`pos` 在迴圈體裡被 `free` 掉的話，讀的就是已經還回去的記憶體。下面[〈邊走邊 `free`：為什麼要 `_safe`〉](#邊走邊-free為什麼要-_safe)實際跑一次。最後一行 `#endif` 結束 ① 開頭的 include guard。

---

**[`tasks.c`](../small-project/s1-11-malloc-list/examples/klist/tasks.c)：一個 task 同時掛在兩條串列上**

`tasks.c`（檔案：[`tasks.c`](../small-project/s1-11-malloc-list/examples/klist/tasks.c)）建 4 個 task，全部掛在 `all_tasks` 上，其中 pid 是偶數的再掛到 `run_queue` 上：

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mylist.h"

struct task {
	int pid;
	char name[12];
	struct list_head all;		/* 掛在「全部的 task」串列上 */
	struct list_head run;		/* 掛在「可執行」串列上 */
};

static LIST_HEAD(all_tasks);
static LIST_HEAD(run_queue);

static struct task *task_new(int pid, const char *name)
{
	struct task *t = malloc(sizeof(*t));

	if (!t)
		return NULL;
	t->pid = pid;
	snprintf(t->name, sizeof(t->name), "%s", name);
	list_add_tail(&t->all, &all_tasks);
	INIT_LIST_HEAD(&t->run);
	return t;
}

int main(void)
{
	static const char *names[] = { "init", "sshd", "bash", "vim" };
	struct task *t, *n;

	printf("offsetof(all) = %zu, offsetof(run) = %zu, sizeof = %zu\n",
	       offsetof(struct task, all), offsetof(struct task, run),
	       sizeof(struct task));

	for (int i = 0; i < 4; i++)
		if (!task_new(i + 1, names[i]))
			return 1;

	/* pid 2、4 可執行 */
	list_for_each_entry(t, &all_tasks, all)
		if (t->pid % 2 == 0)
			list_add_tail(&t->run, &run_queue);

	t = list_entry(all_tasks.next, struct task, all);
	printf("第一個 task = %p，&t->all = %p，差 %td\n",
	       (void *)t, (void *)&t->all, (char *)&t->all - (char *)t);

	printf("all:");
	list_for_each_entry(t, &all_tasks, all)
		printf(" %d:%s", t->pid, t->name);
	printf("\nrun:");
	list_for_each_entry(t, &run_queue, run)
		printf(" %d:%s", t->pid, t->name);
	printf("\n");

	/* 全部釋放：邊走邊刪要用 _safe */
	list_for_each_entry_safe(t, n, &all_tasks, all) {
		list_del(&t->all);
		free(t);
	}
	printf("all 空了？%s\n", list_empty(&all_tasks) ? "是" : "不是");
	return 0;
}
```

`main` 依序做五件事：

1. **印偏移**：`all` 在 16、`run` 在 32、整個 48 byte（版面圖見上一段〈`container_of`〉第 1 步）。
2. **建 4 個 task**：`task_new` 每次 `malloc` 一個 task，用 `list_add_tail` 把 `&t->all` 接到 `all_tasks` 尾巴，所以順序是 1、2、3、4。`t->run` 用 `INIT_LIST_HEAD` 設成指向自己，表示還不在可執行串列上。
3. **掛可執行串列**：走一遍 `all_tasks`，pid 是偶數的（`sshd`、`vim`）把 `&t->run` 接到 `run_queue` 尾巴。
4. **印兩條串列**：走 `all_tasks` 時第三個參數寫 `all`，走 `run_queue` 時寫 `run`。
5. **全部釋放**：用 `_safe` 版一邊 `list_del` 一邊 `free`。

做完第 3 步，記憶體裡是這樣（只畫 `next` 方向；`prev` 方向剛好反過來，最後一個都指回頭）：

```text
  all_tasks ──▶ init.all ──▶ sshd.all ──▶ bash.all ──▶ vim.all ──▶（回 all_tasks）

  run_queue ─────────────▶ sshd.run ─────────────────▶ vim.run ──▶（回 run_queue）

  每個 task 一塊 48 byte：
  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐
  │ 1  init      │  │ 2  sshd      │  │ 3  bash      │  │ 4  vim       │
  │ all ⇄ 串 all │  │ all ⇄ 串 all │  │ all ⇄ 串 all │  │ all ⇄ 串 all │
  │ run：指自己   │  │ run ⇄ 串 run │  │ run：指自己   │  │ run ⇄ 串 run │
  └──────────────┘  └──────────────┘  └──────────────┘  └──────────────┘
```

`sshd` 和 `vim` 只 `malloc` 了一次，卻同時在兩條串列上：兩條串列用的是同一塊記憶體裡**不同的兩個欄位**（`all` 和 `run`），互不干擾。`init`、`bash` 的 `run` 還是第 2 步設的「指向自己」。

```text
$ gcc -Wall -Wextra -g -fsanitize=address,undefined tasks.c -o tasks && ./tasks; echo "exit=$?"
offsetof(all) = 16, offsetof(run) = 32, sizeof = 48
第一個 task = 0x504000000010，&t->all = 0x504000000020，差 16
all: 1:init 2:sshd 3:bash 4:vim
run: 2:sshd 4:vim
all 空了？是
exit=0
```

- 第 1 行：版面是 `pid` 0～3、`name` 4～15、`all` 16～31、`run` 32～47，共 48 byte。
- 第 2 行：`all_tasks.next` 存的是 `init` 的 `&t->all`（`…020`），`list_entry` 減 16 退回 `t`（`…010`）。
- 第 3、4 行：同樣的 `sshd`、`vim` 在兩條串列上都走得到。走哪一條串列，第三個參數就寫那一條用的成員名：寫 `all` 減 16，寫 `run` 減 32。寫錯成員名，就會退到錯的位址。
- 第 5 行：`_safe` 版把每個 task 都 `list_del` 掉了，`all_tasks` 回到指向自己，也就是空串列。ASan 沒有報錯：沒有洩漏，也沒有釋放後使用。

釋放時只從 `all_tasks` 拿下來，沒有從 `run_queue` 拿下來。所以 `free` 完以後，`run_queue.next` 還指著已經被 `free` 掉的 `sshd` 裡的 `run`。這裡不出事，只是因為程式接著就結束了，再也沒有走 `run_queue`。如果只刪其中一個 task、程式還要繼續跑，就要兩條串列都拿下來再 `free`（作業第 5 題）。kernel 的 `struct task_struct` 裡有十幾個 `list_head`（`tasks`、`children`、`sibling`……），同一個行程同時在「全部行程」「父行程的子行程」等好幾條串列上，就是這種用法。

### `container_of` 編出來是一條減法

這一段要回答：**`container_of` 在執行時要花多少成本？** 把它編成組合語言看。`to_task.c`（檔案：[`to_task.c`](../small-project/s1-11-malloc-list/examples/klist/to_task.c)）：

```c
#include "mylist.h"

struct task {
	int pid;
	char name[12];
	struct list_head all;
	struct list_head run;
};

struct task *from_all(struct list_head *p)
{
	return container_of(p, struct task, all);
}

struct task *from_run(struct list_head *p)
{
	return container_of(p, struct task, run);
}
```

```text
$ gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none to_task.c -o -
（指示詞省略）
from_all:
	leaq	-16(%rdi), %rax
	ret
from_run:
	leaq	-32(%rdi), %rax
	ret
```

逐行看 `from_all`：

- 參數 `p` 放在 `%rdi`（第一個參數用 `%rdi`，[第 5 課第五節〈參數與回傳值放哪裡〉](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#五參數與回傳值放哪裡)）。
- `leaq -16(%rdi), %rax`：`%rax = %rdi - 16`。`lea` 只算位址、不讀記憶體（[第 4 課〈`lea`：只算位址，不碰記憶體〉](./x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.md#lea只算位址不碰記憶體)），這裡就是拿來做減法。
- `ret`：回傳值放在 `%rax`，就是 `p - 16`。

`from_run` 一樣，只是減 32。整個 `container_of` 只剩一條減法：`offsetof` 在編譯時就算成常數 16、32，執行時沒有查表、沒有讀記憶體、沒有額外成本。

如果把 `all` 改成 `struct` 的第一個欄位，偏移是 0，連減法都不用。本機實測，`struct t2 { struct list_head all; int pid; };` 的 `container_of` 編出來只剩一條 `movq %rdi, %rax`，把參數原樣當回傳值。

### 邊走邊 `free`：為什麼要 `_safe`

這一段要回答：**用普通的 `list_for_each_entry`，在迴圈裡 `free` 目前這個物件，會發生什麼事？** `unsafe.c`（檔案：[`unsafe.c`](../small-project/s1-11-malloc-list/examples/klist/unsafe.c)）建 3 個 `struct item`，接著一邊走一邊 `free`。第 24 行是 `list_for_each_entry` 那行，第 25 行是 `printf`，第 26 行是 `free`：

```c
#include <stdio.h>
#include <stdlib.h>
#include "mylist.h"

struct item {
	int val;
	struct list_head node;
};

int main(void)
{
	LIST_HEAD(head);
	struct item *it;

	for (int i = 1; i <= 3; i++) {
		it = malloc(sizeof(*it));
		if (!it)
			return 1;
		it->val = i;
		list_add_tail(&it->node, &head);
	}

	/* 錯：沒有用 _safe，free 之後 for 的第三段還要讀 it->node.next */
	list_for_each_entry(it, &head, node) {
		printf("free %d\n", it->val);
		free(it);
	}
	return 0;
}
```

**第 1 步：把第 24 行的巨集展開**

照[〈實驗：`mylist.h` 與 `tasks.c`〉](#實驗mylisth-與-tasksc)⑧ 的方法展開（`pos` = `it`、`member` = `node`；`node` 的偏移是 8，`list_entry` 就是減 8）：

```c
for (it = list_entry(head.next, struct item, node);
     &it->node != &head;
     it = list_entry(it->node.next, struct item, node))   /* ← 第三段要讀 it->node.next */
{
	printf("free %d\n", it->val);
	free(it);                                            /* ← 迴圈體最後把 it free 掉 */
}
```

第一圈的執行順序是：第一段讓 `it` 指向第 1 個 item → 迴圈體印 `free 1`，然後 `free(it)` → 第三段讀 `it->node.next`。**第三段在 `free(it)` 之後才執行**，讀的是剛剛還回去的那塊記憶體。

**第 2 步：那塊記憶體在 `free` 之後裝著什麼**

`struct item` 是 `int val`（4 byte）、補齊 4 byte、`node`（16 byte），共 24 byte。[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](#實驗malloc-不清-0calloc-清-0realloc-會搬家)看過：`free` 時 glibc 把這塊放進 tcache，借用開頭 16 byte，寫進「下一塊的位址」和一個 8 byte 的檢查值。兩邊疊在一起：

```text
  偏移    struct item 的欄位       free 之後 glibc 寫進去的
  0～3    val                    ┐
  4～7    （補齊）                ┘ next（下一塊，編碼過）
  8～15   node.next   ◀── 第三段讀這格 ── 檢查值（亂數）
  16～23  node.prev                 （沒動）
```

第三段讀到的 `it->node.next` 已經不是第 2 個 item 的節點，而是 glibc 的檢查值，一個亂數。

**第 3 步：拿亂數去退、去讀**

第三段把這個亂數減 8 當成新的 `it`。第二段比 `&it->node`（亂數）跟 `&head`，不相等，所以進迴圈。迴圈體第 25 行讀 `it->val`，去讀一個沒有映射的位址，SIGSEGV。用 gdb 跑到當掉，看 `it` 是什麼（`-g -O0` 編譯，讓 gdb 印得出變數）：

```text
$ gcc -g -O0 unsafe.c -o unsafe_g
$ gdb -q -batch -ex run -ex 'p it' -ex 'p &it->node' -ex 'p it->val' ./unsafe_g
free 1

Program received signal SIGSEGV, Segmentation fault.
0x00005555555552a7 in main () at unsafe.c:25
25			printf("free %d\n", it->val);
$1 = (struct item *) 0xad833f6819347895
$2 = (struct list_head *) 0xad833f681934789d
Cannot access memory at address 0xad833f6819347895
```

- 印出 `free 1` 之後，當在第 25 行（`printf` 讀 `it->val`），不是第 26 行的 `free`，也不是第 24 行。
- `$2` 的 `&it->node` 就是第三段讀到的檢查值；`$1` 的 `it` 是它減 8。檢查值每次執行都不一樣，所以這兩個位址每次跑都不同。
- `$1` 的位址讀不到（`Cannot access memory`），所以讀 `it->val` 就 SIGSEGV。

不開 gdb 直接跑，結果一樣是 segfault，結束狀態 139。編譯時 `-Wall` 已經警告了：

```text
$ gcc -Wall -Wextra unsafe.c -o unsafe && ./unsafe; echo "exit=$?"
In file included from unsafe.c:3:
unsafe.c: In function ‘main’:
mylist.h:66:42: warning: pointer ‘it’ used after ‘free’ [-Wuse-after-free]
（巨集展開的 note 省略）
free 1
exit=139
```

- 警告指著 [`mylist.h`](../small-project/s1-11-malloc-list/examples/klist/mylist.h) 第 66 行：就是 `list_for_each_entry` 的第三段 `pos = list_entry(pos->member.next, …)`。
- 在終端機跑才看得到 `free 1`。`stdout` 接到管線時是全緩衝，當掉時還沒寫出去，所以什麼都看不到（[第 8 課〈輸出順序為什麼會變〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#輸出順序為什麼會變stdout-有緩衝stderr-沒有)）。

**用 ASan 跑：抓在讀的那一刻**

```text
$ gcc -Wall -Wextra -g -fsanitize=address unsafe.c -o unsafe_asan && ./unsafe_asan
（同樣的警告省略）
free 1
=================================================================
==22679==ERROR: AddressSanitizer: heap-use-after-free on address 0x503000000048 at pc 0x5f71fbbb0631 bp 0x7ffd95cf4190 sp 0x7ffd95cf4180
READ of size 8 at 0x503000000048 thread T0
    #0 0x5f71fbbb0630 in main …/klist/unsafe.c:24

0x503000000048 is located 8 bytes inside of 24-byte region [0x503000000040,0x503000000058)
freed by thread T0 here:
    #0 0x73d9722fc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x5f71fbbb0608 in main …/klist/unsafe.c:26
（以下省略）
```

- `READ of size 8 … unsafe.c:24`：在第 24 行（`for` 的第三段）讀了 8 byte，也就是一個指標 `it->node.next`。
- `located 8 bytes inside of 24-byte region`：讀的位置在那塊 24 byte 的第 8 byte，就是第 2 步圖裡 `node.next` 那一格。
- `freed by … unsafe.c:26`：這塊是第 26 行的 `free(it)` 還掉的。

為什麼一般執行當在第 25 行，ASan 卻報第 24 行？一般執行時，第 24 行讀 `it->node.next` 本身不會出錯：那塊記憶體還在 heap 裡、讀得到，只是內容變成了檢查值。真正當掉，是下一行拿這個亂數去讀 `it->val`。ASan 把 `free` 掉的記憶體標成不能碰（[第三節〈② 釋放後使用〉](#②-釋放後使用uafc)），所以第 24 行一讀就被抓到，這才是錯誤真正發生的地方。

**改法：用 `_safe` 版**

```c
struct item *it, *n;

list_for_each_entry_safe(it, n, &head, node) {
	printf("free %d\n", it->val);
	free(it);
}
```

`n` 在進迴圈體**之前**就存好了下一個 item（〈實驗〉⑨）。第三段做的是 `it = n`，再讀 `n->node.next`，這兩步都不碰已經 `free` 掉的 `it`。

規則：**迴圈裡會刪除或釋放目前這個節點，就用 `_safe`**。

---

## 七、`goto` 集中清理資源

### 問題：拿了三樣東西，第二樣失敗了

這一節要回答：**一個函式依序拿好幾樣資源，中途失敗時，怎麼保證「已經拿到的全部還掉、還沒拿到的不碰」？**

例子是複製檔案的 `copy_file`，依序拿三樣東西：開來源檔（`in`）、配置緩衝區（`buf`）、開目的檔（`out`）。任何一步失敗，都要把**前面已經拿到的**還回去，而且只能還那些：還沒開的檔不能 `close`，還沒配置的指標不能 `free`。`early_return.c`（檔案：[`early_return.c`](../small-project/s1-11-malloc-list/examples/cleanup/early_return.c)）是「每個錯誤直接 `return`」的寫法，它漏還了東西：

```c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSZ 4096

/* 錯誤版：每個錯誤都直接 return，前面拿到的資源沒還 */
static int copy_file(const char *src, const char *dst)
{
	int in, out;
	char *buf;
	ssize_t n;

	in = open(src, O_RDONLY);
	if (in < 0) {
		perror(src);
		return -1;
	}
	buf = malloc(BUFSZ);
	if (!buf) {
		perror("malloc");
		return -1;		/* 漏了 close(in) */
	}
	out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out < 0) {
		perror(dst);
		return -1;		/* 漏了 free(buf)、close(in) */
	}
	while ((n = read(in, buf, BUFSZ)) > 0)
		if (write(out, buf, n) != n)
			return -1;	/* 漏了三樣 */
	close(out);
	free(buf);
	close(in);
	return n < 0 ? -1 : 0;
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

每個出口「這時已經拿到什麼、`return` 前要還什麼」都不一樣：

| 出口 | 這時已經拿到 | `return` 前要還 | [`early_return.c`](../small-project/s1-11-malloc-list/examples/cleanup/early_return.c) 有還嗎 |
|---|---|---|---|
| `open(src)` 失敗 | 無 | 無 | 不用還 |
| `malloc` 失敗 | `in` | `close(in)` | 沒有 |
| `open(dst)` 失敗 | `in`、`buf` | `free(buf)`、`close(in)` | 沒有 |
| `write` 失敗 | `in`、`buf`、`out` | `close(out)`、`free(buf)`、`close(in)` | 沒有 |
| 正常結束 | `in`、`buf`、`out` | `close(out)`、`free(buf)`、`close(in)` | 有 |

照這張表在每個 `return` 前補上清理，函式會變成這樣（只列出口的部分）：

```c
	buf = malloc(BUFSZ);
	if (!buf) {
		perror("malloc");
		close(in);
		return -1;
	}
	out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out < 0) {
		perror(dst);
		free(buf);
		close(in);
		return -1;
	}
	while ((n = read(in, buf, BUFSZ)) > 0)
		if (write(out, buf, n) != n) {
			close(out);
			free(buf);
			close(in);
			return -1;
		}
	close(out);
	free(buf);
	close(in);
	return n < 0 ? -1 : 0;
```

`free(buf)` 寫了 3 次，`close(in)` 寫了 4 次，`close(out)` 寫了 2 次。每個出口各寫一份不同長度的清理，以後中間再多拿一樣資源（例如在 `buf` 和 `out` 之間多配置一塊），它後面的每個出口都要記得補一行，漏一個就是洩漏。而且這種錯誤只在失敗時才會走到，平常測試測不出來。

### 寫法：標籤依「拿的相反順序」排在函式尾端

`copy.c`（檔案：[`copy.c`](../small-project/s1-11-malloc-list/examples/cleanup/copy.c)）把所有清理寫在函式尾端，**每樣資源只還一次**，失敗時用 `goto` 跳進去：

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
out_free:
	free(buf);
out_close_in:
	close(in);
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

先講一個讀這種程式要知道的事實：**標籤（`out_free:` 這種）只是一個位置的名字，不是函式，也不會讓程式停下來**。執行到標籤時會直接往下一行繼續走，這叫往下掉（fall through）。所以跳到 `out_free` 之後，會依序執行 `free(buf)`、`close(in)`、`return ret`，一路做到底。

規則只有三條：

1. **標籤的順序跟拿資源的順序相反**：拿的順序是 `in` → `buf` → `out`，尾端的清理就排成 `close(out)` → `free(buf)` → `close(in)`。最後拿的最先還，像疊盤子。
2. **失敗時，跳到「還前一樣東西」的標籤**：失敗的那一步沒拿到東西，要還的是它前面那一樣。
3. **成功的路也走同一個出口**：`ret` 一開始設成 `-1`（失敗），只有全部做完才設成 `0`。`ret = 0;` 的下一行就是 `out_close_out:`，往下掉把三樣都還掉，再 `return ret`。整個函式只有一個 `return`。

每一種情況實際執行了哪幾行：

| 情況 | 這時已經拿到 | 跳到 | 往下掉依序執行 | 回傳 |
|---|---|---|---|---|
| `open(src)` 失敗 | 無 | `out` | `return ret` | `-1` |
| `malloc` 失敗 | `in` | `out_close_in` | `close(in)` → `return ret` | `-1` |
| `open(dst)` 失敗 | `in`、`buf` | `out_free` | `free(buf)` → `close(in)` → `return ret` | `-1` |
| `write` 或 `read` 失敗 | `in`、`buf`、`out` | `out_close_out` | `close(out)` → `free(buf)` → `close(in)` → `return ret` | `-1` |
| 成功 | `in`、`buf`、`out` | 不跳，`ret = 0` 後往下掉 | `close(out)` → `free(buf)` → `close(in)` → `return ret` | `0` |

對照上一段的表，每一列「依序執行」的清理，剛好就是「這時已經拿到」的那幾樣，不多也不少。

```mermaid
flowchart TD
    A["open(src)"] -->|失敗| Z["out: return ret"]
    A -->|成功| B["malloc(BUFSZ)"]
    B -->|失敗| E["out_close_in: close(in)"]
    B -->|成功| C["open(dst)"]
    C -->|失敗| D["out_free: free(buf)"]
    C -->|成功| L["read／write 迴圈"]
    L -->|write 或 read 失敗| F["out_close_out: close(out)"]
    L -->|成功：ret = 0| F
    F --> D --> E --> Z
```

圖要看的是右下那一串：所有路最後都落在同一條「往下掉」的清理鏈上，差別只在從哪一格進去。以後在 `buf` 和 `out` 之間多拿一樣資源，只要做兩件事：在清理鏈裡 `out_free` 的上面加一個標籤和一行還它的程式，再把後面失敗時的 `goto` 改成跳到新標籤。其他出口都不用動。

### 實驗：兩個版本在「`dst` 打不開」時

讓目的檔的路徑指向一個不存在的資料夾（`nodir/`），`open(dst)` 就會失敗。這時已經拿到 `in` 和 `buf`，照上面的表應該還這兩樣。兩個版本都用 ASan 編，看有沒有洩漏：

```text
$ printf 'hello\nworld\n' > in.txt
$ gcc -Wall -Wextra -g -fsanitize=address copy.c -o copy
$ gcc -Wall -Wextra -g -fsanitize=address early_return.c -o early
$ ./copy in.txt nodir/out.txt; echo "exit=$?"
nodir/out.txt: No such file or directory
exit=1
```

- `goto` 版本：`perror` 印出錯誤，結束狀態 1，ASan 沒有報洩漏，表示 `buf` 有被 `free`。

```text
$ ./early in.txt nodir/out.txt; echo "exit=$?"
nodir/out.txt: No such file or directory

=================================================================
==21855==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 4096 byte(s) in 1 object(s) allocated from:
    #0 0x7e4695cfd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5f86a501431b in copy_file …/cleanup/early_return.c:20

SUMMARY: AddressSanitizer: 4096 byte(s) leaked in 1 allocation(s).
exit=1
```

- 直接 `return` 的版本：洩漏 4096 byte，就是 [`early_return.c`](../small-project/s1-11-malloc-list/examples/cleanup/early_return.c) 第 20 行 `malloc(BUFSZ)` 的那塊 `buf`。
- 正常情況（`./copy in.txt out.txt`）兩個版本都成功，結束狀態 0，`out.txt` 內容一樣（本機實測）。差別只在錯誤路徑：**平常測試走不到的地方，就是 bug 藏的地方**。

LSan 只管記憶體，沒還的檔案描述子（fd）它看不到。所以改用 `strace` 看 `in` 有沒有被 `close`：不開 ASan 重新編譯，只追 `openat` 和 `close` 兩個系統呼叫（載入器自己開關函式庫的那幾行省略）：

```text
$ gcc -Wall -Wextra copy.c -o copy0 && gcc -Wall -Wextra early_return.c -o early0
$ strace -e trace=openat,close ./copy0 in.txt nodir/out.txt
openat(AT_FDCWD, "in.txt", O_RDONLY)    = 3
openat(AT_FDCWD, "nodir/out.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644) = -1 ENOENT (No such file or directory)
close(4)                                = 0
nodir/out.txt: No such file or directory
close(3)                                = 0
+++ exited with 1 +++
```

```text
$ strace -e trace=openat,close ./early0 in.txt nodir/out.txt
openat(AT_FDCWD, "in.txt", O_RDONLY)    = 3
openat(AT_FDCWD, "nodir/out.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644) = -1 ENOENT (No such file or directory)
close(4)                                = 0
nodir/out.txt: No such file or directory
+++ exited with 1 +++
```

- 第 1 行：兩個版本都把 `in.txt` 開成 fd 3，也就是 `in`。
- `copy0` 最後有 `close(3)`，`in` 還掉了；`early0` 沒有，fd 3 一直開到行程結束，才被 kernel 收回。在跑很久的程式裡，每失敗一次就漏一個 fd，累積到上限以後，`open` 就會失敗，錯誤是 `EMFILE`（Too many open files）。
- 兩邊都有的 `close(4)` 不是 `copy_file` 做的：那是 `perror` 自己 `dup` 了一份 fd 2 再關掉（[第 8 課課後討論第 6 章](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)）。

### kernel 的規定

kernel 的 [`Documentation/process/coding-style.rst`](https://docs.kernel.org/process/coding-style.html#centralized-exiting-of-functions) 第 7 節〈Centralized exiting of functions〉規定的就是這種寫法（[準則速查〈kernel coding style 全部 22 節速查〉](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#三kernel-coding-style-全部-22-節速查)），重點有三條：

**① 有好幾個出口、又要做共同的清理時，用 `goto` 跳到函式尾端；不需要清理的就直接 `return`。** 例如 `copy_file` 的 `open(src)` 失敗時什麼都還沒拿，kernel 的寫法可以直接 `return -1`，不一定要跳 `out`。

**② 標籤名寫它做什麼（`out_free_buffer:`、`err_close_in:`），不要寫 `err1:`、`err2:`。** 用編號的問題，攤開來看。用編號的寫法：

```c
	a = get_a();
	if (!a)
		goto err1;
	b = get_b();
	if (!b)
		goto err2;
	...
err2:
	put_a(a);
err1:
	return ret;
```

在 `a` 和 `b` 之間多拿一樣 `c` 之後：

```c
	a = get_a();
	if (!a)
		goto err1;
	c = get_c();		/* 新的 */
	if (!c)
		goto err2;	/* 新的 c 用掉了 err2 這個編號 */
	b = get_b();
	if (!b)
		goto err3;	/* 原本跳 err2，現在要改成 err3 */
	...
err3:
	put_c(c);
err2:
	put_a(a);
err1:
	return ret;
```

在中間插一樣資源，它後面所有的編號都要跟著改，改漏一個就跳錯地方。標籤名寫成「這裡還什麼」（`out_put_a:`），插新的只要多一個新名字，舊的都不用動。

**③ 小心「one err bug」：所有錯誤都跳同一個 `err:`。** 文件只給了 `err:` 那三行，前面拿資源的部分是我補上的：

```c
	foo = kmalloc(sizeof(*foo), GFP_KERNEL);
	if (!foo)
		goto err;
	foo->bar = kmalloc(...);
	if (!foo->bar)
		goto err;
	...
err:
	kfree(foo->bar);
	kfree(foo);
	return ret;
```

第一個 `kmalloc` 失敗時 `foo` 是 `NULL`，跳到 `err:` 以後第一行就要讀 `foo->bar`，等於對 `NULL` 取值。`kfree(NULL)` 是安全的，可是 `foo->bar` 這個讀取不安全。只有一個標籤，就沒辦法分出「這時 `foo` 有沒有拿到」。改成兩個標籤 `err_free_bar:`（`kfree(foo->bar)`）和 `err_free_foo:`（`kfree(foo)`），第一個失敗跳 `err_free_foo`，第二個失敗跳 `err_free_bar`，就是上一段「各還各的」的寫法。

**為什麼這裡可以用 `goto`**：大家反對 `goto`，是因為到處亂跳、往回跳、跳進迴圈，讀的人追不到程式怎麼走。這裡的 `goto` **只往前跳、只跳到函式尾端的清理區**。讀的人看到 `goto out_free`，就知道「這裡失敗了，接下來只是收拾」。不用 `goto`、只用 `if` 也寫得出來，但會變成每拿一樣東西就多包一層：

```c
	in = open(src, O_RDONLY);
	if (in >= 0) {
		buf = malloc(BUFSZ);
		if (buf) {
			out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (out >= 0) {
				/* 真正的工作（read／write 迴圈）在第 4 層 */
				close(out);
			} else {
				perror(dst);
			}
			free(buf);
		} else {
			perror("malloc");
		}
		close(in);
	} else {
		perror(src);
	}
	return ret;
```

真正要做的事被擠到第 4 層縮排，每樣資源的「失敗處理」也離「拿它的那一行」越來越遠，例如 `perror(src)` 在最下面。`goto` 版的主線從上往下一路讀完，縮排只有一層。kernel 驅動程式的 `probe` 函式（裝置接上時拿一堆資源的那個函式）幾乎都長這樣。

### 補教：沒給初值的區域變數不是 0

> 2026-12-02 複習 malloc 5-2 時使用者問：「`int out;` 難道 `out` 不是 0 嗎？」這一點正文沒有明講（[第 6 課〈函式裡的 `static`：不放堆疊，值留到下一次〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#函式裡的-static不放堆疊值留到下一次)只比較了 `static int n = 0;` 和 `int n = 0;`，兩個都有寫初值），在這裡補上。

這一段要回答的問題：`copy_file` 開頭宣告了 `int out;`，沒有寫 `= 0`。在 `out = open(dst, …)` 執行之前，`out` 是多少？

答案看變數放在哪裡：

| 宣告 | 放在哪裡 | 沒寫初值時是多少 | 為什麼 |
|---|---|---|---|
| 全域 `int g;`、函式裡的 `static int s;` | `.bss`（[第 6 課〈函式裡的 `static`〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#函式裡的-static不放堆疊值留到下一次)） | **保證是 0** | C 標準規定；載入時 kernel 給的 `.bss` 分頁全部是 0 |
| 函式裡的 `int out;`（區域變數） | 堆疊框裡的一格（[第 5 課第四節](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#四堆疊框pushq-rbp-movq-rsp-rbp-與-leave)） | **不確定**：那一格上一次被誰用過，就是誰留下的值 | 進函式時只把 `%rsp` 往下移（`sub $…,%rsp`），不會把那塊清成 0 |
| `malloc` 來的記憶體 | 堆積 | 不確定（本課[第二節〈`malloc` 不清 0〉](#實驗malloc-不清-0calloc-清-0realloc-會搬家)） | 同樣的道理：`malloc` 不清 |

堆疊上的一格會被很多函式輪流用：一個函式回傳之後，它用過的那幾格沒有人清，下一個被呼叫的函式剛好用到同一格，讀到的就是上一個函式留下的值。

```text
main 先呼叫 dirty()                    main 再呼叫 show()
┌──────────────┐                       ┌──────────────┐
│ main 的堆疊框 │                       │ main 的堆疊框 │
├──────────────┤ ← 兩次呼叫時 %rsp 一樣 ├──────────────┤
│ 返回位址      │                       │ 返回位址      │
│ 舊的 %rbp    │                       │ 舊的 %rbp    │
│ -0x4(%rbp):  │  dirty 回傳後沒人清    │ -0x4(%rbp):  │
│ x = 12345    │ ────────────────────▶ │ out 讀到 12345│
└──────────────┘                       └──────────────┘
```

`stackval.c`（檔案：[`stackval.c`](../small-project/s1-11-malloc-list/examples/stackval/stackval.c)）完整原始碼：

```c
/* stackval.c：沒給初值的區域變數不是 0，是那格堆疊上一次留下的值；全域、static 才保證是 0 */
#include <stdio.h>
#include <unistd.h>

int g;				/* 全域，沒給初值：放 .bss，保證是 0 */

static void dirty(void)
{
	volatile int x = 12345;	/* 在堆疊上寫一個值就回去 */

	(void)x;
}

static void show(void)
{
	int out;		/* 區域變數，沒給初值 */

	printf("out = %d\n", out);
}

int main(void)
{
	static int s;		/* 函式裡的 static，沒給初值：也放 .bss，保證是 0 */

	printf("g = %d, s = %d\n", g, s);
	show();			/* ① 這格堆疊之前被誰用過，就是誰留下的值 */
	dirty();
	show();			/* ② 跟 dirty 的 x 用同一格 */
	printf("close(0) = %d\n", close(0));	/* fd 0 也關得掉 */
	return 0;
}
```

```sh
gcc -Wall -Wextra -O0 stackval.c -o stackval && ./stackval
```

```text
stackval.c: In function ‘show’:
stackval.c:18:9: warning: ‘out’ is used uninitialized [-Wuninitialized]
   18 |         printf("out = %d\n", out);
      |         ^~~~~~~~~~~~~~~~~~~~~~~~~
stackval.c:16:13: note: ‘out’ was declared here
   16 |         int out;                /* 區域變數，沒給初值 */
      |             ^~~
g = 0, s = 0
out = 32169
out = 12345
close(0) = 0
```

- 前 6 行是 gcc 的警告：`out` 沒給值就拿來用。
- `g = 0, s = 0`：全域和 `static` 沒寫初值，保證是 0。
- 第一個 `out = 32169`：這格之前被 `main` 之前的程式（`ld.so`、C 函式庫的啟動程式碼）用過，留下 32169。再跑一次是 `30649`，每次都不一樣。
- 第二個 `out = 12345`：`dirty` 的 `x` 和 `show` 的 `out` 都在 `-0x4(%rbp)`（`objdump -d` 看得到兩個函式都用 `-0x4(%rbp)`），兩次呼叫時 `%rbp` 也一樣，所以是同一格，讀到 `dirty` 留下的值。
- `close(0) = 0`：fd 0（stdin）也關得掉，`close` 不會因為它是 0 號而拒絕。
- 這是 `-O0` 的結果。讀沒給值的區域變數，C 標準不保證任何結果；開最佳化後編譯器可能把它放在暫存器、甚至整段刪掉，印出的值會不一樣。能確定的只有一件事：**不能假設它是 0**。

回到 `copy_file`：`malloc` 失敗時如果跳到 `out_close_out`，`close(out)` 關的是這個不確定的編號。它可能剛好是一個打開著的 fd（例如 `in` 自己是 3、`out` 剛好也是 3），就把別人正在用的檔案關掉了。`gcc -Wall -Wextra -O2` 會對這種寫法警告 `‘out’ may be used uninitialized`。

---

## 八、本課用到的工具、選項與完整清單

### `gcc`：本課用到的選項

這裡只列本課用到的 8 個；`gcc` 的選項有上千個，完整清單見 `man gcc`。

| 選項 | 做什麼 | 本課在哪 |
|---|---|---|
| `-fsanitize=address` | 開 ASan：越界、釋放後使用、重複釋放，並包含洩漏檢查（LSan）。編譯和連結都要加 | 第三節 |
| `-fsanitize=undefined` | 開 UBSan（未定義行為消毒器）：有號溢位、位移超過寬度等（[第 9 課](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md)用過）；可以跟 `address` 一起寫成 `-fsanitize=address,undefined` | 第五、六節 |
| `-fsanitize=leak` | 只開 LSan，不開 ASan（比較快）；本課沒單獨用 | 第三節的說明 |
| `-g` | 放除錯資訊，ASan 報告才有檔名與行號 | 第三節 |
| `-Wuse-after-free` | `free` 之後在同一個函式裡又用到那個指標時警告；`-Wall` 包含（gcc 12 起） | 第三節 `uaf.c`、第六節 `unsafe.c` |
| `-Wmaybe-uninitialized` | 可能沒初始化就用時警告；`-Wall` 包含，要 `-O1` 以上才有效 | 第三節 `uninit.c` |
| `-fanalyzer` | gcc 的靜態分析，追蹤每條路徑上的記憶體狀態；慢，會有誤報 | 第三節 `uninit.c` |
| `-O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none` | 看組合語言（[第 10 課第八節](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#八本課用到的工具選項與完整清單)） | 第五、六節 |

`-fsanitize=` 還能接 `thread`（資料競爭）、`kernel-address`（KASAN 用）、`shadow-call-stack` 等十幾種，完整清單見 `man gcc` 的 `-fsanitize=` 一段。

### ASan 的執行時選項

ASan 的行為用環境變數 `ASAN_OPTIONS` 調，格式 `名稱=值:名稱=值`。本機的 ASan 一共有 **132 個**選項（`ASAN_OPTIONS=help=1 ./任何開了ASan的程式` 會全部列出，含說明與目前的值），太多不逐項列，這裡只列本課與作業會碰到的 4 個：

| 選項 | 做什麼 |
|---|---|
| `detect_leaks=0` | 關掉結束時的洩漏檢查（預設 1） |
| `allocator_may_return_null=1` | 要太大的記憶體時讓 `malloc` 回傳 `NULL`（預設 0：ASan 直接報錯結束），用來測「配置失敗」的路徑 |
| `halt_on_error=0` | 發現錯誤後繼續跑（要編譯時加 `-fsanitize-recover=address` 才有效） |
| `help=1` | 列出全部選項 |

LSan 另有 `LSAN_OPTIONS`（例如 `suppressions=檔案`，忽略已知的洩漏）。

### 標頭檔與函式

| 名稱 | 標頭檔 | 本課用途 |
|---|---|---|
| `malloc`、`calloc`、`realloc`、`free`、`reallocarray` | `<stdlib.h>` | 第二節；`man 3 malloc` 一頁就是這 5 個 |
| `malloc_usable_size` | `<malloc.h>` | glibc 專有，查一塊實際可用幾 byte（只能拿來觀察，程式不該依賴它） |
| `strdup` | `<string.h>` | 複製一個字串到新 `malloc` 的空間，用完要 `free`（測驗會用到） |
| `offsetof` | `<stddef.h>` | `container_of` 的核心（[第 10 課](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#offsetof-反過來用下一課的-container_of)） |
| `open`、`read`、`write`、`close` | `<fcntl.h>`、`<unistd.h>` | 第七節；第 ② 站第 4 課細講 |

### kernel 的串列 API

本課 `mylist.h` 寫了 12 個（`LIST_HEAD_INIT`、`LIST_HEAD`、`INIT_LIST_HEAD`、`container_of`、`list_entry`、`list_add`、`list_add_tail`、`list_del`、`list_empty`、`list_for_each`、`list_for_each_entry`、`list_for_each_entry_safe`，加上內部用的 `__list_add`）。kernel 的 `include/linux/list.h` 有上百個（`list_move`、`list_splice`、`list_first_entry`、`list_for_each_entry_reverse`、`list_del_init`、`list_is_last`……，還有單向頭的雜湊串列 `hlist_*`），完整清單直接讀 `list.h`，每個都有註解。

### Valgrind

不用重新編譯、在執行時檢查的記憶體工具；`valgrind --leak-check=full ./程式`。比 ASan 慢 10～50 倍，但抓得到未初始化。**本機沒有安裝，本課沒有實測**。

---

## 九、動手作業

作業在 [`small-project/s1-11-malloc-list/README.md`](../small-project/s1-11-malloc-list/README.md)：抓出四段程式的記憶體錯誤、算 `container_of` 要退多少與它的組合語言、預測一個寫錯的 `**pp` 刪除會把串列弄成怎樣、找出 `goto` 標籤排錯順序時漏還的資源，最後用嵌入式串列與 `container_of` 寫一支任務排程的小程式 `tasks`。

---

## 自我測驗

> 參考答案寫在每題下面，HTML 版預設收起；作答時先不要打開，寫完再對答案。作答寫在 [`small-project/s1-11-malloc-list/quiz.md`](../small-project/s1-11-malloc-list/quiz.md)。
>
> 照新題型出題（`CLAUDE.md` 筆記撰寫規範第 10 點〈題型〉）：大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好；每個大題最多一個小題問「決定它的是哪一個機制」，寫一句就好。

1. `malloc` 家族。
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
   (1) 【預測題】預測：在本機（glibc，程式一開始的三次配置）執行，`b - a`、`c - b` 各是多少？(2) 【預測題】對或錯？「`malloc` 拿到的記憶體一定是 0，因為 kernel 給的新分頁都清成 0。」錯的話給一個反例（寫出會拿到非 0 內容的幾行程式）。(3) 【預測題】預測：`size_t n = SIZE_MAX / 4 + 2;`（本機 `SIZE_MAX` ＝ 2⁶⁴ − 1 ＝ 18446744073709551615 ＝ `0xffffffffffffffff`）之後，`malloc(n * 4)` 實際要了幾 byte？`calloc(n, 4)` 回傳什麼？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **1-1**【[第二節〈實驗：一塊實際佔多少〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗一塊實際佔多少)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `b - a` 是 32。
   > 2. `c - b` 是 48。
   >
   > **詳細說明**：區塊大小是「要的 byte＋8 byte 標頭」補到 16 的倍數、最小 32。24＋8＝32 剛好；25＋8＝33 → 48；1 → 32。所以 `a` 的區塊 32、`b` 的區塊 48（本機實測 32、48；`malloc_usable_size` 是 24、40、24）。要 24 和要 25 只差 1 byte，區塊卻差 16。
   >
   > **1-2**【[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗malloc-不清-0calloc-清-0realloc-會搬家)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯。
   > 2. 反例：先 `malloc`、寫入值、`free`，再 `malloc` 同樣大小，拿到同一塊，裡面是上次留下的值（或 glibc 寫進去的串列指標）。
   >
   > **詳細說明**：「新分頁是 0」只對第一次從 kernel 拿來的記憶體成立。`free` 掉的小區塊不會還給 kernel，留在 glibc 的空閒串列給下一次 `malloc` 用。`alloc.c` 實測 `q == p`，`q` 的後 4 個是 `p` 留下的 `104 105 106 107`，前 16 byte 是 glibc 在 `free` 時寫進去的 tcache 指標與檢查值。要 0 就用 `calloc`。
   >
   > **1-3**【[第二節〈`malloc` 不清 0、`calloc` 清 0、`realloc` 會搬家〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#實驗malloc-不清-0calloc-清-0realloc-會搬家)最後一點】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `malloc(n * 4)` 只要了 4 byte（`n * 4` 無號回繞成 4）。
   > 2. `calloc(n, 4)` 回傳 `NULL`。
   >
   > **詳細說明**：`size_t` 是無號 64 位元，`(SIZE_MAX / 4 + 2) * 4` 超過 `SIZE_MAX`，模 2⁶⁴ 剩 4（本機實測 `n * 4 = 4`）。`calloc` 自己做乘法並檢查溢位，乘不下就失敗。這種 bug 的危險在於 `malloc` **成功**了，程式以為有 `n` 個元素，接著就越界寫入。kernel 用 `kcalloc`、`kmalloc_array`、`array_size()` 防這件事。

2. 記憶體錯誤。
   (1) 【預測題】預測：下面三段各自放進 `int main(void) { … return 0; }`（`#include` 了 `<stdio.h>`、`<stdlib.h>`、`<string.h>`），用 `gcc -g -fsanitize=address` 編譯執行，ASan 報告第一行 `ERROR: AddressSanitizer:` 後面接的錯誤種類各是什麼？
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
   (2) 【預測題】對或錯？「程式用 `-fsanitize=address` 跑過、ASan 沒有報任何錯，就代表程式沒有讀到未初始化的記憶體。」錯的話給一個反例。(3) 【回想題】`dfree.c`（同一塊 `free` 兩次）不開 ASan 執行，印出 `free(): double free detected in tcache 2`，結束狀態 134。決定「程式自己停下來、而且是 134」的是哪一個機制？寫一句。（訊號編號對照，不用背：`SIGINT` 2、`SIGABRT` 6、`SIGKILL` 9、`SIGSEGV` 11、`SIGTERM` 15；完整的見[〈實用 C 工具〉第七節](../html/c/實用C工具-常查的表放在同一頁.html#七結束狀態與訊號編號01125126127128n)）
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

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **2-1**【[第三節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#三五種記憶體錯誤用-asan-抓)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. A：`heap-use-after-free`。
   > 2. B：`attempting double-free`（double-free）。
   > 3. C：`heap-buffer-overflow`。
   >
   > **詳細說明**：A 的 `strdup` 內部用 `malloc`，`free(s)` 之後讀 `s[0]` 就是釋放後使用。B 把 `a` 設成 `NULL` 擋不住 `b`：兩個指標指著同一塊，`free(b)` 還是第二次。C 要 8 byte、寫 9 byte，第 9 個落在紅區（本機三段實測都是這三種；gcc `-Wall` 也會對 A、B 發 `-Wuse-after-free`）。
   >
   > **2-2**【[第三節〈⑤ 未初始化〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#⑤-未初始化uninitc)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯。
   > 2. 反例：`int *sum = malloc(sizeof(*sum));` 之後直接 `*sum += i;`（沒給初值就讀），ASan 不報錯。
   >
   > **詳細說明**：ASan 只檢查「這個位址能不能碰」，不追蹤「值有沒有被寫過」；它把新配置的記憶體填成 `0xbe`，`uninit.c` 印出 `-1094795580`（`0xbebebebe`＋6），結束狀態 0。抓未初始化要用 `-O2 -Wall` 的 `-Wmaybe-uninitialized`、`-fanalyzer`、clang 的 MemorySanitizer 或 Valgrind。
   >
   > **2-3**【[第三節〈③ 重複釋放〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#③-重複釋放dfreec)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. glibc 的 `free` 自己檢查到這塊已經在 tcache 裡，就用 `SIGABRT`（6）把自己的行程結束；被訊號殺掉的行程，shell 把結束狀態設成 128＋訊號編號＝134。
   >
   > **詳細說明**：glibc 是呼叫 `abort()` 送出 `SIGABRT` 的（函式名不列入核心關鍵）。這個檢查靠的是 `free` 時寫在區塊裡的檢查值，只抓得到「剛 `free` 過又馬上 `free`」這種簡單情況；中間隔了別的配置與釋放就可能抓不到，結果是同一塊被配給兩個人。ASan 則每次都抓得到（結束狀態 1）。

3. 指標的指標與 `**pp`。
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
   第五節的 `remove_pp`：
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
   3-2 用的完整程式（`head` 是指標變數、串列 `1 2 3`、沒有頭節點；檔案：[`rm123.c`](../small-project/s1-11-malloc-list/examples/pp/rm123.c)，編譯：`gcc -Wall -Wextra rm123.c -o rm123`）：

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

   (1) 【預測題】預測：`make_buf` 這支程式在終端機執行，印出哪一行？用 `-fsanitize=address` 編譯，ASan 會報哪一種錯？(2) 【預測題】預測：`main` 的 `head`（`struct node *head;`，第五節 `remove.c` 那樣，不是 `list_head` 那種頭節點）指向串列 `1 2 3`，呼叫 `remove_pp(&head, 1)`，`while` 結束時 `pp` 指向哪一格記憶體？改成呼叫 `remove_pp(&head, 3)` 呢？(3) 【回想題】第五節的 `remove_special` 要 `if (!prev)` 特判刪第一個，`remove_pp` 不用。決定這件事的是哪一個機制？寫一句。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **3-1**【[第四節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#四指標的指標要改呼叫者的指標)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 印出 `buf 還是 NULL`。
   > 2. ASan（LeakSanitizer）報記憶體洩漏（16 byte）。
   >
   > **詳細說明**：參數是傳值，`p = malloc(16);` 改的是 `make_buf` 自己的複本，`main` 的 `buf` 還是 `NULL`；那 16 byte 沒有任何指標指著，洩漏（本機實測 `Direct leak of 16 byte(s)`）。`free(NULL)` 什麼都不做。gcc 還會警告 `parameter ‘p’ set but not used`。改法是傳 `char **p`、寫 `*p = malloc(16);`、呼叫 `make_buf(&buf)`。另外注意：ASan 報洩漏時，`stdout` 接到管線或檔案的話那行輸出會不見（第三節〈① 洩漏〉）。
   >
   > **3-2**【[第五節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 刪 1：`pp` 指向 `main` 的 `head` 這個變數（`pp == headp`，迴圈一次都沒跑）。
   > 2. 刪 3：`pp` 指向節點 2 的 `next` 欄位。
   >
   > **詳細說明**：`pp` 一直指著「指向目前節點的那個指標」。節點 1 是被 `head` 指著，所以刪 1 時 `*pp = victim->next` 改的就是 `main` 的 `head`；節點 3 是被節點 2 的 `next` 指著，`*pp = victim->next`（`NULL`）把節點 2 的 `next` 改成 `NULL`。
   >
   > **3-3**【[第五節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#五單向鏈結串列linus-的-pp)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. `pp` 指向的是「指向目前節點的那個指標」，而第一個節點由 `head` 指著、其他節點由前一個節點的 `next` 指著，兩者都是 `struct node *`，所以 `*pp = victim->next` 對第一個和其他節點都一樣成立。
   >
   > **詳細說明**：`remove_special` 想的是「改前一個**節點**的 `next`」，第一個節點沒有前一個節點，只好特判；`remove_pp` 想的是「改指著它的那一格」，那一格不管是 `head` 變數還是某個 `next` 欄位，型別都一樣。這是 Linus good taste 第 1 條〈消除特殊情況〉的經典例子。

4. `list_head` 與 `container_of`。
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
   (1) 【預測題】預測：`offsetof(struct conn, node)` 是多少？`to_conn((struct list_head *)0x7f0000001238)` 回傳的位址是多少？`to_conn` 用 `-O2` 編譯，組合語言是哪兩行？(2) 【預測題】抓錯：下面想把串列上的每個 `item` 拿下來並釋放，用 ASan 跑會報 `heap-use-after-free`。指出錯的那一行，寫出改好的那一行（可以多宣告一個變數）。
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
   （`list_for_each_entry`、`list_for_each_entry_safe`、`list_del` 是第六節 `mylist.h` 的定義。）(3) 【回想題】對或錯？「用 `LIST_HEAD(head);` 宣告的空串列，`head.next` 是 `NULL`。」錯的話寫出它實際的值。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **4-1**【[第六節〈`container_of`：從成員退回整個 `struct`〉、〈`container_of` 編出來是一條減法〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#container_of-編出來是一條減法)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `offsetof` 是 40。
   > 2. 回傳 `0x7f0000001210`（`0x…1238` 減 40）。
   > 3. `leaq -40(%rdi), %rax` 接 `ret`。
   >
   > **詳細說明**：`fd` 0～3、`peer` 4～33，`node` 裡是指標、要對齊 8，34 往上補到 40；`node` 40～55、`bytes` 56～63，`sizeof` 64（本機實測 `node=40`、`0x7f0000001210`、`leaq -40(%rdi), %rax`）。`0x1238 - 0x28 = 0x1210`。
   >
   > **4-2**【[第六節〈邊走邊 `free`：為什麼要 `_safe`〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#邊走邊-free為什麼要-_safe)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯在 `list_for_each_entry(it, head, node)`：`free(it)` 之後，`for` 的第三段還要讀 `it->node.next`。
   > 2. 改成 `list_for_each_entry_safe(it, n, head, node)`（多宣告 `struct item *n;`）。
   >
   > **詳細說明**：`_safe` 版在進迴圈體之前就把下一個存進 `n`。這裡 `list_del` 也會把 `it->node.next` 設成 `NULL`（kernel 是毒值），所以就算不 `free`，沒用 `_safe` 也走不下去。
   >
   > **4-3**【[第六節〈環狀雙向、帶一個頭〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#環狀雙向帶一個頭)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯。
   > 2. `head.next` 和 `head.prev` 都是 `&head`（指向自己）。
   >
   > **詳細說明**：`LIST_HEAD(name)` 展開成 `struct list_head name = { &(name), &(name) }`。空串列是「頭指向自己」，所以 `list_empty` 比的是 `head->next == head`；也因為沒有 `NULL`，插入、刪除不必特判空串列或頭尾。

5. `goto` 集中清理。第七節的 `copy_file`（`copy.c`）：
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
   (1) 【預測題】預測：`in` 開成功、`malloc` 成功、`open(dst, …)` 失敗。從 `perror(dst)` 之後，依序執行了哪幾行？回傳值是多少？(2) 【預測題】抓錯：有人把 `malloc` 失敗那裡的 `goto out_close_in;` 寫成 `goto out_close_out;`。`malloc` 失敗時，哪一行出事、出什麼事？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **5-1**【[第七節〈寫法：標籤依「拿的相反順序」排在函式尾端〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#寫法標籤依拿的相反順序排在函式尾端)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `goto out_free` → `free(buf);` → `close(in);` → `return ret;`（`close(out)` 不執行）。
   > 2. 回傳 −1。
   >
   > **詳細說明**：跳進 `out_free` 之後一路往下掉，把開 `dst` 之前拿到的 `buf`、`in` 依相反順序還掉；`ret` 一開始是 −1，只有成功的路才改成 0。本機 `strace` 實測這個情況有 `close(3)`。
   >
   > **5-2**【[第七節](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#七goto-集中清理資源)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 出事的是 `close(out);`：`out` 還沒被設定（未初始化），關的是一個隨機的 fd 編號——可能關掉別人正在用的檔案。
   >
   > **詳細說明**：之後 `free(buf)`（`NULL`，沒事）、`close(in)`，所以 `in` 有還；問題只在多關了一個不屬於這段程式的 fd。區域變數沒給初值為什麼不是 0，見[第七節〈補教：沒給初值的區域變數不是 0〉](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html#補教沒給初值的區域變數不是-0)。本機 `gcc -Wall -Wextra -O2` 會警告 `‘out’ may be used uninitialized`，`-O0` 只警告 `label ‘out_close_in’ defined but not used`。這就是「失敗時跳到還**前一樣**東西的標籤」這條規則的原因：跳太後面會還到還沒拿的東西，跳太前面會漏還。
