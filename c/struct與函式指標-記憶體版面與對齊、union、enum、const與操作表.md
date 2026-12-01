# `struct` 在記憶體裡長怎樣、函式指標能做什麼？—— 對齊與 padding、組語怎麼存取欄位、`union`、`enum`、`const`／`volatile` 與操作表

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 10 課
> 日期：2026-11-14
> 情境：第 ① 站「C 補完」（第 9～12 課）的第二課。教材 CS:APP 3.8～3.9（陣列、`struct`、`union`、對齊）、K&R 第 5 章（指標，含函式指標）、第 6 章（結構）。kernel 的資料幾乎都是 `struct`（`task_struct`、`inode`、`file`），驅動程式的介面是一張函式指標表（`file_operations`）；這一課把兩者在記憶體裡的樣子拆開來看。
> 對應檔案：範例原始碼在 [`small-project/s1-10-struct-fnptr/examples/`](../small-project/s1-10-struct-fnptr/examples/)（進 git）；`struct file_operations`、`READ_ONCE()`、`offsetof`、`jiffies` 引自本機 `/usr/src/linux-hwe-7.0-headers-7.0.0-43/include/`（kernel 標頭檔，系統檔案，不進 git）。
> 適用範圍：Ubuntu 24.04、x86-64、gcc 13.3（預設 `-std=gnu17`）；對齊數字是 x86-64 System V ABI 的規定，別的架構可能不同。

**一句話結論：`struct` 的欄位照宣告順序放，每個欄位要放在自己大小的倍數位址上，放不上就補空白（padding），整個 `struct` 的大小也補到最大對齊的倍數——所以欄位由大排到小最省空間；編譯器存取欄位就是「基底位址＋固定偏移」，`p->y` 編成 `4(%rdi)`。`union` 讓所有成員從同一個位址開始，是「同一段 byte 換個型別讀」。`const` 只是編譯時的檢查，讀法是「`const` 修飾它左邊的東西」；`volatile` 叫編譯器每次都真的去讀寫記憶體，但不保證多核心之間的順序，所以 kernel 不鼓勵直接用。函式指標存的是函式的位址，一個裝滿函式指標的 `struct` 就是「操作表」，kernel 靠它讓同一段程式碼操作不同的裝置。**

---

## 目錄

- [一、本課在做什麼：kernel 的資料幾乎都是 `struct`](#一本課在做什麼kernel-的資料幾乎都是-struct)
- [二、`struct`：欄位照順序放，中間補 padding](#二struct欄位照順序放中間補-padding)
- [三、組合語言怎麼存取 `struct` 的欄位](#三組合語言怎麼存取-struct-的欄位)
- [四、`union`：同一段 byte，幾種讀法](#四union同一段-byte幾種讀法)
- [五、`enum` 與 `typedef`](#五enum-與-typedef)
- [六、`const` 與 `volatile`](#六const-與-volatile)
- [七、函式指標與操作表](#七函式指標與操作表)
- [八、本課用到的工具、選項與完整清單](#八本課用到的工具選項與完整清單)
- [九、動手作業](#九動手作業)
- [十、課後討論](#十課後討論)
- [自我測驗](#自我測驗)

---

## 一、本課在做什麼：kernel 的資料幾乎都是 `struct`

到第 9 課為止，我們處理的資料都是「一個值」：一個 `int`、一個 `char` 陣列、一個 `float`。真實的程式要描述的東西有好幾個屬性，例如一個行程有 PID、狀態、開啟的檔案、記憶體對映……kernel 把它們包成一個 `struct task_struct`，一個開啟的檔案是 `struct file`，一個網路封包是 `struct sk_buff`。

這一課回答四個問題：

1. **`struct` 在記憶體裡長怎樣？** 欄位之間為什麼有空白、`sizeof` 為什麼比欄位加總大（第二節）。
2. **編譯器怎麼找到一個欄位？** 組合語言裡的 `4(%rdi)`、`8(%rdi,%rax,4)` 是什麼（第三節）。
3. **同一段 byte 能不能用不同型別讀？** `union`（第四節）；附帶 `enum`、`typedef`（第五節）。
4. **怎麼讓一段程式碼呼叫「事先不知道是哪一個」的函式？** 函式指標與操作表（第七節）——這是 kernel 驅動程式介面的形狀。

中間的第六節講兩個型別修飾詞（type qualifier）：`const`（不能透過這個名字寫）和 `volatile`（每次都要真的讀寫記憶體）。

主線位置：[第 2 課](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md)講了「一個整數在記憶體裡是幾個 byte」，[第 3 課](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md)講了「同型別的一排格子」（陣列），這一課講「不同型別的一組格子」（`struct`）。下一課的鏈結串列與 `container_of` 完全建立在本課的 `offsetof` 上。

---

## 二、`struct`：欄位照順序放，中間補 padding

### 文法

```c
struct point {		/* struct <標籤> { 欄位宣告…… }; */
	int x;
	int y;
};

struct point a = { 1, 2 };		/* 照順序給初值 */
struct point b = { .y = 2, .x = 1 };	/* 指定欄位名（designated initializer，C99），順序隨意，沒寫的補 0 */
struct point *p = &a;

a.x = 10;	/* 變數本身用 . */
p->y = 20;	/* 指標用 ->，p->y 就是 (*p).y */
b = a;		/* 整個 struct 可以直接指定：逐 byte 複製 */
```

逐個位置解釋：

- `struct point` 兩個字合起來才是**型別名**。`point` 叫標籤（tag），單獨寫 `point a;` 是錯的（要寫 `struct point a;`，或用第五節的 `typedef`）。
- 大括號裡是欄位（member）宣告，寫法跟宣告變數一樣；最後的 `;` 不能省。
- `.` 和 `->` 的差別只在左邊是 `struct` 本身還是指向 `struct` 的指標。`(*p).y` 要括號是因為 `.` 的優先順序比 `*` 高（[第 9 課第三節〈優先順序：`&` 比 `==` 低〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#優先順序-比--低)的表第 1 級），`->` 就是為了省掉這對括號而設計的。
- `.y = 2` 這種寫法 kernel 到處都在用（第七節的操作表），好處是欄位增減、換順序時不會對錯。
- `struct` 可以整個指定、當參數傳、當回傳值（都是複製一份）；但**不能**用 `==` 比較（要逐欄比，原因在下一小節的 padding：補的那幾個 byte 內容不確定）。

### 對齊規則：每個欄位放在自己大小的倍數上

x86-64 的 System V ABI（Application Binary Interface，應用程式二進位介面——規定型別大小、對齊、呼叫慣例的那份文件，[第 5 課](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#五參數與回傳值放哪裡)的「參數放哪個暫存器」也是它規定的）規定：

| 型別 | 大小 | 對齊（alignment） |
|---|---|---|
| `char` | 1 | 1 |
| `short` | 2 | 2 |
| `int`、`float` | 4 | 4 |
| `long`、`double`、指標 | 8 | 8 |
| `struct` | 見下 | 欄位裡最大的對齊 |

「對齊 4」的意思是：這個型別的變數只能放在位址是 4 的倍數的地方。編譯器排 `struct` 時照三條規則：

1. 欄位**照宣告的順序**放，不會自己重排（C 標準規定）。
2. 每個欄位的偏移（offset，離 `struct` 開頭幾個 byte）要是它對齊的倍數；不是的話，前面補空白 byte，叫 **padding（填充）**。
3. 整個 `struct` 的對齊是欄位裡最大的那個；`sizeof` 要補到這個對齊的倍數（**尾巴的 padding**）。

### 實驗：同樣四個欄位，換個順序就差 8 byte

`layout.c`（檔案：[`layout.c`](../small-project/s1-10-struct-fnptr/examples/layout/layout.c)）完整原始碼：

```c
/* layout.c：struct 的欄位照宣告順序放，中間與尾巴補 padding 讓每個欄位對齊 */
#include <stdio.h>
#include <stddef.h>	/* offsetof */
#include <string.h>	/* memset */

struct bad {		/* 欄位大小交錯 */
	char c;
	int i;
	char d;
	double x;
};

struct good {		/* 同樣四個欄位，由大排到小 */
	double x;
	int i;
	char c;
	char d;
};

int main(void)
{
	struct bad b;

	printf("sizeof(struct bad) = %zu, _Alignof = %zu\n",
	       sizeof(struct bad), _Alignof(struct bad));
	printf("  c @ %zu, i @ %zu, d @ %zu, x @ %zu\n",
	       offsetof(struct bad, c), offsetof(struct bad, i),
	       offsetof(struct bad, d), offsetof(struct bad, x));
	printf("sizeof(struct good) = %zu, _Alignof = %zu\n",
	       sizeof(struct good), _Alignof(struct good));
	printf("  x @ %zu, i @ %zu, c @ %zu, d @ %zu\n",
	       offsetof(struct good, x), offsetof(struct good, i),
	       offsetof(struct good, c), offsetof(struct good, d));

	/* 先把整塊填成 0xaa，再設欄位：沒被蓋掉的 aa 就是 padding */
	memset(&b, 0xaa, sizeof(b));
	b.c = 1;
	b.i = 2;
	b.d = 3;
	b.x = 0.0;
	for (size_t k = 0; k < sizeof(b); k++)
		printf("%02x%c", ((unsigned char *)&b)[k], k % 8 == 7 ? '\n' : ' ');
	return 0;
}
```

兩個新東西：

- `offsetof(型別, 欄位)`（`<stddef.h>`）：欄位離 `struct` 開頭幾個 byte，型別是 `size_t`。kernel 的版本是 `#define offsetof(TYPE, MEMBER) __builtin_offsetof(TYPE, MEMBER)`（`include/linux/stddef.h` 第 16 行），由編譯器直接算。
- `_Alignof(型別)`（C11 關鍵字；`<stdalign.h>` 給它取了別名 `alignof`）：這個型別的對齊。

```text
$ gcc -Wall -Wextra layout.c -o layout && ./layout
sizeof(struct bad) = 24, _Alignof = 8
  c @ 0, i @ 4, d @ 8, x @ 16
sizeof(struct good) = 16, _Alignof = 8
  x @ 0, i @ 8, c @ 12, d @ 13
01 aa aa aa 02 00 00 00
03 aa aa aa aa aa aa aa
00 00 00 00 00 00 00 00
```

- 第 1～2 行：`c` 在 0；`i` 要放在 4 的倍數，1～3 不行，所以跳到 4（**補 3 byte**）；`d` 在 8；`x` 要 8 的倍數，9～15 不行，跳到 16（**補 7 byte**）。欄位本身 1＋4＋1＋8 ＝ 14 byte，`sizeof` 卻是 24。
- 第 3～4 行：由大排到小，`x` 在 0、`i` 在 8、`c` 在 12、`d` 在 13，用到 14；整個 `struct` 對齊 8，大小補到 8 的倍數 16（尾巴補 2 byte）。省了 8 byte。
- 最後三行是 `struct bad` 的 24 個 byte（一行 8 個）：`memset` 先全部填成 `aa`，設完四個欄位後**還是 `aa` 的就是 padding**——第 1 行的 3 個、第 2 行的 7 個，跟上面算的一樣。`02 00 00 00` 是 `i = 2` 的小端序（[第 2 課第三節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)）。

圖一：`struct bad` 與 `struct good` 的版面（數字是上面實測的偏移）

```text
struct bad（24 byte）
偏移  0    1    2    3    4    5    6    7
     ┌────┬────┬────┬────┬────┬────┬────┬────┐
  0  │ c  │ pad│ pad│ pad│ i  │ i  │ i  │ i  │
     ├────┼────┼────┼────┼────┼────┼────┼────┤
  8  │ d  │ pad│ pad│ pad│ pad│ pad│ pad│ pad│
     ├────┼────┼────┼────┼────┼────┼────┼────┤
 16  │ x  │ x  │ x  │ x  │ x  │ x  │ x  │ x  │
     └────┴────┴────┴────┴────┴────┴────┴────┘

struct good（16 byte）
     ┌────┬────┬────┬────┬────┬────┬────┬────┐
  0  │ x  │ x  │ x  │ x  │ x  │ x  │ x  │ x  │
     ├────┼────┼────┼────┼────┼────┼────┼────┤
  8  │ i  │ i  │ i  │ i  │ c  │ d  │ pad│ pad│
     └────┴────┴────┴────┴────┴────┴────┴────┘
```

這張圖要看的是：padding 都出現在「小欄位後面緊接著大欄位」的地方；由大排到小時，小欄位擠在一起，只剩尾巴一點點。

**要編譯器告訴你哪裡補了**：`-Wpadded`（不在 `-Wall`／`-Wextra` 裡，要自己加）：

```text
$ gcc -Wall -Wextra -Wpadded -c layout.c
layout.c:8:13: warning: padding struct to align ‘i’ [-Wpadded]
    8 |         int i;
      |             ^
layout.c:10:16: warning: padding struct to align ‘x’ [-Wpadded]
   10 |         double x;
      |                ^
layout.c:18:1: warning: padding struct size to alignment boundary with 2 bytes [-Wpadded]
   18 | };
      | ^
```

- 前兩個警告是 `struct bad` 的 `i`、`x` 前面補了；第三個是 `struct good` 的尾巴補了 2 byte。
- kernel 開發者常用 `pahole`（dwarves 套件，讀除錯資訊印出每個 `struct` 的洞）找 padding；本機沒裝，未實測。

**為什麼要對齊**：CPU 從記憶體搬資料是以對齊的區塊為單位（快取線是 64 byte）。一個 8 byte 的 `double` 放在 8 的倍數上，一定落在同一個區塊裡、一次搬完；放在奇數位址上，可能橫跨兩個區塊，要搬兩次再拼起來。x86 對沒對齊的存取只是變慢；有些架構（例如舊的 ARM、SPARC）直接觸發例外，程式當掉——本機只有 x86，未實測。

### 尾巴的 padding 是為了陣列；`packed` 拿掉 padding 的代價

`packed.c`（檔案：[`packed.c`](../small-project/s1-10-struct-fnptr/examples/packed/packed.c)）完整原始碼：

```c
/* packed.c：尾巴的 padding 是為了陣列；packed 拿掉 padding 的代價 */
#include <stdio.h>
#include <stddef.h>

struct tail {
	int i;
	char c;
};

struct tight {
	int i;
	char c;
} __attribute__((packed));

int main(void)
{
	struct tail t[2];
	struct tight p[2];

	printf("sizeof(struct tail)  = %zu, _Alignof = %zu\n",
	       sizeof(struct tail), _Alignof(struct tail));
	printf("sizeof(struct tight) = %zu, _Alignof = %zu\n",
	       sizeof(struct tight), _Alignof(struct tight));
	printf("&t[0].i = %p, &t[1].i = %p\n", (void *)&t[0].i, (void *)&t[1].i);
	printf("&p[0].i = %p, &p[1].i = %p\n", (void *)&p[0].i, (void *)&p[1].i);

	int *ip = &p[1].i;	/* 取 packed 欄位的位址：gcc 會警告 */
	*ip = 7;
	printf("p[1].i = %d\n", p[1].i);
	return 0;
}
```

`__attribute__((packed))` 是 GNU C 擴充（[GNU是什麼](../linux/GNU是什麼-Linux核心與GNU工具的分工.md)講過 kernel 用 GNU C 寫），叫編譯器不要補任何 padding、對齊降成 1。

```text
$ gcc -Wall -Wextra packed.c -o packed && ./packed
packed.c: In function ‘main’:
packed.c:27:19: warning: taking address of packed member of ‘struct tight’ may result in an unaligned pointer value [-Waddress-of-packed-member]
   27 |         int *ip = &p[1].i;      /* 取 packed 欄位的位址：gcc 會警告 */
      |                   ^~~~~~~
sizeof(struct tail)  = 8, _Alignof = 4
sizeof(struct tight) = 5, _Alignof = 1
&t[0].i = 0x7fffcd2739d0, &t[1].i = 0x7fffcd2739d8
&p[0].i = 0x7fffcd2739c6, &p[1].i = 0x7fffcd2739cb
p[1].i = 7
```

- `struct tail` 欄位只有 5 byte，`sizeof` 卻是 8：尾巴補 3。**理由在第 3 行**：陣列的元素是緊緊相鄰的（[第 3 課第一節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#一陣列一段連續同型別的格子)），`t[1]` 從 `t[0]` 開始加 `sizeof(struct tail)` 的地方。大小是 8，`t[1].i` 在 `…d8`，仍是 4 的倍數；如果大小是 5，`t[1].i` 就會落在 `…d5`，沒對齊。所以「大小補到對齊的倍數」是為了讓陣列的**每一個**元素都對齊。
- `struct tight` 大小 5、對齊 1：`p[1].i` 在 `…cb`（十進位結尾是 11），不是 4 的倍數。
- 編譯時的警告：拿 packed 欄位的位址存進一般的 `int *`，之後透過 `ip` 存取的程式碼會**假設**它對齊。在 x86 上照樣能跑（最後一行印出 7），在要求對齊的架構上就可能當掉。

**什麼時候用 `packed`**：只有在「版面是外面規定的」時候——網路封包的標頭、檔案格式、硬體暫存器，必須一個 byte 都不差。kernel 自己的資料結構不加 `packed`，要省空間就**重排欄位**：重排不會產生沒對齊的存取，`packed` 會。

### 位元欄位：讓編譯器替你做位移與遮罩

[第 9 課第三節〈取出一段欄位：先位移、再遮罩〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#取出一段欄位先位移再遮罩)用 `(mode >> 6) & 07` 取出擁有者的 `rwx`。C 有另一種寫法：在欄位名字後面寫 `: 位元數`，叫位元欄位（bit-field）。

`bitfield.c`（檔案：[`bitfield.c`](../small-project/s1-10-struct-fnptr/examples/bitfield/bitfield.c)）完整原始碼：

```c
/* bitfield.c：位元欄位——讓編譯器替你做第 9 課的位移與遮罩 */
#include <stdio.h>
#include <string.h>

struct perm {
	unsigned int other : 3;	/* 最低 3 位（gcc 在 x86-64 從低位開始放） */
	unsigned int group : 3;
	unsigned int owner : 3;
	unsigned int special : 3;	/* setuid、setgid、sticky */
	unsigned int type  : 4;
};

int main(void)
{
	struct perm p = { 0 };
	unsigned int raw;

	p.owner = 7;		/* rwx */
	p.group = 5;		/* r-x */
	p.other = 4;		/* r-- */
	p.special = 0;
	p.type = 8;		/* 一般檔案：0100000 >> 12 */
	memcpy(&raw, &p, sizeof(raw));
	printf("sizeof(struct perm) = %zu\n", sizeof(struct perm));
	printf("raw = 0%o (0x%x)\n", raw, raw);

	p.other = 9;		/* 9 放不進 3 個位元（第 27 行） */
	printf("other = %u\n", p.other);
	return 0;
}
```

```text
$ gcc -Wall -Wextra bitfield.c -o bitfield && ./bitfield
bitfield.c: In function ‘main’:
bitfield.c:27:19: warning: unsigned conversion from ‘int’ to ‘unsigned char:3’ changes value from ‘9’ to ‘1’ [-Woverflow]
   27 |         p.other = 9;            /* 9 放不進 3 個位元 */
      |                   ^
sizeof(struct perm) = 4
raw = 0100754 (0x81ec)
other = 1
```

- 五個欄位共 16 位，放在一個 4 byte 的 `unsigned int` 裡。`memcpy` 把整個 `struct` 當一個整數讀出來是 `0100754`——正好是第 9 課那個「一般檔案、`rwxr-xr--`」的 `st_mode`：gcc 在 x86-64 從最低位開始依序放欄位。
- 存 9（`1001`₂）進 3 位的欄位，只留下低 3 位 `001`，讀回來是 1；常數的話 gcc 會用 `-Woverflow` 警告，存變數就不會警告。
- **為什麼 kernel 描述硬體暫存器時大多不用位元欄位，而用第 9 課的遮罩**：C 標準沒規定位元欄位從高位還是低位開始放、會不會跨過儲存單位，這些都是「由實作定義（implementation-defined）」——換編譯器或換架構，版面可能不同。硬體的版面是固定的，所以用 `GENMASK()` 這種明確的遮罩。只在 kernel 內部用、不跟外界交換的旗標，位元欄位就很常見。第三節會看到它編出來的組合語言就是第 9 課的遮罩。

> 課後討論：[第十節第 1 章〈「描述硬體暫存器」是什麼：遮罩看的是值、不是位址，所以不受端序影響〉](#1-描述硬體暫存器是什麼遮罩看的是值不是位址所以不受端序影響)

---

## 三、組合語言怎麼存取 `struct` 的欄位

**結論：`struct` 在組合語言裡不存在，只剩「基底位址＋固定偏移」。** 偏移在編譯時就算好了（就是 `offsetof`），所以存取欄位跟存取陣列元素一樣快。

`access.c`（檔案：[`access.c`](../small-project/s1-10-struct-fnptr/examples/access/access.c)）完整原始碼：

```c
/* access.c：編譯器怎麼存取 struct 的欄位——基底位址＋固定偏移 */
struct point {
	int x;
	int y;
};

struct rec {
	char tag;
	int id;
	int score;
};			/* 12 byte */

struct perm {
	unsigned int other : 3;
	unsigned int group : 3;
};

int get_y(struct point *p)
{
	return p->y;
}

int get_y_val(struct point p)
{
	return p.y;
}

int nth_score(struct rec *r, long i)
{
	return r[i].score;
}

void set_group(struct perm *p, unsigned int v)
{
	p->group = v;
}
```

```text
$ gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none access.c
```

- `-fno-asynchronous-unwind-tables`：不產生 `.cfi_*` 指示詞（[第 4 課第六節〈先看完整的 `.s` 檔：哪些是指令、哪些不是〉](./x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.md#先看完整的-s-檔哪些是指令哪些不是)）。
- `-fcf-protection=none`：不在每個函式開頭放 `endbr64`。Ubuntu 的 gcc 預設會放（控制流程保護，第 9 課的題目都是手動刪掉它）；這裡直接叫 gcc 不放，輸出比較乾淨。

下面的輸出已刪掉 `.globl`、`.type` 等指示詞，只留標籤與指令，`#` 後面是我加的說明。

**`get_y`：指標存取**

```asm
get_y:
	movl	4(%rdi), %eax     # %eax = *(int *)(p + 4)，也就是 p->y
	ret
```

- 第 1 個參數 `p` 在 `%rdi`（[第 5 課第五節](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#五參數與回傳值放哪裡)）。`y` 的偏移是 4，所以讀 `4(%rdi)`：位址 `%rdi + 4` 那 4 個 byte。`x` 的偏移是 0，`p->x` 就會是 `(%rdi)`。

**`get_y_val`：`struct` 整個傳值**

```asm
get_y_val:
	shrq	$32, %rdi         # %rdi 右移 32 位：把高 4 byte 移到低 4 byte
	movl	%edi, %eax        # 取低 4 byte 當回傳值
	ret
```

- `struct point` 只有 8 byte，ABI 規定這麼小的 `struct` 傳值時**整個塞進一個暫存器**：`x` 在 `%rdi` 的低 32 位、`y` 在高 32 位（小端序，偏移 4 的放高位）。所以取 `y` 是右移 32（[第 9 課第四節](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#四右移算術右移與邏輯右移)的 `shr`）。
- 大的 `struct`（超過 16 byte）傳值時會整個複製到堆疊上——這就是 kernel 幾乎只傳 `struct` 的**指標**的原因：複製 8 byte 的位址，而不是整個 `task_struct`（好幾 KB）。

**`nth_score`：`struct` 的陣列**

```asm
nth_score:
	leaq	(%rsi,%rsi,2), %rax   # %rax = i + i*2 = 3i
	movl	8(%rdi,%rax,4), %eax  # %eax = *(int *)(r + 3i*4 + 8)
	ret
```

- `struct rec` 是 `char`＋`int`＋`int`：`tag` 在 0、`id` 在 4（補 3）、`score` 在 8，大小 12。
- `r[i]` 在 `r + i * 12`。`12` 不能直接寫在定址模式裡（比例只能是 1、2、4、8，[第 4 課第四節〈`lea` 被拿來做算術〉](./x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.md#lea-被拿來做算術)），gcc 拆成 `3i × 4`：先 `leaq` 算 `3i`，再在定址模式裡乘 4。
- 前面的 `8` 是 `score` 的偏移。整個位址 ＝ 基底 `%rdi` ＋ 元素位置 `3i × 4` ＋ 欄位偏移 `8`。

**`set_group`：位元欄位寫入**

```asm
set_group:
	andl	$7, %esi              # v &= 7：只留低 3 位
	leal	0(,%rsi,8), %eax      # %eax = v * 8，也就是 v << 3
	movzbl	(%rdi), %esi          # 讀出原本那個 byte（零擴展成 32 位）
	andl	$-57, %esi            # -57 = 0x...c7 = 1100 0111₂：清掉第 3～5 位
	orl	%eax, %esi            # 把新的 group 放進去
	movb	%sil, (%rdi)          # 寫回那個 byte
	ret
```

- 這就是第 9 課的「先清除、再設定」：清除用 `& ~mask`（`-57` 就是 `~0x38`，`0x38` ＝ `111000`₂ 是第 3～5 位），設定用 `|`。位元欄位沒有比較快，只是編譯器替你寫遮罩。
- 讀的是**整個 byte**、改完再寫回去（讀—改—寫，read-modify-write）。如果另一個 CPU 同時在改同一個 byte 裡的 `other`，其中一個人的修改會被蓋掉——位元欄位跟遮罩一樣不是原子操作，多執行緒的問題留到第 ⑤ 站。

> 課後討論：[第十節第 2 章〈`set_group` 的組合語言逐條看：讀—改—寫的 6 步與每一步的值〉](#2-set_group-的組合語言逐條看讀改寫的-6-步與每一步的值)

### `offsetof` 反過來用：下一課的 `container_of`

知道欄位的位址和它的偏移，就能反推整個 `struct` 的開頭：`(char *)欄位位址 - offsetof(型別, 欄位)`。kernel 把這件事包成 `container_of(ptr, type, member)`（`include/linux/container_of.h` 第 19 行），鏈結串列、驅動程式到處都在用。第 11 課講鏈結串列時再細講，這裡先記住：**它之所以可行，是因為欄位的偏移在編譯時就固定了**。

---

## 四、`union`：同一段 byte，幾種讀法

`union` 的文法跟 `struct` 一模一樣，差別只有一個：**所有成員都從偏移 0 開始**，彼此重疊。所以 `sizeof` 是最大的那個成員（再補到對齊），同一時間只有一個成員的值「有意義」。

> 課後討論：[第十節第 5 章〈`union` 的成員大小不必相等：全部從偏移 0 開始，大小是最大的成員補到對齊〉](#5-union-的成員大小不必相等全部從偏移-0-開始大小是最大的成員補到對齊)

`union.c`（檔案：[`union.c`](../small-project/s1-10-struct-fnptr/examples/union/union.c)）完整原始碼：

```c
/* union.c：所有成員從同一個位址開始，大小是最大的成員 */
#include <stdio.h>
#include <stdint.h>

union word {
	uint32_t u;
	float f;
	unsigned char b[4];
};

/* 有標籤的 union（tagged union）：另外記「現在放的是哪一種」 */
enum kind { K_INT, K_FLOAT };

struct value {
	enum kind kind;
	union {
		int i;
		float f;
	};		/* C11 的匿名 union：直接寫 v.i、v.f */
};

static void print_value(const struct value *v)
{
	switch (v->kind) {
	case K_INT:
		printf("int %d\n", v->i);
		break;
	case K_FLOAT:
		printf("float %g\n", v->f);
		break;
	}
}

int main(void)
{
	union word w;

	printf("sizeof(union word) = %zu\n", sizeof(union word));
	printf("&w.u = %p, &w.f = %p, &w.b = %p\n",
	       (void *)&w.u, (void *)&w.f, (void *)&w.b);

	w.f = 9.0f;
	printf("f = %g, u = 0x%08x, b = %02x %02x %02x %02x\n",
	       w.f, w.u, w.b[0], w.b[1], w.b[2], w.b[3]);

	w.u = 0x41424344;
	printf("u = 0x%08x, b = %c%c%c%c\n", w.u, w.b[0], w.b[1], w.b[2], w.b[3]);

	struct value a = { .kind = K_INT, .i = 42 };
	struct value b = { .kind = K_FLOAT, .f = 2.5f };

	print_value(&a);
	print_value(&b);
	printf("sizeof(struct value) = %zu\n", sizeof(struct value));
	return 0;
}
```

```text
$ gcc -Wall -Wextra union.c -o union && ./union
sizeof(union word) = 4
&w.u = 0x7ffe8dd5dad4, &w.f = 0x7ffe8dd5dad4, &w.b = 0x7ffe8dd5dad4
f = 9, u = 0x41100000, b = 00 00 10 41
u = 0x41424344, b = DCBA
int 42
float 2.5
sizeof(struct value) = 8
```

- 第 1～2 行：三個成員都是 4 byte，`union` 也是 4；三個位址一模一樣。
- 第 3 行：寫 `f = 9.0f`，用 `u` 讀出 `0x41100000`——就是[第 9 課第七節〈實驗：把 `float` 拆成三段〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#實驗把-float-拆成三段)用 `memcpy` 看到的同一串位元。用 `b` 一個 byte 一個 byte 讀是 `00 00 10 41`：小端序，最低位的 byte 放在最低位址。
- 第 4 行：`0x41424344` 的四個 byte 從低位址起是 `44 43 42 41`，當字元印是 `DCBA`。
- **這樣讀合法嗎**：在 C 裡，寫一個成員、讀另一個成員，會把那段 byte 重新解讀成新型別（C11 6.5.2.3 的註腳 95），GCC 的手冊也明說支援；C++ 不允許。另一種同樣合法的做法是第 9 課的 `memcpy`。kernel 兩種都用。
- 第 5～7 行：**tagged union**。`union` 自己不記得現在放的是哪一個成員，所以實務上一定配一個欄位記錄種類（`kind`），讀的人先看 `kind` 再決定讀 `i` 還是 `f`。`struct value` 是 `enum`（4 byte）＋`union`（4 byte）＝ 8。中間的 `union` 沒有名字，叫匿名 union（C11），可以直接寫 `v->i`，不用寫 `v->u.i`。

**kernel 裡的 `union`**：同一塊記憶體在不同時期有不同用途時就用 `union` 省空間。例如 `struct page`（描述一個實體分頁）裡有一大段 `union`：這一頁拿來放檔案快取時用一組欄位、拿來給 slab 配置器時用另一組。哪一組有效，由別的旗標決定——跟上面的 `kind` 是同一個道理。

---

## 五、`enum` 與 `typedef`

### `enum`：一組有名字的 `int` 常數

`enum.c`（檔案：[`enum.c`](../small-project/s1-10-struct-fnptr/examples/enum/enum.c)）完整原始碼：

```c
/* enum.c：列舉常數就是 int 常數；switch 漏掉一個值時 -Wswitch 會警告 */
#include <stdio.h>

enum color { RED, GREEN, BLUE };		/* 0, 1, 2 */
enum errno_like { E_OK = 0, E_NOENT = 2, E_IO = 5, E_NEXT };	/* E_NEXT = 6 */

static const char *color_name(enum color c)
{
	switch (c) {
	case RED:
		return "red";
	case GREEN:
		return "green";
	}			/* 故意漏掉 BLUE */
	return "?";
}

int main(void)
{
	enum color c = BLUE;

	printf("RED=%d GREEN=%d BLUE=%d\n", RED, GREEN, BLUE);
	printf("E_IO=%d E_NEXT=%d\n", E_IO, E_NEXT);
	printf("sizeof(enum color) = %zu, sizeof(RED) = %zu\n",
	       sizeof(enum color), sizeof(RED));
	printf("color_name(BLUE) = %s\n", color_name(c));

	c = 42;			/* C 不檢查：42 不是任何一個列舉值，照樣存進去 */
	printf("c = %d\n", c);
	return 0;
}
```

```text
$ gcc -Wall -Wextra enum.c -o enum && ./enum
enum.c: In function ‘color_name’:
enum.c:9:9: warning: enumeration value ‘BLUE’ not handled in switch [-Wswitch]
    9 |         switch (c) {
      |         ^~~~~~
RED=0 GREEN=1 BLUE=2
E_IO=5 E_NEXT=6
sizeof(enum color) = 4, sizeof(RED) = 4
color_name(BLUE) = ?
c = 42
```

- 文法：`enum <標籤> { 名字 [= 值], ... };`。沒給值的從 0 開始，每個比前一個多 1（`E_NEXT` 接在 5 後面是 6）。
- 列舉常數的型別就是 `int`（`sizeof(RED)` 是 4）；`enum color` 型別在 gcc 上也是 4 byte。
- **C 不檢查範圍**：`c = 42` 沒有任何警告，照樣存進去。`enum` 給的是**名字**，不是型別安全。
- 它真正的好處在編譯器警告：`switch` 的對象是 `enum`、又沒有 `default` 時，漏掉任何一個列舉值 `-Wswitch`（`-Wall` 包含）就會警告。所以 kernel 的風格是對 `enum` 做 `switch` 時**不寫 `default`**——以後有人加了新的值，所有沒處理到的 `switch` 都會被編譯器點名。
- 跟 `#define RED 0` 比：`enum` 的名字 gdb 看得到（`print c` 會印 `BLUE` 而不是 2）、有作用範圍、編譯器能做上面的檢查。

### `typedef`：替型別取別名

```c
typedef unsigned int u32;		/* typedef <原本的型別> <新名字>; */
typedef struct point point_t;		/* 之後 point_t a; 等於 struct point a; */
typedef int (*binop_fn)(int, int);	/* 函式指標型別，第七節 */
```

- 讀法：把 `typedef` 拿掉，剩下的就是「宣告一個變數」；加上 `typedef` 後，那個變數名就變成型別名。`typedef int (*binop_fn)(int, int);` 拿掉 `typedef` 是「`binop_fn` 是一個函式指標變數」，所以加上後 `binop_fn` 是「函式指標型別」。
- 它**不產生新型別**，只是別名：`u32` 和 `unsigned int` 完全可以互換。

**kernel 的規定**：[kernel coding style 第 5 節〈Typedefs〉](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#三kernel-coding-style-全部-22-節速查)說**不要對 `struct` 和指標用 `typedef`**：看到 `struct virtual_container *a;` 就知道 `a` 是指向結構的指標，看到 `vps_t a;` 什麼都不知道。只有幾種例外，例如 `u8`／`u32` 這種明確寬度的整數、完全不透明的物件。函式指標型別用 `typedef` 取名（例如 `binop_fn`）在 kernel 裡也常見，因為原本的寫法太難讀。

---

## 六、`const` 與 `volatile`

C17 的型別修飾詞（type qualifier）**全部只有 4 個**：`const`、`volatile`、`restrict`、`_Atomic`。本課講前兩個；`restrict`（告訴編譯器「這個指標指的記憶體不會被別的指標碰」，讓它放心最佳化，`memcpy` 的參數就有）與 `_Atomic`（原子操作，第 ⑤ 站）只先知道名字。

### `const`：不能透過這個名字寫

**讀法**：`const` 修飾它**左邊**緊鄰的東西；左邊沒東西時，修飾右邊。所以：

| 宣告 | 怎麼讀 | `*p = …` | `p = …` |
|---|---|---|---|
| `const int *p` | `const` 左邊沒東西，修飾右邊的 `int`：指向 const int 的指標 | 不行 | 可以 |
| `int const *p` | `const` 修飾左邊的 `int`：跟上一列完全一樣 | 不行 | 可以 |
| `int *const p` | `const` 修飾左邊的 `*`：const 的指標 | 可以 | 不行 |
| `const int *const p` | 兩個都 const | 不行 | 不行 |

另一種讀法是從名字往外、由右往左讀：`int *const p` →「`p` 是 const 的、指標、指向 int」。

`constbad.c`（檔案：[`constbad.c`](../small-project/s1-10-struct-fnptr/examples/const/constbad.c)）完整原始碼（標了「錯」的五行會編譯失敗）：

```c
/* constbad.c：const 擋的是「透過這個名字寫」——四種宣告各擋什麼 */
int main(void)
{
	int a = 1, b = 2;

	const int *p1 = &a;		/* 指向 const int 的指標：*p1 不能改，p1 能改 */
	int *const p2 = &a;		/* const 指標：p2 不能改，*p2 能改 */
	const int *const p3 = &a;	/* 兩個都不能改 */
	int const *p4 = &a;		/* 跟 p1 一樣：const 寫在 int 前後都可以 */

	p1 = &b;	/* OK */
	*p1 = 10;	/* 第 12 行：錯 */
	*p2 = 10;	/* OK */
	p2 = &b;	/* 第 14 行：錯 */
	*p3 = 10;	/* 第 15 行：錯 */
	p3 = &b;	/* 第 16 行：錯 */
	*p4 = 10;	/* 第 17 行：錯 */
	a = 10;		/* OK：a 本身不是 const */
	return 0;
}
```

```text
$ gcc -Wall -Wextra -c constbad.c 2>&1 | grep error
constbad.c:12:13: error: assignment of read-only location ‘*p1’
constbad.c:14:12: error: assignment of read-only variable ‘p2’
constbad.c:15:13: error: assignment of read-only location ‘*(const int *)p3’
constbad.c:16:12: error: assignment of read-only variable ‘p3’
constbad.c:17:13: error: assignment of read-only location ‘*p4’
```

- 錯誤訊息有兩種：`read-only location`（擋的是指到的東西，`*p1`）和 `read-only variable`（擋的是指標本身，`p2`），正好對應表格的兩欄。
- 最後的 `a = 10` 可以：`a` 本身不是 const。`const int *p1 = &a` 只是承諾「**不透過 `p1`** 改 `a`」，不是讓 `a` 變成唯讀。

### 函式參數的 `const`：給呼叫者的承諾

`qualifier.c`（檔案：[`qualifier.c`](../small-project/s1-10-struct-fnptr/examples/const/qualifier.c)）完整原始碼：

```c
/* qualifier.c：把「指向 const 的指標」交給收 char * 的函式，gcc 會警告 */
#include <stdio.h>

static void upcase(char *s)	/* 會改字串：參數不是 const */
{
	for (; *s; s++)
		if (*s >= 'a' && *s <= 'z')
			*s -= 'a' - 'A';
}

static size_t count_a(const char *s)	/* 只讀：參數寫 const，呼叫者一看就知道不會被改 */
{
	size_t n = 0;

	for (; *s; s++)
		n += *s == 'a';
	return n;
}

int main(void)
{
	char buf[] = "banana";		/* 陣列：字串複製到堆疊上，可以改 */
	const char *name = buf;

	printf("%zu\n", count_a(buf));	/* char * 交給 const char *：OK，加上 const 不用轉型 */
	upcase(name);			/* const char * 交給 char *：警告（第 26 行） */
	printf("%s\n", buf);
	return 0;
}
```

```text
$ gcc -Wall -Wextra qualifier.c -o qualifier && ./qualifier
qualifier.c: In function ‘main’:
qualifier.c:26:16: warning: passing argument 1 of ‘upcase’ discards ‘const’ qualifier from pointer target type [-Wdiscarded-qualifiers]
   26 |         upcase(name);                   /* const char * 交給 char *：警告 */
      |                ^~~~
qualifier.c:4:26: note: expected ‘char *’ but argument is of type ‘const char *’
    4 | static void upcase(char *s)     /* 會改字串：參數不是 const */
      |                    ~~~~~~^
3
BANANA
```

- **加上 const 是安全的，拿掉 const 會警告**：`char *` 交給 `const char *`（`count_a(buf)`）沒事，因為函式承諾得更多；`const char *` 交給 `char *`（`upcase(name)`）會丟掉承諾，gcc 用 `-Wdiscarded-qualifiers`（預設就開）警告。這只是警告，程式照樣編出來、照樣改了字串——`const` 是給人和編譯器看的約定。
- 所以標準函式庫只讀的參數都寫 `const`：`size_t strlen(const char *s)`、`int strcmp(const char *, const char *)`。呼叫者看宣告就知道傳進去的字串不會被改，傳 `const char *` 進去也不會有警告。**寫函式時，只讀的指標參數一律加 `const`**。

### `const` 是編譯時的檢查：硬拿掉會怎樣

`castaway.c`（檔案：[`castaway.c`](../small-project/s1-10-struct-fnptr/examples/const/castaway.c)）完整原始碼：

```c
/* castaway.c：const 只是編譯器的檢查；把 const 轉型拿掉再寫，是未定義行為 */
#include <stdio.h>

static const int limit = 100;		/* 全域 const：放在唯讀的 .rodata */

int main(void)
{
	const int local = 5;			/* 區域 const：放在堆疊 */
	int *p = (int *)&local;

	*p = 6;				/* 未定義行為：堆疊可寫，所以「好像成功了」 */
	printf("local = %d, *p = %d\n", local, *p);

	char *s = "hello";		/* 字串常數也在 .rodata，型別卻是 char *（歷史原因） */
	printf("s = %s\n", s);

	int *q = (int *)&limit;
	printf("about to write limit\n");
	fflush(stdout);
	*q = 200;			/* .rodata 是唯讀分頁：segfault */
	printf("limit = %d\n", limit);
	return 0;
}
```

`(int *)&local` 用轉型把 const 拿掉，編譯器就不再擋——但 C 標準規定：**修改一個定義成 const 的物件是未定義行為**。實際會怎樣看最佳化等級：

**① `-O0`：區域的改成功了，全域的 segfault**

```text
$ gcc -Wall -Wextra -O0 castaway.c -o castaway && ./castaway; echo "exit=$?"
local = 6, *p = 6
s = hello
about to write limit
exit=139
```

- 第 1 行：`local` 在堆疊上，堆疊是可寫的分頁，所以寫進去了，`local` 也讀到 6。
- 第 4 行的 139 ＝ 128＋11（SIGSEGV，[第 3 課第五節〈結束狀態 139 和 134 是什麼〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#結束狀態-139-和-134-是什麼)）：`limit` 放在 `.rodata`（`objdump -t castaway | grep -w limit` 印出 `0000000000002004 l     O .rodata	0000000000000004              limit`），載入時對映成唯讀分頁（[ELF是什麼第四節](./ELF是什麼-可執行與可連結格式的兩種視角.md#四名字的關鍵兩種視角)），寫它就被 CPU 擋下來。

**② `-O2`：同一支程式，結果全變了**

```text
$ gcc -Wall -Wextra -O2 castaway.c -o castaway2 && ./castaway2; echo "exit=$?"
local = 5, *p = 6
s = hello
about to write limit
limit = 100
exit=0
```

- 第 1 行：`local` 印 5、`*p` 印 6——同一個位址讀出兩個值。gcc 知道 `local` 是 const 而且是 5，直接把 5 當常數寫進 `printf` 的參數，不去讀記憶體。
- 第 4 行：沒有 segfault，`limit` 還是 100。看組合語言（`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none castaway.c`，`main` 的片段）：

```asm
	movl	$6, %ecx          # printf 的第 4 個參數 *p：常數 6
	movl	$5, %edx          # 第 3 個參數 local：常數 5
	...
	call	fflush@PLT
	movl	$100, %edx        # limit：常數 100，寫入的那一行整個不見了
```

  `*q = 200` 根本沒有被編出來：寫 const 物件是未定義行為，gcc 可以假設它不會發生，就把它刪了；`limit` 也被當常數 100 直接用掉，`.s` 裡連 `limit` 這個符號都沒有。

**結論**：`const` 擋的是「透過這個名字寫」，是編譯時的檢查。轉型可以騙過檢查，但結果是未定義行為——跟[第 2 課第八節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#有號溢位在-c-標準裡是未定義行為)的有號溢位一樣，最佳化等級不同、結果就不同。

**字串常數**：`char *s = "hello";` 沒有警告，但 `"hello"` 也放在 `.rodata`（[第 3 課第四節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#四字串以-0-結尾的-char-陣列)），寫 `s[0] = 'H'` 一樣會 segfault。它的型別是 `char[6]` 而不是 `const char[6]`，只是因為 C 在有 `const` 之前就有字串了，為了相容舊程式沒改。**指向字串常數的指標一律寫 `const char *`**，讓編譯器幫你擋。對照 `qualifier.c` 的 `char buf[] = "banana"`：那是一個陣列，字串被**複製**到堆疊上，可以改。

### `volatile`：每一次讀寫都要真的去碰記憶體

正常情況下，編譯器可以把變數留在暫存器裡、合併重複的寫入、刪掉沒人讀的寫入——只要「這支程式自己」看起來結果一樣。但有些記憶體會被**程式以外的東西**改變或讀取：硬體暫存器（記憶體對映 I/O，MMIO）、別的執行緒、訊號處理函式（第 ② 站）。`volatile` 告訴編譯器：**這個變數的每一次讀、每一次寫都要照原樣產生記憶體存取**。

`volatile.c`（檔案：[`volatile.c`](../small-project/s1-10-struct-fnptr/examples/volatile/volatile.c)）完整原始碼：

```c
/* volatile.c：volatile 叫編譯器每一次讀寫都真的去碰記憶體 */
int flag;
volatile int vflag;

int reg;
volatile int vreg;

void wait_flag(void)
{
	while (!flag)
		;		/* 等別人把 flag 設成 1 */
}

void wait_vflag(void)
{
	while (!vflag)
		;
}

void poke(void)
{
	reg = 1;
	reg = 2;
}

void vpoke(void)
{
	vreg = 1;
	vreg = 2;
}
```

`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none volatile.c` 的輸出（只留指令）：

```asm
wait_flag:
	movl	flag(%rip), %eax      # 讀 flag 一次
	testl	%eax, %eax
	jne	.L1                   # 不是 0 就結束
.L3:
	jmp	.L3                   # 是 0：無窮迴圈，再也不讀 flag
.L1:
	ret
wait_vflag:
.L6:
	movl	vflag(%rip), %eax     # 每一圈都重新讀 vflag
	testl	%eax, %eax
	je	.L6
	ret
poke:
	movl	$2, reg(%rip)         # reg = 1 被刪掉，只剩最後的 2
	ret
vpoke:
	movl	$1, vreg(%rip)        # 兩次寫入都留著
	movl	$2, vreg(%rip)
	ret
```

- `wait_flag`：迴圈裡沒有任何東西會改 `flag`，gcc 就推論「讀一次就夠了」——是 0 的話變成 `jmp .L3` 跳回自己的無窮迴圈。如果 `flag` 其實會被別人改，這個程式永遠等不到。
- `wait_vflag`：`volatile` 讓每一圈都重新 `movl vflag(%rip)`。
- `poke`：`reg = 1` 馬上被 `reg = 2` 蓋掉，gcc 刪掉前一個寫入。如果 `reg` 是一個硬體暫存器（寫 1 啟動、寫 2 送資料），刪掉就壞了；`vpoke` 兩次都留著。

**`volatile` 不做什麼**：它只管「這一個變數的存取不能省、不能合併」，**不保證**多核心之間的順序（CPU 可能讓別的核心先看到後面的寫入）、**不保證**原子性（`vcount++` 仍然是讀—改—寫三步）。用它來做執行緒同步是錯的。

> 課後討論：[第十節第 3 章〈`volatile` 不做什麼：不能合併、不保證原子性、不保證多核心之間的順序〉](#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)

**kernel 為什麼不鼓勵用 `volatile`**：kernel 文件 `Documentation/process/volatile-considered-harmful.rst`（[線上版](https://docs.kernel.org/process/volatile-considered-harmful.html)，2026-11-14 讀）的論點是——`volatile` 的作用是「阻止最佳化」，而這幾乎從來不是你真正要的；kernel 裡共用的資料該用鎖（spinlock、mutex）和記憶體屏障保護，這些機制本身就會阻止編譯器亂搬存取。在鎖保護的區段裡資料根本不會被別人改，加 `volatile` 只會讓程式變慢；文件甚至說，如果還覺得需要 `volatile`，程式裡幾乎一定有 bug。

文件沒講、但 kernel 實際的做法是：真的要「這一次讀一定去讀記憶體」（例如不加鎖地偷看一個旗標）時，用 `READ_ONCE()`／`WRITE_ONCE()` 標在**那一次存取**上，而不是把整個變數宣告成 `volatile`。看本機 kernel 標頭檔 `include/asm-generic/rwonce.h`，它們其實就是在那一次存取時轉型成 `volatile`：

```c
#define __READ_ONCE(x)	(*(const volatile __unqual_scalar_typeof(x) *)&(x))

#define __WRITE_ONCE(x, val)						\
do {									\
	*(volatile typeof(x) *)&(x) = (val);				\
} while (0)
```

- `__READ_ONCE(x)`：取 `x` 的位址、轉成「指向 volatile 的指標」再讀，所以這一次讀一定會產生記憶體存取。`__unqual_scalar_typeof`、`typeof` 是 GNU C 的「取得某個運算式的型別」，[第 12 課](./前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.md#用-_generic-去掉-constvolatileread_once-的-__unqual_scalar_typeof)講巨集時再看。
- 文件列出的少數例外（全部 4 種）：① 硬體 I/O 記憶體的存取函式內部；② 會改記憶體、但沒有其他看得見效果的 inline 組合語言（加 `volatile` 防止 gcc 把它刪掉）；③ `jiffies`（kernel 的時間計數，本機 `include/linux/jiffies.h` 第 86 行宣告成 `extern unsigned long volatile … jiffies;`）——文件引 Linus 的話說這是歷史包袱，不准再新增這種變數；④ 指向會被裝置直接改寫的記憶體的指標（例如網卡的環狀緩衝區）。

---

## 七、函式指標與操作表

### 函式也有位址

函式的機器碼放在 `.text` 裡，跟變數一樣有位址（[第 5 課](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#三call-與-ret用-gdb-一條一條走)的 `call` 就是跳到那個位址）。**函式指標**就是存這個位址的變數，透過它呼叫，就能在執行時才決定要呼叫哪個函式。

**文法**：

```c
int (*op)(int, int);	/* op 是指標，指向「收兩個 int、回傳 int」的函式 */
int *op(int, int);	/* 少了括號：op 是函式，回傳 int *——完全不同的東西 */
```

- 逐位置：`int`（回傳型別）`(*op)`（名字是 `op`，`*` 說它是指標）`(int, int)`（參數型別）。
- `(*op)` 的括號**不能省**：`()`（函式呼叫）的優先順序比 `*` 高，沒括號時 `op` 先跟 `(int, int)` 結合成「函式」，`*` 變成回傳型別的一部分。
- 讀法跟 `const` 一樣從名字往外：`op` → 往右碰到 `)`，回頭往左是 `*`：「`op` 是指標」→ 出括號往右 `(int, int)`：「指向收兩個 `int` 的函式」→ 最左邊 `int`：「回傳 `int`」。
- 函式名本身在運算式裡會自動變成它的位址（跟[第 3 課第三節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#三陣列名稱什麼時候變成指標什麼時候不會)的陣列名稱一樣），所以 `op = add` 和 `op = &add` 相同；呼叫時 `op(7, 3)` 和 `(*op)(7, 3)` 也相同。

`fnptr.c`（檔案：[`fnptr.c`](../small-project/s1-10-struct-fnptr/examples/fnptr/fnptr.c)）完整原始碼：

```c
/* fnptr.c：函式指標——把「要呼叫哪個函式」存進變數 */
#include <stdio.h>
#include <stdlib.h>	/* qsort */

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }

/* qsort 的比較函式：a 該排在 b 前面回傳負數，相等回傳 0，後面回傳正數 */
static int cmp_int(const void *a, const void *b)
{
	int x = *(const int *)a;
	int y = *(const int *)b;

	return (x > y) - (x < y);	/* 不寫 x - y：會溢位 */
}

static int cmp_int_desc(const void *a, const void *b)
{
	return cmp_int(b, a);
}

typedef int (*binop_fn)(int, int);	/* 幫函式指標型別取名字 */

int main(void)
{
	int (*op)(int, int) = add;	/* op 是指標，指向「收兩個 int、回傳 int」的函式 */

	printf("op(7, 3) = %d\n", op(7, 3));
	op = sub;
	printf("op(7, 3) = %d\n", op(7, 3));
	printf("(*op)(7, 3) = %d\n", (*op)(7, 3));	/* 跟 op(7, 3) 一樣 */
	printf("add = %p, &add = %p, sizeof(op) = %zu\n",
	       (void *)add, (void *)&add, sizeof(op));

	binop_fn table[] = { add, sub };	/* 函式指標的陣列 */

	for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); i++)
		printf("table[%zu](10, 4) = %d\n", i, table[i](10, 4));

	int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
	size_t n = sizeof(v) / sizeof(v[0]);

	qsort(v, n, sizeof(v[0]), cmp_int);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	qsort(v, n, sizeof(v[0]), cmp_int_desc);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	return 0;
}
```

```text
$ gcc -Wall -Wextra fnptr.c -o fnptr && ./fnptr
op(7, 3) = 10
op(7, 3) = 4
(*op)(7, 3) = 4
add = 0x573bffea3189, &add = 0x573bffea3189, sizeof(op) = 8
table[0](10, 4) = 14
table[1](10, 4) = 6
-2147483648 -7 0 5 42 2147483647
2147483647 42 5 0 -7 -2147483648
```

- 第 1～3 行：同一個 `op(7, 3)`，換了指向的函式結果就不同；`(*op)` 寫法結果一樣。
- 第 4 行：`add` 和 `&add` 是同一個位址；函式指標在 x86-64 是 8 byte。（把函式指標轉成 `void *` 在標準 C 裡沒有定義，加 `-Wpedantic` 會警告；POSIX 要求這個轉換可行，`dlsym` 就靠它，所以 Linux 上照樣能用。）
- 第 5～6 行：函式指標可以放進陣列，用索引選要呼叫哪個。
- 第 7～8 行：`qsort`。

### callback：`qsort` 不知道怎麼比，讓你告訴它

```c
void qsort(void *base, size_t nmemb, size_t size,
           int (*compar)(const void *, const void *));
```

`qsort`（`man 3 qsort`）能排任何型別的陣列，因為它只知道「從 `base` 開始、有 `nmemb` 個、每個 `size` byte」，**怎麼比兩個元素**由第 4 個參數——你的函式——決定。這種「把自己的函式交給別人，讓別人在適當時候呼叫」的用法叫 **callback（回呼）**。

- 參數是 `const void *`：`qsort` 不知道元素是什麼型別，只能給你一個「指向某個東西」的指標；`const` 表示你不該改它。比較函式自己轉回 `const int *` 再取值。
- 回傳值的約定：負數＝`a` 排前面、0＝相等、正數＝`a` 排後面。`cmp_int_desc` 把參數對調，就變成由大到小。
- **為什麼不寫 `return x - y;`**：`badcmp.c`（檔案：[`badcmp.c`](../small-project/s1-10-struct-fnptr/examples/fnptr/badcmp.c)）完整原始碼：

```c
/* badcmp.c：比較函式寫成 a - b，遇到極端值會溢位，排序就錯了 */
#include <stdio.h>
#include <stdlib.h>
static int cmp_sub(const void *a, const void *b)
{
	return *(const int *)a - *(const int *)b;
}
int main(void)
{
	int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
	size_t n = sizeof(v) / sizeof(v[0]);
	qsort(v, n, sizeof(v[0]), cmp_sub);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	return 0;
}
```

```text
$ gcc -Wall -Wextra badcmp.c -o badcmp && ./badcmp
-7 0 5 42 2147483647 -2147483648
```

  最小的 −2147483648 被排到最後。例如比 `2147483647` 和 `-2147483648`：相減是 4294967295，超出 `int` 範圍，有號溢位（[第 2 課第八節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#八溢位無號回繞有號是未定義行為)），本機實際得到 −1，`qsort` 就以為前者比較小。`(x > y) - (x < y)` 只會算出 1−0、0−0、0−1，不可能溢位。

### 操作表：裝滿函式指標的 `struct`

把好幾個相關的函式指標放進同一個 `struct`，就是一張**操作表（operations table）**。呼叫的程式碼只認得這張表的形狀，不認得背後是哪個實作——換一張表，就換了一個「後端」。這是 C 寫物件導向介面的標準做法。

`devread.c`（檔案：[`devread.c`](../small-project/s1-10-struct-fnptr/examples/devops/devread.c)）模仿 kernel 的 `/dev/zero`、`/dev/null`，完整原始碼：

```c
/* devread.c：操作表——同一段程式碼，換一張函式指標表就換了「裝置」 */
#include <stdio.h>
#include <string.h>

struct dev_ops {
	const char *name;
	size_t (*read)(unsigned char *buf, size_t n);
};

static size_t zero_read(unsigned char *buf, size_t n)	/* 像 /dev/zero */
{
	memset(buf, 0, n);
	return n;
}

static size_t count_read(unsigned char *buf, size_t n)	/* 每次接著上次的數 */
{
	static unsigned char next;

	for (size_t i = 0; i < n; i++)
		buf[i] = next++;
	return n;
}

static size_t null_read(unsigned char *buf, size_t n)	/* 像 /dev/null：讀到的永遠是 EOF */
{
	(void)buf;
	(void)n;
	return 0;
}

static const struct dev_ops devices[] = {
	{ .name = "zero",  .read = zero_read },
	{ .name = "count", .read = count_read },
	{ .name = "null",  .read = null_read },
};

static const struct dev_ops *find_dev(const char *name)
{
	for (size_t i = 0; i < sizeof(devices) / sizeof(devices[0]); i++)
		if (strcmp(devices[i].name, name) == 0)
			return &devices[i];
	return NULL;
}

int main(int argc, char *argv[])
{
	const struct dev_ops *dev;
	unsigned char buf[8];

	if (argc != 2) {
		fprintf(stderr, "usage: devread DEVICE\n");
		return 2;
	}
	dev = find_dev(argv[1]);
	if (!dev) {
		fprintf(stderr, "devread: no such device '%s'\n", argv[1]);
		return 1;
	}
	for (int round = 0; round < 2; round++) {	/* 讀兩次，每次最多 8 byte */
		size_t got = dev->read(buf, sizeof(buf));

		printf("%s: read %zu:", dev->name, got);
		for (size_t i = 0; i < got; i++)
			printf(" %02x", buf[i]);
		putchar('\n');
	}
	return 0;
}
```

- `count_read` 裡的 `static unsigned char next;`：函式裡的 `static`，值留到下一次呼叫（[第 6 課第五節〈函式裡的 `static`：不放堆疊，值留到下一次〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#函式裡的-static不放堆疊值留到下一次)），所以第二次讀接著第一次的數。
- `devices[]` 是 `static const`：`const` 加在**這張表（變數）**上，上面的 `struct dev_ops { … }` 是型別定義，不加。操作表在執行時不需要改，宣告成 `const` 後，執行時它在唯讀的記憶體裡——表裡存的是函式位址，PIE 要等載入時才填得進去，所以 gcc 把它放在 `.data.rel.ro`（不是 `.rodata`），由 `ld.so` 填完後改成唯讀。

> 課後討論：[第十節第 4 章〈操作表的 `const` 加在哪、放在哪〉](#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)

**① 三個裝置：同一段 `main`，行為各不相同**

```text
$ gcc -Wall -Wextra devread.c -o devread
$ ./devread zero; echo "exit=$?"    # 像 /dev/zero：讀到的全是 0
zero: read 8: 00 00 00 00 00 00 00 00
zero: read 8: 00 00 00 00 00 00 00 00
exit=0
```

- 兩次都讀到 8 個 0。

```text
$ ./devread count; echo "exit=$?"   # 每次讀接著上次的數
count: read 8: 00 01 02 03 04 05 06 07
count: read 8: 08 09 0a 0b 0c 0d 0e 0f
exit=0
```

- 第 2 行從 `08` 接著數：`next` 是函式裡的 `static`。

```text
$ ./devread null; echo "exit=$?"    # 像 /dev/null：讀到 0 byte，也就是 EOF
null: read 0:
null: read 0:
exit=0
```

- 讀到 0 個 byte——`read` 回傳 0 就是 EOF（[第 8 課第三節](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#三讀到-eofgetc-為什麼回傳-int)）。

**② 沒有這個裝置、沒給參數**

```text
$ ./devread tty; echo "exit=$?"
devread: no such device 'tty'
exit=1
$ ./devread; echo "exit=$?"
usage: devread DEVICE
exit=2
```

- `find_dev` 找遍整張表沒找到，回傳 `NULL`。

**這張表在說什麼**：`main` 裡沒有任何一行寫著 `zero`、`count` 或 `null`，也沒有 `if (strcmp(name, "zero") == 0) … else if …`。要加一個新裝置（例如 `random`），只要寫一個 `random_read`、在 `devices[]` 加一列，`main` 一個字都不用改。這正是 [good taste 準則第 3 條〈資料結構優先〉](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先)：把「有哪些選擇」放進資料（表格），程式碼只剩一條通用的路徑。

**kernel 的版本：`struct file_operations`**。本機 `include/linux/fs.h` 第 1926 行起（節錄前幾個欄位）：

```c
struct file_operations {
	struct module *owner;
	fop_flags_t fop_flags;
	loff_t (*llseek) (struct file *, loff_t, int);
	ssize_t (*read) (struct file *, char __user *, size_t, loff_t *);
	ssize_t (*write) (struct file *, const char __user *, size_t, loff_t *);
	ssize_t (*read_iter) (struct kiocb *, struct iov_iter *);
	ssize_t (*write_iter) (struct kiocb *, struct iov_iter *);
	/* ……後面還有 poll、unlocked_ioctl、mmap、open、release 等幾十個 */
```

- 每個欄位都是一個函式指標，對應一個系統呼叫。你在使用者空間 `read(fd, buf, n)`，kernel 找到那個 fd 對應的 `struct file`，再呼叫它的 `f_op->read`（或 `read_iter`）——是哪個驅動程式的函式，看當初開的是哪個裝置。`/dev/zero` 和 `/dev/null` 在 kernel 原始碼的 `drivers/char/mem.c` 裡各有一張這樣的表（本機只有標頭檔，沒有這個檔案，第 ② 站和 D 段再實際讀）。
- `char __user *` 的 `__user` 是給靜態檢查工具 sparse 看的標記：「這是使用者空間的位址，不能直接讀」，編譯時是空的。
- 驅動程式裡填表也是用 `.read = xxx_read,` 這種指定欄位名的寫法，沒填的欄位是 `NULL`，kernel 呼叫前會先檢查。
- **操作表為什麼要 `const`**：函式指標是攻擊者最想改的東西——如果能把某張表的 `read` 改成指向自己的程式碼，下一次 `read()` 就會執行它。表放在唯讀記憶體裡，就算有記憶體越界寫入的 bug 也改不了。kernel 的操作表幾乎都宣告成 `static const struct file_operations …`。

> 課後討論：[第十節第 4 章〈操作表的 `const` 加在哪、放在哪〉](#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)（含 kernel 標頭檔裡的實例）

### 組合語言：間接呼叫 `call *`

`indirect.c`（檔案：[`indirect.c`](../small-project/s1-10-struct-fnptr/examples/fnptr/indirect.c)）完整原始碼：

```c
/* indirect.c：透過函式指標呼叫，組語是 call／jmp 到暫存器或記憶體裡的位址 */
int apply(int (*f)(int, int), int a, int b)
{
	return f(a, b);
}

struct ops {
	int (*open)(void);
	int (*read)(char *buf, int n);
};

struct dev {
	const char *name;
	const struct ops *ops;
};

int dev_read(struct dev *d, char *buf, int n)
{
	return d->ops->read(buf, n);
}
```

**① `-O0` 的 `apply`：`call *%rcx`**（`gcc -O0 -S -fno-asynchronous-unwind-tables -fcf-protection=none indirect.c`）

```asm
apply:
	pushq	%rbp
	movq	%rsp, %rbp
	subq	$16, %rsp
	movq	%rdi, -8(%rbp)        # 把 f 存到堆疊
	movl	%esi, -12(%rbp)       # a
	movl	%edx, -16(%rbp)       # b
	movl	-16(%rbp), %edx
	movl	-12(%rbp), %eax
	movq	-8(%rbp), %rcx        # %rcx = f（函式的位址）
	movl	%edx, %esi            # 第 2 個參數 = b
	movl	%eax, %edi            # 第 1 個參數 = a
	call	*%rcx                 # 呼叫 %rcx 裡存的位址
	leave
	ret
```

- 一般的 `call add` 後面是固定的位址；`call *%rcx` 的 `*` 表示「跳到 `%rcx` **裡面存的**位址」，叫**間接呼叫（indirect call）**。這就是函式指標的全部：位址放在暫存器或記憶體裡，執行時才讀出來。

**② `-O2`：`jmp *` 與兩層的 `d->ops->read`**（`gcc -O2 -S …`）

```asm
apply:
	movq	%rdi, %rax            # %rax = f
	movl	%esi, %edi            # 參數往前挪：a 變成第 1 個
	movl	%edx, %esi            # b 變成第 2 個
	jmp	*%rax                 # 直接跳過去（不是 call）
dev_read:
	movq	%rdi, %rax            # %rax = d
	movq	%rsi, %rdi            # buf 變成第 1 個參數
	movl	%edx, %esi            # n 變成第 2 個參數
	movq	8(%rax), %rax         # %rax = d->ops（ops 在 struct dev 的偏移 8）
	jmp	*8(%rax)              # 跳到 d->ops->read（read 在 struct ops 的偏移 8）
```

- **新觀念：尾呼叫（tail call）**。`return f(a, b);` 是函式的最後一件事，`f` 的回傳值就是 `apply` 的回傳值。這時不必 `call` 再 `ret`：直接 `jmp` 過去，`f` 執行完的 `ret` 會直接回到**呼叫 `apply` 的人**那裡（返回位址還是 `apply` 被呼叫時推的那個）。`-O2` 做這個最佳化，省一層堆疊框。
- `dev_read` 看得出兩層偏移：`8(%rax)` 先讀出 `d->ops`（`name` 佔偏移 0～7），`*8(%rax)` 再從表裡讀出 `read` 的位址跳過去（`open` 佔 0～7）。**每多一層 `->` 就多一次記憶體讀取**；kernel 的 `file->f_op->read_iter(...)` 在組合語言裡就是這個樣子。

---

## 八、本課用到的工具、選項與完整清單

### `gcc`：本課用到的選項

這裡只列本課用到的 10 個；`gcc` 的選項有上千個，完整清單見 `man gcc`。警告選項的分組見 [第 2 課第九節〈`gcc`：本課用到的選項〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#gcc本課用到的選項)。

| 選項 | 做什麼 | 本課在哪 |
|---|---|---|
| `-Wpadded` | `struct` 裡補了 padding 就警告；不在 `-Wall`／`-Wextra` 裡 | 第二節 `layout.c` |
| `-Waddress-of-packed-member` | 取 packed 欄位的位址時警告；預設就開 | 第二節 `packed.c` |
| `-Woverflow` | 常數存進放不下的型別（含位元欄位）時警告；預設就開 | 第二節 `bitfield.c` |
| `-Wswitch` | 對 `enum` 做 `switch`、沒有 `default`、又漏了某個值時警告；`-Wall` 包含 | 第五節 `enum.c` |
| `-Wdiscarded-qualifiers` | 把 `const`／`volatile` 指標交給沒有修飾詞的指標時警告；預設就開（C） | 第六節 `qualifier.c` |
| `-Wpedantic` | 嚴格照 ISO C 檢查，GNU 擴充與非標準轉換都警告 | 第七節 `fnptr.c` 的說明 |
| `-fcf-protection=none` | 不產生 `endbr64` 等控制流程保護指令（Ubuntu 預設是 `full`） | 第三、六、七節的組合語言 |
| `-fno-asynchronous-unwind-tables` | 不產生 `.cfi_*` 指示詞 | 同上 |
| `-S`、`-O0`／`-O2` | 只編到組合語言；最佳化等級（[〈gcc最佳化等級〉](./gcc最佳化等級-O0到O3差在哪.md)） | 同上 |

### C 語言：本課的關鍵字與運算子

| 名稱 | 做什麼 | 本課在哪 |
|---|---|---|
| `struct`、`union`、`enum` | 三種自訂型別 | 第二、四、五節 |
| `typedef` | 型別別名 | 第五節 |
| `const`、`volatile` | 型別修飾詞，C17 全部 4 個裡的 2 個（另外是 `restrict`、`_Atomic`） | 第六節 |
| `.`、`->` | 存取欄位；`p->m` 就是 `(*p).m` | 第二節 |
| `_Alignof`（`alignof`）、`_Alignas`（`alignas`） | 查詢對齊；指定對齊（例如 `_Alignas(16) char buf[64];`，本課沒用到） | 第二節 |
| `.欄位 = 值` | 指定欄位名的初始化（C99） | 第二、七節 |

### 標頭檔與函式

| 名稱 | 標頭檔 | 本課用途 |
|---|---|---|
| `offsetof` | `<stddef.h>` | 欄位的偏移 |
| `qsort` | `<stdlib.h>` | 用 callback 排序，`man 3 qsort`；同一類的還有 `bsearch`（二分搜尋，也收比較函式，`man 3 bsearch`） |
| `memset`、`memcpy`、`strcmp` | `<string.h>` | 填 byte、複製 byte、比字串 |
| `uint32_t` 等 | `<stdint.h>` | 固定寬度整數（[第 9 課第八節〈標頭檔與函式〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#標頭檔與函式)） |

### GNU C 的屬性（attribute）

本課只用到 `__attribute__((packed))` 這 1 個。型別屬性還有 `aligned(N)`（提高對齊，kernel 用來讓資料對齊快取線）、`may_alias`、`designated_init`（強制只能用 `.欄位 =` 初始化，kernel 的操作表有用）等十幾個；函式、變數、型別各有一組，完整清單見 GCC 手冊〈Common Type Attributes〉〈Common Function Attributes〉〈Common Variable Attributes〉三節（`info gcc`，或 gcc.gnu.org 的線上手冊）。

### x86 指令

本課新出現 2 種寫法：`call *<暫存器或記憶體>`、`jmp *<暫存器或記憶體>`（間接呼叫、間接跳躍，`*` 表示「目的位址存在這裡面」）；其餘（`movl`、`movzbl`、`movslq`、`leaq`、`andl`、`orl`、`shrq`、`imulq`）都在第 4、5、9 課出現過。完整指令清單見 Intel《Intel 64 and IA-32 Architectures Software Developer's Manual》第 2 卷。

---

## 九、動手作業

作業在 [`small-project/s1-10-struct-fnptr/README.md`](../small-project/s1-10-struct-fnptr/README.md)：手算一個封包 `struct` 的版面並重排、讀懂 `const` 與函式指標的宣告、從組合語言反推 `struct` 的版面、預測 `union` 的輸出，最後用操作表寫一支可以換輸出格式（`text`／`csv`／`json`）的 `report`。

## 十、課後討論

課堂中的追問與延伸討論集中在這一節，正文被問到的地方放一行連結指過來。

- [第 1 章](#1-描述硬體暫存器是什麼遮罩看的是值不是位址所以不受端序影響)：「描述硬體暫存器」是什麼：遮罩看的是值、不是位址，所以不受端序影響
- [第 2 章](#2-set_group-的組合語言逐條看讀改寫的-6-步與每一步的值)：`set_group` 的組合語言逐條看：讀—改—寫的 6 步與每一步的值
- [第 3 章](#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)：`volatile` 不做什麼：不能合併、不保證原子性、不保證多核心之間的順序
- [第 4 章](#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)：操作表的 `const` 加在哪、放在哪：加在變數上，載入後才變唯讀
- [第 5 章](#5-union-的成員大小不必相等全部從偏移-0-開始大小是最大的成員補到對齊)：`union` 的成員大小不必相等：全部從偏移 0 開始，大小是最大的成員補到對齊

### 1. 「描述硬體暫存器」是什麼：遮罩看的是值、不是位址，所以不受端序影響

> 2026-11-15 課後提問：
> - 「kernel 描述硬體暫存器時大多不用位元欄位——什麼叫做描述硬體暫存器，為什麼說的跟位元欄位有關」
> - 「所以用 mask 就是因為反正我都是從低位址開始讀寫，所以不管大小端序都沒差？」
> - 「`0xff` 不就是最低 8 個位址的遮罩嗎？為什麼大端序、小端序讀出來會一樣？」
> - 「你這邊指的暫存器是什麼的暫存器？」
>
> 正文出處：[第二節〈位元欄位：讓編譯器替你做位移與遮罩〉](#位元欄位讓編譯器替你做位移與遮罩)最後一點「為什麼 kernel 描述硬體暫存器時大多不用位元欄位」。

**結論：遮罩（`&`、`>>`）是對 CPU 暫存器裡的「值」運算，值沒有位址，所以跟端序無關；位元欄位的「第幾位」是編譯器挑的，編譯器挑的時候會參考端序。裝置的版面是硬體寫死的，所以 kernel 用遮罩，把第幾位寫死在程式碼裡。**

> 硬體暫存器、`readl()`、驅動程式屬於 K 站的內容，這一章只講到讀懂正文那一句需要的程度。

#### 1-1. 兩種「暫存器」：CPU 的與裝置的

正文那一句的「硬體暫存器」不是[第 4 課第二節〈暫存器：CPU 裡的 16 個變數〉](./x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.md#二暫存器cpu-裡的-16-個變數)的 `%eax`，是**周邊裝置**（網卡、序列埠、GPIO 控制器）開放給 CPU 讀寫的暫存器。

| | CPU 的暫存器（`%eax`） | 裝置的暫存器 |
|---|---|---|
| 在哪裡 | CPU 裡面 | 裝置上 |
| 有沒有位址 | **沒有**，用名字指定 | **有**，CPU 透過一個位址讀寫它，跟讀寫記憶體一樣 |
| 跟端序有沒有關 | 沒有，裡面只有一個值 | 有，從位址讀進來時要決定哪個 byte 在前 |
| 每一位的意義誰規定 | 沒人規定，放什麼就是什麼 | 晶片的資料手冊（datasheet） |

裝置暫存器通常是 32 位元，每一位或每一段各有意義。一個**虛構**的序列埠控制暫存器：

```text
位元：  31 ............ 8   7 ...... 4   3   2   1   0
意義：       保留            鮑率除數    中斷 收  送  啟用
```

「描述」這個暫存器，就是在 C 程式裡寫下「這 32 位元怎麼切、每一段叫什麼名字」，讓程式碼可以用名字讀寫某一段——跟[第 9 課第三節〈取出一段欄位：先位移、再遮罩〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#取出一段欄位先位移再遮罩)從 `st_mode` 取權限是同一個問題。C 有兩種寫法：

| 寫法 | 誰決定每段放在第幾位 |
|---|---|
| 遮罩＋位移：`#define BAUD_MASK GENMASK(7, 4)`，`(reg & BAUD_MASK) >> 4` | **你**，寫死在程式碼裡 |
| 位元欄位：`struct { unsigned enable:1; unsigned tx:1; … unsigned baud:4; }` | **編譯器** |

位元欄位寫起來比較好看，所以才會問「為什麼不用它」。答案就在「誰決定」那一欄：

- 硬體的版面是死的：資料手冊說除數在第 4～7 位，就一定是第 4～7 位。
- 位元欄位從最低位還是最高位開始放，C 標準交給實作決定（implementation-defined）。正文的 `bitfield.c` 實測 gcc 在 x86-64 從最低位開始放；在大端序架構上 gcc 習慣從最高位開始放（**未實測**，本機沒有大端序的交叉編譯器）。換一個架構，`enable` 就可能從第 0 位跑到第 31 位。
- 另一個理由（**未實測**，屬 K 站）：寫一個位元欄位，編譯器產生的是「讀出整個單位、改幾位、寫回去」，一次讀寫幾個 byte 也由它決定。有些裝置暫存器只准用 32 位元存取，或者讀一次就會清掉狀態；用遮罩，讀寫幾次、寬度多少都由你明確寫出來。

只在 kernel 內部用、不跟外界交換的旗標，讀寫都是同一個編譯器編出來的，放在哪一位都無所謂，所以位元欄位在那裡很常見。

#### 1-2. 「第幾位」是值的概念，「低位址」是記憶體的概念

容易混在一起的兩件事：

- **第幾位（bit 0～31）講的是「值」**：bit 0 代表 1，bit 4 代表 16，是數學上的定義，跟記憶體無關。`0xff` 就是 255，它的 bit 0～7 是 1，**裡面沒有任何位址**。真要換算成位址，8 個位元也只是 1 個 byte，也就是 1 個位址，不是 8 個。
- **端序講的是「記憶體」**：一個多 byte 的值存進記憶體時，哪個 byte 放在低位址（[第 2 課第三節〈位元組順序（endianness）〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)）。

`x & 0xff` 分兩步做，端序只出現在第一步：

```text
                大端序機器                    小端序機器（x86）
記憶體        位址 100 101 102 103          位址 100 101 102 103
                    12  34  56  78                78  56  34  12
                     │                             │
① 載入        CPU 依「自己的」端序把 4 個 byte 組成一個值
                     ▼                             ▼
CPU 暫存器        0x12345678                    0x12345678     ← 兩邊一樣
                     │                             │
② & 0xff          0x78                          0x78           ← 暫存器裡沒有位址
```

位址 100～103 是示意；小端序那一欄的 byte 順序就是下面 `value_bytes.c` 印出的 `78 56 34 12`，大端序那一欄是照定義畫的（**未實測**）。這張圖要看的重點：端序在 ① 載入時就處理掉了，② 的遮罩面對的只是一個值。十進位的比喻：1234 不管從左寫還是從右寫，個位數都是 4；`1234 % 10` 是對數字運算，不是對紙上的格子運算。

`value_bytes.c`（檔案：[`value_bytes.c`](../small-project/s1-10-struct-fnptr/examples/endian-mask/value_bytes.c)）完整原始碼：

```c
/* value_bytes.c：對值做遮罩 vs 透過指標一格一格看記憶體 */
#include <stdio.h>

int main(void)
{
	unsigned int v = 0x12345678;
	unsigned char *b = (unsigned char *)&v;

	printf("v & 0xff        = 0x%x\n", v & 0xff);
	printf("(v >> 24) & 0xff = 0x%x\n", (v >> 24) & 0xff);
	printf("bytes in memory: %02x %02x %02x %02x\n", b[0], b[1], b[2], b[3]);
	return 0;
}
```

```text
$ gcc -Wall -Wextra value_bytes.c -o value_bytes && ./value_bytes
v & 0xff        = 0x78
(v >> 24) & 0xff = 0x12
bytes in memory: 78 56 34 12
```

- 前兩行是**對值運算**：C 的語意保證在大端序機器上也印 `0x78`、`0x12`。
- 第 3 行是**透過指標看記憶體**，這才跟端序有關：x86 是小端序，低位址放 `78`；大端序機器會印 `12 34 56 78`（未實測）。

#### 1-3. 組合語言：兩種「取低 8 位」

`lowbyte.c`（檔案：[`lowbyte.c`](../small-project/s1-10-struct-fnptr/examples/endian-mask/lowbyte.c)）完整原始碼：

```c
/* lowbyte.c：對值做遮罩 vs 讀最低位址的那個 byte */
unsigned int low_by_mask(unsigned int *p)
{
	return *p & 0xff;		/* 對值做遮罩 */
}

unsigned int low_by_addr(unsigned int *p)
{
	return *(unsigned char *)p;	/* 讀最低位址的那個 byte */
}
```

```text
$ gcc -O0 -S -fno-asynchronous-unwind-tables lowbyte.c -o - | grep -v -e '^\s*\.' -e '^[0-9]:'
low_by_mask:
	endbr64
	pushq	%rbp
	movq	%rsp, %rbp
	movq	%rdi, -8(%rbp)
	movq	-8(%rbp), %rax
	movl	(%rax), %eax
	movzbl	%al, %eax
	popq	%rbp
	ret
low_by_addr:
	endbr64
	pushq	%rbp
	movq	%rsp, %rbp
	movq	%rdi, -8(%rbp)
	movq	-8(%rbp), %rax
	movzbl	(%rax), %eax
	movzbl	%al, %eax
	popq	%rbp
	ret
```

- `grep -v` 濾掉組譯器指示（以 `.` 開頭的行）和 `0:`～`4:` 這種屬於檔尾附註區段的標籤，只留指令。
- `low_by_mask`：輸出第 7 行 `movl (%rax), %eax` 從位址 `p` 讀 **4 byte**，拼成一個值放進 `%eax`（端序在這一步處理掉）；第 8 行 `movzbl %al, %eax` 只留 `%eax` 的低 8 位、上面補 0，就是 `& 0xff`（gcc 用它代替 `andl $255`，結果一樣）。
- `low_by_addr`：輸出第 17 行 `movzbl (%rax), %eax` 直接到位址 `p` 讀 **1 byte**。讀到的是最低位址那一格，小端序是 `0x78`、大端序是 `0x12`（未實測）。**只有這一種受端序影響。**
- 兩個函式後面多一次 `movzbl %al, %eax` 是 `-O0` 把結果轉成 `unsigned int` 回傳時做的，不影響結論。

#### 1-4. 串起來：驅動程式讀一個裝置暫存器

```text
裝置的暫存器（有位址）
   │
   │ ① readl(位址)：從那個位址讀 4 byte，依「裝置」規定的端序拼成值
   ▼
CPU 的暫存器（沒有位址，只有值）
   │
   │ ② & GENMASK(7, 4)、>> 4：在值上取第 4～7 位
   ▼
鮑率除數
```

- 端序只出現在 ①：裝置有位址，才有「哪個 byte 在前」的問題。裝置規定的端序可能跟 CPU 不同，`readl()` 負責轉好（K 站）。
- 遮罩在 ②，面對的是值，跟端序無關。
- 位元欄位的問題也在 ②：「哪幾位叫 `baud`」由編譯器挑，不一定對得上資料手冊。

**一句話：裝置暫存器有位址，讀進來時要管端序；CPU 暫存器沒有位址，遮罩在那裡做，所以不用管。**

### 2. `set_group` 的組合語言逐條看：讀—改—寫的 6 步與每一步的值

> 2026-11-15 課後提問：「無法理解 set_group 的組語是怎麼運作的」
> 正文出處：[第三節〈組合語言怎麼存取 `struct` 的欄位〉](#三組合語言怎麼存取-struct-的欄位)的「**`set_group`：位元欄位寫入**」——正文每條指令只有一行註解，這一章用 gdb 一條一條跑，把每一步的值印出來。

**結論：這 6 條指令就是[第 9 課第三節〈實驗：四個動作〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#實驗四個動作)的「先清除、再設定」——截成 3 位 → 左移到定位 → 讀出整個 byte → 清掉舊的 → 放進新的 → 寫回。**

#### 2-1. 要做什麼：把 `v` 塞進第 3～5 位，其他位不動

正文 `access.c` 的 `struct perm` 兩個欄位只佔 6 個位元。下面 2-2 的 `main.c` 宣告了一個 `struct perm p`（`sizeof` 是 4 byte，因為欄位的型別是 `unsigned int`），兩個欄位都放在 **`p` 的第 0 個 byte**（`p` 開頭位址的那一個 byte）裡；`p` 的第 1～3 個 byte 沒有用到，`set_group` 也不會碰。

**這一章說的「byte」，都是指 `p` 的第 0 個 byte。** `set_group` 的參數也叫 `p`，它是指向 `main` 那個 `p` 的指標（`&p`），所以在 `set_group` 裡 `(%rdi)` 讀寫的，就是 `main` 那個 `p` 的第 0 個 byte。

```text
p 的第 0 個 byte：  第 7 6 │ 5 4 3 │ 2 1 0
                   (沒用) │ group │ other
```

`p->group = v` 要把 `v` 放進第 3～5 位，而且 `other`（第 0～2 位）和沒用到的第 6、7 位都不能被改到。

> **注意：第 6、7 位沒有人設定過，裡面是殘留值。** `main.c` 的 `{ .other = 5, .group = 2 }` 只設定了第 0～5 位；第 6、7 位不屬於任何欄位，初始化不管它，`p` 又是堆疊上的區域變數，所以那兩位是**那塊堆疊記憶體之前留下來的值**，不是程式寫進去的。本機這次跑剛好是 `11`，換一台機器、改一下程式都可能不同。下面看到 `0xd5` 最上面的 `11` 時，不必去想「它為什麼是 11」——它沒有意義，重點是 `set_group` **沒有改動它**。

#### 2-2. 實際跑一次：`other = 5`、`group = 2`，呼叫 `set_group(&p, 14)`

`main.c`（檔案：[`main.c`](../small-project/s1-10-struct-fnptr/examples/access/main.c)）完整原始碼，跟正文的 `access.c`（檔案：[`access.c`](../small-project/s1-10-struct-fnptr/examples/access/access.c)，原始碼見[第三節](#三組合語言怎麼存取-struct-的欄位)）一起編譯；14（`1110`₂）故意放不進 3 個位元：

```c
/* main.c：呼叫 access.c 的 set_group，看那個 byte 前後的值 */
#include <stdio.h>
#include <string.h>

struct perm {
	unsigned int other : 3;
	unsigned int group : 3;
};

void set_group(struct perm *p, unsigned int v);

int main(void)
{
	struct perm p = { .other = 5, .group = 2 };
	unsigned char b;

	memcpy(&b, &p, 1);
	printf("before: byte = 0x%02x\n", b);
	set_group(&p, 14);	/* 14 = 1110₂，放不進 3 位 */
	memcpy(&b, &p, 1);
	printf("after:  byte = 0x%02x, other = %u, group = %u\n", b, p.other, p.group);
	return 0;
}
```

**① 編譯與執行：`group` 變成 6，`other` 沒被動到**

```text
$ gcc -O2 -fcf-protection=none -c access.c     # access.c 照正文用 -O2 編，set_group 的指令跟正文一樣
$ gcc -O0 -g main.c access.o -o sg
$ ./sg
before: byte = 0xd5
after:  byte = 0xf5, other = 5, group = 6
```

- 印的是 `p` 的第 0 個 byte（`memcpy` 把它複製到 `b`）。`0xd5` 平常寫成 `1101 0101`₂；這裡照欄位的邊界改成 2＋3＋3 分組，寫成 `11 010 101`₂，是同一串位元：`other` ＝ `101`（5）、`group` ＝ `010`（2）。
- 最上面的 `11` 是**殘留值**（見 2-1 的注意），不是程式設定的。
- `0xf5` ＝ `11 110 101`₂：只有中間 3 位變成 `110`（6），`other` 和殘留的 `11` 都沒變。

**② 用 gdb 一條一條執行**

`set_group.gdb`（檔案：[`set_group.gdb`](../small-project/s1-10-struct-fnptr/examples/access/set_group.gdb)）完整內容：

```text
# set_group.gdb：停在 set_group，每執行一條指令就印出相關的暫存器與那個 byte
break set_group
run
printf "start: esi=%#x  byte=%#x\n", $esi, *(unsigned char *)$rdi
stepi
printf "andl $7:      esi=%#x\n", $esi
stepi
printf "leal:         eax=%#x\n", $eax
stepi
printf "movzbl:       esi=%#x\n", $esi
stepi
printf "andl $-57:    esi=%#x\n", $esi
stepi
printf "orl:          esi=%#x\n", $esi
stepi
printf "movb:         byte=%#x\n", *(unsigned char *)$rdi
continue
```

（`stepi` 執行一條機器指令；`printf` 印暫存器時寫 `$esi`、`$eax`，`*(unsigned char *)$rdi` 是讀位址 `p` 那個 byte。gdb 命令的完整清單見 [gdb完整命令參考](./gdb完整命令參考.md)。）

```text
$ gdb -q -batch -x set_group.gdb ./sg
Breakpoint 1 at 0x1240
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, 0x0000555555555240 in set_group ()
start: esi=0xe  byte=0xd5
0x0000555555555243 in set_group ()
andl $7:      esi=0x6
0x000055555555524a in set_group ()
leal:         eax=0x30
0x000055555555524d in set_group ()
movzbl:       esi=0xd5
0x0000555555555250 in set_group ()
andl $-57:    esi=0xc5
0x0000555555555252 in set_group ()
orl:          esi=0xf5
0x0000555555555255 in set_group ()
movb:         byte=0xf5
before: byte = 0xd5
after:  byte = 0xf5, other = 5, group = 6
[Inferior 1 (process 17762) exited normally]
```

- `0x…in set_group ()` 那幾行是 gdb 每次 `stepi` 後自己印的目前位址；我們要看的是自己 `printf` 的那幾行。
- `printf` 裡的 `byte=` 是 `*(unsigned char *)$rdi`：`%rdi` 是參數 `p`（也就是 `main` 的 `&p`），所以印的是 `p` 的第 0 個 byte。
- `start:` 那行：進函式時 `%esi` ＝ `0xe`（14，第 2 個參數 `v`），`p` 的第 0 個 byte 是 `0xd5`。

#### 2-3. 逐條對照（換成二進位）

進函式時 `%rdi` ＝ `p`（第 1 個參數）、`%esi` ＝ `v`（第 2 個參數，[第 5 課第五節](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#五參數與回傳值放哪裡)）。

| # | 指令 | 做什麼 | 結果（二進位） |
|---|---|---|---|
| 0 | （進來時） | `v` ＝ 14；`p` 的第 0 個 byte | `v` ＝ `0000 1110`；`p` 的第 0 個 byte ＝ `11 010 101`（`11` 是殘留值） |
| 1 | `andl $7, %esi` | `v &= 7`：欄位只有 3 位，只留低 3 位 | `%esi` ＝ `0000 0110`（6） |
| 2 | `leal 0(,%rsi,8), %eax` | `%eax = v * 8`，也就是 `v << 3`，推到第 3～5 位 | `%eax` ＝ `00 110 000`（`0x30`） |
| 3 | `movzbl (%rdi), %esi` | 讀 `p` 的第 0 個 byte，上面補 0 | `%esi` ＝ `11 010 101`（`0xd5`） |
| 4 | `andl $-57, %esi` | `& 0xc7`：清掉第 3～5 位，其他保留 | `%esi` ＝ `11 000 101`（`0xc5`） |
| 5 | `orl %eax, %esi` | `|` 把新的 group 放進去 | `%esi` ＝ `11 110 101`（`0xf5`） |
| 6 | `movb %sil, (%rdi)` | 把 `%esi` 的最低 8 位寫回 `p` 的第 0 個 byte | `p` 的第 0 個 byte ＝ `11 110 101`（`0xf5`） |

每一列對照 2-2 的 gdb 輸出（第 0 列是 `start:`，第 1～6 列依序是 `andl $7:`～`movb:`）：

- **第 1 列為什麼要 `& 7`**：14 是 `1110`，有 4 位，不截掉就會蓋到第 6 位。截成低 3 位 `110`（6），所以最後 `group = 6`——跟正文[〈位元欄位〉](#位元欄位讓編譯器替你做位移與遮罩)`bitfield.c` 的「存 9 讀回 1」同一件事。
- **第 2 列為什麼用 `lea`**：`lea` 只算「位移＋基底＋索引×比例」的公式、不讀記憶體（[第 4 課第四節〈`lea` 被拿來做算術〉](./x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.md#lea-被拿來做算術)）；`0(,%rsi,8)` ＝ `0 + %rsi × 8`，等於左移 3。group 從第 3 位開始，所以移 3。
- **第 3 列為什麼只讀 1 個 byte**：兩個欄位都在 `p` 的第 0 個 byte 裡，gcc 只需要碰這一個 byte，第 1～3 個 byte 不讀也不寫。`movzbl` ＝ 讀 byte（`b`）、零擴展（`z`）成 32 位（`l`）。
- **第 4 列的 `-57`**：寫成 32 位元的二補數是 `0xffffffc7`（`objdump -d` 就直接顯示成 `$0xffffffc7`），最低 byte `0xc7` ＝ `1100 0111`₂：第 3～5 位是 0、其他是 1。它就是 `~0x38`，`0x38` ＝ `0011 1000`₂ 正好是 group 那 3 位的遮罩。`&` 一個「要清的位是 0、其他是 1」的數，就只清掉 group。
- **第 5 列**：第 3～5 位已經是 0，`|` 上 `0x30` 就把 `110` 放進去，其他位不受影響。
- **第 6 列**：`%sil` 是 `%rsi` 的最低 8 位（跟[第 4 課〈讀懂實驗一的範例：為什麼寫 `1(%rdi)`、為什麼用 `%dil`〉](./x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.md#讀懂實驗一的範例為什麼寫-1rdi為什麼用-dil)的 `%dil` 同一類）；只寫回 1 個 byte，跟第 3 列只讀 1 個 byte 對稱。

**最上面的 `11`（殘留值）去哪了**：它不屬於任何欄位，第 4 列的遮罩在那兩位是 1，所以原樣保留，寫回去還是 `11`。這就是讀—改—寫的意思：把 `p` 的第 0 個 byte 整個讀出來，只改 group 那 3 位，其他位原封不動地寫回去——也是正文說「另一個 CPU 同時改 `other` 會被蓋掉」的原因：第 3 列到第 6 列之間別人寫進去的值，會被第 6 列用舊的 `other` 蓋回去。

### 3. `volatile` 不做什麼：不能合併、不保證原子性、不保證多核心之間的順序

> 2026-11-16 課後提問：「volatile 不做什麼：……用它來做執行緒同步是錯的。有點看不明白這段話的意思，存取不能省能理解，但不能合併是什麼？另外後面幾句的意思是什麼」
> 正文出處：[第六節〈`volatile`：每一次讀寫都要真的去碰記憶體〉](#volatile每一次讀寫都要真的去碰記憶體)最後的〈`volatile` 不做什麼〉那一段。

**一句話：`volatile` 只約束編譯器——每一次讀寫都照原樣發出指令；指令發出去之後，兩個核心的指令會不會交錯（原子性）、別的核心什麼時候看到這次寫入（順序），它都管不到。**

> 這一章後半用到**執行緒（thread）**，是第 ⑤ 站（並行）才正式教的內容，這裡只先用來把現象跑出來。執行緒是同一支程式裡「同時在跑的好幾條執行流程」，共用同一份全域變數，可以分在不同的 CPU 核心上**真的同時**執行；`pthread_create` 開一條新的執行緒去跑指定的函式，`pthread_join` 等它跑完，編譯要加 `-pthread`。本機 `nproc` 印 `32`（32 個核心）。

#### 3-1. 「不能合併」：好幾次存取不能併成一次

「不能省」是一次都不能少；「不能合併」是好幾次不能**變成一次**。`merge.c`（檔案：[`merge.c`](../small-project/s1-10-struct-fnptr/examples/merge/merge.c)）完整原始碼：

```c
/* merge.c：同樣的讀寫，一般變數會被合併，volatile 不會 */
int x;
volatile int vx;

int read_twice(void)
{
	return x + x;		/* 讀 x 兩次 */
}

int vread_twice(void)
{
	return vx + vx;		/* 讀 vx 兩次 */
}

void add_twice(void)
{
	x += 1;
	x += 1;
}

void vadd_twice(void)
{
	vx += 1;
	vx += 1;
}
```

```sh
gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none merge.c -o -   # 印到螢幕，下面只留指令
```

```asm
read_twice:
	movl	x(%rip), %eax         # 只讀 x 一次
	addl	%eax, %eax            # 自己加自己
	ret
vread_twice:
	movl	vx(%rip), %eax        # 讀第 1 次
	movl	vx(%rip), %edx        # 讀第 2 次
	addl	%edx, %eax
	ret
add_twice:
	addl	$2, x(%rip)           # 兩次 +1 併成一次 +2
	ret
vadd_twice:
	movl	vx(%rip), %eax        # 第 1 次：讀
	addl	$1, %eax              #          加 1
	movl	%eax, vx(%rip)        #          寫回
	movl	vx(%rip), %eax        # 第 2 次：讀
	addl	$1, %eax              #          加 1
	movl	%eax, vx(%rip)        #          寫回
	ret
```

- `read_twice`：C 寫了讀兩次，gcc 推論「兩次之間沒人改 `x`，讀到的一定一樣」，只讀一次。
- `add_twice`：兩次 `+1` **合併**成一次 `addl $2`，中間「`x` 等於舊值 ＋ 1」的那一刻消失了。
- 加了 `volatile` 就讀幾次讀幾次、寫幾次寫幾次。`vx` 如果是硬體暫存器（每讀一次就從裝置拿一筆新資料、寫一次就是一個命令），兩次讀本來就可能不一樣、`+2` 也不能代替兩次 `+1`，合併就錯了。正文 `poke` 刪掉 `reg = 1` 是「省」，這裡是「併」，同一類事。

#### 3-2. 「不保證原子性」：`vcount++` 仍然是三個指令

3-1 的 `vadd_twice` 已經看到：每一個 `vx += 1` 都是**讀、加 1、寫回**三個指令。**原子性（atomicity）**是「這件事要嘛整個做完、要嘛完全沒做，中間不會被別人插進來」。`volatile` 只保證三步都真的做，不會把它們變成不可分割的一步；三個指令之間，別的核心可以插進來。

`lostinc.c`（檔案：[`lostinc.c`](../small-project/s1-10-struct-fnptr/examples/lostinc/lostinc.c)）讓兩條執行緒各把 `vcount` 加 1,000,000 次：

```c
/* lostinc.c：兩個執行緒各把 volatile 的 vcount 加 1,000,000 次，結果卻不到 2,000,000 */
#include <pthread.h>
#include <stdio.h>

#define N 1000000

volatile int vcount;

static void *worker(void *arg)
{
	(void)arg;
	for (int i = 0; i < N; i++)
		vcount++;	/* 讀、加 1、寫回：三步 */
	return NULL;
}

int main(void)
{
	pthread_t t1, t2;

	pthread_create(&t1, NULL, worker, NULL);
	pthread_create(&t2, NULL, worker, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	printf("vcount = %d（應該是 %d）\n", vcount, 2 * N);
	return 0;
}
```

```sh
gcc -Wall -Wextra -O2 -pthread lostinc.c -o lostinc && for i in 1 2 3; do ./lostinc; done   # 跑三次
```

```text
vcount = 1040696（應該是 2000000）
vcount = 1360834（應該是 2000000）
vcount = 1033558（應該是 2000000）
```

- 少了將近一半，而且每次少的不一樣。

少掉的那一次是這樣發生的（假設 `vcount` 是 5）：

| 時間 | 核心 A | 核心 B | 記憶體裡的 `vcount` |
|---|---|---|---|
| 1 | 讀到 5 | | 5 |
| 2 | | 讀到 5 | 5 |
| 3 | 加 1 → 6 | 加 1 → 6 | 5 |
| 4 | 寫回 6 | | 6 |
| 5 | | 寫回 6 | 6 |

- 兩邊各加了一次，結果只多 1。每一步都真的讀寫了記憶體（`volatile` 做到了），問題出在兩邊的三步**交錯**。要解決，得用不可分割的讀—改—寫指令（x86 的 `lock` 前綴，原子操作）或鎖，第 ⑤ 站教。

#### 3-3. 「不保證多核心之間的順序」：寫入緩衝區

`volatile` 保證的是**編譯器**照程式順序發出讀寫指令；指令發出去之後，**CPU** 什麼時候讓別的核心看到，它管不到。CPU 為了快，每個核心有一個**寫入緩衝區（store buffer）**：寫入先放進自己的緩衝區，指令就算做完、接著往下跑，晚一點才真的寫進大家共用的記憶體。所以核心 A 先寫了 `x`，這筆寫入還在 A 的緩衝區裡時，核心 B 去讀 `x`，讀到的還是舊值。

`sb.c`（store buffering，寫入緩衝的經典實驗；檔案：[`sb.c`](../small-project/s1-10-struct-fnptr/examples/storebuf/sb.c)）：兩條執行緒各自「**先寫自己的變數，再讀對方的變數**」，重複 100 萬回合，數「兩邊都讀到 0」的次數：

```c
/* sb.c：store buffering。兩個執行緒各「先寫自己的、再讀對方的」，
 * 照程式順序 r1、r2 不可能同時是 0，但多核心上會發生 */
#include <pthread.h>
#include <stdio.h>

#define ROUNDS 1000000

volatile int x, y, r1, r2;
volatile int go1, go2, done1, done2;

static void *t1(void *arg)
{
	(void)arg;
	for (int i = 1; i <= ROUNDS; i++) {
		while (go1 != i)
			;		/* 等 main 叫我開始第 i 回合 */
		x = 1;			/* 先寫 x */
		r1 = y;			/* 再讀 y */
		done1 = i;
	}
	return NULL;
}

static void *t2(void *arg)
{
	(void)arg;
	for (int i = 1; i <= ROUNDS; i++) {
		while (go2 != i)
			;
		y = 1;			/* 先寫 y */
		r2 = x;			/* 再讀 x */
		done2 = i;
	}
	return NULL;
}

int main(void)
{
	pthread_t a, b;
	int both_zero = 0;

	pthread_create(&a, NULL, t1, NULL);
	pthread_create(&b, NULL, t2, NULL);
	for (int i = 1; i <= ROUNDS; i++) {
		x = 0;
		y = 0;
		go1 = i;		/* 兩個執行緒同時開始 */
		go2 = i;
		while (done1 != i || done2 != i)
			;		/* 等兩邊都做完 */
		if (r1 == 0 && r2 == 0)
			both_zero++;
	}
	pthread_join(a, NULL);
	pthread_join(b, NULL);
	printf("%d 回合裡，r1 和 r2 同時是 0 的有 %d 次\n", ROUNDS, both_zero);
	return 0;
}
```

照程式順序，`r1`、`r2` **不可能同時是 0**：兩條執行緒的「讀」都排在自己的「寫」後面，所以比較晚讀的那一邊，讀的時候兩個寫都已經做了，至少它會讀到 1。

```sh
gcc -Wall -Wextra -O2 -pthread sb.c -o sb && ./sb && ./sb   # 跑兩次
```

```text
1000000 回合裡，r1 和 r2 同時是 0 的有 757 次
1000000 回合裡，r1 和 r2 同時是 0 的有 997 次
```

- 「不可能」的事發生了幾百次。

是不是編譯器把順序搬亂了？看 `t1` 的機器碼：

```sh
objdump -d --no-show-raw-insn sb   # 下面只節錄 t1 裡寫 x、讀 y、存 r1 的三行
```

```text
    12ca:	movl   $0x1,0x2d5c(%rip)        # 4030 <x>
    12d4:	mov    0x2d52(%rip),%eax        # 402c <y>
    12da:	mov    %eax,0x2d48(%rip)        # 4028 <r1>
```

- 第 1 行先寫 `x`，第 2 行再讀 `y`，**順序完全照 C 寫的**：`volatile` 的工作做到了。
- 錯在 CPU：兩個核心的 `x = 1`、`y = 1` 都還在各自的寫入緩衝區裡，兩邊去讀對方的變數，都讀到舊的 0。

圖一：兩邊都讀到 0 的那一回合（順序是一種可能的情況）：

```mermaid
sequenceDiagram
    autonumber
    participant A as 核心 A（t1）
    participant BA as A 的寫入緩衝區
    participant M as 共用記憶體（x=0, y=0）
    participant BB as B 的寫入緩衝區
    participant B as 核心 B（t2）
    A->>BA: x = 1（先放進緩衝區，指令就算做完）
    B->>BB: y = 1（先放進緩衝區）
    A->>M: 讀 y：記憶體裡還是 0，r1 = 0
    B->>M: 讀 x：記憶體裡還是 0，r2 = 0
    BA->>M: 晚一點才寫進 x = 1
    BB->>M: 晚一點才寫進 y = 1
```

重點：第 1、2 步「寫」在程式裡排在前面，也真的先執行了，但它們停在各自的緩衝區；第 3、4 步的「讀」去共用記憶體拿，拿到的是舊值。

要讓 CPU 也守順序，得加**記憶體屏障（memory barrier）**：「在這裡停下來，等我的寫入讓大家都看到，才往下做」。`sb_fence.c`（檔案：[`sb_fence.c`](../small-project/s1-10-struct-fnptr/examples/storebuf/sb_fence.c)）只在兩個「先寫」後面各加一行 `__atomic_thread_fence(__ATOMIC_SEQ_CST);`（GCC 的內建函式，`SEQ_CST` 是最強的那一種屏障），其他跟 `sb.c` 一樣。完整原始碼：

```c
/* sb_fence.c：跟 sb.c 一樣，只在兩個「先寫」後面各加一道記憶體屏障，
 * 等自己的寫入讓別的核心看得到，才去讀對方的 */
#include <pthread.h>
#include <stdio.h>

#define ROUNDS 1000000

volatile int x, y, r1, r2;
volatile int go1, go2, done1, done2;

static void *t1(void *arg)
{
	(void)arg;
	for (int i = 1; i <= ROUNDS; i++) {
		while (go1 != i)
			;		/* 等 main 叫我開始第 i 回合 */
		x = 1;			/* 先寫 x */
		__atomic_thread_fence(__ATOMIC_SEQ_CST);	/* 屏障 */
		r1 = y;			/* 再讀 y */
		done1 = i;
	}
	return NULL;
}

static void *t2(void *arg)
{
	(void)arg;
	for (int i = 1; i <= ROUNDS; i++) {
		while (go2 != i)
			;
		y = 1;			/* 先寫 y */
		__atomic_thread_fence(__ATOMIC_SEQ_CST);	/* 屏障 */
		r2 = x;			/* 再讀 x */
		done2 = i;
	}
	return NULL;
}

int main(void)
{
	pthread_t a, b;
	int both_zero = 0;

	pthread_create(&a, NULL, t1, NULL);
	pthread_create(&b, NULL, t2, NULL);
	for (int i = 1; i <= ROUNDS; i++) {
		x = 0;
		y = 0;
		go1 = i;		/* 兩個執行緒同時開始 */
		go2 = i;
		while (done1 != i || done2 != i)
			;		/* 等兩邊都做完 */
		if (r1 == 0 && r2 == 0)
			both_zero++;
	}
	pthread_join(a, NULL);
	pthread_join(b, NULL);
	printf("%d 回合裡，r1 和 r2 同時是 0 的有 %d 次\n", ROUNDS, both_zero);
	return 0;
}
```

```sh
gcc -Wall -Wextra -O2 -pthread sb_fence.c -o sb_fence && ./sb_fence && ./sb_fence   # 跑兩次
```

```text
1000000 回合裡，r1 和 r2 同時是 0 的有 0 次
1000000 回合裡，r1 和 r2 同時是 0 的有 0 次
```

```sh
objdump -d --no-show-raw-insn sb_fence   # 下面只節錄 t1 裡寫 x、屏障、讀 y 的三行
```

```text
    131a:	movl   $0x1,0x2d0c(%rip)        # 4030 <x>
    1324:	lock orq $0x0,(%rsp)
    132a:	mov    0x2cfc(%rip),%eax        # 402c <y>
```

- 變成 0 次。屏障在機器碼裡是第 2 行的 `lock orq $0x0,(%rsp)`：對堆疊頂端「或上 0」，值不變，真正的作用在 `lock` 前綴——它會先把寫入緩衝區清空。
- `volatile` 不會產生這種指令，所以它管不到 CPU 的順序。

**另一種順序問題（未實測）**：`volatile` 只約束 volatile 變數**彼此之間**的順序，編譯器仍然可以把**一般變數**的讀寫搬到 volatile 存取的前後。例如 `data = 42;`（一般變數）接 `ready = 1;`（volatile），寫 `data` 可能被搬到寫 `ready` 之後，另一個核心看到 `ready` 是 1，卻讀到舊的 `data`。

#### 3-4. 所以「用它做執行緒同步是錯的」

同步要的兩件事，`volatile` 一件都不給：

| 同步要的 | `volatile` 有嗎 | 該用什麼（第 ⑤ 站） |
|---|---|---|
| 讀—改—寫不被插隊（原子性） | 沒有（3-2 的 `lostinc.c`） | 原子操作（`lock` 前綴）、鎖 |
| 別的核心照順序看到我的寫入 | 沒有（3-3 的 `sb.c`） | 記憶體屏障、鎖（鎖裡面就有屏障） |

這就是正文接著引的 kernel 文件 `volatile-considered-harmful` 的論點：共用的資料用鎖和屏障保護。`volatile` 真正適合的是正文說的硬體暫存器——要的只是「每一次讀寫都真的發出去、不能省、不能併」。


### 4. 操作表的 `const` 加在哪、放在哪：加在變數上，載入後才變唯讀

> 2026-11-17 課後提問：「你雖然強調操作表要 const，但我看你給出的例子沒有」
> 正文出處：[第七節〈操作表：裝滿函式指標的 `struct`〉](#操作表裝滿函式指標的-struct)——`devread.c` 的 `struct dev_ops { … }`、kernel 的 `struct file_operations { … }` 節錄，以及最後一條〈操作表為什麼要 `const`〉。

**一句話：`const` 加在「那張表」這個變數上，不加在 `struct` 的型別定義上；表裡是函式位址，PIE 要載入時才填得進去，所以 gcc 把它放在 `.data.rel.ro`，`ld.so` 填完後由 RELRO 改成唯讀——之後硬寫就是 segfault。**

#### 4-1. 型別定義不加 `const`，變數才加

先看平常的寫法：`int` 是型別，要一個不能改的整數時寫 `const int max = 5;`——`const` 加在變數 `max` 上，沒有人去改 `int` 的定義。`struct` 一樣：

- `struct dev_ops { … };` 是**型別定義**，只描述「一張表長什麼形狀」，這時一張表都還不存在，沒有東西可以「不能改」。
- `static const struct dev_ops devices[] = { … };` 才是**變數**——真正佔記憶體、裝著函式位址的那張表，`const` 加在這裡。
- 拿到表的人用 `const struct dev_ops *`（`devread.c` 的 `find_dev` 回傳值、`main` 的 `dev`），透過這個指標也改不了表。

正文節錄的 `struct file_operations { … }`、[〈組合語言：間接呼叫 `call *`〉](#組合語言間接呼叫-call-)的 `indirect.c` 裡的 `struct ops { … }` 都是型別定義，所以沒有 `const`（`indirect.c` 根本沒有宣告任何一張表，只有 `struct dev` 裡的 `const struct ops *ops` 指標）。

kernel 的實例：本機 `/usr/src/linux-headers-7.0.0-43-generic/include/linux/fs.h` 第 3513 行，`DEFINE_SIMPLE_ATTRIBUTE_XSIGNED` 巨集展開後的那張表（`\` 是巨集的續行，`##` 把名字接起來）：

```c
static const struct file_operations __fops = {				\
	.owner	 = THIS_MODULE,						\
	.open	 = __fops ## _open,					\
	.release = simple_attr_release,					\
	.read	 = simple_attr_read,					\
	.write	 = (__is_signed) ? simple_attr_write_signed : simple_attr_write,	\
	.llseek	 = generic_file_llseek,					\
}
```

- 型別 `struct file_operations` 照舊沒有 `const`，變數 `__fops` 是 `static const`。同樣的寫法在 `debugfs.h` 第 54 行、`seq_file.h` 第 198 行也有。

> 也可以把 `const` 寫進型別裡的每個欄位（`size_t (*const read)(…);`），讓這個型別的每一張表都改不了；但那樣連「先建好、再填」的表都不能用，kernel 不這樣寫，照慣例把 `const` 放在變數上。

#### 4-2. 宣告成 `const`，表在哪個區段？不是 `.rodata`

把 `devread.c` 編成 `.o`，再做一份拿掉 `const` 的 `devread_rw.c` 對照：

```text
$ sed 's/^static const struct dev_ops devices/static struct dev_ops devices/' devread.c > devread_rw.c   # 拿掉 const 的對照組
$ gcc -c devread.c && objdump -t devread.o | grep devices
0000000000000000 l     O .data.rel.ro.local	0000000000000030 devices
```

```text
$ gcc -c devread_rw.c && objdump -t devread_rw.o | grep devices
0000000000000000 l     O .data.rel.local	0000000000000030 devices
```

- 有 `const` 在 `.data.rel.ro.local`，沒有在 `.data.rel.local`——兩個都不是 `.rodata`。大小 `0x30` = 48 byte：3 列 × 16 byte（`name` 指標 8＋`read` 指標 8）。
- 名字裡的 `rel` 是「有重定位（relocation）要做」，`ro` 是「做完之後唯讀」。

**為什麼不能放 `.rodata`？** 表裡存的是函式位址（和字串 `"zero"` 的位址）。本機 gcc 預設產生 PIE（[ELF 那篇第三節〈為什麼一般的執行檔跟函式庫同一類（DYN）？〉](./ELF是什麼-可執行與可連結格式的兩種視角.md#三一種格式四種檔案)），每次載入的基底位址都不一樣，所以這幾格的值要等 `ld.so` 載入時才算得出來、寫進去。`.rodata` 從頭到尾不會被寫，放不了「載入時要寫一次」的東西；`.data.rel.ro` 就是給這種東西用的：`ld.so` 填完位址後，把那一段改成唯讀，這叫 **RELRO**（Relocation Read-Only，重定位後唯讀）——跟 [第 7 課第九節第 6 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#6-兩支程式都用-libcountso記憶體裡是同一份嗎)看到的 GOT 那頁是同一個機制。

#### 4-3. 實驗：硬改 `const` 操作表裡的函式指標

`poke.c`（檔案：[`poke.c`](../small-project/s1-10-struct-fnptr/examples/constops/poke.c)）模擬一個有越界寫入 bug 的程式去改操作表的 `read`，完整原始碼：

```c
/* poke.c：硬改 const 操作表裡的函式指標，看會不會被擋 */
#include <stdio.h>

static int real_read(void) { return 1; }
static int evil_read(void) { return 666; }

struct ops {
	int (*read)(void);
};

static const struct ops table = { .read = real_read };

int main(void)
{
	struct ops *p = (struct ops *)&table;	/* 硬拿掉 const */

	printf("table at %p\n", (void *)&table);
	p->read = evil_read;			/* 模擬越界寫入改函式指標 */
	printf("read() = %d\n", table.read());
	return 0;
}
```

**① 有 `const`：寫入被擋，segfault**

```text
$ gcc -O0 poke.c -o poke && ./poke; echo "exit=$?"
exit=139
```

- `exit=139` 是 128＋11，被 11 號訊號 SIGSEGV 殺掉：`p->read = evil_read;` 寫到唯讀的頁。
- 第一個 `printf` 的 `table at …` 也沒印出來：這裡的輸出接到管線，stdout 是整塊緩衝，程式還沒把緩衝區送出去就被殺了。

**② 它確實在 `.data.rel.ro`，而且被 `GNU_RELRO` 蓋到**

```text
$ objdump -t poke | grep ' table$'
0000000000003dc0 l     O .data.rel.ro	0000000000000008              table
```

```text
$ readelf -SW poke | grep -E '\.data\.rel\.ro|\.rodata '
  [18] .rodata           PROGBITS        0000000000002000 002000 00001e 00   A  0   0  4
  [23] .data.rel.ro      PROGBITS        0000000000003dc0 002dc0 000008 00  WA  0   0  8
```

```text
$ readelf -lW poke | grep RELRO
  GNU_RELRO      0x002db0 0x0000000000003db0 0x0000000000003db0 0x000250 0x000250 R   0x1
```

- 第 2 行 `.data.rel.ro` 的旗標是 `WA`（可寫、要載入）：在檔案裡它是可寫的，因為 `ld.so` 要寫它；`.rodata` 只有 `A`。
- `table` 在 `0x3dc0`，落在 `GNU_RELRO` 的範圍 `0x3db0`～`0x4000`（`0x3db0 + 0x250`）裡：`ld.so` 填完位址就把這一段改成唯讀（`R`），所以 ① 寫進去會 segfault。

**③ 拿掉 `const`：函式指標被改掉，跑的是 `evil_read`**

```text
$ sed 's/static const struct ops table/static struct ops table/' poke.c > poke_rw.c   # 拿掉 const
$ gcc -O0 poke_rw.c -o poke_rw && ./poke_rw; echo "exit=$?"
table at 0x5bfb8701e010
read() = 666
exit=0
```

```text
$ objdump -t poke_rw | grep ' table$'
0000000000004010 l     O .data	0000000000000008              table
```

- 表放在一般的 `.data`，寫得進去；下一次透過表呼叫 `read`，跑的就是攻擊者指定的函式——正文〈操作表為什麼要 `const`〉說「函式指標是攻擊者最想改的東西」就是這個情況。

**④ 對照：不是 PIE 時，同一張表就在 `.rodata`**

```text
$ gcc -O0 -fno-pie -no-pie poke.c -o poke_np && ./poke_np; echo "exit=$?"   # 編譯與連結都不要 PIE
exit=139
```

```text
$ objdump -t poke_np | grep ' table$'
0000000000402008 l     O .rodata	0000000000000008              table
```

- 位址固定（`0x402008`），`real_read` 的位址連結時就算得出來，表不必在載入時寫，所以直接放進 `.rodata`。這證明 4-2 的原因：放 `.data.rel.ro` 是因為 PIE 的位址要載入時才知道，不是 `const` 本身的關係。
- 只加 `-no-pie`、不加 `-fno-pie` 時，編譯階段仍照 PIE 的方式產生 `.o`，`table` 還是在 `.data.rel.ro`（實測如此）。

| 編法 | `table` 在哪 | 硬寫的結果 |
|---|---|---|
| 預設（PIE）、有 `const` | `.data.rel.ro`（載入後 RELRO 唯讀） | segfault（`exit=139`） |
| 預設（PIE）、沒有 `const` | `.data` | 改成功，`read() = 666` |
| `-fno-pie -no-pie`、有 `const` | `.rodata` | segfault（`exit=139`） |

### 5. `union` 的成員大小不必相等：全部從偏移 0 開始，大小是最大的成員補到對齊

> 2026-11-22 課後提問：「問一下 union是不是每一個成員的size都要相等?」
> 正文出處：[第四節〈`union`：同一段 byte，幾種讀法〉](#四union同一段-byte幾種讀法)第一段——那一節的兩個例子剛好都是 4 byte（`union word` 是 `uint32_t`／`float`／`unsigned char[4]`，tagged union 是 `int`／`float`），容易誤會成「成員一定要一樣大」。

**一句話：不用相等。每個成員都從偏移 0 開始，小的成員只用到開頭那幾個 byte；`sizeof` 是最大的成員，再補到 `union` 對齊（成員裡最嚴格的那個）的倍數。**

`mix.c`（檔案：[`mix.c`](../small-project/s1-10-struct-fnptr/examples/union-sizes/mix.c)）完整原始碼——四個成員分別是 1、4、8、13 byte：

```c
/* mix.c：union 的成員大小可以不一樣——全部從偏移 0 開始，大小是最大的成員補到對齊 */
#include <stdio.h>
#include <stddef.h>

union mix { char c; int i; double d; char s[13]; };

int main(void)
{
	union mix m;
	m.i = 0x41424344;
	printf("sizeof c=%zu i=%zu d=%zu s=%zu union=%zu align=%zu\n",
	       sizeof m.c, sizeof m.i, sizeof m.d, sizeof m.s, sizeof m, _Alignof(union mix));
	printf("offsets %zu %zu %zu %zu\n", offsetof(union mix,c), offsetof(union mix,i), offsetof(union mix,d), offsetof(union mix,s));
	printf("m.c = 0x%x\n", m.c);
	return 0;
}
```

```text
$ gcc -Wall -Wextra mix.c -o mix && ./mix
sizeof c=1 i=4 d=8 s=13 union=16 align=8
offsets 0 0 0 0
m.c = 0x44
```

- 第 1 行：成員是 1、4、8、13 byte，大小不同照樣能放進同一個 `union`。
- 第 2 行：四個 `offsetof` 都是 0——不管成員多大，都從 `union` 的第一個 byte 開始，彼此重疊。
- 第 1 行的 `union=16`，不是 13：最大的成員 `s` 佔 13 byte，但 `union` 的對齊取成員裡最嚴格的 `double` 的 8（`align=8`），13 補到 8 的倍數是 16。補尾巴的理由跟 `struct` 一樣，是為了讓 `union mix` 的陣列每個元素都對齊（[第二節〈尾巴的 padding 是為了陣列〉](#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)）。
- 第 3 行：`m.i` 寫進 4 個 byte，`m.c` 只讀第 0 個 byte。本機是小端序，`0x41424344` 最低位的 `0x44` 放在第 0 個 byte（[第 2 課第三節〈位元組順序〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)），所以讀到 `0x44`。

圖一：`union mix` 的 16 個 byte，每個成員佔哪幾個（`m.i = 0x41424344` 之後）

```text
byte    0    1    2    3    4    5    6    7    8    9   10   11   12   13   14   15  
      ┌────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┐
      │ 44 │ 43 │ 42 │ 41 │ ?? │ ?? │ ?? │ ?? │ ?? │ ?? │ ?? │ ?? │ ?? │ pd │ pd │ pd │
      └────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┘
c     ├ 1 ─┤
i     ├──────── 4 ────────┤
d     ├────────────────── 8 ──────────────────┤
s     ├────────────────────────────── 13 ──────────────────────────────┤
```

- 四個成員的左端都對齊在 byte 0，這就是「全部從偏移 0 開始」。
- `??` 是沒寫過的 byte：只寫了 `m.i`，所以 byte 4～12 的內容沒有定義；`pd` 是 byte 13～15，補到 16 的 padding，不屬於任何成員。
- 同一時間只有最後寫進去的成員有意義（正文第四節第一段）：這時讀 `m.d` 或 `m.s`，前 4 個 byte 是 `m.i` 留下的，後面是 `??`。

---

## 自我測驗

> 參考答案寫在每題下面，HTML 版預設收起；作答時先不要打開，寫完再對答案。作答寫在 [`small-project/s1-10-struct-fnptr/quiz.md`](../small-project/s1-10-struct-fnptr/quiz.md)。
>
> 2026-11-18 照新題型重出（`CLAUDE.md` 筆記撰寫規範第 10 點〈題型〉）：大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好；每個大題最多一個小題問「決定它的是哪一個機制」，寫一句就好。

1. 尾巴的 padding 與 `packed`。
   ```c
   struct tail {
   	int i;
   	char c;
   };

   struct tight {
   	int i;
   	char c;
   } __attribute__((packed));
   ```
   (1) 預測：`struct tail t[2];` 的 `(char *)&t[1].i - (char *)&t[0]` 是多少？假設 `struct tail` 尾巴不補、大小是 5，`t[1].i` 從陣列開頭 `&t[0]` 算起的偏移會是多少？它是不是 4 的倍數？(2) `struct tight p[2];` 之後寫 `int *ip = &p[1].i;`，gcc 會警告。同一支程式在 x86 上跑得出正確結果，換到某些架構卻會當掉——決定這個差別的是哪一個機制？寫一句。(3) 下面這個 `struct` 是 24 byte。只能調整欄位順序（不准用 `packed`），`sizeof` 最小能到多少？寫出一個順序。原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？
   ```c
   struct s {
   	char a;
   	long b;
   	char c;
   };
   ```

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **1-1**【[第二節〈尾巴的 padding 是為了陣列〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 8。
   > 2. 5，不是 4 的倍數（沒對齊）。
   >
   > **詳細說明**：陣列元素緊緊相鄰，`t[1]` 從 `t[0]` 加 `sizeof` 的地方開始，所以差的就是 `sizeof(struct tail)` ＝ 8（本機實測 8）。大小補到 `struct` 對齊（4）的倍數，**每一個**元素的 `i` 才會落在 4 的倍數上；單一個 `struct tail` 不補也不會沒對齊，尾巴的 padding 完全是為了陣列。
   >
   > **1-2**【[第二節〈尾巴的 padding 是為了陣列〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)、〈對齊規則〉後面的「為什麼要對齊」】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. 硬體對「沒對齊的存取」的規定不同：x86 允許（只是可能變慢），有些架構（舊 ARM、SPARC）不允許、會觸發例外。
   >
   > **詳細說明**：`packed` 讓對齊變 1，`p[1].i` 的位址（本機 `…cb`）不是 4 的倍數；存進一般的 `int *` 後，透過它存取的程式碼會假設它對齊，所以 gcc 用 `-Waddress-of-packed-member` 警告。直接寫 `p[1].i = 7` 不會警告，因為編譯器知道它是 packed 欄位，會在需要的架構上產生逐 byte 的存取；拿出位址後這個資訊就丟了。
   >
   > **1-3**【[第二節〈實驗：同樣四個欄位，換個順序就差 8 byte〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#實驗同樣四個欄位換個順序就差-8-byte)、〈尾巴的 padding 是為了陣列〉】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 最小 16，順序要讓兩個 `char` 相鄰，例如 `long b; char a; char c;`（`char a; char c; long b;` 也是 16）。
   > 2. `packed` 是 10。
   >
   > **詳細說明**：原本 `a` 在 0、`b` 在 8（補 7）、`c` 在 16、尾巴補 7，共 24；重排後 `b` 0、`a` 8、`c` 9、尾巴補 6，共 16（本機實測 24、10）。`packed` 比 16 小，但換來的是每次讀 `b` 都沒對齊，所以 kernel 選重排；`packed` 只用在版面是外面規定的時候（網路封包標頭、檔案格式、硬體暫存器）。可以用 `-Wpadded` 或 `pahole` 找洞。

2. 從組合語言看欄位存取。下面是 `access.c` 的兩個函式與它們的 `-O2` 組合語言（`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none access.c`）。
   ```c
   struct point {
   	int x;
   	int y;
   };

   struct rec {
   	char tag;
   	int id;
   	int score;
   };

   int get_y_val(struct point p)
   {
   	return p.y;
   }

   int nth_score(struct rec *r, long i)
   {
   	return r[i].score;
   }
   ```
   ```asm
   get_y_val:
   	shrq	$32, %rdi         # %rdi 邏輯右移 32 位
   	movl	%edi, %eax        # 取低 4 byte 當回傳值
   	ret
   nth_score:
   	leaq	(%rsi,%rsi,2), %rax   # %rax = %rsi + %rsi*2
   	movl	8(%rdi,%rax,4), %eax  # %eax = 位址 %rdi + %rax*4 + 8 的 4 byte
   	ret
   ```
   (1) `nth_score` 的 `movl` 讀的是哪個位址？用 `r`、`i` 寫成一個式子。(2) 預測：把 `struct rec` 的 `char tag;` 改成 `long tag;`，其他不變。`sizeof(struct rec)` 變成多少？`score` 的偏移變成多少？(3) 預測：再寫一個 `int get_x_val(struct point p) { return p.x; }`，同樣用 `-O2` 編譯，它的組合語言是哪幾行？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **2-1**【[第三節〈`nth_score`：`struct` 的陣列〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. `r + 12i + 8`（寫成 `r + 3i × 4 + 8` 也對）。
   >
   > **詳細說明**：`r[i]` 在 `r + i × sizeof(struct rec)`，`sizeof` 是 12（`tag` 1＋padding 3＋`id` 4＋`score` 4）；`8` 是 `score` 的偏移。定址模式的比例只能是 1、2、4、8，不能是 12，所以先用 `leaq (%rsi,%rsi,2)` 算 `3i`（用 `lea` 做算術，第 4 課），再在定址模式裡乘 4。
   >
   > **2-2**【[第二節〈對齊規則〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)、第三節】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `sizeof` 是 16。
   > 2. `score` 的偏移是 12。
   >
   > **詳細說明**：`tag` 0～7、`id` 8～11、`score` 12～15，`struct` 對齊 8，16 剛好是 8 的倍數、尾巴不用補。本機實測 `-O2` 的 `nth_score` 變成 `salq $4, %rsi`（`i × 16`，16 是 2 的次方，直接左移）接 `movl 12(%rsi,%rdi), %eax`，連 `leaq` 都不用了。
   >
   > **2-3**【[第三節〈`get_y_val`：`struct` 整個傳值〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. `movl %edi, %eax` 接 `ret`，沒有 `shrq`。
   >
   > **詳細說明**：8 byte 的 `struct point` 傳值時整個放在 `%rdi`：`x`（偏移 0）在低 32 位、`y`（偏移 4）在高 32 位（小端序讓偏移大的欄位落在高位）。`y` 要右移 32 才到低位，`x` 本來就在低 32 位，`movl` 取低 4 byte 就是它（本機實測）。kernel 幾乎都傳 `struct` 的指標：傳值要複製整個 `struct`，kernel 的 `struct` 動輒幾百 byte。

3. `const` 與 `volatile`。`castaway.c` 用轉型拿掉 `const` 再寫：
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
   另外，`volatile.c` 的 `wait_flag` 在 `-O2` 編成：
   ```c
   int flag;

   void wait_flag(void) { while (!flag) ; }
   ```
   ```asm
   wait_flag:
   	movl	flag(%rip), %eax      # 讀 flag
   	testl	%eax, %eax
   	jne	.L1                   # 不是 0 就跳到 ret
   .L3:
   	jmp	.L3                   # 跳回自己
   .L1:
   	ret
   ```
   (1) 預測：`gcc -Wall -Wextra -O0 castaway.c -o castaway` 編譯執行，會印出哪幾行？結束狀態是多少？(2) 改用 `-O2` 編譯，印出 `local = 5, *p = 6`、`about to write limit`、`limit = 100`，結束狀態 0。同一個位址印出兩個不同的值、寫 `limit` 也沒當掉——決定這個結果的是哪一個機制？寫一句。(3) 抓錯：`flag` 是 0 時，`wait_flag` 永遠卡住，即使別的執行緒後來把 `flag` 設成 1。指出組合語言裡讓它卡住的那一行；再寫兩種 C 的改法：一種改宣告、一種是 kernel 的寫法，只改迴圈裡那一次讀。(4) 對或錯？「把共用的計數器宣告成 `volatile int`，兩條執行緒各做 `count++` 100 萬次，結果一定是 200 萬。」錯的話，用一句話寫出結果會怎樣、是哪一步出事。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **3-1**【[第六節〈`const` 是編譯時的檢查：硬拿掉會怎樣〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const-是編譯時的檢查硬拿掉會怎樣)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 印出 `local = 6, *p = 6` 與 `about to write limit`，沒有 `limit = …` 那行。
   > 2. 寫 `limit` 時 segfault，結束狀態 139。
   >
   > **詳細說明**：`local` 在堆疊，堆疊的分頁可寫，所以寫得進去；`limit` 是全域的 const，放在 `.rodata`，載入時對映成唯讀分頁，寫它被 CPU 擋下（SIGSEGV，139 ＝ 128＋11）。`const` 本身只是編譯時的檢查，轉型騙過檢查後，有沒有真的被擋取決於那塊記憶體的分頁權限。兩者都是未定義行為。`fflush` 讓 `about to write limit` 在當掉前就寫出去。
   >
   > **3-2**【[第六節〈`const` 是編譯時的檢查：硬拿掉會怎樣〉②](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const-是編譯時的檢查硬拿掉會怎樣)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. 修改定義成 `const` 的物件是未定義行為，編譯器假設它不會被改（2026-11-29 照 UB 出題規則收窄：最佳化器怎麼利用這個假設不列入核心關鍵）。
   >
   > **詳細說明**：編譯器利用這個假設，把 `local` 直接當常數 5 用、對 `limit` 的寫入整個刪掉（這是 gcc 這一版 `-O2` 的做法，不保證）。`-O2` 的組合語言裡是 `movl $5, %edx`、`movl $6, %ecx`、`movl $100, %edx`，沒有任何對 `limit` 的寫入，連 `limit` 符號都沒有。跟第 2 課的有號溢位一樣：UB 的結果隨最佳化等級變。
   >
   > **3-3**【[第六節〈`volatile`：每一次讀寫都要真的去碰記憶體〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#volatile每一次讀寫都要真的去碰記憶體)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 卡住的是 `.L3: jmp .L3`：跳回自己，再也不讀 `flag`。
   > 2. 改宣告：`volatile int flag;`。
   > 3. kernel 的寫法：`while (!READ_ONCE(flag)) ;`。
   >
   > **詳細說明**：迴圈裡沒有東西會改 `flag`，編譯器推論讀一次就夠（它只保證「這支程式自己」看起來結果一樣，不知道別的執行緒、硬體、訊號處理函式會改它）。`volatile` 要求每一次讀寫都照原樣產生記憶體存取，`wait_vflag` 就變成每一圈都重新 `movl vflag(%rip)`。kernel 不鼓勵把變數整個宣告成 `volatile`（`volatile-considered-harmful.rst`），而是用 `READ_ONCE()`／`WRITE_ONCE()` 標在需要的那一次存取上（它們內部就是轉型成 `volatile` 指標）；共用的資料該用鎖保護，鎖本身就會阻止編譯器亂搬存取。
   >
   > **3-4**【[第十節第 3 章〈3-2〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯。
   > 2. 結果會少於 200 萬；出事的是 `count++` 的「讀、加 1、寫回」被另一條執行緒插進來：兩邊讀到同一個舊值，各自寫回同一個新值，有一次加 1 遺失。
   >
   > **詳細說明**：`volatile` 只保證每次都真的讀寫記憶體，不保證這三步不被打斷（不是原子操作）；題目沒問 `volatile` 為什麼救不了，沒寫不扣（2026-11-27 改判後從核心關鍵移到這裡）。筆記的 `lostinc.c` 實測結果不到 200 萬，而且每次跑都不一樣。要正確就要用原子操作（kernel 的 `atomic_t`／`atomic_inc()`）或鎖。

4. `union` 與 `enum`。
   ```c
   union word {
   	uint32_t u;
   	float f;
   	unsigned char b[4];
   };
   ```
   (1) 預測：寫 `w.f = 9.0f;` 之後，用 `w.u` 讀是 `0x41100000`。在 x86 上用 `w.b[0]`～`w.b[3]` 讀，依序是哪四個 byte？`sizeof(union word)` 是多少？(2) 抓錯：下面的程式想印出 `float 1.5`，實際印出 `int 1069547520`。指出錯的那一行，寫出改好的那一行。
   ```c
   #include <stdio.h>

   enum kind { K_INT, K_FLOAT };

   struct value {
   	enum kind kind;
   	union {
   		int i;
   		float f;
   	};
   };

   static void print_value(const struct value *v)
   {
   	switch (v->kind) {
   	case K_INT:
   		printf("int %d\n", v->i);
   		break;
   	case K_FLOAT:
   		printf("float %g\n", v->f);
   		break;
   	}
   }

   int main(void)
   {
   	struct value v;

   	v.kind = K_INT;
   	v.f = 1.5f;
   	print_value(&v);
   	return 0;
   }
   ```
   (3) 預測：下面的 `name` 原本只有 `RED`、`GREEN`、`BLUE` 三個值，後來有人在 `enum` 加了 `PURPLE`，`switch` 沒有改。`gcc -Wall -Wextra sw.c -o sw` 編譯會不會有警告？有的話，警告指出什麼？如果 `switch` 裡原本就有 `default: return "?";`，編譯會不會有警告？
   ```c
   #include <stdio.h>

   enum color { RED, GREEN, BLUE, PURPLE };

   static const char *name(enum color c)
   {
   	switch (c) {
   	case RED:
   		return "red";
   	case GREEN:
   		return "green";
   	case BLUE:
   		return "blue";
   	}
   	return "?";
   }

   int main(void)
   {
   	puts(name(PURPLE));
   	return 0;
   }
   ```

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **4-1**【[第四節](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `00 00 10 41`。
   > 2. `sizeof` 是 4。
   >
   > **詳細說明**：`union` 的所有成員都從偏移 0 開始、重疊在同一段 byte，大小是最大的成員（4），不是 4＋4＋4。x86 是小端序：`u` 的最低位 byte `00` 放在最低位址（`b[0]`），最高位 byte `41` 放在 `b[3]`。`0x41100000` 是 9.0 的 IEEE 754 位元（第 9 課）。在 C 裡寫一個成員、讀另一個成員是合法的重新解讀（C11 6.5.2.3 註腳 95），C++ 不行。
   >
   > **4-2**【[第四節〈tagged union〉段落](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯在 `v.kind = K_INT;`：最後寫的是 `f`，`kind` 卻說是 `int`。
   > 2. 改成 `v.kind = K_FLOAT;`。
   >
   > **詳細說明**：`union` 自己不記得最後寫的是哪個成員，`kind` 就是用來記這件事的；`kind` 跟最後寫的成員對不上，`print_value` 就拿 `1.5f` 的位元 `0x3fc00000` 當 `int` 讀，得到 1069547520（本機實測）。kernel 的 `struct page` 也是同一個道理：大段 `union` 的哪一組欄位有效，由別的旗標決定。
   >
   > **4-3**【[第五節〈`enum`：一組有名字的 `int` 常數〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#enum一組有名字的-int-常數)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 沒有 `default`：有警告，指出 `PURPLE` 沒有在 `switch` 裡處理（`-Wswitch`）。
   > 2. 有 `default`：沒有警告，`PURPLE` 安靜地掉進 `default`。
   >
   > **詳細說明**：本機實測：`warning: enumeration value ‘PURPLE’ not handled in switch [-Wswitch]`。`-Wswitch` 只在 `switch` 的對象是 `enum` 型別、而且沒有 `default` 時檢查，所以 kernel 對 `enum` 做 `switch` 時不寫 `default`：以後加新值，所有沒處理到它的 `switch` 都會被點名。這也是 `enum` 比 `#define` 好的地方之一（另外還有 gdb 印得出名字、有作用範圍）；C 本身不檢查範圍，`enum color c = 42;` 不會警告。

5. 函式指標與操作表。
   ```c
   #include <stdio.h>
   #include <stdlib.h>

   static int cmp_sub(const void *a, const void *b)
   {
   	return *(const int *)a - *(const int *)b;
   }

   int main(void)
   {
   	int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
   	size_t n = sizeof(v) / sizeof(v[0]);

   	qsort(v, n, sizeof(v[0]), cmp_sub);
   	for (size_t i = 0; i < n; i++)
   		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
   	return 0;
   }
   ```
   執行結果是 `-7 0 5 42 2147483647 -2147483648`。
   ```c
   struct dev_ops {
   	const char *name;
   	size_t (*read)(unsigned char *buf, size_t n);
   };

   static const struct dev_ops devices[] = {
   	{ .name = "zero",  .read = zero_read },
   	{ .name = "count", .read = count_read },
   	{ .name = "null",  .read = null_read },
   };
   ```
   （第七節的 `devread.c`：`main` 用 `find_dev` 在 `devices[]` 裡用 `strcmp` 找名字，找到那一列再呼叫 `dev->read(buf, sizeof(buf))`；`main` 和 `find_dev` 裡沒有任何裝置的名字。）
   ```c
   struct ops {
   	int (*open)(void);
   	int (*read)(char *buf, int n);
   };

   struct dev {
   	const char *name;
   	const struct ops *ops;
   };

   int dev_read(struct dev *d, char *buf, int n)
   {
   	return d->ops->read(buf, n);
   }
   ```
   ```asm
   dev_read:
   	movq	%rdi, %rax            # %rax = d
   	movq	%rsi, %rdi            # buf 變成第 1 個參數
   	movl	%edx, %esi            # n 變成第 2 個參數
   	movq	8(%rax), %rax
   	jmp	*8(%rax)
   ```
   (1) `int (*op)(int, int);` 和 `int *op(int, int);` 各宣告了什麼？各用一句話寫。(2) 抓錯：`cmp_sub` 把 −2147483648 排到最後。指出錯的那一行，寫出改好的那一行。(3) 要在 `devread.c` 加一個新裝置 `random`，要改哪幾個地方？列出來就好（不用寫程式碼）。(4) `devices[]` 宣告成 `const`，決定性的好處是什麼？寫一句。(5) 預測：`dev_read` 的組合語言裡兩個 `8` 各是哪個欄位的偏移？如果在 `struct ops` 的 `open` **前面**再加一個 `int (*close)(void);`，重新編譯後，`jmp` 那一行會變成什麼？（2026-11-27 補「重新編譯後」，內容沒變）

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **5-1**【[第七節〈函式也有位址〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#函式也有位址)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `int (*op)(int, int);`：`op` 是指標，指向「收兩個 `int`、回傳 `int`」的函式。
   > 2. `int *op(int, int);`：`op` 是函式（的宣告），回傳 `int *`。
   >
   > **詳細說明**：函式呼叫的 `()` 比 `*` 優先，沒括號時 `op` 先跟 `(int, int)` 結合成函式，`*` 就變成回傳型別的一部分；括號讓 `*` 先跟 `op` 結合。
   >
   > **5-2**【[第七節〈callback：`qsort` 不知道怎麼比，讓你告訴它〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#callbackqsort-不知道怎麼比讓你告訴它)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 錯在 `return *(const int *)a - *(const int *)b;`：相減遇到極端值會有號溢位。
   > 2. 改成只比較不相減，例如 `return (x > y) - (x < y);`（先把兩個值取到 `int x`、`int y`），或用 `if` 分別回傳 1、0、−1。
   >
   > **詳細說明**：例如 2147483647 − (−2147483648) 超出 `int`，本機實際算出 −1，`qsort` 只看回傳值的正負，就以為大的比較小。有號溢位是未定義行為（第 2 課第八節）。
   >
   > **5-3**【[第七節〈操作表：裝滿函式指標的 `struct`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 寫一個 `random_read` 函式。
   > 2. 在 `devices[]` 加一列 `{ .name = "random", .read = random_read }`；`main`、`find_dev` 都不用改。
   >
   > **詳細說明**：`main` 只透過表格的形狀（查表、`dev->read` 呼叫）工作，不認得任何一個具體的裝置。這是 good taste 的「資料結構優先」：把選擇放進資料，程式碼只剩一條路徑。kernel 的 `file_operations` 是同一個形狀。
   >
   > **5-4**【[第七節〈操作表：裝滿函式指標的 `struct`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)、[第十節第 4 章](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. 表放進唯讀記憶體，裡面的函式指標在執行時改不掉（就算有越界寫入的 bug 或攻擊，也不能把它換成別的位址去執行）。
   >
   > **詳細說明**：PIE 下這張表放在 `.data.rel.ro`：載入時 `ld.so` 先填好函式位址，再由 RELRO 把那頁改成唯讀；筆記的 `poke.c` 硬改它會 segfault，拿掉 `const` 就被改掉。kernel 的 `file_operations` 也幾乎都宣告成 `static const`。
   >
   > **5-5**【[第七節〈組合語言：間接呼叫 `call *`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#組合語言間接呼叫-call-)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 第一個 `8` 是 `ops` 在 `struct dev` 的偏移；第二個 `8` 是 `read` 在 `struct ops` 的偏移。
   > 2. 加了 `close` 之後變成 `jmp *16(%rax)`。
   >
   > **詳細說明**：`name` 佔 0～7，所以 `ops` 在 8；`open` 佔 0～7，所以 `read` 在 8；`close` 加在最前面後，`open` 在 8、`read` 在 16（本機實測）。`jmp *` 是間接跳躍：跳到記憶體裡**存的**位址，執行時才決定；`call add` 的目的位址固定寫在指令裡。`-O2` 用 `jmp` 不用 `call` 是尾呼叫：`return f(...)` 是最後一件事，直接跳過去，`f` 的 `ret` 會回到呼叫 `dev_read` 的人那裡。

6. 位元的位置與端序。
   ```c
   unsigned int x = 0x12345678;
   unsigned int a = x & 0xff;
   unsigned int b = *(unsigned char *)&x;
   ```
   (1) 預測：在 x86（小端序）上，`a`、`b` 各是多少？(2) 預測：換到大端序的機器，`a`、`b` 各是多少？(3) 驅動程式要描述裝置暫存器（例如「第 4～7 位是鮑率除數」）時用遮罩、不用位元欄位。決定這件事的是哪一個機制？寫一句。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **6-1**【[第十節第 1 章〈1-2〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-2-第幾位是值的概念低位址是記憶體的概念)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. `a` = `0x78`，`b` = `0x78`。
   >
   > **詳細說明**：`a` 是取值的最低 8 位；`b` 是讀 `x` 最低位址的那個 byte，x86 是小端序，最低位址放的剛好是最低位 byte，所以兩者在 x86 上碰巧一樣。
   >
   > **6-2**【[第十節第 1 章〈1-2〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-2-第幾位是值的概念低位址是記憶體的概念)〈1-3〉】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. `a` 還是 `0x78`，`b` 變成 `0x12`。
   >
   > **詳細說明**：`b` 是拿 `&x` 去讀**最低位址**的那個 byte，大端序的最低位址放的是最高位 byte。`a` 不變：`&` 是對載入後的**值**運算，值沒有位址；端序在載入時就處理掉了，`0xff` 是值的 bit 0～7，不是位址。組合語言上，`x & 0xff` 是先 `movl` 讀 4 byte 拼成值、再在暫存器裡取低 8 位；`*(unsigned char *)&x` 是 `movzbl (位址)` 直接讀 1 byte。
   >
   > **6-3**【[第二節〈位元欄位〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#位元欄位讓編譯器替你做位移與遮罩)最後一點、[第十節第 1 章〈1-1〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-1-兩種暫存器cpu-的與裝置的)】
   >
   > **核心關鍵**（答到這點就算對）：
   >
   > 1. 位元欄位放在第幾位由編譯器決定（implementation-defined，gcc 會隨端序改），硬體暫存器每一位的意義卻是寫死的；遮罩把第幾位寫死在程式碼裡，在哪個架構上都一樣。
   >
   > **詳細說明**：另一個理由是存取寬度與次數：位元欄位的寫入會變成編譯器決定的「讀－改－寫」，遮罩讓你明確控制（K 站）。只在 kernel 內部用的旗標不受這個限制，位元欄位很常見。
