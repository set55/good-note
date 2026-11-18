# 陣列、字串與指標運算 —— C 不檢查邊界：越界為什麼有時當掉、有時安靜出錯，怎麼用 gdb 找到它

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 3 課
> 日期：2026-09-27
> 情境：系統化學習路線第 ① 站第 3 課。對應 CS:APP 第 3.8 節（Array Allocation and Access）的 C 語意部分
> （該節的組合語言留到第 4、5 課），以及 3.10.3～3.10.4（越界存取與緩衝區溢位、堆疊保護）
> 適用範圍：實測本機 Ubuntu 24.04、x86-64、gcc 13.3.0、glibc 2.39、gdb 15.1；所有輸出都是本機實際執行結果
> （位址每次執行不同，因為 ASLR；在 gdb 裡跑的位址固定，因為 gdb 預設關掉 ASLR，見[第 2 課第二節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#二指標就是位址)的〈每次執行位址都不一樣〉）
> 對應檔案：每個實驗程式的完整原始碼都寫在它出現的那一節，可以直接複製編譯；
> 作業在 [`small-project/s1-03-arrays-pointers/`](../small-project/s1-03-arrays-pointers/)（會進 git）
> 相關：[C的資料在記憶體裡長怎樣](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md)（第 2 課：位元組、指標、有號無號）、
> [gdb完整命令參考](./gdb完整命令參考.md)（本課用到的 gdb 命令都在那裡）、
> [ELF是什麼](./ELF是什麼-可執行與可連結格式的兩種視角.md)（`.rodata`、載入段與權限）

**一句話結論：陣列是一段連續、同型別的格子；`p + 1` 走的是「一個元素」，不是一個 byte，`p[i]` 就是 `*(p + i)` 的縮寫。
陣列名稱在大多數地方會變成「指向第 0 個元素的指標」，所以傳進函式後就不知道自己多長——長度要另外傳。
字串只是「以 `\0` 結尾的 `char` 陣列」。C 完全不檢查邊界：越界存取是未定義行為，結果可能是**安靜地讀到垃圾、改掉別的資料**、
被**堆疊保護**抓到、或**碰到沒對映的分頁才 segfault**——當掉的那一行通常不是犯錯的那一行。
所以不能等它當掉：用 `gdb` 看「當在哪、當時的值」，用 AddressSanitizer 在**第一次越界的當下**抓到它。**

---

## 目錄

- [零、開課複習：第 2 課卡住的三件事，在本課會再出現](#零開課複習第-2-課卡住的三件事在本課會再出現)
- [一、陣列：一段連續、同型別的格子](#一陣列一段連續同型別的格子)
- [二、指標運算：`p + 1` 走一個元素，不是一個 byte](#二指標運算p--1-走一個元素不是一個-byte)
- [三、陣列名稱什麼時候變成指標、什麼時候不會](#三陣列名稱什麼時候變成指標什麼時候不會)
- [四、字串：以 `\0` 結尾的 `char` 陣列](#四字串以-0-結尾的-char-陣列)
- [五、C 不檢查邊界：越界的三種下場](#五c-不檢查邊界越界的三種下場)
- [六、用 gdb 找 segfault：實際走一次](#六用-gdb-找-segfault實際走一次)
- [七、AddressSanitizer：在第一次越界的當下抓到它](#七addresssanitizer在第一次越界的當下抓到它)
- [八、本課用到的工具與選項](#八本課用到的工具與選項)
- [九、動手作業](#九動手作業)

---

## 零、開課複習：第 2 課卡住的三件事，在本課會再出現

1. **截斷 vs. 同寬換讀法**：同寬的有號↔無號轉換，位元一個都不動，只換讀法（`-1` ↔ `4294967295`）；
   **寬變窄**才是截斷（丟掉高位 byte）。「只換讀法」這句話只在同寬時成立。
2. **常數也有型別**：十進位常數沒有後綴時，依序試 `int`、`long`、`long long`，**沒有無號型別**；
   十六進位／八進位常數會試無號型別。所以 `2147483648` 是 `long`、`0x80000000` 是 `unsigned int`。
   比較時照「一般算術轉換」決定以誰為準（[第 2 課第四節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#四無號整數二進位與回繞)〈怎麼確定一個常數的型別？比較時以誰為準？〉）。
3. **`char` 在 x86-64 上是有號的**：讀到 UTF-8 的 `0xe5` 會變成 −27。**把記憶體當一格一格的 byte 看時，用 `unsigned char`**。

這三件事本課都會用到：第二節用 `unsigned char *` 一格一格走記憶體；`sizeof` 的結果是 `size_t`（無號），
兩個指標相減的結果 `ptrdiff_t` 是**有號**的，兩者混在一起比較又會碰到[第 2 課第七節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#七陷阱有號和無號混在一起比較)的陷阱（本課第三節、作業第 5 題）。

---

## 一、陣列：一段連續、同型別的格子

`int a[5];` 宣告一個**陣列（array）**：5 個 `int` **緊密相連**地放在記憶體裡，中間沒有空隙。
`a[i]` 是第 `i` 個元素，編號從 0 開始，最後一個是 `a[4]`。

`arr.c`：

```c
#include <stdio.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};

    printf("sizeof a    = %zu\n", sizeof a);
    printf("sizeof a[0] = %zu\n", sizeof a[0]);
    printf("元素個數    = %zu\n", sizeof a / sizeof a[0]);
    for (int i = 0; i < 5; i++)
        printf("a[%d] = %d  位址 %p\n", i, a[i], (void *)&a[i]);
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o arr arr.c && ./arr
sizeof a    = 20
sizeof a[0] = 4
元素個數    = 5
a[0] = 10  位址 0x7ffdbf471f30
a[1] = 20  位址 0x7ffdbf471f34
a[2] = 30  位址 0x7ffdbf471f38
a[3] = 40  位址 0x7ffdbf471f3c
a[4] = 50  位址 0x7ffdbf471f40
```

- `sizeof a` 是**整個陣列**的大小：5 × 4 = 20 byte。
- 相鄰元素的位址差 4：正好是一個 `int` 的大小，證明它們緊密相連。
- `sizeof a / sizeof a[0]` 是求元素個數的慣用寫法——**只在 `a` 真的是陣列時有效**（第三節會看到它什麼時候失效）。
- 位址在 `0x7ff…` 開頭：區域變數放在**堆疊（stack）**上（[第 2 課第二節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#二指標就是位址)的〈`0x7fffffffd254` 在哪裡？〉那一段：用 `info proc mappings` 看出位址落在 `[stack]`）。

陣列有兩個性質是後面所有事情的根源：

1. **長度在編譯時就固定**，而且**只存在於型別裡**（`int [5]`），記憶體裡沒有任何一個 byte 記著「這個陣列長 5」。
2. **C 不在執行時檢查 `i` 有沒有超出 0～4**。`a[7]` 照樣會算出一個位址、照樣去讀寫（第五節）。

---

## 二、指標運算：`p + 1` 走一個元素，不是一個 byte

第 2 課講過：指標就是一個位址，**指標的型別決定從那個位址讀幾個 byte、怎麼解讀**。
本課再加一條：**指標的型別也決定 `+ 1` 要走幾個 byte**。

**指標運算（pointer arithmetic）** 的規則：`p` 的型別是 `T *` 時，`p + n` 的位址是 `p` 的位址加上 `n × sizeof(T)` 個 byte。

`ptrarith.c`：

```c
#include <stdio.h>
#include <stddef.h>

int main(void)
{
    int a[4] = {10, 20, 30, 40};
    int *p = a;                 /* 等於 &a[0] */
    unsigned char *c = (unsigned char *)a;
    double d[2] = {1.5, 2.5};
    double *q = d;

    printf("p     = %p   p + 1 = %p\n", (void *)p, (void *)(p + 1));
    printf("c     = %p   c + 1 = %p\n", (void *)c, (void *)(c + 1));
    printf("q     = %p   q + 1 = %p\n", (void *)q, (void *)(q + 1));

    printf("*(p + 2) = %d   p[2] = %d   2[p] = %d\n", *(p + 2), p[2], 2[p]);

    int *first = &a[0];
    int *last = &a[3];
    ptrdiff_t n = last - first;
    ptrdiff_t back = first - last;
    printf("last - first = %td   first - last = %td\n", n, back);
    printf("以 byte 算：%td\n", (unsigned char *)last - (unsigned char *)first);
    printf("sizeof(ptrdiff_t) = %zu\n", sizeof(ptrdiff_t));
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o ptrarith ptrarith.c && ./ptrarith
p     = 0x7ffc40825f30   p + 1 = 0x7ffc40825f34
c     = 0x7ffc40825f30   c + 1 = 0x7ffc40825f31
q     = 0x7ffc40825f40   q + 1 = 0x7ffc40825f48
*(p + 2) = 30   p[2] = 30   2[p] = 30
last - first = 3   first - last = -3
以 byte 算：12
sizeof(ptrdiff_t) = 8
```

逐行看：

- **`p` 和 `c` 存的是同一個位址**（都是 `...5f30`），但 `p + 1` 多 4、`c + 1` 多 1、`q + 1` 多 8——各自是 `sizeof(int)`、`sizeof(unsigned char)`、`sizeof(double)`。
  位址本身沒有變，變的是「你用什麼型別看它」。這就是第 2 課「型別決定讀法」的延伸。
- **想一個 byte 一個 byte 地走記憶體，就轉成 `unsigned char *`**（開課複習第 3 點）：它的 `+ 1` 剛好是 1 byte，讀出來也不會變負數。

### `p[i]` 就是 `*(p + i)`

C 標準對下標運算的**定義**就是：`E1[E2]` 等於 `*((E1) + (E2))`。所以：

- `p[2]` = `*(p + 2)` = 「從 `p` 往後走 2 個元素，讀那一格」。
- 加法可以交換，`*(p + 2)` = `*(2 + p)`，所以 `2[p]` 也合法而且是同一個值（輸出第 4 行）。
  沒有人會這樣寫程式；它的價值是證明 **`[]` 不是陣列專屬的語法，只是指標加法再取值的縮寫**。
- 因此 `a[i]` 也是 `*(a + i)`——這裡 `a` 先變成指向 `a[0]` 的指標（第三節）。

### 兩個指標相減：得到「差幾個元素」，型別是 `ptrdiff_t`

- 指向**同一個陣列**的兩個指標可以相減，結果是**中間差幾個元素**，不是差幾個 byte：`last - first` 是 3。
  轉成 `unsigned char *` 再減，才是 byte 數 12（= 3 × 4）。
- 結果的型別是 `<stddef.h>` 裡的 **`ptrdiff_t`**（pointer difference type）：本機是 8 byte 的**有號**整數（`long`），
  因為相減可以是負的（`first - last` 是 −3）。`printf` 用 **`%td`** 印（`t` 是 `ptrdiff_t` 的長度修飾字，見[第 2 課第九節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#printf-的格式完整文法)〈`printf` 的格式：完整文法〉）。
- 對照 `sizeof` 的結果 `size_t`：**無號**，用 `%zu`。一個有號一個無號，混在一起比較就會踩到[第 2 課第七節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#七陷阱有號和無號混在一起比較)的陷阱。
- 兩個指標**相加沒有意義**，C 不允許（`p + q` 編譯錯誤）；指向**不同陣列**的指標相減是未定義行為。

---

## 三、陣列名稱什麼時候變成指標、什麼時候不會

`int a[5];` 的 `a` 在**大多數**運算式裡，會自動轉成「指向 `a[0]` 的指標」（型別 `int *`）。
這個轉換叫做**陣列退化成指標（array-to-pointer decay）**。例外只有幾個，最重要的是：

- `sizeof a`：得到整個陣列的大小，不退化。
- `&a`：得到「指向整個陣列」的指標，型別是 `int (*)[5]`，不退化。
- 用字串常數初始化 `char` 陣列（`char s[] = "hi";`，第四節）。

`decay.c`：

```c
#include <stdio.h>

void show(int a[])
{
    printf("函式裡 sizeof a = %zu\n", sizeof a);
}

int main(void)
{
    int a[5] = {0};
    int *p = a;

    printf("main 裡 sizeof a = %zu, sizeof p = %zu\n", sizeof a, sizeof p);
    show(a);
    printf("a      = %p   a + 1  = %p\n", (void *)a, (void *)(a + 1));
    printf("&a     = %p   &a + 1 = %p\n", (void *)&a, (void *)(&a + 1));
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o decay decay.c
decay.c: In function ‘show’:
decay.c:5:46: warning: ‘sizeof’ on array function parameter ‘a’ will return size of ‘int *’ [-Wsizeof-array-argument]
    5 |     printf("函式裡 sizeof a = %zu\n", sizeof a);
      |                                              ^
decay.c:3:15: note: declared here
    3 | void show(int a[])
      |           ~~~~^~~~~
$ ./decay
main 裡 sizeof a = 20, sizeof p = 8
函式裡 sizeof a = 8
a      = 0x7fffd4ec3200   a + 1  = 0x7fffd4ec3204
&a     = 0x7fffd4ec3200   &a + 1 = 0x7fffd4ec3214
```

### 函式參數寫成 `int a[]`，其實就是 `int *a`

- `main` 裡 `sizeof a` 是 20（陣列），`sizeof p` 是 8（指標）。
- 傳進 `show` 之後，`sizeof a` 變成 8：**函式參數宣告成 `int a[]`（甚至 `int a[5]`），編譯器一律把它當成 `int *a`**。
  呼叫 `show(a)` 時，`a` 已經退化成指標，傳過去的只有一個 8 byte 的位址，**陣列的長度沒有跟著傳過去**。
- gcc 知道這很容易誤會，所以 `-Wsizeof-array-argument`（預設就開）直接警告「這會回傳 `int *` 的大小」。

**結論：在 C 裡，把陣列交給函式時，長度一定要另外傳**（例如 `long sum(int *p, int n)`，第五、六節）。
C 標準函式庫也是這樣設計的：`memcpy(dst, src, n)`、`read(fd, buf, count)` 都帶長度。字串是唯一的例外——它靠結尾的 `\0` 知道自己在哪結束（第四節）。

### `a` 和 `&a`：位址一樣，型別不一樣

輸出最後兩行：`a` 和 `&a` 印出**同一個位址** `...3200`，但 `a + 1` 多 4、`&a + 1` 多 **20**（`0x14`）。
套用第二節的規則就懂了：`a` 退化成 `int *`，`+ 1` 走一個 `int`；`&a` 的型別是 `int (*)[5]`（指向「5 個 `int` 的陣列」），
`+ 1` 走一整個陣列 = 20 byte。**又一次：位址相同，型別決定怎麼走。**

### 算元素個數再跑迴圈：又碰到有號無號（[第 2 課第七節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#七陷阱有號和無號混在一起比較)）

`count.c`：

```c
#include <stdio.h>

int main(void)
{
    int a[5] = {1, 2, 3, 4, 5};
    int total = 0;

    for (int i = 0; i < sizeof a / sizeof a[0]; i++)   /* 第 8 行 */
        total += a[i];
    printf("total = %d\n", total);
    return 0;
}
```

```
$ gcc -Wall -o count count.c && echo "(-Wall 沒有警告)"
(-Wall 沒有警告)
$ gcc -Wall -Wextra -o count count.c
count.c: In function ‘main’:
count.c:8:23: warning: comparison of integer expressions of different signedness: ‘int’ and ‘long unsigned int’ [-Wsign-compare]
    8 |     for (int i = 0; i < sizeof a / sizeof a[0]; i++)   /* 第 8 行 */
      |                       ^
$ ./count
total = 15
```

`sizeof a / sizeof a[0]` 的型別是 `size_t`（`unsigned long`），`i` 是 `int`，比較時 `i` 被轉成 `unsigned long`。
這裡 `i` 從 0 開始、不會是負的，所以結果正確；但同樣的寫法只要 `i` 可能是負數就會出錯（[第 2 課第七節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#七陷阱有號和無號混在一起比較)）。
常見的改法是把 `i` 宣告成 `size_t`——但往回數的迴圈改成 `size_t` 又有另一個陷阱（作業第 5 題）。

---

## 四、字串：以 `\0` 結尾的 `char` 陣列

C 沒有「字串型別」。**字串（string）** 是一串 `char`，最後接一個值為 0 的 byte（`'\0'`，稱為**結尾空字元（null terminator）**）。
`"hi"` 在記憶體裡是 3 個 byte：`'h'`、`'i'`、`'\0'`（〈字元是什麼〉第三節的 `sizeof("A")` 是 2 就是這個原因）。
`strlen` 從開頭一個一個數，數到 `\0` 停，**不算 `\0` 本身**。它沒有其他辦法知道字串多長。

同樣寫 `"hi"`，放進陣列和交給指標是兩回事。`strings.c`：

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char s1[] = "hi";       /* 陣列：在堆疊上有自己的 3 個 byte */
    char *s2 = "hi";        /* 指標：指向字串常數 */

    printf("sizeof s1 = %zu, strlen(s1) = %zu\n", sizeof s1, strlen(s1));
    printf("sizeof s2 = %zu, strlen(s2) = %zu\n", sizeof s2, strlen(s2));
    printf("s1 在 %p\n", (void *)s1);
    printf("s2 指向 %p\n", (void *)s2);

    s1[0] = 'H';
    printf("改完 s1 = %s\n", s1);

    s2[0] = 'H';            /* 第 17 行：寫進唯讀記憶體 */
    printf("改完 s2 = %s\n", s2);
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o strings strings.c
$ ./strings; echo "exit=$?"
sizeof s1 = 3, strlen(s1) = 2
sizeof s2 = 8, strlen(s2) = 2
s1 在 0x7ffd6d4f7645
s2 指向 0x579d88111008
改完 s1 = Hi
exit=139
```

（互動式的 shell 還會另外印一行 segmentation fault 的訊息，字樣依 shell 而定；這裡用 `echo exit=$?` 看結束狀態，139 的意思見第五節。）

- **`char s1[] = "hi";`**：宣告一個 3 byte 的陣列，把 `h`、`i`、`\0` **複製**進去。`sizeof s1` 是 3（陣列大小，含 `\0`），
  位址在 `0x7ff…`（堆疊上）。它是你自己的記憶體，可以改。
- **`char *s2 = "hi";`**：`s2` 只是一個 8 byte 的指標，指向編譯器放在**執行檔裡**的字串常數（string literal）。
  `sizeof s2` 是 8（指標大小），位址在 `0x5…`（執行檔被載入的區域）。改它就當掉。

字串常數放在哪裡？用 `readelf -p`（把一個區段當字串印出來，見 [readelf完整選項參考](./readelf完整選項參考.md)）看 `.rodata`（read-only data，唯讀資料）區段：

```
$ readelf -p .rodata strings

String dump of section '.rodata':
  [     8]  hi
  [    10]  sizeof s1 = %zu, strlen(s1) = %zu\n
  [    38]  sizeof s2 = %zu, strlen(s2) = %zu\n
  ...
```

（後面幾行含中文的格式字串，`readelf` 把非 ASCII 的 byte 印成亂碼，省略。）`"hi"` 在 `.rodata` 的偏移 8——
`s2` 指向的 `0x...008` 結尾正是它。`printf` 的格式字串也全都在這裡。

在 gdb 裡跑，當掉時看它指向的那一頁的權限：

```
$ gdb -q ./strings
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x0000555555555262 in main () at strings.c:17
17	    s2[0] = 'H';            /* 第 17 行：寫進唯讀記憶體 */
(gdb) print s2
$1 = 0x555555556008 "hi"
(gdb) info proc mappings
          Start Addr           End Addr       Size     Offset  Perms  objfile
      0x555555554000     0x555555555000     0x1000        0x0  r--p   /…/strings
      0x555555555000     0x555555556000     0x1000     0x1000  r-xp   /…/strings
      0x555555556000     0x555555557000     0x1000     0x2000  r--p   /…/strings
      ...
      0x7ffffffdd000     0x7ffffffff000    0x22000        0x0  rw-p   [stack]
```

`0x555555556008` 落在 `0x555555556000`～`0x555555557000` 這一頁，權限是 **`r--p`：可讀、不可寫、不可執行**。
這就是 [ELF是什麼](./ELF是什麼-可執行與可連結格式的兩種視角.md) 講的：連結器把權限相同的區段打包成載入段，核心**以分頁為單位**設定權限。
對唯讀的分頁寫入，CPU 會拒絕，核心就送出 SIGSEGV（第五節）。**C 標準本身只說「修改字串常數是未定義行為」；
在 Linux／gcc 上，這個未定義行為的實際表現就是 segfault。**

**所以：要修改的字串，用 `char s[] = "..."`（有自己的副本）；只讀不改的，用指標也可以。**

### 陣列大小跟字串長度不一樣時：比較長、剛好、比較短

> 2026-09-29 批改作業第 3 題時補教。

`char s[] = "..."` 不寫大小時，編譯器照字串長度＋1（`\0`）決定。**自己寫了大小**，就有三種情況：

| 宣告 | 陣列大小 vs 字串 | 結果 | `-Wall -Wextra` 警告？ |
|---|---|---|---|
| `char name[16] = "Linux";` | 比較長（16 > 5＋1） | 前 6 格是 `L i n u x \0`，**剩下的格子全部補 0** | 沒有 |
| `char t[5] = "Linux";` | **剛好**等於字元數（5） | 放得下 5 個字元，**放不下 `\0`**——C 允許這樣寫，`t` 不是一個字串 | **沒有**（本機 gcc 13.3） |
| `char u[4] = "Linux";` | 比較短（4 < 5） | 只放得下 `Linu`，多的被丟掉，也沒有 `\0` | 有：`initializer-string for array of 'char' is too long` |

第一列「剩下補 0」是 C 的規則：陣列的初始值比陣列短時，沒給到的元素一律設成 0（`int a[10] = {1, 2};` 也是後 8 個為 0）。`fill.c`：

```c
#include <stdio.h>

int main(void)
{
    char name[16] = "Linux";
    for (int i = 0; i < 16; i++)
        printf("%d ", name[i]);
    printf("\n");
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 fill.c -o fill && ./fill
76 105 110 117 120 0 0 0 0 0 0 0 0 0 0 0
```

第二列最危險：**只有太短（第三列）會被警告，剛好塞滿、少了 `\0` 的那一種不會**。之後把 `t` 交給 `strlen`、`printf("%s")`，
它們會一路讀過 `t` 的結尾，直到碰巧遇到一個 0 為止。讀到哪裡停，取決於 `t` 後面緊鄰的是什麼。`layout.c` 印出三個陣列的位址：

```c
#include <stdio.h>

int main(void)
{
    char li[] = "Linux";
    char t[5] = "Linux";
    char u[4] = "Linux";
    printf("u  在 %p\n", (void *)u);
    printf("t  在 %p\n", (void *)t);
    printf("li 在 %p\n", (void *)li);
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 layout.c -o layout && ./layout      （編譯時只有 u 那一行的警告）
u  在 0x7fff67120019
t  在 0x7fff6712001d        ← u + 4
li 在 0x7fff67120022        ← t + 5
```

三個陣列在堆疊上**緊緊相連**：`u`（4 byte）後面就是 `t`（5 byte），`t` 後面就是 `li` 的 `Linux\0`。
所以對 `t` 算長度會讀過 `t`、一路讀完 `li` 才碰到 `\0`，得到 10（`LinuxLinux`）；對 `u` 則是 4＋5＋5 = 14（`LinuLinuxLinux`）。
如果 `t` 後面剛好是一個 0 byte（例如對齊留下的空隙），就會得到「看起來正確」的 5——**結果對，不代表程式對**，這正是第五節「下場一：安靜地出錯」。
堆疊上的排列是編譯器決定的，換最佳化等級、多一個變數都可能改變，不能依賴。

> 補充一個 I/O 的陷阱（第 ⑤ 站會正式講）：上面的輸出是在終端機上跑的。如果把輸出導向檔案或管線（`./strings > out.txt`），
> `printf` 會先把字存在程式自己的緩衝區裡，還沒寫出去程式就當掉，結果**什麼都看不到**。當掉的程式印得少，不代表它當在比較前面。

---

## 五、C 不檢查邊界：越界的三種下場

**越界存取（out-of-bounds access）**：讀寫陣列範圍以外的位置，例如 `int a[4]` 的 `a[4]`、`a[-1]`。
C 標準規定這是**未定義行為（UB，Undefined Behavior）**（[第 2 課第八節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#八溢位無號回繞有號是未定義行為)）：標準不規定會發生什麼，編譯器也不必檢查。
實際上 `a[4]` 就是 `*(a + 4)`——算出一個位址，照樣去讀寫。會發生什麼事，取決於**那個位址上剛好有什麼**：

| 下場 | 什麼時候 | 本節的例子 |
|---|---|---|
| **安靜地出錯** | 那個位址還在程式可以存取的記憶體裡（例如堆疊上的其他資料） | `oob.c`：讀到垃圾、寫壞別的東西，程式照常結束 |
| **被保護機制抓到** | 剛好蓋到編譯器放的「檢查值」 | `smash.c`：`*** stack smashing detected ***` |
| **segfault** | 那個位址所在的分頁**沒有對映**，或權限不允許這種存取 | `segv.c`（第六節）、`strings.c`（第四節） |

### 下場一：安靜地出錯

`oob.c`：

```c
#include <stdio.h>

int main(void)
{
    int a[4] = {1, 2, 3, 4};

    /* 讀：a[4] 已經超出陣列 */
    printf("a[4] = %d\n", a[4]);            /* 第 8 行 */

    /* 寫：i <= 4 多寫了一格 */
    for (int i = 0; i <= 4; i++)
        a[i] = 99;                          /* 第 12 行 */

    printf("寫完了，a[0] = %d\n", a[0]);
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o oob oob.c
$ ./oob; echo "exit=$?"
a[4] = -83499216
寫完了，a[0] = 99
exit=0
```

- `./oob; echo "exit=$?"` 是兩個命令：先跑 `oob`，不論成敗再用 `echo` 印出它的結束狀態 `$?`。這個寫法的逐段解說見 [分號與結束狀態](../linux/分號與結束狀態-命令串接與錢字號問號.md)（2026-09-28 課後提問）。
- `-Wall -Wextra` 在 `-O0` **一個警告都沒有**。
- `a[4]` 讀到一個垃圾值（每次執行都不同），多寫的那一格寫到了堆疊上 `a` 後面的某個東西，**程式照常結束，結束狀態 0**。
- 這是最危險的一種：錯了卻沒有任何跡象。那個被蓋掉的東西如果是另一個變數，錯誤會在很久以後、很遠的地方才出現。

改用 `-O2` 編譯，gcc 反而會警告：

```
$ gcc -Wall -Wextra -g -O2 -o oob2 oob.c
oob.c: In function ‘main’:
oob.c:12:14: warning: iteration 4 invokes undefined behavior [-Waggressive-loop-optimizations]
   12 |         a[i] = 99;                          /* 第 12 行 */
      |         ~~~~~^~~~
oob.c:11:23: note: within this loop
   11 |     for (int i = 0; i <= 4; i++)
      |                     ~~^~~~
oob.c:8:5: warning: array subscript 4 is above array bounds of ‘int[4]’ [-Warray-bounds=]
    8 |     printf("a[4] = %d\n", a[4]);            /* 第 8 行 */
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~
oob.c:5:9: note: while referencing ‘a’
    5 |     int a[4] = {1, 2, 3, 4};
      |         ^
oob.c:12:10: warning: array subscript 4 is above array bounds of ‘int[4]’ [-Warray-bounds=]
   12 |         a[i] = 99;                          /* 第 12 行 */
      |         ~^~~
oob.c:5:9: note: while referencing ‘a’
    5 |     int a[4] = {1, 2, 3, 4};
      |         ^
$ ./oob2; echo "exit=$?"
a[4] = 1353146480
寫完了，a[0] = 99
exit=0
```

- `-Warray-bounds` 和 `-Waggressive-loop-optimizations` 是**最佳化過程順便做的分析**：`-O0` 不做這些分析，所以不會警告
  （`-Warray-bounds` 其實已經被 `-Wall` 打開了，只是沒有分析就沒有東西可報）。
- 第一個警告直接說出第 2 課的觀念：「第 4 圈會觸發未定義行為」——gcc 知道 `a[4]` 是 UB，就可以假設迴圈跑不到第 4 圈，並依此最佳化。
- **這些警告只抓得到編譯時看得出來的越界**（索引是常數或迴圈範圍固定）。索引來自使用者輸入、函式參數時，編譯器什麼都看不出來（第六節的 `segv.c` 就沒有任何警告）。

### 下場二：被堆疊保護抓到

`smash.c`：往 8 byte 的 `char` 陣列寫 32 個 `'A'`：

```c
#include <stdio.h>

int main(void)
{
    char buf[8];
    int i;

    printf("buf 在 %p，i 在 %p\n", (void *)buf, (void *)&i);

    /* 往 8 byte 的陣列寫 32 個 byte */
    for (i = 0; i < 32; i++)
        buf[i] = 'A';                       /* 第 12 行 */

    printf("迴圈結束時 i = %d\n", i);
    return 0;                               /* 第 15 行 */
}                                           /* 第 16 行 */
```

```
$ gcc -Wall -Wextra -g -O0 -o smash smash.c
$ ./smash; echo "exit=$?"
buf 在 0x7fffc9f4b330，i 在 0x7fffc9f4b32c
迴圈結束時 i = 32
*** stack smashing detected ***: terminated
exit=134
```

- 迴圈**完整跑完**、`printf` 也印了——越界寫入的當下沒有人發現。
- 到 `main` 要**結束時**，才出現 `*** stack smashing detected ***`，程式被終止。

這是 gcc 的**堆疊保護（stack protector）**：編譯器在函式的區域陣列**後面**（較高位址）放一個隨機的**檢查值（canary，金絲雀值**，
取名自礦坑裡用來提早發現毒氣的金絲雀），函式**返回前**檢查它有沒有被改掉；被改了就呼叫 glibc 的 `__stack_chk_fail`，印出這行訊息並中止程式。
Ubuntu 的 gcc **預設**就開了 `-fstack-protector-strong`（本機實測）：

```
$ gcc -Q --help=common | grep fstack-protector
  -fstack-protector           		[disabled]
  -fstack-protector-all       		[disabled]
  -fstack-protector-explicit  		[disabled]
  -fstack-protector-strong    		[enabled]
```

它只在**函式返回時**檢查一次，所以：抓到的時間點晚於犯錯的時間點；而且只抓得到「一路寫到檢查值」的越界——只多寫 1 格、剛好沒碰到檢查值（像 `oob.c`）就抓不到。

**為什麼 `i` 沒被蓋掉？** 輸出第一行：`i` 的位址比 `buf` **低** 4 byte，而越界是往高位址寫，所以沒碰到 `i`。
這是 gcc 在這次編譯的排法，**不是保證**；換個編譯器或選項，被蓋掉的可能就是 `i`，迴圈就會出現莫名其妙的行為。

### 關掉保護，看看下面是什麼：返回時 segfault

```
$ gcc -Wall -Wextra -g -O0 -fno-stack-protector -o smash_np smash.c
$ ./smash_np; echo "exit=$?"
buf 在 0x7ffe2ea6f4e8，i 在 0x7ffe2ea6f4e4
迴圈結束時 i = 32
exit=139
```

一樣跑完迴圈、印完字，然後以 139 結束（segfault）。用 gdb 看當在哪：

```
$ gdb -q ./smash_np
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x00005555555551b7 in main () at smash.c:16
16	}                                           /* 第 16 行 */
```

**當在第 16 行 `}`——函式結束的地方，不是寫壞東西的第 12 行。** 在第 15 行停下來，看被蓋掉的是什麼：

```
(gdb) break 15
(gdb) run
Breakpoint 1, main () at smash.c:15
15	    return 0;                               /* 第 15 行 */
(gdb) print &buf
$1 = (char (*)[8]) 0x7fffffffd308
(gdb) x/32xb buf
0x7fffffffd308:	0x41	0x41	0x41	0x41	0x41	0x41	0x41	0x41
0x7fffffffd310:	0x41	0x41	0x41	0x41	0x41	0x41	0x41	0x41
0x7fffffffd318:	0x41	0x41	0x41	0x41	0x41	0x41	0x41	0x41
0x7fffffffd320:	0x41	0x41	0x41	0x41	0x41	0x41	0x41	0x41
(gdb) info frame
Stack level 0, frame at 0x7fffffffd320:
 rip = 0x5555555551b1 in main (smash.c:15); saved rip = 0x4141414141414141
 ...
 Saved registers:
  rbp at 0x7fffffffd310, rip at 0x7fffffffd318
```

- `print &buf` 的型別是 `char (*)[8]`——第三節的「指向整個陣列的指標」。
- `x/32xb` 看到從 `buf` 開始 32 個 byte 全是 `0x41`（`'A'` 的 ASCII 碼）。
- `info frame` 說：**「`saved rip` 存在 `0x7fffffffd318`，值是 `0x4141414141414141`」**。
  用中文說：一個函式結束時，要跳回「呼叫它的那個地方」繼續執行，**那個返回位址就存在堆疊上**，就在區域變數的上面（較高位址）。
  這裡它在 `buf` 往後 16 byte 的地方，被 `'A'` 蓋成了 `0x4141414141414141`。
  （`rip` 是 CPU 裡記錄「下一個要執行的指令在哪」的暫存器；`saved rip` 就是存起來、等返回時放回去的那個值。暫存器與堆疊框是第 4、5 課的內容，這裡只要知道「返回位址存在堆疊上」。）
- `main` 在第 16 行返回，CPU 跳到 `0x4141414141414141`——這個位址連 canonical 都不是（[第 2 課第二節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#二指標就是位址)〈位址看起來只有 6 byte？〉：最上面 16 bit 必須全 0 或全 1），
  更不可能有對映，於是 segfault。

這就是**緩衝區溢位（buffer overflow）**：往陣列寫超過它的大小，蓋掉旁邊的資料。蓋到返回位址時，
如果寫進去的不是 `'A'` 而是精心挑選的位址，程式就會跳去攻擊者想要的地方——這是歷史上最經典的漏洞類型，也是堆疊保護存在的原因。

### 結束狀態 139 和 134 是什麼

程式被**訊號（signal）** 終止時，shell 把結束狀態設成 **128 + 訊號編號**：

| 結束狀態 | 訊號 | 誰送的、為什麼 |
|---|---|---|
| 139 = 128 + 11 | `SIGSEGV`（segmentation violation，區段違規） | 核心：程式存取了沒對映、或權限不允許的位址 |
| 134 = 128 + 6 | `SIGABRT`（abort，中止） | 程式自己：`__stack_chk_fail` 發現檢查值被改，呼叫 `abort()` |

用 `kill -l <編號>` 可以把編號換成名字（本機 zsh：`kill -l 11` 印 `SEGV`；`kill -l 6` 印 `IOT`，是 `ABRT` 的舊別名）。
訊號是第 ② 站（行程）的主題，這裡只需要知道：**segfault 不是 C 語言的機制，是 CPU 與核心的機制**——
CPU 查分頁表發現這個位址不能這樣存取，交給核心處理，核心對這個行程送出 `SIGSEGV`，預設動作是終止行程。

---

## 六、用 gdb 找 segfault：實際走一次

最常見的 segfault 情境：函式收到的長度是錯的。`segv.c`：

```c
#include <stdio.h>

long sum(int *p, int n)
{
    long s = 0;
    for (int i = 0; i < n; i++)
        s += p[i];              /* 第 7 行 */
    return s;
}

int main(void)
{
    int a[10];
    for (int i = 0; i < 10; i++)
        a[i] = i;

    printf("sum(a, 10) = %ld\n", sum(a, 10));
    printf("sum(a, 1000000) = %ld\n", sum(a, 1000000));   /* 第 18 行：長度傳錯 */
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o segv segv.c        ← 沒有任何警告
$ ./segv; echo "exit=$?"
sum(a, 10) = 45
exit=139
```

只知道「當了」，不知道當在哪。用 gdb 一步一步問：

**第 1 步：跑起來，讓它當在 gdb 裡。**

```
$ gdb -q ./segv
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x000055555555519d in sum (p=0x7fffffffd2f0, n=1000000) at segv.c:7
7	        s += p[i];              /* 第 7 行 */
```

gdb 攔下了 `SIGSEGV`，程式停在出事的那一刻：`sum` 函式、第 7 行，參數 `n=1000000`。

**第 2 步：`backtrace`（`bt`）——誰呼叫了誰。**

```
(gdb) bt
#0  0x000055555555519d in sum (p=0x7fffffffd2f0, n=1000000) at segv.c:7
#1  0x000055555555522a in main () at segv.c:18
```

`#0` 是當掉的那一層，`#1` 是呼叫它的：`main` 的第 18 行。**錯誤的長度就是從那裡來的。**

**第 3 步：看當時的值。**

```
(gdb) print i
$1 = 1860
(gdb) print &p[i]
$2 = (int *) 0x7ffffffff000
(gdb) print &p[i] - p
$3 = 1860
(gdb) x/4xb &p[i]
0x7ffffffff000:	Cannot access memory at address 0x7ffffffff000
```

- 已經讀到第 1860 個元素——陣列只有 10 個，**前面 1850 次越界讀取都沒有當掉**，只是安靜地讀了垃圾（下場一）。
- 要讀的位址是 `0x7ffffffff000`，gdb 自己也讀不到（`Cannot access memory`）。
- `print` 裡可以寫 C 的指標運算：`&p[i] - p` 得到 1860，跟第二節「相減得到元素個數」一致。

**第 4 步：這個位址在哪？**

```
(gdb) info proc mappings
          Start Addr           End Addr       Size     Offset  Perms  objfile
      ...
      0x7ffffffdd000     0x7ffffffff000    0x22000        0x0  rw-p   [stack]
  0xffffffffff600000 0xffffffffff601000     0x1000        0x0  --xp   [vsyscall]
```

`[stack]` 的結尾（End Addr，不含）正好是 `0x7ffffffff000`。陣列 `a` 在堆疊上，一路往高位址讀，
**讀到堆疊區域的盡頭、踏進沒有對映的分頁的那一刻，才 segfault**。
驗算：`p` 是 `0x7fffffffd2f0`，1860 × 4 = 7440 = `0x1d10`，`0x7fffffffd2f0 + 0x1d10 = 0x7ffffffff000`。

**第 5 步：切到呼叫者那一層看。**

```
(gdb) ptype p
type = int *
(gdb) print *p@10
$4 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
(gdb) frame 1
#1  0x000055555555522a in main () at segv.c:18
18	    printf("sum(a, 1000000) = %ld\n", sum(a, 1000000));   /* 第 18 行：長度傳錯 */
(gdb) ptype a
type = int [10]
(gdb) print a
$5 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
(gdb) print sizeof a
$6 = 40
```

- 在 `sum` 裡，`p` 的型別是 `int *`：`print p` 只會印出位址，**gdb 也不知道它指向幾個元素**（第三節：長度沒有跟著傳進來）。
  要看內容，用 gdb 的 **`@` 運算子**：`*p@10` 的意思是「從 `*p` 開始，把連續 10 個同型別的東西當成陣列印出來」。
  `@` 是 gdb 自己的語法，不是 C（`help print` 有說明）。
- `frame 1` 切到 `main` 那一層（程式本身沒有動），在那裡 `a` 還是 `int [10]`，`print a` 直接印出整個陣列，`sizeof a` 是 40。

### 當掉的那一行 ≠ 犯錯的那一行

| 例子 | 當在 | 犯錯在 |
|---|---|---|
| `segv.c` | 第 7 行 `s += p[i]`（`sum` 裡） | 第 18 行：傳了錯的長度（`main` 裡） |
| `smash.c`（關掉保護） | 第 16 行 `}` | 第 12 行：寫超過 8 byte |
| `smash.c`（有保護） | `main` 返回時 | 第 12 行 |

segfault 發生在**第一次碰到不能碰的分頁**的時候，那往往離真正的錯誤很遠。所以 gdb 的用法是：
`bt` 找出當掉的位置**和一路呼叫過來的路徑**，在每一層用 `print` 看參數與變數，**往回推「這個錯的值是從哪裡來的」**。

### 作業第 4、5 題的補教：當掉的位置由「哪裡沒有對映」決定

> 2026-09-30 批改作業第 4、5 題時補教。三件事：全域陣列為什麼讀進 `[heap]` 才當、倒著讀為什麼剛好約 8 MB 才當、十六進位的位址怎麼驗算。

**第一件：全域陣列 `data` 讀出界，當在哪裡？** 作業第 4 題的 `find.c`（完整原始碼）：

```c
#include <stdio.h>

int data[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int *find(int *p, int target)
{
    int *start = p;             /* 只是為了在 gdb 裡算「走了多遠」 */
    while (*p != target)        /* 第 8 行 */
        p++;
    (void)start;                /* 告訴編譯器「我知道 start 沒被用到」，避免 -Wextra 的警告 */
    return p;
}

int main(void)
{
    printf("找 5：第 %td 個\n", find(data, 5) - data);
    printf("找 7：第 %td 個\n", find(data, 7) - data);   /* 第 17 行 */
    return 0;
}
```

在 gdb 裡跑（`gcc -Wall -Wextra -g -O0 find.c -o find`，`gdb -q ./find`，`run`）：

```
Program received signal SIGSEGV, Segmentation fault.
0x000055555555516b in find (p=0x55555557a000, target=7) at find.c:8
(gdb) print &data
$2 = (int (*)[8]) 0x555555558020 <data>
(gdb) print p - start
$1 = 34808
(gdb) info proc mappings                                    （節錄）
      0x555555558000     0x555555559000     0x1000     0x3000  rw-p   /…/find      ← data 在這裡（.data）
      0x555555559000     0x55555557a000    0x21000        0x0  rw-p   [heap]       ← 緊接在後
```

- `data` 在執行檔自己的 `rw-p` 那一段（可讀寫、有檔名 `find`，也就是 `.data` 區段所在的載入段，見 [ELF是什麼](./ELF是什麼-可執行與可連結格式的兩種視角.md)）。
- 那一段結束在 `0x555555559000`，但 **`[heap]` 剛好從同一個位址開始**，中間沒有空隙。`p` 走出 `.data` 時踏進的是**有對映**的 `[heap]`，所以不會當；
  一路讀到 `[heap]` 的結尾 `0x55555557a000`（End Addr，不含），下一格沒有對映，才 segfault。
- 這跟堆疊保護的金絲雀無關：金絲雀只保護堆疊上的返回位址，而且只在函式返回時檢查；這裡是全域變數、只有讀取。

**但這個 34808 只在 gdb 裡成立。** gdb 預設會**關掉位址隨機化**（ASLR，見 [ELF是什麼](./ELF是什麼-可執行與可連結格式的兩種視角.md) 第三節），`[heap]` 才會緊貼在 `.data` 後面。
gdb 的 `set disable-randomization off` 可以打開它（這是 gdb 上百個 `set` 子命令之一，說明見 `help set disable-randomization`；分類見 [gdb完整命令參考](./gdb完整命令參考.md)）。本機實測三次：

```
$ gdb -q -batch -ex 'set disable-randomization off' -ex run -ex 'print p - start' -ex 'print p' -ex 'info proc mappings' ./find
$1 = 1016
$2 = (int *) 0x5c2bfcd70000
      0x5c2bfcd6f000     0x5c2bfcd70000     0x1000     0x3000  rw-p   /…/find
      0x5c2c38d59000     0x5c2c38d7a000    0x21000        0x0  rw-p   [heap]     ← 離得很遠
（另外兩次也都是 1016，只有位址不同）
```

開著 ASLR 時，`[heap]` 被放到一段隨機距離之外，`.data` 後面就是沒有對映的空洞，所以一走出 `.data` 那一頁就當：
`data` 在頁內偏移 `0x20`，那一頁還剩 `0x1000 − 0x20` = 4064 byte ＝ **1016 個 `int`**。直接 `./find` 跑也是這種情況。
**同一個越界，在 gdb 裡和 gdb 外當在不同的地方**——再次說明「當在哪裡」只看旁邊的記憶體有沒有對映，跟錯誤本身無關。

**第二件：`back.c` 倒著讀，為什麼剛好約 209 萬行才當？** 作業第 5 題的 `back.c`：

```c
#include <stdio.h>

int main()
{
    int a[5] = {1, 2, 3, 4, 5};
    for (size_t i = sizeof a / sizeof a[0] - 1; i >= 0; i--)
        printf("%d\n", a[i]);
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -o back back.c        （-Wtype-limits 警告 i >= 0 永遠成立）
$ ./back | wc -l
2093475
$ ulimit -s
8192
```

- `i` 從 0 再減 1，變成 `SIZE_MAX`（18446744073709551615）。`a[i]` 是 `*(a + i)`，位址是 `a + i × 4`。位址只有 64 bit，超過 2⁶⁴ 就回繞（跟第 2 課無號整數回繞同一件事）：
  `SIZE_MAX × 4` = 2⁶⁶ − 4，對 2⁶⁴ 取餘數是 2⁶⁴ − 4，加到 `a` 上等於 **`a − 4`**，也就是 `a[-1]`。再減一次是 `a[-2]`……
  所以迴圈實際上是**從 `a` 往低位址、一格一格倒著讀**，這就是 ASan 報 `stack-buffer-underflow`（在陣列**前面**）的原因。
- `a` 在堆疊上。堆疊往**低位址**長，`info proc mappings` 看到的 `[stack]` 起初只有 `0x22000`（136 KB），但往下讀到還沒對映的地方時，
  **核心會自動把堆疊往下延長**，直到上限 `ulimit -s`（本機 8192 KB ＝ 8 MB）。
- 209 萬行 × 4 byte ≈ 8.37 MB，差不多就是 8 MB 的堆疊上限（`a` 上面還有環境變數、命令列參數等，所以不是剛好 8 MB）。讀到上限以下，核心不再延長，才 segfault。

**第三件：十六進位的位址怎麼驗算？** 不必手算，交給工具：

```
$ printf '%#x\n' $((0x555555558020 + 4*34808))      # shell：$(( )) 做整數運算，printf %#x 印成 0x 開頭的十六進位
0x55555557a000
(gdb) print/x 0x555555558020 + 4*34808              # gdb：print/x 用十六進位印（見 gdb完整命令參考 的 x／print 格式字母）
$3 = 0x55555557a000
```

- `$(( ))` 是 shell 的**算術展開**（arithmetic expansion），認得 `0x` 開頭的十六進位；這裡只用到 `+`、`*` 兩個運算子，
  完整運算子清單（`-`、`/`、`%`、`<<`、`&`、比較、三元運算……）見 `man bash` 的 ARITHMETIC EVALUATION 一節。
- `printf` 的 `%#x`：`x` 是十六進位、`#` 是「加上 `0x` 前綴」，跟 C 的 `printf` 同一套格式（[第 2 課第九節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#printf-的格式完整文法)）。
- gdb 的 `print/x`：`/x` 是輸出格式，完整的格式字母見 [gdb完整命令參考第三節](./gdb完整命令參考.md#三gdb-內部命令的共通文法)〈輸出格式 `/FMT`：`print` 與 `x` 共用〉。
- 驗算的意思：34808 × 4 = 139232 = `0x21fe0`，`0x555555558020 + 0x21fe0 = 0x55555557a000`，正好是 `[heap]` 的結尾。

---

## 七、AddressSanitizer：在第一次越界的當下抓到它

第五節的三種下場有個共同問題：**越界的當下沒有人發現**。
**AddressSanitizer（ASan，位址消毒器）** 是 gcc／clang 內建的工具：加 `-fsanitize=address` 編譯，編譯器會在**每一次**讀寫記憶體前插入檢查，
並在每個陣列的前後放一段**禁區（redzone）**。一碰到禁區就立刻停下來，報告**哪一行、讀還是寫、幾個 byte、越過了哪個變數**。

它跟第 2 課的 UBSan（`-fsanitize=undefined`）是同一家族：UBSan 抓有號溢位這類 UB，ASan 抓記憶體存取錯誤。

拿第五節的 `oob.c` 來試（原始碼同上，不用改）：

```
$ gcc -Wall -Wextra -g -O0 -fsanitize=address -o oob_asan oob.c
$ ./oob_asan; echo "exit=$?"
=================================================================
==118093==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x701fac900030 at pc 0x5660c03173f9 bp 0x7ffd5c286a00 sp 0x7ffd5c2869f0
READ of size 4 at 0x701fac900030 thread T0
    #0 0x5660c03173f8 in main /…/oob.c:8
    #1 0x701faea2a1c9 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:58
    #2 0x701faea2a28a in __libc_start_main_impl ../csu/libc-start.c:360
    #3 0x5660c0317184 in _start (/…/oob_asan+0x1184) (BuildId: 21d3ca8f73b8fb972ee2af64ced150aab2712db2)

Address 0x701fac900030 is located in stack of thread T0 at offset 48 in frame
    #0 0x5660c0317258 in main /…/oob.c:4

  This frame has 1 object(s):
    [32, 48) 'a' (line 5) <== Memory access at offset 48 overflows this variable
HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
      (longjmp and C++ exceptions *are* supported)
SUMMARY: AddressSanitizer: stack-buffer-overflow /…/oob.c:8 in main
Shadow bytes around the buggy address:
  ...
=>0x701fac900000: f1 f1 f1 f1 00 00[f3]f3 00 00 00 00 00 00 00 00
  ...
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
  Stack mid redzone:       f2
  Stack right redzone:     f3
  ...（共 18 種標記，省略其餘）
==118093==ABORTING
exit=1
```

（路徑以 `/…/` 省略，`Shadow bytes` 上下各 5 行全 `00` 的列省略。）逐段讀：

| 報告的哪裡 | 意思 |
|---|---|
| `stack-buffer-overflow` | 錯誤種類：堆疊上的陣列溢位（其他種類如 `heap-buffer-overflow`、`stack-buffer-underflow`） |
| `READ of size 4` | **讀**了 **4 byte**（一個 `int`）；寫入會是 `WRITE` |
| `#0 ... in main /…/oob.c:8` | 發生在 `oob.c` **第 8 行**——就是 `a[4]` 那一行，不是之後某個地方 |
| `[32, 48) 'a' (line 5) <== Memory access at offset 48 overflows this variable` | 這個堆疊框裡有一個變數 `a`（第 5 行宣告），佔偏移 32～47；存取的是偏移 48——**剛好超出 `a` 的結尾** |
| `Shadow bytes` 那一列 | ASan 用 1 個「影子 byte」記錄每 8 個 byte 能不能碰：`00` 可以、`f1`／`f3` 是陣列左右的禁區；`[f3]` 是這次碰到的那一格 |
| `ABORTING`、`exit=1` | **第一個錯誤就停**，後面第 12 行的越界寫入沒有機會報告 |

### `[96, 101)` 怎麼讀：半開區間、偏移與影子 byte

> 2026-09-30 補：批改作業第 3-3 題時使用者問「`[96,101)` 是什麼意思」。

**`[a, b)` 是數學的「半開區間」（half-open interval）寫法**：方括號 `[` 表示**包含**這一端，圓括號 `)` 表示**不包含**。
所以 `[96, 101)` 是 96 ≤ 偏移 < 101，也就是 96、97、98、99、100 這 **5 個 byte**。記法：

- 長度 = 右端 − 左端：101 − 96 = 5，剛好是 `char t[5]` 的大小，不用 ±1。
- 右端那個數字**就是「剛好超出結尾」的第一個 byte**。報告說存取的是 `offset 101`，一看就知道是 `t` 後面緊接的那一格（`t[5]`）。
- C 的習慣本來就是這樣：陣列索引 0～n−1、迴圈寫 `i < n`，`n` 本身不在範圍內——`[0, n)`。

**偏移（offset）從哪裡算？** 從這個函式的「區域變數區塊」起點算起，以 byte 為單位。報告的位址減掉偏移就是起點。
下面是作業第 3 題 `strlen.c`（使用者的作業程式）的 ASan 輸出，完整原始碼：

```c
#include <stdio.h>

size_t my_strlen(char *s){
    char *start = s;
    while (*s != '\0') {                                        /* 第 5 行：越界讀取發生在這裡 */
        s++;
    }
    return s - start;
}

int main() {
    char li[] = "Linux";
    char empty[] = ""; 
    char word[] = "字";
    char t[5] = "Linux";                                        /* 第 15 行：剛好 5 格，沒有 '\0' */
    char u[4] = "Linux";
    printf("Length of '%s' is %zu\n", li, my_strlen(li));
    printf("Length of '%s' is %zu\n", empty, my_strlen(empty));
    printf("Length of '%s' is %zu\n", word, my_strlen(word));
    printf("Length of '%s' is %zu\n", t, my_strlen(t));        /* 第 20 行 */
    printf("Length of '%s' is %zu\n", u, my_strlen(u));

    char name[16] = "Linux";
    printf("Length of '%s' is %zu\n", name, sizeof name);
    printf("Length of '%s' is %zu\n", name, my_strlen(name));
    
    return 0;
}
```

```
$ gcc -Wall -Wextra -g -O0 -fsanitize=address strlen.c -o strlen_asan    （u 那一行的警告省略）
$ ./strlen_asan                                                              （節錄）
==17658==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x700862d00065 ...
READ of size 1 at 0x700862d00065 thread T0
    #0 0x5f45c56ac2fb in my_strlen strlen.c:5
Address 0x700862d00065 is located in stack of thread T0 at offset 101 in frame
  This frame has 6 object(s):
    [48, 49) 'empty' (line 13)
    [64, 68) 'word' (line 14)
    [80, 84) 'u' (line 16)
    [96, 101) 't' (line 15) <== Memory access at offset 101 overflows this variable
    [128, 134) 'li' (line 12)
    [160, 176) 'name' (line 23)
Shadow bytes around the buggy address:
=>0x700862d00000: f1 f1 f1 f1 f1 f1 01 f2 04 f2 04 f2[05]f2 f2 f2
  0x700862d00080: 06 f2 f2 f2 00 00 f3 f3 00 00 00 00 00 00 00 00
```

- 位址 `0x700862d00065` − 偏移 101（`0x65`）= `0x700862d00000`，正是 `=>` 那一列的開頭：區域變數區塊從這裡開始。
- 每個變數的區間長度都等於它的大小：`empty` 1（`""` 只有 `\0`）、`word` 4（`字` 的 3 byte ＋ `\0`）、`u` 4、`t` 5、`li` 6、`name` 16。
- 區間之間**有空隙**（例如 `[84, 96)`、`[101, 128)`）：那就是 ASan 塞進去的**禁區**。沒有 ASan 時，同一支程式的 `u`、`t`、`li` 是緊緊相連的（第四節〈陣列大小跟字串長度不一樣時〉的實測）——
  所以一般編譯讀過 `t` 會安靜地讀進 `li`，ASan 版讀過 `t` 則立刻踩進禁區。

**影子 byte 那一列跟區間是同一件事的另一種寫法**：1 個影子 byte 代表 8 個真正的 byte，`=>` 那一列的 16 個影子 byte 就是偏移 0～127：

```
影子 byte：  f1 f1 f1 f1 f1 f1 | 01    | f2    | 04    | f2    | 04    | f2    |[05]    | f2 f2 f2
代表偏移：   0 ～ 47           | 48～55 | 56～63 | 64～71 | 72～79 | 80～87 | 88～95 | 96～103 | 104～127
對應變數：   左禁區             | empty  | 禁區   | word   | 禁區   | u      | 禁區   | t       | 禁區
```

- `00` 表示這 8 個 byte 全部可以碰；`01`～`07` 表示**只有前 N 個**可以碰。`[05]` 就是「偏移 96～103 這 8 個 byte 裡，只有前 5 個（96～100）屬於 `t`」——跟 `[96, 101)` 說的完全一樣。
- 方括號 `[05]` 標出這次存取落在哪一組；偏移 101 是這組的第 6 個 byte，超出前 5 個，所以報錯。
- 下一列開頭的 `06` 是 `li`（偏移 128～133，6 個 byte），`00 00` 是 `name` 的 16 個 byte。

---

**上圖的 `01`：影子 byte 的值是「個數」，不是資料**

> 2026-10-11 提問：「這裏01到底是什麼意思?」（指上圖 `empty` 那一格的 `01`）

影子 byte 存的**不是記憶體裡的內容**，而是 ASan 記的一個**計數**：「這一組 8 個 byte 裡，從開頭算起有幾個可以碰」。
所以 `01` 的意思是：**偏移 48～55 這 8 個 byte 裡，只有第 1 個（偏移 48）可以碰**，49～55 都是禁區。
為什麼只有 1 個？因為這一組裡只放了 `empty`，而 `char empty[] = "";` 只有一個 `'\0'`，大小是 1 byte——報告裡的 `[48, 49) 'empty'` 說的是同一件事。

影子 byte 的值整理成表。這裡只列堆疊陣列會遇到的 5 列；報告最後的 `Shadow byte legend` 一共列 18 種（`00` 算一種、`01`～`07` 合算一種，其餘是 heap、全域變數、已釋放記憶體等用的禁區標記），每次 ASan 報錯都會印出完整清單：

| 影子 byte | 意思 | 本節的例子 |
|---|---|---|
| `00` | 8 個 byte 全部可以碰 | `name` 的 16 byte → `00 00` |
| `01`～`07` | 只有前 N 個可以碰，後面 8 − N 個不行 | `empty` 1 byte → `01`；`word`、`u` 4 byte → `04`；`t` 5 byte → `05` |
| `f1` | 堆疊左禁區（第一個變數前面） | 偏移 0～47 |
| `f2` | 堆疊中間禁區（變數之間） | `01` 後面的 `f2` |
| `f3` | 堆疊右禁區（最後一個變數後面） | 本節第一份輸出的 `[f3]` |

沒有 `08`：8 個全可以碰就寫 `00`。也沒有「中間幾個可以、前面不行」的寫法，因為 ASan 會把每個變數的起點對齊到 8 的倍數（上面區間的左端 48、64、80、96、128、160 都是 8 的倍數），可以碰的部分一定從一組的開頭算起。

**一個變數比 8 byte 大時**，前面完整的幾組寫 `00`，最後不滿 8 個的那一組寫剩下的個數。用一個實際的程式看 `01` 和「`00` ＋ 餘數」。

`shadow.c`（檔案：[`shadow.c`](../small-project/s1-03-arrays-pointers/note-sample/shadow.c)）完整原始碼：

```c
#include <stdio.h>

int main(int argc, char *argv[])
{
    char empty[] = "";            /* 1 byte：只有 '\0' */
    char c11[11] = "0123456789";  /* 11 byte：10 個字元 + '\0' */
    int i = argc;                 /* 不帶參數執行時 argc = 1 */

    (void)argv;
    printf("%d\n", c11[0]);
    printf("%d\n", empty[i]);     /* 第 11 行：empty[1]，越界 1 格 */
    return 0;
}
```

（`i` 從 `argc` 來，是為了讓 gcc 在編譯時看不出是 `empty[1]`，不會先警告。）

```
$ gcc -Wall -Wextra -g -O0 -fsanitize=address shadow.c -o shadow
$ ./shadow                                                       （節錄）
==14028==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x753511800031 ...
READ of size 1 at 0x753511800031 thread T0
    #0 0x56aefe72c3a4 in main /…/shadow.c:11
Address 0x753511800031 is located in stack of thread T0 at offset 49 in frame
  This frame has 2 object(s):
    [48, 49) 'empty' (line 5) <== Memory access at offset 49 overflows this variable
    [64, 75) 'c11' (line 6)
Shadow bytes around the buggy address:
=>0x753511800000: f1 f1 f1 f1 f1 f1[01]f2 00 03 f3 f3 00 00 00 00
```

逐格對照：

```
影子 byte：  f1 f1 f1 f1 f1 f1 | [01]   | f2     | 00     | 03     | f3 f3
代表偏移：   0 ～ 47           | 48～55 | 56～63 | 64～71 | 72～79 | 80～95
對應變數：   左禁區             | empty  | 中間禁區 | c11 前 8 byte | c11 後 3 byte | 右禁區
```

- `[01]`：`empty` 佔 `[48, 49)`，1 byte → 這組只有前 1 個可以碰。這次讀的是偏移 49（`empty[1]`），是這組的第 2 個 byte，超出前 1 個，所以報錯；方括號標出的就是這一組。
- `00 03`：`c11` 佔 `[64, 75)`，11 byte ＝ 8 ＋ 3，所以是一組全可碰的 `00`，加上一組只有前 3 個可碰的 `03`。
- 反過來讀也可以：看到 `00 03`，就知道那個變數是 8 × 1 ＋ 3 ＝ 11 byte。

*（追問補充結束，以下回到主線）*

---

**附帶一提：這個位址為什麼不像 `[stack]` 的 `0x7ff…`？** ASan 預設開著 `detect_stack_use_after_return`（`ASAN_OPTIONS=help=1 ./strlen_asan` 可以看到 `Current Value: true`），
它會把區域變數放在自己另外配置的一塊記憶體（「假的堆疊」），才能抓「函式返回後還在用它的區域變數」這種錯。關掉它，位址就回到真正的堆疊，偏移不變：

```
$ ASAN_OPTIONS=detect_stack_use_after_return=0 ./strlen_asan     （節錄）
READ of size 1 at 0x7ffd5b033245 thread T0
Address 0x7ffd5b033245 is located in stack of thread T0 at offset 101 in frame
    [96, 101) 't' (line 15) <== Memory access at offset 101 overflows this variable
```

再拿 `smash.c` 試——剛才堆疊保護要等到返回時才抓到，ASan 在第一次越界時就抓到：

```
$ gcc -g -O0 -fsanitize=address -o smash_asan smash.c
$ ./smash_asan
...
WRITE of size 1 at 0x7236a2a00048 thread T0
    #0 0x576bbeb843c6 in main smash.c:12
  ...
  This frame has 2 object(s):
    [48, 52) 'i' (line 6)
    [64, 72) 'buf' (line 5) <== Memory access at offset 72 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow smash.c:12 in main
```

`WRITE of size 1`（寫 1 個 `char`）、**第 12 行**、越過 `buf` 的結尾——正是犯錯的那一行。

**ASan 的限制與用法：**

- 要**重新編譯**才有效，而且要加 `-g` 才有行號。報告是在執行時產生的：**沒被執行到的程式碼路徑，它抓不到**。
- 會讓程式變慢、用更多記憶體（官方文件說典型的減速約 2 倍，本機未量測），所以**用在開發與測試，不用在正式版**。
- 它的執行時行為可以用環境變數 `ASAN_OPTIONS` 調整。本機 gcc 13.3 的 ASan 用 `ASAN_OPTIONS=help=1 ./程式` 列出 **132 個**選項；
  本課**全部用預設值，一個都沒用到**，所以不逐項列，需要時用那個指令查。
- kernel 也有同樣的東西：**KASAN（Kernel Address Sanitizer）**，是 kernel 開發時找記憶體錯誤的主要工具（第二段 K0 以後會用到）。

---

## 八、本課用到的工具與選項

### `gcc`：本課新用到的選項

`gcc` 的選項有上千個，**這裡只列本課新用到的 7 個**（`-Wall`、`-Wextra`、`-g`、`-O0`、`-O2`、`-Wsign-compare` 見前兩課），
完整清單見 `man gcc`（警告在 Warning Options、`-fsanitize` 與 `-fstack-protector*` 在 Instrumentation Options）。
警告全部 427 個的查法見 [第 2 課第九節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#九本課用到的工具與選項)。

| 選項 | 作用 | 本機狀態 |
|---|---|---|
| `-Wsizeof-array-argument` | 對「宣告成陣列的函式參數」用 `sizeof` 時警告 | 預設開 |
| `-Warray-bounds` | 編譯時看得出來的越界警告；**需要最佳化分析（`-O2`）才報得出來** | `-Wall` 開（等級 1） |
| `-Waggressive-loop-optimizations` | 迴圈某一圈確定會觸發 UB 時警告（同樣要 `-O2`） | 預設開 |
| `-fstack-protector-strong` | 對含陣列等的函式插入檢查值，返回時檢查 | **Ubuntu 預設開** |
| `-fno-stack-protector` | 關掉堆疊保護（本課只為了示範） | — |
| `-fsanitize=address` | AddressSanitizer：每次記憶體存取都檢查，越界立刻報告 | — |
| `-Q --help=common` | 列出通用選項與目前狀態（本課用來確認 `-fstack-protector-strong` 預設開啟） | — |

### `gdb`：本課用到的命令

**這是全部 173 個頂層命令裡的 9 個**（加上 `info` 的 65 個子命令裡的 2 個），完整清單與每個命令的說明見
[gdb完整命令參考](./gdb完整命令參考.md) 第四、五節。

| 命令 | 本課怎麼用 | 參考 |
|---|---|---|
| `run` | 開始執行，當掉時 gdb 會攔下訊號、停在那一行 | 4.1 running |
| `break 15` | 在第 15 行設中斷點 | 4.2 breakpoints |
| `backtrace`（`bt`） | 列出呼叫路徑：`#0` 是目前這層，`#1` 是呼叫它的 | 4.4 stack |
| `frame 1` | 切換到 `#1` 那一層，才看得到那層的區域變數 | 4.4 stack |
| `print`（`p`） | 印出 C 表達式的值，可以寫 `&p[i] - p`、`sizeof a`；`*p@10` 是 gdb 的「連續 10 個」語法 | 4.3 data、第三節〈表達式〉 |
| `ptype` | 印出型別：`int *` vs `int [10]` | 4.3 data |
| `x/32xb 位址` | 從位址開始看 32 個 byte、十六進位 | 4.3 data、第三節〈`/FMT`〉 |
| `info proc mappings` | 行程的記憶體對映：每一段的位址範圍與權限（`r`／`w`／`x`） | 第五節 `info` |
| `info frame` | 目前堆疊框的詳細資訊，本課只看 `saved rip`（返回位址存在哪、值是多少） | 第五節 `info` |

### 其他

| 工具 | 本課用法 | 完整參考 |
|---|---|---|
| `readelf -p .rodata` | 把 `.rodata` 區段當字串印出來，看字串常數在哪 | [readelf完整選項參考](./readelf完整選項參考.md) |
| `printf` 的 `%td` | 印 `ptrdiff_t` | [第 2 課第九節 `printf` 完整文法](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#printf-的格式完整文法) |
| `ASAN_OPTIONS=help=1 ./程式` | 列出 ASan 全部 132 個執行時選項（本課沒用任何一個） | 同左 |
| `kill -l 11` | 把訊號編號換成名字 | `man 7 signal`（第 ② 站） |

---

## 九、動手作業

作業在 [`small-project/s1-03-arrays-pointers/`](../small-project/s1-03-arrays-pointers/README.md)，
自我測驗作答在同資料夾的 [`quiz.md`](../small-project/s1-03-arrays-pointers/quiz.md)。

---

## 自我測驗

> 參考答案寫在每題下面（2026-10-06 使用者指定）。作答時先遮住答案、自己想過再對照。

1. `int *p` 和 `unsigned char *c` 存著同一個位址，為什麼 `p + 1` 和 `c + 1` 不一樣？`p[3]` 在 C 標準裡是怎麼定義的？為什麼 `3[p]` 也能編譯，而且值一樣？
   > **參考答案**【[第二節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#二指標運算p--1-走一個元素不是一個-byte)〈`p[i]` 就是 `*(p + i)`〉】（2026-10-12 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   >
   > 1. `T *p` 的 `p + n` 走 `n × sizeof(T)` byte：`int *` 走 4，`unsigned char *` 走 1。
   > 2. `p[3]` 的定義是 **`*(p + 3)`**（往後走 3 個元素，再取值）。
   > 3. `3[p]` ＝ `*(3 + p)`，加法可以交換，所以等於 `*(p + 3)` ＝ `p[3]`。
   >
   > 詳細說明：位址本身一樣，差在用什麼型別看它。C 標準把下標定義成 `E1[E2]` ≡ `*((E1) + (E2))`；`p + 3` 只是位址，要加 `*` 才是值。`3[p]` 能編譯，證明 `[]` 只是「指標加法再取值」的縮寫。
2. `int a[10];` 在 `main` 裡 `sizeof a` 是 40，傳進 `void f(int a[])` 之後 `sizeof a` 變成 8。為什麼？這件事對「怎麼設計接收陣列的函式」有什麼影響？另外，`a` 和 `&a` 印出來的位址一樣，它們差在哪裡？
   > **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉、〈`a` 和 `&a`：位址一樣，型別不一樣〉】（2026-10-09 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   > - `sizeof` 為什麼變 8：
   >   1. 在 `main` 裡，`sizeof a` 是「陣列名稱不退化」的例外，量的是整個陣列：10 × 4 = 40 byte。
   >   2. 參數寫成 `int a[]` 其實就是 `int *a`，`f(a)` 傳過去的只是 `a[0]` 的位址，所以 `f` 裡的 `sizeof a` 是指標的 8 byte。
   > - 對函式設計的影響：
   >   1. 函式不知道陣列多長，**長度一定要另外當參數傳**（例如 `long sum(int *p, int n)`）。
   > - `a` 和 `&a`：
   >   1. 位址相同，但指的東西不同：`a` 退化成指向第一個元素（`int`）的指標，`&a` 是指向**整個陣列**的指標。
   >   2. 所以 `a + 1` 走 4 byte（一個 `int`），`&a + 1` 走 40 byte（一整個陣列）。
   >
   > 詳細說明：gcc 對這種寫法有 `-Wsizeof-array-argument` 警告。呼叫端用 `sizeof a / sizeof a[0]` 算長度，標準函式庫的 `memcpy`、`read` 也是這樣設計的；字串是例外，靠結尾的 `\0`。用型別的話說，`a` 是 `int *`，`&a` 是 `int (*)[10]`（2026-10-16 改判後從核心關鍵移到這裡：題目沒要求寫出型別）；括號讓 `*` 先跟名字結合，宣告變數時寫成 `int (*p)[10] = &a;`；沒有括號的 `int *[10]` 是「10 個 `int *` 組成的陣列」。
3. `char s1[] = "hi";` 可以改 `s1[0]`，`char *s2 = "hi";` 改 `s2[0]` 卻 segfault。兩者的 `"hi"` 分別在記憶體的哪裡？為什麼寫入一個會當、一個不會？你會怎麼在 gdb 裡確認？
   > **參考答案**【[第四節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#四字串以-0-結尾的-char-陣列)、[第五節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#五c-不檢查邊界越界的三種下場)開頭的表格】（2026-10-09 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   > - `"hi"` 在哪裡：
   >   1. `char s1[] = "hi";`：`"hi"` 在**堆疊**上（`s1` 是一個 3 byte 的區域陣列）。
   >   2. `char *s2 = "hi";`：`"hi"` 是字串常數，在 **`.rodata`**；`s2` 只是指向它的指標。
   > - 為什麼一個會當、一個不會：
   >   1. `s1` 的副本在堆疊上，那一頁是 `rw-p`，可以寫。
   >   2. `s2` 指向 `.rodata`，分頁權限是 `r--p`：**有對映**但**不允許寫**，CPU 拒絕，核心送出 `SIGSEGV`。
   > - gdb 確認：
   >   1. 讓程式當在 `s2[0] = 'H';`，用 `print s2` 拿到位址。
   >   2. 用 `info proc mappings` 找到那個位址所在的那一段，看它的**權限是 `r--p`**。
   >
   > 詳細說明：`s1` 的 3 個 byte（`h`、`i`、`\0`）是**複製**進陣列的，是 `s1` 自己的一份，所以能改；`s2` 本身是 8 byte 的指標（2026-10-16 改判後，「複製」從核心關鍵移到這裡）。堆疊不是 `.data`。`.data` 是放有初始值的全域變數與 `static` 變數的區段，堆疊是 `info proc mappings` 裡的 `[stack]`，兩者權限剛好都是 `rw-p`。C 標準只說修改字串常數是未定義行為；本機會 segfault，是因為 gcc 把字串常數放進唯讀分頁。拿來對照的話，`print &s1` 落在 `[stack]`（`rw-p`）。`x s2` 是去看 `s2` 指向的內容，要拿位址用 `print s2` 比較直接。
4. 本課看到越界存取有三種下場：安靜出錯、`stack smashing detected`、segfault。分別是什麼決定會落到哪一種？為什麼「程式沒當掉」不能證明沒有越界？
   > **參考答案**【[第五節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#五c-不檢查邊界越界的三種下場)開頭的表格、〈下場一：安靜地出錯〉、〈下場二：被堆疊保護抓到〉】（2026-10-12 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   >
   > 1. 位址還在可存取的記憶體 → **安靜出錯**；越界**寫入**改掉金絲雀、函式返回前檢查 → **`stack smashing detected`**；分頁**沒有對映或權限不允許** → **segfault**。
   > 2. 「沒當掉」不能證明沒越界：C 不檢查邊界（越界是未定義行為），落在還能存取的記憶體時沒有任何機制會報錯。
   >
   > 詳細說明：金絲雀是 gcc 放在區域陣列後面的檢查值，返回前才檢查，所以發現得比犯錯晚；只讀不寫不會改到它。檢查失敗時由 `__stack_chk_fail` 中止程式，不會執行 `ret`——所以被蓋掉的返回位址不會被用到，這正是金絲雀要擋的事。segfault 是核心送出的 `SIGSEGV`。「沒當掉」的時候可能讀到垃圾、寫壞別人的資料，程式照常結束（`oob.c` 結束狀態 0），錯誤很久以後才在別處出現。
5. 情境題：同事的程式偶爾 segfault，gdb 的 `bt` 顯示當在 `parse()` 裡 `x = buf[k];` 這一行，`k` 的值是 523871，而 `buf` 只有 256 個元素。你接下來要怎麼查出真正的錯誤在哪裡？對或錯：「在這一行前面加 `if (k >= 256) return;`，這個 bug 就修好了。」錯的話，寫一句：真正該修的是哪裡。要在「第一次越界的當下」就抓到它，寫出重新編譯的 `gcc` 指令（要加哪些選項）；決定它抓得到第一次越界、原本的程式卻要等到碰到不能碰的分頁才當掉的，是哪一個機制？寫一句。（2026-11-18 依新題型改寫第二、三問）
   > **參考答案**【[第六節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#六用-gdb-找-segfault實際走一次)〈當掉的那一行 ≠ 犯錯的那一行〉、[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)】（2026-10-09 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   > - 怎麼查：
   >   1. 當掉的那一行只是錯的 `k` **第一次碰到不能碰的分頁**的地方，不是 `k` 變錯的地方。（已拆小題的 5-1 只問「怎麼查」，這點作答沒寫不扣分；它的理由由 5-2 問。）
   >   2. 用 `bt` 看呼叫路徑，`frame N` 切到每一層、`print` 看 `k` 和決定 `k` 的變數，往回推 523871 是在哪裡算出來的。
   > - 對或錯（5-2，2026-11-18 改題）：
   >   1. 錯。
   >   2. 該修的是算出錯的 `k`（523871）的那段程式；這一行只是症狀出現的地方。
   >   （原本的核心關鍵改成說明：加檢查或把 `k` 夾在範圍內只是把症狀藏起來；錯的 `k` 可能已經寫壞其他資料，之後會在別處以更難查的方式出現。）
   > - 第一次越界就抓到（5-3，2026-11-18 改題）：
   >   1. `gcc -g -fsanitize=address …` 重新編譯再重現。
   >   2. 機制（一句）：ASan 在陣列前後放禁區（redzone），每次讀寫前都檢查；原本的程式不檢查，越界只要還落在有映射的分頁裡就照樣讀寫。
   >
   > 詳細說明：順便檢查 `parse` 有沒有拿到 `buf` 的長度、有沒有檢查 `k`。ASan 的報告會寫出是讀還是寫、幾個 byte、哪一行、越過了哪個變數。限制：要重新編譯、沒執行到的程式路徑抓不到、程式會變慢，所以用在開發與測試。
6. 情境題：ASan 報告裡有一行 `[16, 40) 'buf' (line 7) <== Memory access at offset 40 overflows this variable`，上面寫著 `WRITE of size 4`。`buf` 佔幾個 byte？如果它是 `int` 陣列，有幾個元素？這次寫到的是 `buf` 的第幾格（索引多少）？影子 byte 那一列裡，`buf` 會是幾個什麼樣的影子 byte？
   > **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈`[96, 101)` 怎麼讀：半開區間、偏移與影子 byte〉】（2026-10-11 改寫成核心關鍵格式）
   >
   > 核心關鍵（6-1～6-4）：
   > 1. 6-1：區間以 byte 為單位、半開，長度 ＝ 40 − 16 ＝ **24 byte**。
   > 2. 6-2：24 ÷ 4 ＝ **6 個** `int`。
   > 3. 6-3：(40 − 16) ÷ 4 ＝ **索引 6**（`buf[6]`，剛好超出結尾一格）。
   > 4. 6-4：1 個影子 byte 代表 8 個 byte；24 byte ＝ 3 組，全部可以碰 → **3 個 `00`**。
   >
   > 詳細說明：影子 byte 的值 `00` 是「這 8 個 byte 都能碰」，`f1`、`f3` 是陣列左右的禁區（本筆記表格〈`Shadow bytes` 那一列〉）。本機實測那一列是 `f1 f1 f1 f1 f1 f1 04 f2 00 00 00[f3]f3 f3 f3 f3`：`buf` 的 3 個 `00` 後面緊接右禁區 `f3`，`[f3]` 就是這次寫到的偏移 40。索引 6 是典型的 `i <= n` 錯誤：迴圈多跑了一圈。
7. 情境題：ASan 報告的影子 byte 那一列裡，某個堆疊上的 `char` 陣列對應到 `00 00 06`，前後都是 `f2`。這個陣列佔幾個 byte？`06` 的 6 是什麼意思？如果它是 `char s[] = "…";` 這樣用字串初始化的，字串本身（不含 `'\0'`）有幾個字元？為什麼影子 byte 裡不會出現 `08`？（2026-10-11 追問新增）
   > **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈上圖的 `01`：影子 byte 的值是「個數」，不是資料〉】
   >
   > 核心關鍵：
   > 1. 7-1：`00 00 06` ＝ 8 ＋ 8 ＋ 6 ＝ **22 byte**。
   > 2. 7-2：最後那一組 8 個 byte 裡，**只有前 6 個**可以碰，後 2 個是禁區。
   > 3. 7-3：`char s[] = "…"` 的大小是字串長度 ＋ 1（`'\0'`），所以字串有 **21 個字元**。
   > 4. 7-4：8 個 byte 全部可以碰已經寫成 `00`；`01`～`07` 只用來表示「不滿 8 個」，所以不需要 `08`。
   >
   > 詳細說明：影子 byte 存的是計數，不是記憶體內容。前後的 `f2` 是變數之間的中間禁區。反過來，宣告 `char s[22]` 就能預測影子 byte 是 `00 00 06`。可以碰的部分一定從一組的開頭算起，因為 ASan 把每個變數的起點對齊到 8 的倍數。
