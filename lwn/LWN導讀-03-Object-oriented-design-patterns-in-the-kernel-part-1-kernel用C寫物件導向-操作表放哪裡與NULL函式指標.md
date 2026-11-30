# LWN 導讀第 3 週：Object-oriented design patterns in the kernel, part 1 —— kernel 用 C 寫物件導向：操作表該放什麼、放哪裡、NULL 函式指標好不好？

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜平行軌道 D（社群閱讀）・第 3 週
> 日期：2026-11-23
> 原文：Neil Brown，[Object-oriented design patterns in the kernel, part 1](https://lwn.net/Articles/444910/)，LWN.net，2011-06-01（免費公開）。下一篇（part 2）講「資料的繼承」，也就是第 11 課要教的 `container_of`
> 情境：第 10 課[第七節〈操作表：裝滿函式指標的 `struct`〉](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#操作表裝滿函式指標的-struct)剛教完；這篇是 kernel 老手整理「操作表在 kernel 裡實際怎麼用、哪些用法好、哪些不好」
> 適用範圍：原文以 Linux 2.6.39 為準；跟本機 7.0 標頭檔不同的地方整理在[第五節](#五2011-年到現在改了什麼)。本機實驗是 Ubuntu 24.04、gcc 13.3
> 對應檔案：範例在 [`small-project/lwn-w03-oo-patterns/`](../small-project/lwn-w03-oo-patterns/README.md)，會進 git

**一句話結論：kernel 的「類別」就是一張 `const` 的操作表（vtable），物件裡只放一個指向它的指標；表裡只放函式指標，預設行為最好明寫成函式，而不是留 NULL 讓每個呼叫端去檢查。**

> 這篇是**逐段對照的導讀**：照原文的順序，每一段原文先引一句英文關鍵句，再用中文把整段完整重述（不是全文翻譯：原文有版權）；讀完[第三節](#三分段導讀)就不必再開原網頁。導讀的問題（[第八節](#八讀完要能回答的問題)）在對話裡回答，不排間隔複習。

## 目錄

- [一、為什麼選這篇](#一為什麼選這篇)
- [二、讀之前要知道的](#二讀之前要知道的)
- [三、分段導讀](#三分段導讀)
- [四、在本機實際看一次](#四在本機實際看一次)
- [五、2011 年到現在改了什麼](#五2011-年到現在改了什麼)
- [六、術語表](#六術語表)
- [七、社群觀察](#七社群觀察)
- [八、讀完要能回答的問題](#八讀完要能回答的問題)
- [九、commit message 精讀](#九commit-message-精讀)

---

## 一、為什麼選這篇

- **接回第 10 課**：第 10 課[第七節〈操作表〉](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#操作表裝滿函式指標的-struct)用 `devread.c` 自己做了一張操作表，也看了 `file_operations`；[課後討論第 4 章](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)講了操作表為什麼加 `const`。這篇是「整個 kernel 有幾百張這種表，它們有哪些共同的寫法」。
- **接回第 1、2 週**：第 1 週的 `struct linux_binfmt` 就是一張操作表，而且帶著 `list_head`——這篇第 3 段正好解釋「操作表裡為什麼可以有串列欄位」。
- **預告第 11 課**：part 2 講「資料繼承」，主角是 `container_of`（第 11 課）。下週可以接著讀 part 2。
- **為 kernel 工作準備**：寫驅動程式（driver）最先做的事就是「填一張別人定義好的操作表」。知道哪些欄位可以留空、留空代表什麼，才看得懂 code review 在講什麼。

## 二、讀之前要知道的

| 文章裡出現的 | 白話說明 | 課程裡什麼時候正式教 |
|---|---|---|
| 物件導向（object-oriented）、方法（method）、類別（class）、繼承（inheritance） | 原文假設你懂這些詞。用 C 的話說：物件＝一個 `struct` 變數；方法＝第一個參數是這個 `struct` 指標的函式；類別＝同一組方法 | 你寫過 PHP／Go：PHP 的 class、Go 的 interface 就是這回事 |
| vtable（virtual method table，虛擬方法表） | 「一張放函式指標的表」，C++ 編譯器替每個類別產生一張；kernel 手寫，叫 `xxx_operations` 或 `xxx_ops` | 已教：第 10 課的「操作表」就是它 |
| method dispatch（方法分派） | 「呼叫 `obj->ops->read(obj)` 時，實際跑哪個函式」由執行時表裡的指標決定 | 已教：第 10 課[〈間接呼叫 `call *`〉](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#組合語言間接呼叫-call-) |
| mixin（混入） | 不屬於物件「本業」、可以另外掛上去的一組功能（例如「這個檔案系統支援磁碟配額」） | 新觀念，這篇第 4 段 |
| inode、dentry、super_block | 檔案系統的三種物件：inode＝一個檔案本身（大小、權限、資料在哪）；dentry＝路徑裡的一個名字（目錄項）；super_block＝一個掛載起來的檔案系統 | 第 ② 站（檔案 I/O）、②K |
| designated initializer（指定初始化） | `.read = my_read,` 這種照欄位名字初始化的寫法（C99） | 已教：第 10 課 `devread.c` |
| `EACCES` | 錯誤碼「權限不足」，值是 13；kernel 回傳 `-EACCES` | 已教：第 8 課 `errno` |
| BKL（Big Kernel Lock，大核心鎖） | 早期整個 kernel 只有一把鎖；2011 年前後被拆掉 | 不在主線，知道是歷史就好 |

## 三、分段導讀

原文有七個部分：沒有標題的引言，加上 Method Dispatch、NULL function pointers、Members other than function pointers、Combining Methods for different objects、Directly embedded function pointers、Method Dispatch Summary 六個小標題。〈Combining Methods…〉的後半講「函式指標該放在哪一個物件上」，自成一題，這裡拆成第 6 段；〈Directly embedded…〉和〈Summary〉合成第 7 段，所以下面一樣是 7 段（2026-11-27 重讀原文，更正原本「那段夾在第 4、5 個小標題之間」的說法）。下面照原文順序逐段對照：原文每一段是一則（¶1、¶2……），先引那段的一句英文關鍵句，再用中文把整段完整講一遍。原文的圖重畫在對應的那一則，下面附原圖連結；kernel 檔案連到原文根據的版本（v2.6.39）。

**這篇不畫總覽流程圖**：原文是設計準則的整理（哪種寫法好、為什麼），不是帶著讀一條程式碼路徑，也沒有先後順序或狀態轉換，用第五節的表與第 7 段的摘要表比較清楚。

### 第 1 段：引言——kernel 的物件導向長什麼樣

**¶1**

> *"Developers wanting to use these object-oriented techniques receive little support or guidance from the language"*

Linux kernel 雖然幾乎都是 C 寫的，卻大量使用物件導向（object-oriented）程式設計的手法。想用這些手法的開發者，從 C 語言本身得不到什麼支援或指引，只能自己摸索。作者說這是一把雙面刃：這種自由讓開發者能做出非常聰明的東西，也讓他們能做出非常蠢的東西；而且乍看之下，常常看不出某個做法是哪一種——更精確地說，看不出它落在「聰明」到「蠢」之間的哪個位置。

**¶2**

> *"Instead of looking to the language to provide guidance, a software engineer must look to established practice"*

既然語言不給指引，工程師就要去看**已經確立的慣例**：哪些做法效果好、哪些最好避開。解讀這些慣例不一定容易，但值得花力氣，而且花了力氣就該寫下來，免得白費。所以作者寫了這篇，作為 LWN [不定期的「kernel 設計模式」系列](https://lwn.net/Articles/336224/)的新一篇：舉例整理 kernel 裡產生物件導向風格的各種模式。

**¶3**

> *"we will assume the reader has a basic knowledge of objects, classes, methods, inheritance, and similar terms"*

作者很想先介紹一下物件導向是什麼，但忍住了：這篇假設讀者已經知道物件（object）、類別（class）、方法（method）、繼承（inheritance）這些詞；不熟的人可以去網路上找入門資料。（不熟的話，本篇[第二節](#二讀之前要知道的)有這篇用到的幾個詞。）

**¶4**

> *"Over two weeks we will look for patterns in just two areas: method dispatch and data inheritance."*

這個系列分兩週，只看兩個主題：**方法分派**（method dispatch，呼叫一個方法時怎麼找到該執行哪個函式）和**資料繼承**（data inheritance）。作者說這兩個題目看起來簡單，裡面能挖的東西卻很多。這一篇（part 1）只講方法分派；資料繼承是 part 2（那篇講的就是第 11 課的 `container_of`）。

### 第 2 段：Method Dispatch——最單純的操作表

**¶1**

> *"It is simply an abstraction comprising both state and behavior."*

現在的程式語言對繼承有各式各樣的風格和規則，所以「物件導向」到底是什麼，大家並沒有共識。作者把它比作「愛」：每個人都以為自己懂，細問下去才發現各有各的想法。「導向」（oriented）是什麼意思說不清楚，但「物件」是什麼大家倒是有共識：**一個把狀態（資料）和行為包在一起的抽象**。它就像 Pascal 的 record 或 C 的 `struct`，只是有些成員是函式的名字，那些函式作用在這個物件的其他欄位上；這種函式成員通常叫做「方法」。

**¶2**

> *"The most obvious way to implement objects in C is to declare a "struct" where some fields are pointers to functions"*

在 C 裡實作物件，最直接的做法是寫一個 `struct`，其中一些欄位是函式指標，每個函式的第一個參數都是指向這個 `struct` 本身的指標。對物件 `bar` 呼叫方法 `foo`，寫起來就是：

```c
bar->foo(bar, /* 其他參數 */);
```

kernel 裡也有這種寫法，但它不是主流，作者留到最後（第 7 段）再講。

**¶3**

> *"As methods (unlike state) are not normally changed on a per-object basis"*

方法通常不會因物件而異（狀態才會），所以一個沒那麼直接、但更常見的做法是：把**同一類物件的所有方法**收進另一個 `struct`，叫做[虛擬函式表](https://en.wikipedia.org/wiki/Virtual_method_table)（virtual function table，vtable；本課程叫「操作表」）。每個物件只放**一個**指向這張表的指標，不必每個方法各放一個指標，省記憶體。

**¶4**

> *"a **pure vtable** being a structure which contains only function pointers"*

這帶出第一個模式——**純操作表**（pure vtable）：一個**只有函式指標**的 `struct`，每個函式的第一個參數是某種物件的指標，而那種物件裡有一個指回這張表的指標。kernel 的兩個例子：`file_lock_operations` 有兩個函式指標，都拿 `struct file_lock *`；`seq_operations` 有四個，都作用在 `struct seq_file` 上（分別定義在 2.6.39 的 [`include/linux/fs.h`](https://github.com/torvalds/linux/blob/v2.6.39/include/linux/fs.h) 和 [`include/linux/seq_file.h`](https://github.com/torvalds/linux/blob/v2.6.39/include/linux/seq_file.h)）。操作表的命名通常是「物件 `struct` 的名字＋`_operations`」，但不是每個都這樣：2.6.39 大約有 30 個 `*_operations`、遠超過 100 個 `*_ops`，大多數（甚至全部）都是操作表；另外有幾個本質上也是操作表、名字卻看不出來的，例如 RAID 的 `struct mdk_personality`。（對照第 10 課：`devread.c` 的 `struct dev_ops` 就是純操作表。）

### 第 3 段：NULL function pointers——表裡的 NULL 是什麼意思

**這是全篇最重要的一段。** ¶1～¶4 列出表裡出現 NULL 的四種原因，¶5～¶10 是作者的主張，¶11～¶15 是一個有理由的例外。

**¶1**

> *"The first observation is that some function pointers in some vtables are allowed to be NULL."*

第一個觀察：有些操作表的某些函式指標**允許是 NULL**。呼叫 NULL 沒有意義，所以呼叫端通常先檢查是不是 NULL。NULL 的理由有好幾種，最容易理解的是**漸進開發**：在 `struct` 定義裡加一個新的函式指標欄位時，所有既有的表（用指定初始化寫的）都會自動把這一格設成 NULL。所以可以先寫好呼叫新方法的程式碼——檢查 NULL、是 NULL 就做預設行為——之後再慢慢替需要的實作補上真正的函式。

**¶2**

> *"This is simply the most recent example of a very common theme."*

例子：commit `77af1b2641faf4` 在 `struct regulator_ops`（作用在 `struct regulator_dev` 上）加了 `set_voltage_time_sel()`；後來的 commit `42ab616afe8844` 才替某一個裝置實作它。作者說這只是一個非常常見的模式裡最新的一例。

**¶3**

> *"So inode_operations structures for non-directories typically have NULL for the create() function"*

第二種理由：某個方法對某些物件**根本沒有意義**，呼叫端檢查到 NULL 就回錯誤。VFS（Virtual File System，虛擬檔案系統）層有好幾個例子：`inode_operations` 的 `create()`（在目錄裡建立新檔案）只對目錄的 inode 有意義，所以非目錄的 `inode_operations` 這一格通常是 NULL，`vfs_create()` 看到 NULL 就回 `-EACCES`。

**¶4**

> *"During this transition a file system would typically define only one of two, leaving the other defaulting to NULL."*

第三種理由：**兩個介面之間的過渡期**。例子是 `file_operations` 的 `ioctl()`：2.6.11 新增了 `unlocked_ioctl()`，呼叫時不拿大核心鎖（BKL，big kernel lock）；到 2.6.36，所有驅動和檔案系統都改用新的之後，舊的 `ioctl()` 才拿掉。過渡期間，一個檔案系統通常只定義兩個之一，另一個留 NULL。

**¶5**

> *"In this case there appears to be no intention of ever removing read()"*

一個比較細的情況是 `file_operations` 的 `read()` 與 `aio_read()`（`write()` 與 `aio_write()` 同理）。`aio_read()` 是為了非同步 I/O 加的；有了它，同步的 `read()` 其實可以不用定義，因為 `do_sync_read()` 就是呼叫 `aio_read()` 來完成同步讀取。但看起來**沒有要拿掉 `read()` 的打算**：不在乎非同步 I/O 的地方（例如 procfs、sysfs 這類特殊檔案系統）還是用它。所以每一對還是只需要定義一個，但這是**永久的狀態**，不是過渡。

**¶6**

> *"almost every case is an example of one simple pattern - that of providing a default implementation for the method."*

NULL 的理由雖然有好幾種，**幾乎每一種都是同一個模式：替方法提供預設實作**。漸進開發和「沒有意義」兩種情況，預設很明顯——例如 `inode->create()` 的預設就是回錯誤。過渡期的預設沒那麼明顯：`unlocked_ioctl()` 的預設是「拿 BKL，再呼叫舊的 `ioctl()`」。`read()` 的預設是 `do_sync_read()`；有些檔案系統（例如 ext3）還**明寫**這個值，而不是留 NULL。

**¶7**

> *"maybe the best approach would be to explicitly give a default rather than using the circuitous route"*

既然真正的目的是「預設值」，最好的做法大概是**直接明寫預設**，而不是繞一圈：先用 NULL、再在每個呼叫端把 NULL 解讀成預設。

**¶8**

> *"C99 allows fields in a structure to be initialized multiple times with only the final value taking effect"*

NULL 是最容易的預設，因為 C 保證沒初始化的 `struct` 成員會是 NULL；但給一個更有用的預設也不難。作者感謝 LWN 讀者 [wahern](https://lwn.net/Articles/437878/) 指出：C99 允許同一個欄位在初始化時**寫好幾次，只有最後一次算數**。所以可以做一個 `_DEFAULTS` 巨集放預設值，每張表先展開它、再覆寫自己要改的欄位。照這個想法自己寫的例子（不是原文那段；這一則後面的〈🔬 動手 ①〉有能跑的完整版）：

```c
#define DEV_OPS_DEFAULTS .open = dev_default_open, .close = dev_default_close

static const struct dev_ops null_ops = {
	DEV_OPS_DEFAULTS,
	.open = null_open,	/* 後寫的蓋掉 DEV_OPS_DEFAULTS 裡的 .open */
};
```

**🔬 動手 ①：NULL 當預設 vs `_DEFAULTS` 巨集**

`defaults.c`（檔案：[`defaults.c`](../small-project/lwn-w03-oo-patterns/examples/defaults/defaults.c)）完整原始碼。寫法一的表全部是 NULL，呼叫端 `vfs_style_create()` 自己檢查；寫法二用 `NODE_OPS_DEFAULTS` 先填好預設，`dir_ops` 再覆寫 `.create`，呼叫端 `plain_create()` 不檢查：

```c
/* LWN 導讀第 3 週：NULL 當預設 vs 明寫預設（_DEFAULTS 巨集） */
#include <stdio.h>
#include <errno.h>

struct node;

struct node_ops {
	int (*create)(struct node *n, const char *name);
	int (*show)(struct node *n);
};

struct node {
	const char *name;
	const struct node_ops *ops;
};

/* ---- 寫法一：NULL 代表「沒有」，呼叫端要檢查 ---- */
static int vfs_style_create(struct node *n, const char *name)
{
	if (!n->ops->create)              /* 中間層替驅動決定「沒有就回錯」 */
		return -EACCES;
	return n->ops->create(n, name);
}

/* ---- 寫法二：明寫預設，呼叫端不必檢查 ---- */
static int default_create(struct node *n, const char *name)
{
	(void)n; (void)name;
	return -EACCES;
}

static int default_show(struct node *n)
{
	printf("  [default show] %s\n", n->name);
	return 0;
}

#define NODE_OPS_DEFAULTS \
	.create = default_create, \
	.show   = default_show

static int dir_create(struct node *n, const char *name)
{
	printf("  [dir create] %s/%s\n", n->name, name);
	return 0;
}

static const struct node_ops file_null_ops = { 0 };      /* 全部 NULL */

static const struct node_ops file_ops = {
	NODE_OPS_DEFAULTS,                                  /* 全部用預設 */
};

static const struct node_ops dir_ops = {
	NODE_OPS_DEFAULTS,
	.create = dir_create,                               /* 後寫的蓋掉前面的 */
};

static int plain_create(struct node *n, const char *name)
{
	return n->ops->create(n, name);   /* 不檢查 NULL：ops 保證每格都有值 */
}

int main(void)
{
	struct node f0 = { "f0", &file_null_ops };
	struct node f  = { "f",  &file_ops };
	struct node d  = { "d",  &dir_ops };

	printf("寫法一 f0 create -> %d\n", vfs_style_create(&f0, "x"));
	printf("寫法二 f  create -> %d\n", plain_create(&f, "x"));
	printf("寫法二 d  create -> %d\n", plain_create(&d, "x"));
	printf("d.ops->show 是 default_show？%s\n",
	       d.ops->show == default_show ? "是" : "否");
	d.ops->show(&d);
	return 0;
}
```

**用 `-Wall -Wextra` 編：程式對，但 gcc 警告「欄位被覆寫」**

```sh
gcc -Wall -Wextra -o defaults defaults.c
```

```text
defaults.c:56:19: warning: initialized field overwritten [-Woverride-init]
   56 |         .create = dir_create,                               /* 後寫的蓋掉前面的 */
      |                   ^~~~~~~~~~
defaults.c:56:19: note: (near initialization for ‘dir_ops.create’)
```

- 第 56 行是 `dir_ops` 裡的 `.create = dir_create`：同一個欄位初始化兩次，C99 規定後面的算數，但 gcc 的 `-Wextra` 會開 `-Woverride-init` 提醒你「是不是寫錯了」。只開 `-Wall` 不會有這個警告（實測）；`-Wno-override-init` 可以單獨關掉它。
- 這就是這個技巧的代價：它故意做一件「通常是筆誤」的事。用這招的程式要在 Makefile 關掉這個警告。

**執行：兩種寫法的結果一樣**

```sh
./defaults
```

```text
寫法一 f0 create -> -13
寫法二 f  create -> -13
  [dir create] d/x
寫法二 d  create -> 0
d.ops->show 是 default_show？是
  [default show] d
```

- 第 1、2 行：`f0` 的表全 NULL，由呼叫端回 `-13`（`-EACCES`）；`f` 的表用預設 `default_create`，由**預設函式**回 `-13`。結果一樣，差別是「誰決定」：寫法一是呼叫端（中間層），寫法二是表的主人。
- 第 3、4 行：`dir_ops` 的 `.create` 被 `dir_create` 覆寫了，`.show` 沒覆寫，第 5、6 行證明它還是 `default_show`——「後寫的贏、沒寫的留預設」。

**¶9**

> *"This will declare my_foo with a predefined default value for baz and a localized value for bar."*

這樣宣告出來的表，沒覆寫的欄位拿到預設值，覆寫的欄位拿到自己的值（上面的例子：`close` 是 `dev_default_close`、`open` 是 `null_open`）。代價很小：寫幾個預設函式、每張表加一個 `_DEFAULTS`。換來的是：每個欄位在**新增的那一刻**就能決定它的預設，而且之後每一張表都自動帶上。

**¶10**

> *"In those cases where the function pointer actually is NULL it is probably faster to test and branch"*

預設還能提升效率。指標**真的是** NULL 的時候，「比較＋跳躍」大概比間接呼叫快；但 NULL 通常是例外情況，替例外情況最佳化不是一般的做法。在常見的「不是 NULL」情況下，那個 NULL 檢查純粹浪費程式碼大小和執行時間。如果不支援 NULL，每個呼叫點都會更小、更簡單。（這一則後面的〈🔬 動手 ②〉有本機的組合語言對照。）

**🔬 動手 ②：呼叫端檢查 NULL，組合語言多了什麼**

`dispatch.c`（檔案：[`dispatch.c`](../small-project/lwn-w03-oo-patterns/examples/defaults/dispatch.c)）只放兩個呼叫函式，單獨編譯（`defaults.c` 裡的版本會被 gcc 內嵌掉，看不到）：

```c
/* LWN 導讀第 3 週：呼叫端檢查 NULL 與不檢查，編出來差什麼（只編譯、不連結） */
#include <errno.h>

struct node;

struct node_ops {
	int (*create)(struct node *n, const char *name);
};

struct node {
	const char *name;
	const struct node_ops *ops;
};

int call_checked(struct node *n, const char *name)
{
	if (!n->ops->create)
		return -EACCES;
	return n->ops->create(n, name);
}

int call_plain(struct node *n, const char *name)
{
	return n->ops->create(n, name);
}
```

```sh
# -fcf-protection=none 拿掉 endbr64，-fno-asynchronous-unwind-tables 拿掉 .cfi 指示，比較好讀
gcc -O2 -fno-asynchronous-unwind-tables -fcf-protection=none -S dispatch.c
```

```asm
call_checked:
	movq	8(%rdi), %rax
	movq	(%rax), %rax
	testq	%rax, %rax
	je	.L2
	jmp	*%rax
.L2:
	movl	$-13, %eax
	ret
	.size	call_checked, .-call_checked
	.p2align 4
	.globl	call_plain
	.type	call_plain, @function
call_plain:
	movq	8(%rdi), %rax
	jmp	*(%rax)
	.size	call_plain, .-call_plain
```

逐行說明：

- `movq 8(%rdi), %rax`：`%rdi` 是第一個參數 `n`；`ops` 在 `struct node` 的偏移 8（`name` 佔 0～7），所以讀出 `n->ops`。
- `call_checked` 的 `movq (%rax), %rax`：讀表的第 0 格 `create`；`testq %rax, %rax`＋`je .L2`：是 0（NULL）就跳到 `.L2` 回 `-13`；不是就 `jmp *%rax`——第 10 課[〈間接呼叫 `call *`〉](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#組合語言間接呼叫-call-)講過的尾呼叫，直接跳過去、讓 `create` 自己 `ret` 回原呼叫者。
- `call_plain` 只有兩行：讀 `n->ops`，然後 `jmp *(%rax)`（直接跳到表第 0 格裡的位址）。
- 差別：多了一次載入到暫存器、一個比較、一個條件跳躍，以及 `.L2` 那兩行。一次呼叫很少，但 kernel 裡這種呼叫端成千上萬，**每一個**都要付——這就是原文說的「為少數情況付成本」。

**¶11**

> *"any testing performed by the caller before calling a method can be seen as an instance of the "mid-layer mistake""*

一般來說，呼叫端在呼叫方法之前做的任何檢查，都可以看成「**中間層錯誤**」（mid-layer mistake，作者在[之前一篇](https://lwn.net/Articles/336262/)講過）的一例：中間層自己假設底層驅動會怎麼做，而不是讓驅動用最適合它的方式去做。這不一定很貴，但最好避免。話雖如此，kernel 確實很常允許操作表的指標是 NULL（通常是為了過渡），遇到這種表，呼叫點還是應該先檢查 NULL 再呼叫。

**有理由的例外：dentry**（¶12～¶15）

**¶12**

> *"The observant reader will have noticed a hole in the above logic denouncing the use NULL pointers for defaults."*

細心的讀者會發現上面「反對用 NULL 當預設」的論證有個漏洞：如果預設才是**常見情況**、而且效能是首要考量，上面的理由就不成立，用 NULL 指標可能說得過去。kernel 正好有一個這種例子可以看。

**¶13**

> *"A "dentry" represents a name in the filesystem, and so each "dentry" has a parent"*

VFS 把檔案系統的資訊快取在叫 dentry 的結構裡。一個 dentry 代表檔案系統裡的一個**名字**，所以每個 dentry 有一個父 dentry（包含它的目錄），並指向這個名字對應的 inode（檔案本身）。dentry 和 inode 分開，是因為一個檔案可以有好幾個名字（硬連結），所以一個 inode 可以有好幾個 dentry。`dentry_operations` 裡有 `d_compare`（比較兩個名字）和 `d_hash`（替名字算雜湊值，決定 dentry 放在雜湊表的哪一格）。大多數檔案系統不需要這種彈性：名字就是一串不解讀的 byte，所以預設的比較與雜湊才是常見情況；只有少數檔案系統定義了「不分大小寫」的版本。

**¶14**

> *"What we find though is that when such an optimization is warranted it is not by itself enough."*

查檔名是常見而且效能關鍵的操作，看起來正適合「檢查 NULL、是 NULL 就跑內嵌的預設」。但實際上，就算這種最佳化有道理，**光這樣還不夠**：呼叫 `d_compare()`、`d_hash()`（和其他幾個 dentry 操作）的地方根本不檢查 NULL，而是檢查 **dentry 自己的旗標** `DCACHE_OP_HASH`、`DCACHE_OP_COMPARE`（2.6.39 的 [`include/linux/dcache.h`](https://github.com/torvalds/linux/blob/v2.6.39/include/linux/dcache.h)）：旗標沒設就用預設，設了才去呼叫函式。dentry 的旗標欄位這時多半已經在快取裡，而 `dentry_operations` 那張表常常根本用不到——這樣就在熱路徑上省掉一次記憶體讀取。

**¶15**

> *"it is not actually used; instead, a different, more efficient, mechanism is used to indicate that the default method is requested"*

所以，唯一一個「用 NULL 函式指標表示預設」說得過去的情況，kernel 其實**沒有**這樣用，而是用另一個更有效率的機制（旗標）表示「請用預設」。

### 第 4 段：Members other than function pointers——表裡可以放資料嗎

**¶1**

> *"While most vtable-like structures in the kernel contain exclusively function pointers"*

kernel 裡大多數類似操作表的 `struct` 只有函式指標，但有不算少的一部分還有別的欄位。很多看起來是隨手加的；仔細看，有些是設計不良或程式碼腐爛（bit-rot，沒人清的舊東西）的結果，拿掉反而會讓程式碼更好。

**¶2**

> *"There is one exception to the "functions only" pattern that occurs repeatedly and provides real value"*

但有一個例外反覆出現、而且真的有用。它最完整的樣子在 `struct mdk_personality`（2.6.39 的 [`drivers/md/md.h`](https://github.com/torvalds/linux/blob/v2.6.39/drivers/md/md.h)），這張表提供某一種軟體 RAID 等級的操作。它除了函式指標，還有 `owner`、`name`、`list` 三個欄位：

- `owner`：提供這個實作的**模組**；
- 名字：一個簡單的識別。各張表的名字型別和欄位名不一樣（`version`、`family`、`drvname`、`level`），但概念上都是名字；`mdk_personality` 有兩個——一個字串，加上一個數字的 `level`。

**¶3**

> *"The underlying idea here is that for any particular implementation of an interface"*

- 串列：比較少見，但屬於同一套功能。`struct mdk_personality` 有一個 `struct list_head`，`struct ts_ops`（文字搜尋）也有；`struct file_system_type` 則是一個指向下一個 `file_system_type` 的簡單指標。

背後的想法是：一個介面的每一個實作（或說每一個「最終」類別的定義），都要**註冊**起來才找得到；找到之後，提供它的模組在使用期間不能被卸載。

**¶4**

> *"finding strong patterns there would be a difficult task"*

Linux 的註冊方式差不多跟介面一樣多，要從中找出一個強的共同模式很難。不過，操作表常常就是一個實作的主要「把手」，所以它常有一個 `owner` 指標，用來替提供它的模組增加引用計數。（第 1 週的 `struct linux_binfmt` 就是這樣：有串列、有 `module`。）

**¶5**

> *"should normally contain **only** function pointers"*

所以這個模式是：用來分派方法的函式指標 `struct`，通常**只**放函式指標；例外要有清楚的理由。常見而可以接受的例外是加一個模組指標，有時再加名字和串列指標，用來支援這個介面的註冊流程。**沒有串列指標的操作表大概是唯讀的，常常宣告成 `const`，可以放在唯讀記憶體**——有串列就不行，因為註冊時要改串列指標。這正是第 10 課[課後討論第 4 章](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)的 `const` 操作表。

### 第 5 段：Combining Methods for different objects——第一個參數不是物件的時候

**¶1**

> *"It turns out that there are few, some more interesting than others."*

最後一種常見的偏離「純操作表」的情況：函式的第一個參數**不一定是同一種物件**。純操作表裡，第一個參數永遠是「存著這張表指標的那個 `struct`」。為什麼要偏離？原因有幾個，有的比其他的有意思。

**¶2**

> *"There is nothing obviously wrong with this choice and it is unlikely to confuse developers."*

最簡單也最無聊的原因：那個物件出現在參數列的別的位置，沒什麼特別理由。`struct fb_ops`（framebuffer）的函式都拿 `struct fb_info`：18 個放在第一個參數、5 個放在最後一個。作者說這沒什麼錯，也不太會讓開發者搞混；只是對他這種做資料探勘（data mining）的人來說很煩，要先把這種無關的模式濾掉。

**¶3**

> *"so set_block() could easily be defined to take a struct rfkill and simply to follow the ->data link itself"*

一個小變形在 `struct rfkill_ops`（無線電開關）：三個函式裡兩個拿 `struct rfkill`，第三個 `set_block()` 卻拿 `void *data`。而那個 `data` 其實就是 `rfkill->data`，所以 `set_block()` 大可改成拿 `struct rfkill`、自己去拿 `->data`。作者認為這種寫法不直觀，會讓開發者和資料探勘的人都搞混，應該避免。

**¶4**

> *"These take an odd assortment of arguments with no obvious pattern."*

下一種變形在 `platform_suspend_ops`、`oprofile_operations`、`security_operations` 等幾張表：它們的參數五花八門、看不出規律。但它們其實是另一種操作表：它們的物件是**單例**（singleton）——整台機器只有一個在用的平台、一個效能分析器、一個安全策略。所以「物件」就是全域狀態的一部分，不必當參數傳進函式。

**¶5**

> *"Having filtered these two patterns out as not being very interesting"*

把上面兩種不太有意思的模式濾掉之後，剩下兩種能讓我們看到 kernel 怎麼使用物件。

**¶6**

> *"They don't all act on the same object simply because the functionality in question depends on a variety of objects."*

`quota_format_ops`（磁碟配額）和 `export_operations`（NFS 匯出）都作用在好幾種資料結構上。每一種情況裡，主要的物件（`struct super_block`、`struct dentry`）都**已經有自己的操作表**（`super_operations`、`dentry_operations`）；這兩張新表補上更多操作，而且各自是一個完整的功能單元（磁碟配額、NFS 匯出）。它們的函式不全作用在同一種物件上，只是因為這個功能本來就牽涉好幾種物件。

**¶7**

> *"the idea of bringing in a collection of functionality without using strict hierarchical inheritance is very close"*

物件導向裡最接近的說法大概是 [mixin](https://en.wikipedia.org/wiki/Mixin)（混入）。看你怎麼定義 mixin，不一定完全吻合；但「不透過嚴格的階層式繼承、直接帶進一整組功能」這個想法，跟 `quota_format_ops`、`export_operations` 做的事非常接近。

**¶8**

> *"it makes a lot of sense to divide them into separate vtable-like structures"*

找 mixin 要看另一個特徵：不是「一張表作用在很多種物件上」，而是「表裡的函式作用在**已經有自己操作表的物件**上」。當一種物件有很多相關的操作、而且分得出群組時，把它們拆成幾張獨立的表很合理。網路程式碼就是例子：`tcp_congestion_ops`（TCP 擁塞控制）和 `inet_connection_sock_af_ops` 主要都作用在 `struct sock` 上，而 `struct sock` 自己已經有一小組操作。

**¶9**

> *"is a pattern that is often found in the kernel and appears to be quite valuable"*

所以 mixin——一組套用在一個或多個物件上、但不是那些物件**主要**操作的操作——在 kernel 裡很常見，而且看起來對程式碼的模組化很有價值。

### 第 6 段：函式指標該放在哪一個物件上（沒有標題的那段）

這段原文沒有自己的小標題，是〈Combining Methods for different objects〉的後半；講的是第一個參數不一致的最後一種原因。

**¶1**

> *"The last pattern which explains non-uniform function targets is probably the most interesting"*

最後一種解釋「函式作用的對象不一致」的模式大概最有意思，尤其是拿來跟物件導向最直觀的用法對照時。例子很多：`ata_port_operations`、`tty_operations`、`nfs_rpc_ops`、`atmdev_ops`；作者挑檔案系統的例子講，特別是 `super_operations` 和 `inode_operations`（都在 [`include/linux/fs.h`](https://github.com/torvalds/linux/blob/v2.6.39/include/linux/fs.h)）。

**¶2**

> *"There is a strong hierarchy of objects in the implementation of a filesystem"*

檔案系統的實作裡，物件有很強的階層關係：一個檔案系統（`super_block`）有很多檔案（`struct inode`），每個檔案可以有好幾個名字或連結（`struct dentry`），每個檔案的資料可能放在頁快取裡（`struct address_space`），而頁快取由很多個別的頁（`struct page`）組成。這些全都屬於整個檔案系統。要從檔案載入某一頁時，檔案系統知道怎麼做，而且通常每個檔案的每一頁都用同一種方法；不一樣的地方，檔案系統也知道。所以**理論上**，每個物件的每個操作都可以放在 `struct super_block` 裡，因為它代表整個檔案系統，什麼情況該怎麼做它都知道。

**¶3**

> *"In practice that extreme is not really helpful."*

實際上，走到這個極端沒什麼幫助。一般檔案和目錄的儲存方式很像，但在重要的地方不同，用不同的操作表能把這些差異表達清楚。例如：小的符號連結可能直接存在 inode 裡，大的則像一般檔案內容那樣存；兩種情況各自有一個 `readlink()`，程式碼會好讀很多。

**¶4**

> *"The struct page in Linux does not have a vtable pointer at all"*

反過來的極端——每種物件都有自己的操作表——也不理想。`struct page` **完全沒有**操作表指標，部分原因是頁的數量非常多，要讓它越小越好。作用在頁上的操作放在 `address_space_operations`（上一層物件的表）裡。同樣地，`super_operations` 裡有一些作用在 inode 上的操作，`inode_operations` 裡有一些作用在 dentry 上的操作。（這一則後面的〈🔬 動手 ③〉有本機算的「一個物件多一個指標要多少記憶體」。）

**🔬 動手 ③：函式指標放在每個物件裡 vs 共用一張表**

`embed.c`（檔案：[`embed.c`](../small-project/lwn-w03-oo-patterns/examples/embed/embed.c)）比較兩種版面的大小：

```c
/* LWN 導讀第 3 週：函式指標直接放在物件裡 vs 共用一張操作表 */
#include <stdio.h>

struct obj;

struct obj_ops {
	int (*open)(struct obj *);
	int (*close)(struct obj *);
	int (*read)(struct obj *);
	int (*write)(struct obj *);
	int (*flush)(struct obj *);
	int (*poll)(struct obj *);
};

struct obj_embedded {            /* 六個函式指標直接放在每個物件裡 */
	long state;
	int (*open)(struct obj *);
	int (*close)(struct obj *);
	int (*read)(struct obj *);
	int (*write)(struct obj *);
	int (*flush)(struct obj *);
	int (*poll)(struct obj *);
};

struct obj_vtable {              /* 每個物件只放一個指向操作表的指標 */
	long state;
	const struct obj_ops *ops;
};

int main(void)
{
	const long n = 1000000;      /* 假設有一百萬個物件 */

	printf("sizeof(struct obj_ops)      = %zu\n", sizeof(struct obj_ops));
	printf("sizeof(struct obj_embedded) = %zu\n", sizeof(struct obj_embedded));
	printf("sizeof(struct obj_vtable)   = %zu\n", sizeof(struct obj_vtable));
	printf("%ld 個 embedded：%ld byte\n", n, n * (long)sizeof(struct obj_embedded));
	printf("%ld 個 vtable  ：%ld byte（＋一張表 %zu byte）\n",
	       n, n * (long)sizeof(struct obj_vtable), sizeof(struct obj_ops));
	return 0;
}
```

```sh
gcc -Wall -Wextra -o embed embed.c && ./embed
```

```text
sizeof(struct obj_ops)      = 48
sizeof(struct obj_embedded) = 56
sizeof(struct obj_vtable)   = 16
1000000 個 embedded：56000000 byte
1000000 個 vtable  ：16000000 byte（＋一張表 48 byte）
```

- 6 個函式指標 × 8 byte＝48；直接放在物件裡，每個物件 `8 + 48 = 56` byte；改放一個表指標，每個物件 `8 + 8 = 16` byte。
- 一百萬個物件差 40 MB，表本身只有一張 48 byte。`struct page` 一頁一個（16 GB 的機器約 400 萬個），所以它連「一個表指標」的 8 byte 都不放，把操作放到上一層的 `address_space_operations`（第 6 段）。

**¶5**

> *"In the case of struct page which avoids having a vtable pointer altogether the benefit is clear."*

顯然可以把操作掛在目標物件的「父」物件上——只要目標物件有指向父物件的參照（通常都有）。比較不清楚的是這樣做是不是**一定**有好處。`struct page` 因此完全不用帶操作表指標，好處很明顯；但 `struct inode` 自己已經有操作表指標，把它的一些操作（例如 `destroy_inode()`、`write_inode()`）放到 `super_block` 的表裡，好處就沒那麼清楚。

**¶6**

> *"the actual choice is in many cases little more than historical accident"*

既然一個函式指標可以放在好幾張表的其中一張，實際放在哪裡，很多時候**只是歷史的意外**。dentry 的操作會散進 `inode_operations`，大概是因為有些函式當初直接作用在 inode 上，後來 VFS 改版才需要改成作用在 dentry：在 2.1.78-pre1，`link()`、`readlink()`、`followlink()`（和幾個現在已經不存在的）從拿 `struct inode` 改成拿 `struct dentry`。這讓 `inode_operations` 裡出現作用在 dentry 上的操作成了自然的事，所以 2.3.48 加 `setattr`、`getattr` 時，也就順手放進 `inode_operations`，雖然它們主要作用在 dentry 上。

**¶7**

> *"Possibly we could simplify things by getting rid of dentry_operations altogether."*

作者提議：也許可以乾脆拿掉 `dentry_operations`，把它的操作移到 `inode_operations` 和 `super_operations`。dentry 沒有 `struct page` 那麼多，但數量也不少；拿掉 dentry 的 `d_op` 欄位，在 x86-64 上大約省下這個 `struct` 5% 的記憶體。

**¶8**

> *"Do these cases justify the 5% space cost? Arguably not."*

幾乎每個在用的檔案系統，同一時間都只有一張 dentry 操作表在作用。有些（例如 vfat）定義了兩張——分大小寫、不分大小寫——但每個 super_block 只用其中一張。所以這些操作可以移到 `super_operations`，或透過 super_block 的 `s_d_op` 拿到。例外有兩個：ceph 和 procfs 在檔案系統的不同部分用不同的 `d_revalidate()`，procfs 還用不同的 `d_release()`；但這些差別用「每個 super_block 一份」的操作也很容易處理。作者的結論：這些例外值得付出 5% 的空間嗎？**大概不值得**。

### 第 7 段：Directly embedded function pointers 與 Summary——直接放在物件裡

**〈Directly embedded function pointers〉**（¶1～¶4）

**¶1**

> *"This pattern can be seen in struct request_queue which has nine function pointers"*

回到開頭（第 2 段 ¶2）提過的另一種模式：函式指標**直接放在物件裡**，不另外放一張表。例子：`struct request_queue`（區塊裝置的請求佇列）有 9 個函式指標、`struct efi` 有 10 個、`struct sock` 有 6 個。

**¶2**

> *"The cost of embedded pointers is obviously space."*

直接放在物件裡的代價顯然是空間。用操作表的話，表只有一份、物件通常有很多個，所以需要好幾個函式指標時，操作表省空間。操作表的代價是多一次記憶體存取（快取常常能把這個成本降下來），而且比較沒彈性：如果每個物件需要的操作完全一樣，操作表很好；如果要**依每個物件量身訂做**，直接放在物件裡才有這個彈性。

**¶3**

> *"This is illustrated quite nicely by the comment with "zoom_video" in struct pcmcia_socket"*

`struct pcmcia_socket` 裡一段關於 `zoom_video` 的註解把這種彈性說得很清楚。註解大意是：zoom video 的行為跟晶片的關係太大，不值得放進那張 `_ops` 表——所以它的函式指標直接放在 socket 物件裡。

**¶4**

> *"embedded function pointers are used instead of a separate vtable."*

所以，物件數量不多、函式指標清單很短、或需要好幾個 mixin 的時候，就用直接放的函式指標，不另開操作表。

**〈Method Dispatch Summary〉**（¶5～¶9）

**¶5**

> *"If we combine all the pattern elements that we have found in Linux we find that:"*

把在 Linux 裡找到的模式全部合起來，作者寫了一段摘要（原文用引言框起來）：

**¶6**

> *"Method pointers that operate on a particular type of object are normally collected in a vtable"*

作用在某一種物件上的方法指標，通常收在一張跟這種物件相關的操作表裡。它們也可能出現在：

| 函式指標放在 | 什麼時候 |
|---|---|
| 物件自己的操作表（主流） | 這組操作作用在這種物件上 |
| mixin 操作表 | 一組相關功能，可以跟物件的基本型別分開選 |
| 「父」物件的操作表 | 避免數量非常多的物件帶一個操作表指標（`struct page`） |
| 物件本身 | 方法指標很少，或要依每個物件量身訂做 |

**¶7**

> *"These vtables rarely contain anything other than function pointers"*

這些操作表裡很少放函式指標以外的東西，不過註冊這種物件類別需要的欄位可以放。允許函式指標是 NULL 是處理預設的常見做法，但不一定是最理想的。

**¶8**

> *"even though it is not written in an object-oriented language, it certainly contains objects"*

所以，雖然 kernel 不是用物件導向語言寫的，它裡面確實有物件、有類別（以操作表的形式），甚至有 mixin；還有一些物件導向語言通常沒有的東西，例如把一個物件的方法**委派給「父」物件**。

**¶9**

> *"we will explore the various ways that data inheritance is achieved in the Linux kernel"*

作者希望大家理解這些模式、以及在它們之間選擇的理由之後，kernel 各處的用法會更一致，新人也更容易看出某段程式碼用的是哪一種模式。下一篇（part 2）講 kernel 達成資料繼承的各種方式，以及每一種的優缺點，看它們各自最適合用在哪裡。

### 句型拆解

從上面的關鍵句挑 3 句結構最難的，拆開來讀。讀法：先找**主幹**（主詞＋動詞），其他部分都是掛在主幹上的修飾。

**① 第 1 段 ¶2**

> *"Instead of looking to the language to provide guidance, a software engineer must look to established practice"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | Instead of looking to the language to provide guidance, | 句首的副詞片語：`instead of` ＋ 動名詞（V-ing），後面到逗號為止 | 與其指望語言給指引， |
| 2 | **a software engineer must look** | **主幹**：主詞＋助動詞＋動詞 | 軟體工程師必須去看 |
| 3 | to established practice | `look to` 的受詞（`look to X`＝指望 X、向 X 求助） | 已經確立的慣例 |

- 第 1 塊裡又有一個 `to provide guidance`：不定詞當目的，「（指望語言）來提供指引」。
- **帶走的句型**：`Instead of V-ing A, (someone) must V B.`（與其做 A，不如／必須做 B）。`look to` 在前後各出現一次，作者故意用同一個動詞對照：不是 look to 語言，而是 look to 慣例。

**② 第 3 段 ¶10**

> *"In those cases where the function pointer actually is NULL it is probably faster to test and branch"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | In those cases | 句首的介系詞片語（地點、情況） | 在那些情況下 |
| 2 | where the function pointer actually is NULL | 關係副詞子句，修飾 `cases`：`where` 帶出「哪種情況」 | 函式指標真的是 NULL 的（那些情況） |
| 3 | **it is probably faster** | **主幹**：`it` 是虛主詞，真正的主詞在後面 | 比較快的大概是 |
| 4 | to test and branch | 真主詞：不定詞片語 | 檢查然後跳躍 |

- 原文第 2、3 塊之間**沒有逗號**，所以讀的時候要自己找子句在哪裡結束：`where` 子句的動詞是 `is NULL`，它後面的 `it is` 才是主幹開始。
- **帶走的句型**：`In cases where X, it is faster to Y.`（在 X 的情況下，Y 比較快）。`it is + 形容詞 + to V` 是技術文件最常見的句型之一。

**③ 第 3 段 ¶15**

> *"it is not actually used; instead, a different, more efficient, mechanism is used to indicate that the default method is requested"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | **it is not actually used**; | 前半句的主幹（被動式 `is used`），`it` 指「用 NULL 函式指標表示預設」 | 實際上並沒有這樣用； |
| 2 | instead, | 連接副詞：分號後面接「取而代之的是」 | 反而是 |
| 3 | a different, more efficient, mechanism | 後半句的主詞：兩個形容詞疊在 `mechanism` 前面，`more efficient` 用逗號夾起來當補充 | 一個不同的、更有效率的機制 |
| 4 | **is used** | 後半句的動詞（又是被動式） | 被用來 |
| 5 | to indicate | 不定詞當目的 | 表示 |
| 6 | that the default method is requested | `indicate` 的受詞：`that` 子句（第三個被動式） | 要的是預設方法 |

- 一句裡三個被動式（`is used`、`is used`、`is requested`）：技術寫作常用被動，因為重點是「機制」，不是「誰」去用。
- **帶走的句型**：`X is not used; instead, Y is used to V.`（不用 X，改用 Y 來做 V）。分號＋`instead` 是寫 commit message 說明「改了什麼」的常用講法。


## 四、在本機實際看一次

> 2026-11-30 起，這一節的實驗都搬進〈分段導讀〉，標「🔬 動手」，讀一段做一段：
>
> - ① NULL 當預設 vs `_DEFAULTS` 巨集：[第 3 段 ¶8 後面](#第-3-段null-function-pointers表裡的-null-是什麼意思)
> - ② 呼叫端檢查 NULL，組合語言多了什麼：[第 3 段 ¶10 後面](#第-3-段null-function-pointers表裡的-null-是什麼意思)
> - ③ 函式指標放在每個物件裡 vs 共用一張表：[第 6 段 ¶4 後面](#第-6-段函式指標該放在哪一個物件上沒有標題的那段)

## 五、2011 年到現在改了什麼

2026-11-23 對照本機 `linux-hwe-7.0-headers-7.0.0-43` 的 `include/`（Ubuntu 的標頭檔套件，只有標頭、沒有 `.c`，所以只能查定義、查不到呼叫端）：

| 原文（2.6.39） | 本機 7.0 標頭檔 | 影響 |
|---|---|---|
| 全部原始碼約 30 個 `*_operations`、100 多個 `*_ops` | 光是 `include/` 裡，行首就有 50 個 `struct …_operations {`、544 個 `struct …_ops {` 的定義（`grep -rhE "^struct [a-z0-9_]+_ops[[:space:]]*\{"` 數的） | 操作表只多不少，這篇的準則更有用 |
| `file_operations` 的 `ioctl()` 正在換成 `unlocked_ioctl()` | `fs.h` 只剩 `unlocked_ioctl`、`compat_ioctl`，舊的 `ioctl` 早就沒了 | 第 3 段原因 ③ 的過渡已經走完 |
| `read()`／`write()` 與 `aio_read()`／`aio_write()` 兩套 | `aio_read` 沒了，換成 `read_iter`／`write_iter`；`read` 還在（`fs.h` 第 1930、1932 行） | 原因 ④「一直留著兩套」到今天還是成立，只是新的那套換了名字 |
| `DCACHE_OP_HASH`、`DCACHE_OP_COMPARE` 旗標 | 還在（`dcache.h` 第 181、182 行，改成 `enum` 的 `BIT(0)`、`BIT(1)`） | 第 3 段的例外沿用至今 |
| 提議拿掉 dentry 的 `d_op` | `struct dentry` 仍有 `const struct dentry_operations *d_op`（`dcache.h` 第 108 行）；super_block 另有 `__s_d_op`「dentry 預設的 d_op」和 `set_default_d_op()` | 提議沒被採納，但「從 super_block 拿預設」那一半成了真 |
| `seq_operations` 四個函式、`file_lock_operations` 兩個函式 | 一模一樣（`seq_file.h`、`filelock.h`） | 第 2 段的例子還能直接對照 |
| 「第一個參數是物件」 | `inode_operations` 的 `create` 現在第一個參數是 `struct mnt_idmap *`（掛載點的 ID 對應，2023 年前後為了容器加的） | 第 5 段的規則有新的例外：一個橫跨所有操作的「情境」參數被放在最前面 |

**教訓**：準則還在、例子換了名字。讀舊 LWN 時，用 `grep` 對照現在的標頭檔，很快就知道哪些還成立。

## 六、術語表

| 英文 | 中文說明 |
|---|---|
| vtable / operations structure | 操作表：放函式指標的 `struct`，同一類物件共用一張 |
| method dispatch | 方法分派：透過表裡的指標決定實際呼叫哪個函式 |
| designated initializer | 指定初始化：`.欄位 = 值`；同一個欄位寫兩次，後面的算數 |
| default / fallback | 預設行為：表裡那格沒有特別實作時要做的事 |
| mid-layer mistake | 中間層錯誤：上層替下層做本該由下層決定的事（例如「沒有就回錯」） |
| hot path（熱路徑） | 執行非常頻繁、多一條指令都在意的程式路徑（例如路徑查詢） |
| registration（註冊） | 把一個實作交給 kernel 記住，之後找得到（`owner`、名字、`list_head`） |
| singleton（單例） | 整個系統只有一個的物件 |
| mixin | 掛在別的物件上的一組附加功能 |
| bit-rot | 程式碼沒人維護、慢慢跟現實脫節 |

## 七、社群觀察

- **作者是誰**：Neil Brown 長年維護 md（軟體 RAID）與 kernel 的 NFS 伺服器，所以第 4 段拿 RAID 的 `mdk_personality` 當範本、mixin 拿 NFS 匯出當例子——寫自己最熟的子系統。這是 LWN 的**客座文章**（guest article），不是編輯寫的。
- **讀者的留言進了正文**：`_DEFAULTS` 巨集的技巧來自讀者 wahern 在 LWN 的一則留言，作者寫進這篇並註明出處。LWN 留言區常有這種品質的內容。
- **這是「整理慣例」的文章**，不是規格：作者自己說很多放法是歷史的意外，也承認 NULL 檢查實際上到處都是。kernel 沒有一份「物件導向規範」，只有慣例；讀懂慣例，review 別人的 patch 時才知道「這裡為什麼要你改成 `const`」「為什麼不要傳 `void *`」。
- **系列文**：這篇屬於 LWN 的「Linux kernel design patterns」系列（[系列首篇](https://lwn.net/Articles/336224/)，2009），part 2 講資料繼承。

## 八、讀完要能回答的問題

> 在對話裡回答，Claude 批改；不排間隔複習。

1. （預測）承第 3 段〈🔬 ①〉的 `defaults.c`：如果把 `dir_ops` 改成下面這樣（`.create = dir_create` 寫在巨集**前面**），`plain_create(&d, "x")` 會印什麼、回傳幾？`-Wall -Wextra` 還會不會有 `-Woverride-init` 警告？
   ```c
   static const struct node_ops dir_ops = {
   	.create = dir_create,
   	NODE_OPS_DEFAULTS,
   };
   ```
   > **參考答案**【[第三節第 3 段](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#第-3-段null-function-pointers表裡的-null-是什麼意思)、[第三節第 3 段〈🔬 動手 ①〉](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#第-3-段null-function-pointers表裡的-null-是什麼意思)】
   > 核心關鍵：
   > 1. 什麼都不印，回傳 `-13`：巨集裡的 `.create = default_create` 寫在後面，蓋掉了 `dir_create`。
   > 2. 還是有警告（同一個欄位初始化兩次，不管順序）。
   >
   > 詳細說明：「後寫的贏」看的是初始化串列裡的順序，所以 kernel 用這招時巨集一定放在最前面。這也是為什麼 gcc 要警告：順序寫反時程式照樣編得過，只是行為默默變成預設。
2. （⑤ 收窄的為什麼）dentry 的 `d_hash`／`d_compare` 大多數檔案系統都用預設。kernel 用 `DCACHE_OP_HASH` 旗標決定要不要呼叫，比「檢查 `d_op->d_hash` 是不是 NULL」省下的是哪一件事？寫一句。
   > **參考答案**【[第三節第 3 段〈有理由的例外〉](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#第-3-段null-function-pointers表裡的-null-是什麼意思)】
   > 核心關鍵：
   > 1. 省下一次記憶體讀取：旗標就在 dentry 自己身上，檢查 NULL 卻得先順著 `d_op` 去讀操作表那一格。
   >
   > 詳細說明：對照第 3 段〈🔬 ②〉的組合語言，檢查 NULL 要先 `movq 8(%rdi)` 讀出表指標、再 `movq (%rax)` 讀表的那一格才能 `testq`；旗標是 dentry 裡一個整數的一個位元，dentry 本來就要讀，所以不必多碰另一塊記憶體。路徑查詢是熱路徑，每次都省這一次就值得。
3. （情境）你要替一個新子系統設計操作表，打算放 `owner`、`name`、`list_head` 和五個函式指標，還想加一個「這種裝置的最大傳輸量」`int max_xfer`。照這篇的準則，哪一個欄位不該放進表裡？這張表能不能宣告成 `const`？
   > **參考答案**【[第三節第 4 段](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#第-4-段members-other-than-function-pointers表裡可以放資料嗎)】
   > 核心關鍵：
   > 1. `max_xfer` 不該放：表只放函式指標，例外只有註冊用的 `owner`、名字、串列。
   > 2. 不能宣告 `const`：有 `list_head`，註冊時要改它的指標。
   >
   > 詳細說明：`max_xfer` 是每個裝置的資料，應該放在物件（裝置的 `struct`）裡，或做成一個函式讓表回答。`owner`、`name` 本身不必改，所以要 `const` 的話，可以把串列拆到另一個註冊用的 `struct`——這是設計上的取捨，原文沒有規定。

## 九、commit message 精讀

這週讀原文第 3 段 ¶2 提到的那一則：替 `struct regulator_ops` 加 `set_voltage_time_sel()` 的 commit。它正好示範原文講的「**漸進開發**：操作表加一格，呼叫端先檢查 NULL」。

> commit：[`77af1b2641faf45788a0d480db94082ebee931dc`](https://github.com/torvalds/linux/commit/77af1b2641faf45788a0d480db94082ebee931dc)（作者 Linus Walleij；改了 [`drivers/regulator/core.c`](https://github.com/torvalds/linux/blob/77af1b2641faf45788a0d480db94082ebee931dc/drivers/regulator/core.c) +25、[`include/linux/regulator/driver.h`](https://github.com/torvalds/linux/blob/77af1b2641faf45788a0d480db94082ebee931dc/include/linux/regulator/driver.h) +9 −2）。
> regulator（穩壓器）是板子上供電給晶片的元件，驅動程式可以叫它換電壓；selector（選擇子）是「電壓表的第幾格」，很多穩壓器只能從一張固定的電壓表裡挑一格。

### 1. 完整的 commit message

```text
regulator: add set_voltage_time_sel infrastructure

This makes it possible to set the stabilization time for voltage
regulators in the same manner as enable_time(). The interface only
supports regulators that implements fixed selectors.

Cc: Bengt Jonsson
Signed-off-by: Linus Walleij
Acked-by: Mark Brown
Signed-off-by: Liam Girdwood
```

（GitHub 網頁把內文顯示成一段，原本在哪裡換行看不出來，這裡照 kernel 慣例每行約 72 字重排；trailer 原本後面都有 email，這裡拿掉。）

### 2. 格式：三個部分

| 部分 | 這則的內容 | 規則 |
|---|---|---|
| **標題** | `regulator: add set_voltage_time_sel infrastructure` | `子系統: ` 開頭（這裡是 `regulator`），後面用**祈使句、動詞原形**（`add`，不是 `added`、`adds`），句尾不加句號 |
| **內文** | 兩句：做了什麼、限制是什麼 | 跟標題之間空一行；講「這個改動做了什麼、為什麼要做」，不重述程式碼 |
| **trailer** | `Cc:`、`Signed-off-by:`、`Acked-by:` | 每行一個；誰經手、誰同意。順序就是 patch 一路經過的人 |

trailer 的意思：

- `Cc: Bengt Jonsson`：寄 patch 時副本給他（相關的人，可能是要用到這個介面的驅動作者）；不代表他同意。
- `Signed-off-by: Linus Walleij`：作者聲明「這是我寫的、我有權用 GPL 送出」（DCO，Developer Certificate of Origin，開發者原創聲明）。
- `Acked-by: Mark Brown`：他看過、同意這個改動（當時 regulator 子系統的維護者之一）。
- `Signed-off-by: Liam Girdwood`：第二個 Signed-off-by 是**把它收進自己的樹**的維護者（他也是 commit 的 committer）。

### 3. 逐句讀

**標題** `regulator: add set_voltage_time_sel infrastructure`

- 「regulator 子系統：加上 `set_voltage_time_sel` 的基礎設施」。`infrastructure` 在這裡是「讓別人能用的框架」：這個 commit 只加介面和呼叫端，還沒有任何驅動實作它——原文 ¶2 說的「後來的 commit `42ab616afe8844` 才替一個裝置實作」。

**第 1 句** *This makes it possible to set the stabilization time for voltage regulators in the same manner as enable_time().*

| 塊 | 是什麼 | 中文 |
|---|---|---|
| **This makes it possible** | 主幹：`make it possible to V`，`it` 是虛受詞，真正的受詞是後面的 `to set …` | 這讓……變得可能 |
| to set the stabilization time | 真受詞：不定詞片語 | 設定穩定時間 |
| for voltage regulators | 介系詞片語，修飾 `time` | 穩壓器的 |
| in the same manner as enable_time() | 方式：`in the same manner as X`＝用跟 X 一樣的方式 | 跟 `enable_time()` 一樣的做法 |

整句：「這讓穩壓器（換電壓後）的穩定時間，可以用跟 `enable_time()` 一樣的方式設定。」`This makes it possible to …` 是 commit message 開頭的標準句型，值得背起來。

**第 2 句** *The interface only supports regulators that implements fixed selectors.*

- 「這個介面只支援用固定選擇子的穩壓器。」`that implements fixed selectors` 是關係子句，修飾 `regulators`。
- **原文有文法錯誤**：`regulators` 是複數，應該是 `that implement`。kernel 社群很多人英文不是母語，這種小錯很常見，也照樣被收進去——維護者在乎的是意思清不清楚。所以你以後寫 commit message 不必怕英文不完美。

### 4. 對照程式碼：漸進開發的樣子

[`include/linux/regulator/driver.h`](https://github.com/torvalds/linux/blob/77af1b2641faf45788a0d480db94082ebee931dc/include/linux/regulator/driver.h)：在 `struct regulator_ops` 加一格（縮排照 kernel 風格重排；GPL）

```c
	/* Time taken to enable or set voltage on the regulator */
	int (*enable_time) (struct regulator_dev *);
	int (*set_voltage_time_sel) (struct regulator_dev *,
				     unsigned int old_selector,
				     unsigned int new_selector);
```

[`drivers/regulator/core.c`](https://github.com/torvalds/linux/blob/77af1b2641faf45788a0d480db94082ebee931dc/drivers/regulator/core.c)：呼叫端**先檢查 NULL**，有實作才呼叫

```c
	/*
	 * If we can't obtain the old selector there is not enough
	 * info to call set_voltage_time_sel().
	 */
	if (rdev->desc->ops->set_voltage_time_sel &&
	    rdev->desc->ops->get_voltage_sel) {
		unsigned int old_selector = 0;

		ret = rdev->desc->ops->get_voltage_sel(rdev);
		if (ret < 0)
			return ret;
		old_selector = ret;
		delay = rdev->desc->ops->set_voltage_time_sel(rdev,
					old_selector, selector);
	}
```

- 既有的驅動都沒填這一格，指定初始化讓它自動是 NULL，所以 `if` 不成立、`delay` 維持 0，行為跟以前一樣——這就是原文 ¶1 說的「先寫呼叫端、之後再慢慢補實作」。
- 程式碼裡的註解：*If we can't obtain the old selector there is not enough info to call set_voltage_time_sel().*（拿不到舊的選擇子，就沒有足夠的資訊呼叫 `set_voltage_time_sel()`）——`there is not enough info to V` 也是常用句型。
- 同一個 commit 在 [`driver.h`](https://github.com/torvalds/linux/blob/77af1b2641faf45788a0d480db94082ebee931dc/include/linux/regulator/driver.h) 的註解裡順手把拼錯的 `stabalise` 改成 `stabilise`：拼字修正常常夾帶在相關的 commit 裡。

### 5. 生字

| 字 | 這裡的意思 |
|---|---|
| infrastructure | 基礎設施、讓別人能用的框架 |
| stabilization（英式 stabilisation） | 穩定（換電壓後等電壓穩下來） |
| in the same manner as | 用跟……一樣的方式 |
| selector | 選擇子（電壓表的第幾格） |
| implement | 實作 |
| obtain | 取得 |

還有不認得的字，寫進 [`small-project/lwn-w03-oo-patterns/README.md`〈生字〉](../small-project/lwn-w03-oo-patterns/README.md#生字)。
