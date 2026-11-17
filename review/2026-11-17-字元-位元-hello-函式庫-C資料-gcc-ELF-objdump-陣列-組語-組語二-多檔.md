# 2026-11-17 複習：字元、位元、hello、函式庫、C資料、gcc、ELF、objdump、陣列、組語、組語二、多檔

> 依[複習排程](../learning/複習排程.md)出 2026-11-17 到期的全部題目（每天出完所有到期題），共 **21 題、46 個作答框**，沒有過期的。2026-11-16 應使用者要求提前建立。
> 盒子 1：字元 3-1（11-16 錯，已自我練習過關）；盒子 2：位元 3-3（11-14 作答）、hello 2-1～2-3、hello 3（11-14 作答）；盒子 3：函式庫 3-1～3-3、11-1～11-4，C資料 2、10（11-10 作答）；盒子 4：gcc 5、ELF 4、objdump 4、C資料 6、字元 5、陣列 4、7，組語 7、11，組語二 1、4，多檔 3、4（11-03 作答）。
> 陣列 4、7，組語 7、11，組語二 1、4，多檔 3、4 是 11-09 以前的整題列，這次小題全考，批改後拆成小題各一列、各自升降。
> **排序**：盒子小的排前面。
> **題目更新**：字元 3 依使用者要求（11-16）拆成三個小題，今天只考 3-1 `sizeof('A')`。
> 題目照原題複製，用到的程式碼都附在題目裡，「過去的作答」連到之前的作答（含批改與參考答案）。
>
> **怎麼寫**：闔上筆記，每題寫 1～2 句關鍵句就好。可以分幾次寫，寫完一部分就可以先說「幫我批改」。複習不重答，批改會直接附參考答案。
> 已拆小題的題目，每個小題一個作答框，每個小題各自排程。

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 字元 3-1 | 1 | 2026-11-17 |
| 2 | 位元 3-3，hello 2-1～2-3、hello 3 | 2 | 2026-11-17 |
| 3 | 函式庫 3-1～3-3、11-1～11-4，C資料 2、10 | 3 | 2026-11-17 |
| 4 | gcc 5，ELF 4，objdump 4，C資料 6，字元 5，陣列 4（2 小題）、7（4 小題），組語 7（4 小題）、11（3 小題），組語二 1（4 小題）、4（2 小題），多檔 3（3 小題）、4（4 小題） | 4 | 2026-11-17 |

---

## 字元：[字元是什麼-char就是1byte的整數與ASCII和UTF-8](../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html)

### 字元 3. `sizeof('A')`、`sizeof("A")`、`sizeof("字")`

> 盒子 1｜過去的作答：[s1-02 quiz.md 第 3 題](../small-project/s1-02-data-repr/quiz.md#3-sizeofasizeofasizeof字-在本機各是多少分別解釋為什麼)、[10-22 複習](./2026-10-22-組語-C資料-objdump-字元-陣列.md)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)、[11-16 複習](./2026-11-16-位元-wc-函式庫-多檔-interp-C資料-字元-陣列-組語-組語二.md)

> 11-16 依使用者要求拆成三個小題各自排程（出錯都在 `'A'`）。3-2（`"A"`）、3-3（`"字"`）下次 12-16，今天不考。

#### 字元 3-1. `sizeof('A')` 在本機是多少？為什麼？

> 題目：`sizeof('A')` 在本機是多少？為什麼？

```
是4個byte, 他是int代表65
```

## 位元：[位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html)

### 位元 3. 情境：驅動程式裡的忙碌檢查

> 盒子 2｜過去的作答（第一次作答，含批改、參考答案）：[3-3 quiz.md](../small-project/s1-09-bitops/quiz.md#3-3-如果要把忙不忙存成-0-或-1-的整數為什麼要寫-status--dev_busy-而不是-status--dev_busy)、[11-15 複習](./2026-11-15-位元-wc-組語.md)（3-1、3-2）

> 3-1、3-2 下次 11-18，今天不考。

你在讀一段驅動程式，看到下面的判斷，作者想在「裝置沒有忙碌」時才送下一個命令。

```c
#define DEV_BUSY	(1u << 4)

	if (status & DEV_BUSY == 0)
		send_next_command();
```

#### 位元 3-3. 如果要把「忙不忙」存成 0 或 1 的整數，為什麼要寫 `!!(status & DEV_BUSY)` 而不是 `status & DEV_BUSY`？

> 題目：如果要把「忙不忙」存成 0 或 1 的整數，為什麼要寫 `!!(status & DEV_BUSY)` 而不是 `status & DEV_BUSY`？

```
因爲 第一次! 會把數字結果(status & DEV_BUSY)轉成0/1, 再1次! 就會在轉成1/0
```

## hello：[hello.c怎麼變成能跑的程式-編譯的四個階段](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html)

### hello 2. 程式碼在哪、真正的位址由誰填、`ld` 為什麼填不出來（11-13 改寫）

> `hello.i` 裡有 `printf` 的宣告，卻沒有它的程式碼。(1) 那它的程式碼在哪？(2) `main` 裡的 `call puts@plt` 最後要跳到 `puts` 的**真正位址**，這個位址是在哪個時間點、由誰填進去的？(3) 為什麼連結時的 `ld` 填不出這個位址？
>
> 盒子 2｜過去的作答（舊題目）：[s1-01 quiz.md 第 2 題](../small-project/s1-01-hello-compile/quiz.md#2-helloi-裡有-printf-的宣告卻沒有它的程式碼那它的程式碼在哪是在哪個時間點由誰把呼叫-printf和printf-的程式碼接起來的)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)、[11-13 複習](./2026-11-13-C資料-組語-wc-函式庫-hello-gcc-GNU-interp-ELF-字元-陣列.md#hello-2-helloi-裡有-printf-的宣告卻沒有它的程式碼那它的程式碼在哪是在哪個時間點由誰把呼叫-printf和printf-的程式碼接起來的)（含題目改寫的經過）、[11-14 複習](./2026-11-14-hello-wc-函式庫.md)

題目用到的程式 `hello.c`（檔案：[`hello.c`](../small-project/s1-01-hello-compile/hello.c)）完整原始碼：

```c
#include <stdio.h>

#define GREETING "hello, world"

int main(void)
{
    printf("%s\n", GREETING);
    return 0;
}
```

編譯：`gcc hello.c -o hello`（`printf("%s\n", 字串)` 會被 gcc 換成 `puts(字串)`，所以執行檔裡呼叫的是 `puts`。）

#### hello 2-1. 那它（`printf`／`puts`）的程式碼在哪？

> 題目：那它的程式碼在哪？

```
在libc.so.6
```

#### hello 2-2. `main` 裡的 `call puts@plt` 最後要跳到 `puts` 的真正位址，這個位址是在哪個時間點、由誰填進去的？

> 題目：`main` 裡的 `call puts@plt` 最後要跳到 `puts` 的**真正位址**，這個位址是在哪個時間點、由誰填進去的？

```
ld.so 在執行的時候將puts的真正位址,寫入到hello的.got的那格
```

#### hello 2-3. 為什麼連結時的 `ld` 填不出這個位址？

> 題目：（承上）為什麼連結時的 `ld` 填不出這個位址？

```
因爲 puts實際的位址,是在執行的時候ld.so把libc.so.6映射到記憶體纔會產生
所以只能靠ld.so填入真實的記憶體位址
```

---

### hello 3. `hello.o` 裡「呼叫 `puts`」的地方，要跳去的位址為什麼暫時是 0（空著）？什麼資訊讓連結器知道之後要把它填成什麼？

> 盒子 2｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3-helloo-裡-call-指令後面的四個-byte-為什麼是-00-00-00-00什麼資訊讓連結器知道要把它填成什麼)（舊題目文字）、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md#hello-3-helloo-裡-call-指令後面的四個-byte-為什麼是-00-00-00-00什麼資訊讓連結器知道要把它填成什麼)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)、[11-13 複習](./2026-11-13-C資料-組語-wc-函式庫-hello-gcc-GNU-interp-ELF-字元-陣列.md#hello-3-helloo-裡呼叫-puts的地方要跳去的位址為什麼暫時是-0空著什麼資訊讓連結器知道之後要把它填成什麼)、[11-14 複習](./2026-11-14-hello-wc-函式庫.md)

題目用到的程式 `hello.c`（檔案：[`hello.c`](../small-project/s1-01-hello-compile/hello.c)）完整原始碼：

```c
#include <stdio.h>

#define GREETING "hello, world"

int main(void)
{
    printf("%s\n", GREETING);
    return 0;
}
```

產生 `hello.o` 的指令（只編譯＋組譯、不連結）：

```sh
gcc -c hello.c -o hello.o
```

（原始碼寫的是 `printf`，gcc 把「`printf("%s\n", 字串)`」換成了 `puts(字串)`，所以 `hello.o` 裡呼叫的是 `puts`——見筆記第三節。）

> 題目：`hello.o` 裡「呼叫 `puts`」的地方，要跳去的位址為什麼暫時是 0（空著）？什麼資訊讓連結器知道之後要把它填成什麼？

```
因爲在編譯hello.o的時候 as 不清楚puts來自哪裏,所以把這裏的位址留空,並提示重定位類型,讓ld去找與連結
12:   e8 00 00 00 00          call   17 <main+0x17>
                        13: R_X86_64_PLT32      puts-0x4
```

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 3. `-fPIC`：哪個變數出問題、為什麼要 GOT

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 3 題](../small-project/s1-07-libraries/quiz.md#3--fpic哪個變數出問題為什麼要-got)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-3--fpic哪個變數出問題為什麼要-got)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-3--fpic哪個變數出問題為什麼要-got)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-3--fpic哪個變數出問題為什麼要-got)、[11-04 複習](./2026-11-04-函式庫-C資料-陣列-組語-組語二-多檔-字元-interp-GNU.md#函式庫-3--fpic哪個變數出問題為什麼要-got)、[11-07 複習](./2026-11-07-函式庫-C資料-組語二.md#函式庫-3--fpic哪個變數出問題為什麼要-got)、[11-10 複習](./2026-11-10-組語-函式庫-C資料-gcc-objdump.md)

下面的 `stats.c` 不加 `-fPIC` 編成 `stats.o`，再用 `gcc -shared stats.o -o libstats.so`。會成功嗎？錯誤訊息會提到哪個變數？為什麼另一個變數不會有問題？為什麼 `.so` 存取全域變數一定要經過 GOT，而不能像執行檔那樣用 `%rip` 加固定距離直接讀（講出兩個理由）？

```c
/* stats.c */
int hits = 0;
static int misses = 0;

void hit(void)  { hits = hits + 1; }
void miss(void) { misses = misses + 1; }
```
編譯：`gcc -Wall -c stats.c -o stats.o && gcc -shared stats.o -o libstats.so`

#### 函式庫 3-1. 會成功嗎？錯誤訊息會提到哪個變數？

```
不會
stats.o: relocation R_X86_64_PC32 against symbol `hits' can not be used when making a shared object; recompile with -fPIC
```

#### 函式庫 3-2. 為什麼另一個變數不會有問題？

```
因爲他是靜態變數, local符號不需要與其他人連結,只有stats.c自己會用到
```

#### 函式庫 3-3. 為什麼 `.so` 存取全域變數一定要經過 GOT，而不能像執行檔那樣用 `%rip` 加固定距離直接讀（講出兩個理由）？

```
1. 執行檔有/沒有全域變數定義: 因爲不確定執行檔會不會由全域變數,所以.so用got 兩個情況都可以兼顧
2. 需要共用.so程式碼: 因爲.so可能會被不同執行檔共用,所以爲了讓程式碼用的是在記憶體同一份,只能用.got, 直接存好相對應的全域變數位址
```

---

### 函式庫 11. 主程式只寫 `extern`：變數放在哪裡（10-26 追問新增）

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 11 題](../small-project/s1-07-libraries/quiz.md#11-主程式只寫-extern變數放在哪裡10-26-追問新增)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-11-主程式只寫-extern變數放在哪裡10-26-追問新增)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-11-主程式只寫-extern變數放在哪裡10-26-追問新增)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-11-主程式只寫-extern變數放在哪裡10-26-追問新增)、[11-06 複習](./2026-11-06-函式庫-GNU-C資料-組語-字元-hello.md#函式庫-11-主程式只寫-extern變數放在哪裡10-26-追問新增)、[11-07 複習](./2026-11-07-函式庫-C資料-組語二.md#函式庫-11-主程式只寫-extern變數放在哪裡10-26-追問新增)、[11-10 複習](./2026-11-10-組語-函式庫-C資料-gcc-objdump.md)

`libcfg.so` 定義了 `int level = 3;` 與 `get_level()`，主程式 `setlevel.c` 只寫了 `extern int level;`。(1) 執行後兩行各印多少？(2) `nm setlevel` 會不會看到 `level`？在哪一種區段？為什麼原始碼只有 `extern` 卻會有？(3) 第一行印出的值是怎麼放進那裡的？`get_level()` 讀的是哪一份 `level`？用重定位的類型和 `ld.so` 找符號的順序說明。(4) 之後把 `cfg.c` 改成 `long level = 3;` 重做 `libcfg.so`，`setlevel` 不重新連結就執行，會發生什麼事、為什麼？

```c
/* cfg.c */
int level = 3;

int get_level(void)
{
    return level;
}
```
```c
/* setlevel.c */
#include <stdio.h>

extern int level;
int get_level(void);

int main(void)
{
    printf("一開始 level = %d\n", level);
    level = 7;
    printf("get_level() = %d\n", get_level());
    return 0;
}
```
編譯：`gcc -Wall -fPIC -c cfg.c -o cfg.pic.o && gcc -shared cfg.pic.o -o libcfg.so && gcc -Wall setlevel.c -L. -lcfg -Wl,-rpath,'$ORIGIN' -o setlevel`（檔案：[`cfg.c`](../small-project/s1-07-libraries/examples/pic/cfg.c)、[`setlevel.c`](../small-project/s1-07-libraries/examples/pic/setlevel.c)）。主程式是 Ubuntu 預設的 `-fPIE`。

#### 函式庫 11-1. 執行後兩行各印多少？

```
3
7
```

#### 函式庫 11-2. `nm setlevel` 會不會看到 `level`？在哪一種區段？為什麼原始碼只有 `extern` 卻會有？

```
會
.bss
因爲執行檔是走-fPIE, 不會用.got的機制, 他會直接把level的定義存在.bss,執行檔可以直接用rip+固定距離找到level
```

#### 函式庫 11-3. 第一行印出的值是怎麼放進那裡的？`get_level()` 讀的是哪一份 `level`？用重定位的類型和 `ld.so` 找符號的順序說明。

```
執行的時候ld.so 看到level的重定位是R_X86_64_COPY, 所以會把.so的level值複製過來執行檔的.bss
get_level讀得是got裏面執行檔的level位址,這個位址是在ld.so決定符號位址的順序決定的,執行檔先於.so
```

#### 函式庫 11-4. 之後把 `cfg.c` 改成 `long level = 3;` 重做 `libcfg.so`，`setlevel` 不重新連結就執行，會發生什麼事、為什麼？

```
執行的時候ld.so會發現 兩個level的size不同,所以會發出警告
./setlevel: Symbol `level' has different size in shared object, consider re-linking
```

## C資料：[C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html)

### C資料 2. `int x = 0x12345678; unsigned char *b = (unsigned char *)&x;` 在本機 `*b` 是多少？換到大端序的機器上是多少？各是為什麼？另外，為什麼 `int *p = &x;` 的 `*p` 在兩種機器上都是 `0x12345678`？

> 盒子 3｜過去的作答：[s1-02 quiz.md 第 2 題](../small-project/s1-02-data-repr/quiz.md#2-int-x--0x12345678-unsigned-char-b--unsigned-char-x-在本機-b-是多少換到大端序的機器上是多少為什麼-int-p--x-的-p-在兩種機器上都是-0x12345678)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-2-int-x--0x12345678-unsigned-char-b--unsigned-char-x-在本機-b-是多少換到大端序的機器上是多少各是為什麼另外為什麼-int-p--x-的-p-在兩種機器上都是-0x12345678)、[11-06 複習](./2026-11-06-函式庫-GNU-C資料-組語-字元-hello.md#c資料-2-int-x--0x12345678-unsigned-char-b--unsigned-char-x-在本機-b-是多少換到大端序的機器上是多少各是為什麼另外為什麼-int-p--x-的-p-在兩種機器上都是-0x12345678)、[11-07 複習](./2026-11-07-函式庫-C資料-組語二.md#c資料-2-int-x--0x12345678-unsigned-char-b--unsigned-char-x-在本機-b-是多少換到大端序的機器上是多少各是為什麼另外為什麼-int-p--x-的-p-在兩種機器上都是-0x12345678)、[11-10 複習](./2026-11-10-組語-函式庫-C資料-gcc-objdump.md)

**題目用到的程式**：筆記[第二節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#二指標就是位址)的 `addr.c`：

```c
#include <stdio.h>

int main(void)
{
    int x = 0x12345678;
    int *p = &x;                              /* p 存著 x 的位址 */
    unsigned char *b = (unsigned char *)&x;   /* 同一個位址，但宣告成指向 1 個 byte */

    printf("x        = 0x%x (%d)\n", x, x);
    printf("&x       = %p\n", (void *)&x);
    printf("p        = %p\n", (void *)p);
    printf("*p       = 0x%x\n", *p);              /* 從那個位址讀 4 個 byte，當成 int */
    printf("b        = %p\n", (void *)b);
    printf("*b       = 0x%02x\n", *b);            /* 從同一個位址只讀 1 個 byte */
    *p = 0x11223344;                              /* 第 15 行：透過指標寫回去 */
    printf("after *p = 0x11223344, x = 0x%x\n", x);
    return 0;
}
```

```sh
$ gcc -Wall -g -O0 -o addr addr.c
$ ./addr
```

> 題目：`int x = 0x12345678; unsigned char *b = (unsigned char *)&x;` 在本機 `*b` 是多少？換到大端序的機器上是多少？各是為什麼？另外，為什麼 `int *p = &x;` 的 `*p` 在兩種機器上都是 `0x12345678`？

```
0x78 小端序 低位址寫入低位
0x12 大端序 低位址寫入高位

小端序讀的時候從高位址讀到低位址
大端序讀得時候從低位址讀到高位址
```

---

### C資料 10. `long a = -1; unsigned int b = 1;` 與 `int c = -1; unsigned long d = 1;`，`a < b` 和 `c < d` 各是真還是假？兩邊各被轉成什麼型別，依據的是哪一條規則？為什麼 gcc 只對其中一個發出 `-Wsign-compare` 警告？

**題目用到的程式**（把題目的兩組宣告寫成可以編譯的完整程式 `cmp.c`，`-Wall -Wextra` 編譯）：

```c
#include <stdio.h>

int main(void)
{
    long a = -1;
    unsigned int b = 1;

    int c = -1;
    unsigned long d = 1;

    printf("a < b: %d\n", a < b);
    printf("c < d: %d\n", c < d);
    return 0;
}
```

```sh
gcc -Wall -Wextra cmp.c -o cmp && ./cmp
```

> 盒子 3｜過去的作答：[s1-02 quiz.md 第 10 題](../small-project/s1-02-data-repr/quiz.md#10-long-a---1-unsigned-int-b--1-與-int-c---1-unsigned-long-d--1a--b-和-c--d-各是真還是假兩邊各被轉成什麼型別依據的是哪一條規則為什麼-gcc-只對其中一個發出--wsign-compare-警告)、[10-05 複習](./2026-10-05-gcc-陣列-GNU-C資料-字元.md)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-10-long-a---1-unsigned-int-b--1-與-int-c---1-unsigned-long-d--1a--b-和-c--d-各是真還是假兩邊各被轉成什麼型別依據的是哪一條規則為什麼-gcc-只對其中一個發出--wsign-compare-警告)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-10-long-a---1-unsigned-int-b--1-與-int-c---1-unsigned-long-d--1a--b-和-c--d-各是真還是假兩邊各被轉成什麼型別依據的是哪一條規則為什麼-gcc-只對其中一個發出--wsign-compare-警告)、[11-10 複習](./2026-11-10-組語-函式庫-C資料-gcc-objdump.md)

> 題目：`long a = -1; unsigned int b = 1;` 與 `int c = -1; unsigned long d = 1;`，`a < b` 和 `c < d` 各是真還是假？兩邊各被轉成什麼型別，依據的是哪一條規則？為什麼 gcc 只對其中一個發出 `-Wsign-compare` 警告？

```
a < b: 依照 有號包含了無號的所有值: 轉long a < b true
c < d: 依照 無號的型別等級高於有號 , 轉unsigned long 所以 c < d false
對 c < d發出, 因爲這個是signed 轉unsigned
```

---

### C資料 6. `printf("%p")` 印出 `0x7ffe50b23624`，只有 12 位十六進位。指標到底佔幾個 byte？印出來為什麼比較短？如果在 kernel 的錯誤訊息裡看到 `0xffff888102a4c000`，從位址的長相你能判斷什麼？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 6 題](../small-project/s1-02-data-repr/quiz.md#6-printfp-印出-0x7ffe50b23624只有-12-位十六進位指標到底佔幾個-byte印出來為什麼比較短如果在-kernel-的錯誤訊息裡看到-0xffff888102a4c000從位址的長相你能判斷什麼)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-6-printfp-印出-0x7ffe50b23624只有-12-位十六進位指標到底佔幾個-byte印出來為什麼比較短如果在-kernel-的錯誤訊息裡看到-0xffff888102a4c000從位址的長相你能判斷什麼)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

```
8byte
因爲前面2byte都是0,所以不顯示, 都是0代表是userspace 的記憶體空間
前面都是ffff代表是kernel用的記憶體空間
就看最前面16位, 0: userspace 1: kernel
```

## gcc：[gcc最佳化等級-O0到O3差在哪](../html/c/gcc最佳化等級-O0到O3差在哪.html)

### gcc 5. 情境題：你在自己的程式裡用 `-O2` 編譯，`gdb` 印某個變數時顯示 `<optimized out>`。你會怎麼處理？如果是在 kernel 裡遇到同樣的狀況，處理方式又有什麼不同？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 5 題](../small-project/s1-01-hello-compile/quiz.md#5-情境題你在自己的程式裡用--o2-編譯gdb-印某個變數時顯示-optimized-out你會怎麼處理如果是在-kernel-裡遇到同樣的狀況處理方式又有什麼不同)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gcc-5-情境題你在自己的程式裡用--o2-編譯gdb-印某個變數時顯示-optimized-out你會怎麼處理如果是在-kernel-裡遇到同樣的狀況處理方式又有什麼不同)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

## ELF：[ELF是什麼-可執行與可連結格式的兩種視角](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html)

### ELF 4. 區段（section）和載入段（segment）差在哪？為什麼核心載入時要把很多區段打包成少數幾個載入段？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 4 題](../small-project/s1-01-hello-compile/quiz.md#4-區段section和載入段segment差在哪為什麼核心載入時要把很多區段打包成少數幾個載入段)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md#elf-4-區段section和載入段segment差在哪為什麼核心載入時要把很多區段打包成少數幾個載入段)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#elf-4-區段section和載入段segment差在哪為什麼核心載入時要把很多區段打包成少數幾個載入段)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

## objdump：[objdump能不能代替ldd找依賴庫-需求單與實際載入](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html)

### objdump 4. 情境題：同事傳來一支 ARM 開發板用的執行檔，問你「它需要哪些函式庫」。你在自己的 x86-64 電腦上該用哪個工具？用 `ldd` 會發生什麼事，為什麼？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 4 題](../small-project/s1-01-hello-compile/quiz.md#4-情境題同事傳來一支-arm-開發板用的執行檔問你它需要哪些函式庫你在自己的-x86-64-電腦上該用哪個工具用-ldd-會發生什麼事為什麼)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-21 複習](./2026-10-21-字元-objdump-陣列-組語-interp-ELF-GNU.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#objdump-4-情境題同事傳來一支-arm-開發板用的執行檔問你它需要哪些函式庫你在自己的-x86-64-電腦上該用哪個工具用-ldd-會發生什麼事為什麼)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

## 字元：[字元是什麼-char就是1byte的整數與ASCII和UTF-8](../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html)

### 字元 5. 有人說「『字』是 3 個字元」，另一個人說「是 1 個字元」，誰對？`strlen("字")` 和 `mbstowcs(NULL, "字", 0)` 各會得到多少？如果程式忘了呼叫 `setlocale`，後者會得到什麼，那個數字是怎麼來的？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 5 題](../small-project/s1-02-data-repr/quiz.md#5-有人說字是-3-個字元另一個人說是-1-個字元誰對strlen字-和-mbstowcsnull-字-0-各會得到多少如果程式忘了呼叫-setlocale後者會得到什麼那個數字是怎麼來的)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#字元-5-有人說字是-3-個字元另一個人說是-1-個字元誰對strlen字-和-mbstowcsnull-字-0-各會得到多少如果程式忘了呼叫-setlocale後者會得到什麼那個數字是怎麼來的)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 4. 越界的三種下場

#### 陣列 4-1. 越界存取有三種下場：安靜出錯、`stack smashing detected`、segfault。分別是什麼決定會落到哪一種？

> 盒子 4｜過去的作答：[s1-03 quiz.md 4-1](../small-project/s1-03-arrays-pointers/quiz.md#4-1-越界存取有三種下場安靜出錯stack-smashing-detectedsegfault分別是什麼決定會落到哪一種)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-21 複習](./2026-10-21-字元-objdump-陣列-組語-interp-ELF-GNU.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#陣列-4-越界的三種下場)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

#### 陣列 4-2. 為什麼「程式沒當掉」不能證明沒有越界？

```
```

---

### 陣列 7. 情境題：讀懂 ASan 的影子 byte

> ASan 報告的影子 byte 那一列裡，某個堆疊上的 `char` 陣列對應到 `00 00 06`，前後都是 `f2`。
>
> 盒子 4｜過去的作答：2026-10-11 在對話裡作答（筆記[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈上圖的 `01`：影子 byte 的值是「個數」，不是資料〉的追問）、[10-22 複習](./2026-10-22-組語-C資料-objdump-字元-陣列.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#陣列-7-情境題讀懂-asan-的影子-byte)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

#### 陣列 7-1. 這個陣列佔幾個 byte？

```
22
```

#### 陣列 7-2. `06` 的 6 是什麼意思？

> 題目：（影子 byte 是 `00 00 06`，前後都是 `f2`）`06` 的 6 是什麼意思？

```
前6byte可以用
```

#### 陣列 7-3. 如果它是 `char s[] = "…";` 這樣用字串初始化的，字串本身（不含 `'\0'`）有幾個字元？

> 題目：（影子 byte 是 `00 00 06`）如果它是 `char s[] = "…";` 這樣用字串初始化的，字串本身（不含 `'\0'`）有幾個字元？

```
21
```

#### 陣列 7-4. 為什麼影子 byte 裡不會出現 `08`？

```
00 08 都是一樣可用8byte 沒必要在用08
```

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 7. 參數只佔暫存器的一部分

> `int widen_char(signed char c) { return c; }` 編出 `movsbl %dil, %eax`。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 7 題](../small-project/s1-04-asm-basics/quiz.md#7-參數只佔暫存器的一部分2026-10-06-課後提問新增)、[10-13 複習](./2026-10-13-組語-字元.md)、[10-21 複習](./2026-10-21-字元-objdump-陣列-組語-interp-ELF-GNU.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-7-參數只佔暫存器的一部分)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

用到的程式（檔案：[`dil.c`](../small-project/s1-04-asm-basics/dil.c)）：

```c
#include <stdio.h>

__attribute__((noinline)) int widen_char(signed char c) { return c; }   /* noinline：不准內嵌，才看得到真的呼叫 */

int main(void)
{
    printf("%d\n", widen_char(-1));
    return 0;
}
```

```sh
gcc -O2 -g dil.c -o dil
objdump -d --no-show-raw-insn dil
```

`widen_char` 編出來的組合語言（`objdump` 節錄）：

```asm
widen_char:
	endbr64                # 給 CPU 的控制流程保護標記，跟計算無關（佔 4 byte，所以下一條是 widen_char+4）
	movsbl	%dil, %eax     # 讀 %dil（1 byte），有號擴展成 4 byte 放進 %eax
	ret                    # 回傳 %eax
```

筆記的 gdb 實驗：停在 `movsbl` 之前，把 `%rdi` 整個改掉，再執行一條指令看結果。

```sh
gdb -batch -ex 'break *widen_char+4' -ex run -ex 'p/x $rdi' \
    -ex 'set $rdi = 0x11223344556677ff' -ex 'p/x $rdi' -ex 'p/x $dil' \
    -ex stepi -ex 'p $eax' -ex 'p/x $rax' -ex continue ./dil
```

（`break *widen_char+4`：停在 `widen_char` 開頭往後 4 byte 那條指令；`set $rdi = …`：改暫存器；`stepi`：只執行一條機器指令。）

#### 組語 7-1. 在 64 位元的機器上，為什麼它只讀 `%dil`，而不讀整個 `%rdi`？

```
他的參數型別是char 只有 8位元, 只需要讀8位元的dil, 如果讀到64位元(rdi),那會拿到很多垃圾信息
```

#### 組語 7-2. 之後 `%eax` 的十六進位是多少？

> 題目：假設 `widen_char` 改成讀 4 byte 的 `movl %edi, %eax`，在上面的 `gdb` 實驗裡把 `%rdi` 改成 `0x11223344556677ff`。之後 `%eax` 的十六進位是多少？

```
0x556677ff
```

#### 組語 7-3. 是正數還是負數？

> 題目：（承 7-2）`movl %edi, %eax` 之後的 `%eax` 是正數還是負數？

```
正數
```

#### 組語 7-4. 跟 C 期望的 −1 差在哪？

> 題目：（承 7-2）改成 `movl %edi, %eax` 之後得到的值，跟 C 期望的 −1 差在哪？

```
因爲已經加入了556677這種垃圾信息,所以已經沒辦法正確的得到-1
```

---

### 組語 11. gdb 的 `break *位址`

> `break deref+4` 會得到 `Function "deref+4" not defined.`，`break *deref+4` 卻可以。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 11 題](../small-project/s1-04-asm-basics/quiz.md#11-gdb-的-break-位址2026-10-06-課後提問新增)、[10-13 複習](./2026-10-13-組語-字元.md)、[10-22 複習](./2026-10-22-組語-C資料-objdump-字元-陣列.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-11-gdb-的-break-位址)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

用到的程式（檔案：[`paren.c`](../small-project/s1-04-asm-basics/paren.c)）：

```c
#include <stdio.h>

__attribute__((noinline)) long copy_val(long x)  { return x; }    /* 回傳 x 本身 */
__attribute__((noinline)) long deref(long *p)    { return *p; }   /* 回傳 p 指向的值 */

int main(void)
{
    long v = 1234;
    printf("%ld %ld\n", copy_val(v), deref(&v));
    return 0;
}
```

```sh
gcc -O2 -g paren.c -o paren
objdump -d --no-show-raw-insn paren
```

`-O2` 編出的 `deref`：

```asm
deref:
	endbr64                 # 控制流程保護標記（佔 4 byte，所以下一條是 deref+4）
	mov	(%rdi),%rax         # 把 %rdi 當位址，讀 8 byte 放進 %rax
	ret                     # 回傳 %rax
```

#### 組語 11-1. `*` 讓 gdb 怎麼理解後面的東西？

```
*告訴gdb 根據符號的記憶體位址  與加減 算出要break在哪裏
```

#### 組語 11-2. 這個 `*` 跟 C 的 `*p` 是同一個意思嗎？

```
gdb的*是要計算出要斷點的地方
C的*p是取那格記憶體位址存的值
```

#### 組語 11-3. 在 `-O0` 的程式上，`break deref` 和 `break *deref` 為什麼會停在不同的位址？

同一個 `paren.c` 改用 `-O0` 編，`deref` 的組合語言：

```sh
gcc -O0 -g paren.c -o paren0
objdump -d --no-show-raw-insn paren0
gdb -batch -ex 'break deref' -ex 'break *deref' ./paren0     # 看兩個中斷點各下在哪個位址
```

```asm
000000000000117b <deref>:
    117b:	endbr64                 # 控制流程保護標記
    117f:	push   %rbp             # 把呼叫者的 %rbp 存到堆疊（第 5 課的序言）
    1180:	mov    %rsp,%rbp        # %rbp = 目前堆疊頂，建立這個函式的堆疊框
    1183:	mov    %rdi,-0x8(%rbp)  # 把參數 p（在 %rdi）存進堆疊上的區域變數
    1187:	mov    -0x8(%rbp),%rax  # 從堆疊讀回 p 放進 %rax
    118b:	mov    (%rax),%rax      # *p：把 p 當位址讀 8 byte
    118e:	pop    %rbp             # 還原呼叫者的 %rbp
    118f:	ret                     # 回傳 %rax
```

> 題目：在 `-O0` 的程式上，`break deref` 和 `break *deref` 為什麼會停在不同的位址？

```
```

## 組語二：[x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html)

### 組語二 1. `call` 與 `ret`

> 盒子 4｜過去的作答：[s1-05 quiz.md 第 1 題](../small-project/s1-05-asm-calls/quiz.md#1-call-與-ret)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語二-1-call-與-ret)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

`frame.c` 的 `main` 裡有 `call 1149 <add3>`（位址 `0x1194`），下一條指令在 `0x1199`；`add3` 最後一條是 `ret`。

完整原始碼（檔案：[`frame.c`](../small-project/s1-05-asm-calls/frame.c)）與編譯指令：

```c
#include <stdio.h>

long add3(long a, long b, long c)
{
    long s = a + b;
    return s + c;
}

int main(void)
{
    long r = add3(1, 2, 3);
    printf("%ld\n", r);
    return 0;
}
```

```sh
gcc -O0 -g -fno-asynchronous-unwind-tables frame.c -o frame
objdump -d --no-show-raw-insn frame
```

```asm
# main
1194:	call   1149 <add3>
1199:	mov    %rax,-0x8(%rbp)
# add3 的最後
1177:	pop    %rbp
1178:	ret
```

#### 組語二 1-1. `call` 做了哪兩件事？

```
rsp - 8byte 存入返回位址
然後jmp到call的位址
```

#### 組語二 1-2. `ret` 做了什麼？

```
ret 直接看rsp指向的那個返回位址, 將rsp+回8byte 清除返回位址
然後往返回位址跳
```

#### 組語二 1-3. `ret` 怎麼知道要回到 `0x1199`？

```
因爲這個時候rsp存的那格就是0x1199,
ret 在清除rsp這格的時候,就把這個位址當作返回位址,跳回
```

#### 組語二 1-4. 如果 `add3` 裡有個陣列越界寫入，剛好蓋掉了堆疊上的返回位址，`ret` 會發生什麼事？

```
可能會跳到找不到對映的記憶體 或 權限不足的地方造成segfault, 也可能跳到一個邏輯錯誤的地方,導致程式的結果出錯
```

---

### 組語二 4. callee-saved 與對齊

> 盒子 4｜過去的作答：[s1-05 quiz.md 第 4 題](../small-project/s1-05-asm-calls/quiz.md#4-callee-saved-與對齊)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語二-4-callee-saved-與對齊)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

下面兩個函式用 `-O2` 編譯（`g` 只有宣告）。

```c
/* saved.c */                          /* noret.c */
long g(long x);                         long g(long x);

long f(long x)                          long f(long x)
{                                       {
    long y = g(x);                          long y = g(x);
    return x + y;                           return y * 2;
}                                       }
```

完整原始碼（檔案：[`saved.c`](../small-project/s1-05-asm-calls/saved.c)、[`noret.c`](../small-project/s1-05-asm-calls/noret.c)；`g` 只有宣告，只編成 `.o`）與編譯指令：

```sh
gcc -O2 -c -fno-asynchronous-unwind-tables saved.c -o saved.o
gcc -O2 -c -fno-asynchronous-unwind-tables noret.c -o noret.o
objdump -d --no-show-raw-insn saved.o noret.o
```

```asm
# saved.c 的 f                          # noret.c 的 f
push   %rbx                             sub    $0x8,%rsp
mov    %rdi,%rbx                        call   g
call   g                                add    $0x8,%rsp
add    %rbx,%rax                        add    %rax,%rax
pop    %rbx                             ret
ret
```

#### 組語二 4-1. 為什麼 `saved.c` 的 `f` 要 `push %rbx`，而不是讓 `x` 留在 `%rdi`？

```
因爲rdi 是 caller saved, g用了以後不保證相同,加上x後面還有用到,所以把rdi存到rbx, 而且rbx 是callee saved, 不需要擔心
g去改他, 但是f自己本身也是別人的callee, 所以要把原本的rbx也存起來, 因此把原本的rbx 存到函式堆疊上
```

#### 組語二 4-2. `noret.c` 的 `f` 不需要保存任何值，為什麼還要 `sub $0x8,%rsp`？

```
因爲不知道g是什麼,所以我們要確保在叫g的時候rsp位址是16的倍數,因爲f本來被call的時候
rsp已經降8byte了,因此在減8byte
```

## 多檔：[多檔案的C程式-標頭檔、static與extern、連結錯誤與make](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html)

### 多檔 3. `static` 的兩種意思

> 盒子 4｜過去的作答：[s1-06 quiz.md 第 3 題](../small-project/s1-06-multi-file/quiz.md#3-static-的兩種意思)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#多檔-3-static-的兩種意思)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

`static` 寫在函式外面和寫在函式裡面，各改變了什麼？用下面兩個例子說明：(a) `a.c`、`b.c` 各有一個 `static int helper(void)`，為什麼能一起連結，拿掉 `static` 為什麼就 `multiple definition`？(b) `next_id()` 呼叫三次回傳 1、2、3，`plain_id()` 每次都是 1，兩個 `n` 各放在記憶體的哪裡？

```c
/* a.c（b.c 一樣，只是 helper 回傳 2、函式叫 b_value） */
static int helper(void)
{
    return 1;
}

int a_value(void)
{
    return helper();
}
```
```c
/* nextid.c 的兩個函式 */
int next_id(void)
{
    static int n = 0;
    n = n + 1;
    return n;
}

int plain_id(void)
{
    int n = 0;
    n = n + 1;
    return n;
}
```

#### 多檔 3-1. `static` 寫在函式外面和寫在函式裡面，各改變了什麼？

```
寫在函式外面: 說明只有這個檔案用的了這個函式, 函式的符號是local別人也無法跟他做連結
寫在函式裏面: 這個靜態變數不會存在函式的堆疊上,而是存在.bss 或 .data 而且即使函式結束,這個變數也不想區域變數一樣被清除
, 下次執行這個函式 靜態變數還是一樣
```

#### 多檔 3-2. (a) `a.c`、`b.c` 各有一個 `static int helper(void)`，為什麼能一起連結，拿掉 `static` 為什麼就 `multiple definition`？

```
因爲static 讓函式的符號在各自的檔案變成local, 他們都只能自己使用,ld在合成兩個.o的時候 兩個符號不會連結 也不會衝突.
拿掉static的話, 兩個符號變成global 而且兩個都有定義 直接衝突
```

#### 多檔 3-3. (b) `next_id()` 呼叫三次回傳 1、2、3，`plain_id()` 每次都是 1，兩個 `n` 各放在記憶體的哪裡？

```
next_id: 放在 .bss
plain_id 放在 stack上
```

---

### 多檔 4. 標頭檔裡的 `long hits;`

> 盒子 4｜過去的作答：[s1-06 quiz.md 第 4 題](../small-project/s1-06-multi-file/quiz.md#4-標頭檔裡的-long-hits)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#多檔-4-標頭檔裡的-long-hits)、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)

下面的 `hits.h` 被 `hits.c` 和 `hits_main.c` 都 `#include`，兩個 `.c` 都沒有再寫 `hits` 的定義。本機 gcc 13 連結時出現 `multiple definition of 'hits'`。為什麼？已經有 include guard 了，為什麼沒擋住？該怎麼改（標頭檔寫什麼、哪裡寫什麼）？為什麼同樣的程式碼在舊版 gcc 上可以連結？

```c
/* hits.h */
#ifndef HITS_H
#define HITS_H

long hits;
void hit(void);

#endif
```
```c
/* hits.c */
#include "hits.h"

void hit(void)
{
    hits = hits + 1;
}
```
```c
/* hits_main.c */
#include <stdio.h>
#include "hits.h"

int main(void)
{
    hit();
    hit();
    hit();
    printf("hits = %ld\n", hits);
    return 0;
}
```
編譯與連結：`gcc -c hits.c hits_main.c && gcc -o hits hits_main.o hits.o`

#### 多檔 4-1. 為什麼？

```
因爲他們各自編譯成.o, 每個.o都有自己的hits定義 所以連結的時候會有雙重定義的問題
```

#### 多檔 4-2. 已經有 include guard 了，為什麼沒擋住？

```
include只是擋住同一個檔案重複引用, 他無法擋住多個檔案
```

#### 多檔 4-3. 該怎麼改（標頭檔寫什麼、哪裡寫什麼）？

```
.h 加extern
然後hits.c long hits; 的定義
```

#### 多檔 4-4. 為什麼同樣的程式碼在舊版 gcc 上可以連結？

```
因爲舊版的會默認打開-fcommon, 兩個的hits符號都會變成COM,最後ld在連結就會直接把這兩個統一起來
```
