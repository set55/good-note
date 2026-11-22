# LWN 導讀第 3 週：Object-oriented design patterns in the kernel, part 1 —— kernel 用 C 寫物件導向：操作表該放什麼、放哪裡、NULL 函式指標好不好？

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜平行軌道 D（社群閱讀）・第 3 週
> 日期：2026-11-23
> 原文：Neil Brown，[Object-oriented design patterns in the kernel, part 1](https://lwn.net/Articles/444910/)，LWN.net，2011-06-01（免費公開）。下一篇（part 2）講「資料的繼承」，也就是第 11 課要教的 `container_of`
> 情境：第 10 課[第七節〈操作表：裝滿函式指標的 `struct`〉](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#操作表裝滿函式指標的-struct)剛教完；這篇是 kernel 老手整理「操作表在 kernel 裡實際怎麼用、哪些用法好、哪些不好」
> 適用範圍：原文以 Linux 2.6.39 為準；跟本機 7.0 標頭檔不同的地方整理在[第五節](#五2011-年到現在改了什麼)。本機實驗是 Ubuntu 24.04、gcc 13.3
> 對應檔案：範例在 [`small-project/lwn-w03-oo-patterns/`](../small-project/lwn-w03-oo-patterns/README.md)，會進 git

**一句話結論：kernel 的「類別」就是一張 `const` 的操作表（vtable），物件裡只放一個指向它的指標；表裡只放函式指標，預設行為最好明寫成函式，而不是留 NULL 讓每個呼叫端去檢查。**

> 這篇是**導讀**，不是原文的翻譯：每一段在講什麼用我的話摘要，細節請讀原文。導讀的問題（[第八節](#八讀完要能回答的問題)）在對話裡回答，不排間隔複習。

## 目錄

- [一、為什麼選這篇](#一為什麼選這篇)
- [二、讀之前要知道的](#二讀之前要知道的)
- [三、分段導讀](#三分段導讀)
- [四、在本機實際看一次](#四在本機實際看一次)
- [五、2011 年到現在改了什麼](#五2011-年到現在改了什麼)
- [六、術語表](#六術語表)
- [七、社群觀察](#七社群觀察)
- [八、讀完要能回答的問題](#八讀完要能回答的問題)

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

原文分兩大塊：開頭的引言，加上「Method Dispatch」底下的五個小標題；「函式指標該放哪」那段沒有自己的標題，夾在第 4、5 個小標題之間。下面照順序分成 7 段。

**這篇不畫總覽流程圖**：原文是設計準則的整理（哪種寫法好、為什麼），不是帶著讀一條程式碼路徑，也沒有先後順序或狀態轉換，用第五節的表與第 7 段的摘要表比較清楚。

### 第 1 段：引言——kernel 的物件導向長什麼樣

- kernel 是 C 寫的，語言幾乎不幫忙，但物件導向的手法到處都是。這系列要把「已經在用的慣例」整理出來。
- 分派方法有兩種：**函式指標直接放在每個物件裡**（有，但不是主流），或**物件只放一個指標，指向一張大家共用的操作表**（主流，省記憶體）。
- 2.6.39 有大約 30 個 `*_operations`、100 多個 `*_ops`，還有一些名字不一樣的（例如 RAID 的 `struct mdk_personality`）。

### 第 2 段：Method Dispatch——最單純的操作表

- 最單純的操作表：**只有函式指標**，每個函式的**第一個參數是物件的指標**，物件裡有一個指向這張表的指標。
- 例子：`file_lock_operations`（兩個函式，參數是 `struct file_lock *`）、`seq_operations`（四個函式，參數是 `struct seq_file *`）。命名慣例是「物件名（可縮寫）＋`_operations`」。
- 對照第 10 課：`devread.c` 的 `struct dev_ops` 就是這個樣子。

### 第 3 段：NULL function pointers——表裡的 NULL 是什麼意思

**這是全篇最重要的一段。** 先列表裡出現 NULL 的四種原因：

| 原因 | 例子 |
|---|---|
| ① 慢慢加功能：表新增一格，舊的驅動還沒填，呼叫端先檢查 NULL 用預設 | `regulator_ops` 新增 `set_voltage_time_sel()`，之後的 commit 才替一個裝置實作 |
| ② 對這種物件沒有意義 | `inode_operations` 的 `create()` 只對目錄有意義；`vfs_create()` 看到 NULL 就回 `-EACCES` |
| ③ 介面換代的過渡期 | `file_operations` 的 `ioctl()` 換成 `unlocked_ioctl()`（2.6.11 加新的，2.6.36 拿掉舊的） |
| ④ 一直留著兩套 | `read()`／`write()` 與 `aio_read()`／`aio_write()`：`aio_read()` 可以透過 `do_sync_read()` 代替 `read()`，但 procfs、sysfs 還在用 `read()` |

作者的分析與主張：

- **幾乎每一種 NULL 都是在表達「用預設」**：`create()` 的預設是回錯誤、`unlocked_ioctl()` 的預設是拿 BKL 再呼叫舊的 `ioctl()`、`read()` 的預設是 `do_sync_read()`。
- **主張：把預設明寫成函式，不要用 NULL**。寫法是讀者 wahern 留言提供的 C99 技巧：指定初始化可以對同一個欄位寫兩次，**後寫的贏**。做一個 `FOO_DEFAULTS` 巨集把每格填成預設，每張表先展開它、再覆寫自己要改的欄位（第四節 ① 實際跑一次）。
- **NULL 檢查的成本**：指標真的是 NULL 時，「比較＋跳躍」比間接呼叫快；但 NULL 通常是少數情況，為少數情況最佳化不是常規做法。指標不是 NULL 時，檢查就是白花的程式碼大小與時間（第四節 ② 看組合語言差多少）。
- **「中間層錯誤」（mid-layer mistake）**：呼叫端先檢查 NULL、自己決定沒有就怎樣，等於上層替驅動做決定。作者認為最好避免，但承認不一定很貴。
- **現實**：可以是 NULL 的操作表欄位很常見（多半為了過渡），所以呼叫端還是得檢查。
- **有理由的例外**：dentry 快取。`dentry_operations` 的 `d_hash`、`d_compare` 大多數檔案系統都用預設（名字就是一串 byte），而且查路徑是熱路徑。kernel 不檢查 NULL，而是在 dentry 自己的旗標放 `DCACHE_OP_HASH`、`DCACHE_OP_COMPARE`：旗標沒設就直接用預設，**連操作表都不用去讀**——省一次記憶體存取。

### 第 4 段：Members other than function pointers——表裡可以放資料嗎

- 少數操作表裡有函式指標以外的欄位，有些是隨手加的或是沒人清的舊東西（bit-rot），作者認為應該拿掉。
- **可以接受的例外：註冊用的欄位**。範本是 RAID 的 `struct mdk_personality`：
  - `owner`：實作它的模組，模組使用中就不能卸載；
  - 名字（字串、編號或都有）；
  - `list_head`：把所有實作串起來，讓 kernel 找得到。
- 其他例子：`struct ts_ops` 有 `list_head`、`struct file_system_type` 有指向下一個的指標。第 1 週的 `struct linux_binfmt` 也是這一類（有 `lh` 串列、`module`）。
- **規則**：操作表通常只放函式指標；例外要有清楚的理由，可接受的是 `owner`、名字、（可選的）串列。**沒有串列的表通常是唯讀的，可以宣告 `const`**——有串列就不行，因為註冊時要改串列指標。這正是第 10 課[課後討論第 4 章](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)的 `const` 操作表。

### 第 5 段：Combining Methods for different objects——第一個參數不是物件的時候

第一個參數不是這張表的物件，有四種原因：

| 原因 | 例子 | 作者的評價 |
|---|---|---|
| 位置隨意 | `fb_ops` 的函式都拿 `struct fb_info`，18 個放第一個、5 個放最後 | 無害，但做統計分析時很煩 |
| 不透明資料 | `rfkill_ops` 的 `set_block()` 拿 `void *data`（其實就是 `rfkill->data`） | **應該避免**：傳 `struct rfkill *` 再自己去拿就好 |
| 單例（singleton） | `platform_suspend_ops`、`security_operations`：整台機器只有一個平台、一個安全策略 | 沒問題：物件就是全域狀態，不必當參數傳 |
| mixin | `quota_format_ops`（磁碟配額）、`export_operations`（NFS 匯出）作用在 `super_block`、`dentry` 這些已經有自己操作表的物件上 | **有價值**：把一個完整功能打包，模組化 |

### 第 6 段：函式指標該放在哪一個物件上（沒有標題的那段）

- 很多時候放哪裡「只是歷史的意外」。
- `struct page` 數量極多，為了小，**沒有**操作表指標；它的操作放在上一層 `address_space_operations`（第四節 ③ 算算看省多少）。
- `inode_operations` 裡有一些其實是作用在 dentry 的（`link()`、`readlink()` 在 2.1.78-pre1 從拿 inode 改成拿 dentry，之後 `setattr`、`getattr` 也加在這裡）。
- 作者提議：`dentry_operations` 可以拿掉，改從 super_block 拿（只有 ceph、procfs 同一個檔案系統用不只一種）；拿掉 `d_op` 欄位在 x86-64 約省 dentry 大小的 5%，但他自己也說「大概不值得」。

### 第 7 段：Directly embedded function pointers 與 Summary——直接放在物件裡

- 例子：`struct request_queue`（9 個函式指標）、`struct efi`（10 個）、`struct sock`（6 個）。
- 代價比較：直接放在物件裡，每個物件都帶一份，**佔空間**；共用一張表多一次記憶體讀取（快取常常能蓋掉）。直接放的好處是**每個物件可以不一樣**。
- **規則**：物件很少、指標很少、或需要好幾個 mixin 時才直接放。

作者最後的摘要整理成表：

| 函式指標放在 | 什麼時候 |
|---|---|
| 物件自己的操作表（主流） | 這組操作只作用在這種物件上 |
| mixin 操作表 | 一組相關功能，可以跟物件本身的型別分開選 |
| 上一層物件的操作表 | 物件數量多到不想放一個指標（`struct page`） |
| 物件本身 | 指標很少，或每個物件要不一樣 |

另外兩點：操作表裡很少放函式指標以外的東西（註冊欄位可以）；NULL 函式指標很常見，但不一定是表達預設最好的方法。

## 四、在本機實際看一次

### ① NULL 當預設 vs `_DEFAULTS` 巨集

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

### ② 呼叫端檢查 NULL，組合語言多了什麼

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

### ③ 函式指標放在每個物件裡 vs 共用一張表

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

1. （預測）承第四節 ① 的 `defaults.c`：如果把 `dir_ops` 改成下面這樣（`.create = dir_create` 寫在巨集**前面**），`plain_create(&d, "x")` 會印什麼、回傳幾？`-Wall -Wextra` 還會不會有 `-Woverride-init` 警告？
   ```c
   static const struct node_ops dir_ops = {
   	.create = dir_create,
   	NODE_OPS_DEFAULTS,
   };
   ```
   > **參考答案**【[第三節第 3 段](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#第-3-段null-function-pointers表裡的-null-是什麼意思)、[第四節 ①](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#①-null-當預設-vs-_defaults-巨集)】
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
   > 詳細說明：對照第四節 ② 的組合語言，檢查 NULL 要先 `movq 8(%rdi)` 讀出表指標、再 `movq (%rax)` 讀表的那一格才能 `testq`；旗標是 dentry 裡一個整數的一個位元，dentry 本來就要讀，所以不必多碰另一塊記憶體。路徑查詢是熱路徑，每次都省這一次就值得。
3. （情境）你要替一個新子系統設計操作表，打算放 `owner`、`name`、`list_head` 和五個函式指標，還想加一個「這種裝置的最大傳輸量」`int max_xfer`。照這篇的準則，哪一個欄位不該放進表裡？這張表能不能宣告成 `const`？
   > **參考答案**【[第三節第 4 段](../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html#第-4-段members-other-than-function-pointers表裡可以放資料嗎)】
   > 核心關鍵：
   > 1. `max_xfer` 不該放：表只放函式指標，例外只有註冊用的 `owner`、名字、串列。
   > 2. 不能宣告 `const`：有 `list_head`，註冊時要改它的指標。
   >
   > 詳細說明：`max_xfer` 是每個裝置的資料，應該放在物件（裝置的 `struct`）裡，或做成一個函式讓表回答。`owner`、`name` 本身不必改，所以要 `const` 的話，可以把串列拆到另一個註冊用的 `struct`——這是設計上的取捨，原文沒有規定。
