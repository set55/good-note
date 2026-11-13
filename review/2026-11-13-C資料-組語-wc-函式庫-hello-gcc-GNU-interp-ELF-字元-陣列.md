# 2026-11-13 複習：C資料、組語、wc、函式庫、hello、gcc、GNU、interp、ELF、字元、陣列

> 依[複習排程](../learning/複習排程.md)出 2026-11-13 到期的全部題目（每天出完所有到期題），共 **24 題、38 個作答框**，沒有過期的。2026-11-12 應使用者要求提前建立。
> 盒子 1：wc 6-4、函式庫 10-1（11-12 不是「對」）；盒子 2：組語 4-3（11-10）、wc 1-1、1-2、2-1、2-3、4-1、5-1～5-3、7-1、7-2（第 8 課自我測驗，11-10 進排程）；盒子 4：其餘 16 題（10-30 作答）。
> 組語 2、3、5，陣列 1、6 是 11-09 以前的整題列，這次小題全考，批改後拆成小題各一列、各自升降。
> **排序**：目前在讀第 9 課（位元運算與型別轉換），C資料 7（常數的型別）、組語 3（有號與無號在哪裡決定）跟它直接相關，排在最前面；其餘依盒子小的筆記排前面。同一大題裡沒到期的小題不放作答框，大題下面註明下次日期。
> 題目照原題複製（已對照筆記〈自我測驗〉的最新題目），用到的程式碼都附在題目裡，「過去的作答」連到之前每一次作答（含批改與參考答案）。
>
> **怎麼寫**：闔上筆記，每題寫 1～2 句關鍵句就好。可以分幾次寫，寫完一部分就可以先說「幫我批改」。複習不重答，批改會直接附參考答案。
> 已拆小題的題目，每個小題一個作答框，每個小題各自排程。

## 批改結果（2026-11-13）

> 38 個小題：對 36（ELF 2 對話補答；wc 4-1 改判）、不完整 1（hello 2）、錯 1（hello 3）。不對的 2 題要在自我練習框練到過關。
> 組語 2、3、5，陣列 1、6 是 11-09 以前的整題列，批改後拆成小題各一列，每個小題從盒子 4 出發各自升降。
> 這次要注意的地方：**hello 2、hello 3 都錯在第 1 課的老觀念**——連結時 `ld` 只寫需求單、留記號（重定位項目），執行時 `ld.so` 才把位址接上。同一天的函式庫 10-1 你把 `ld.so` 填 `.got.plt` 講得很對，hello 2 是同一件事。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| C資料 7 | 對 | 4 → 5 | 2026-12-13 | 抓到：十進位 `int`→`long`、十六進位清單有 `unsigned int`；`int` 對 `unsigned int` 無號贏 → 假；對 `long` 還是 −1 → 真 | — |
| 組語 3-1 | 對 | 4 → 5 | 2026-12-13 | 抓到：有號看 SF ≠ OF、無號看 CF。小修：寫出 `setl`／`setb` | — |
| 組語 3-2 | 對 | 4 → 5 | 2026-12-13 | 抓到：C 的型別決定、gcc 選指令。小修：是「指令」不是「運算元」 | — |
| 組語 4-3 | 對 | 2 → 3 | 2026-11-20 | 抓到：`addl` 改旗標、`je` 看它的結果。小修：講出後果（不再判斷奇偶） | — |
| 組語 2-1 | 對 | 4 → 5 | 2026-12-13 | 抓到：寫 32 位元名字自動清高 32 位，就是零擴展 | — |
| 組語 2-2 | 對 | 4 → 5 | 2026-12-13 | 抓到：只有 32 位元會清。小修：16 位元保留舊值 | — |
| 組語 5-1 | 對 | 4 → 5 | 2026-12-13 | 抓到：`long`（8 byte）。小修：根據是比例 8＋`movq` | — |
| 組語 5-2 | 對 | 4 → 5 | 2026-12-13 | 抓到：`a[i+3]` | — |
| 組語 5-3 | 對 | 4 → 5 | 2026-12-13 | 抓到：`&a[i+3]` | — |
| wc 6-4 | 對 | 1 → 2 | 2026-11-16 | 抓到：行程結束沒人收回傳值（11-12 寫反的改對）、41 行是 `strace` 印的。小修：關鍵詞「`exit_group` 不返回」 | — |
| wc 1-1 | 對 | 2 → 3 | 2026-11-20 | 抓到：`0xff` 存進有號 `char` 是 −1、等於 `EOF` | — |
| wc 1-2 | 對 | 2 → 3 | 2026-11-20 | 抓到：無號 `char` 永遠不是 −1。小修：`EOF` 存進去變 255 | — |
| wc 2-1 | 對 | 2 → 3 | 2026-11-20 | 抓到：`errno` 不會自動清 0、是前一次失敗留下的 | — |
| wc 2-3 | 對 | 2 → 3 | 2026-11-20 | 抓到：`printf` 可能改 `errno`、`perror` 印錯原因。小修（第二次）：成功的呼叫也可能改 | — |
| wc 4-1 | 對（改判） | 2 → 3 | 2026-11-20 | 改判：作答的 `1` 是 `cat -n` 的行號、`6` 來自自己兩行 `banana` 的 `fruit.txt`；`result.txt` 只有一行「次數 檔名」的觀念對。照題目設定是 `3 fruit.txt` | — |
| wc 5-1 | 對 | 2 → 3 | 2026-11-20 | 抓到：`argc` 4、五個 `argv`、單引號不展開 | — |
| wc 5-2 | 對 | 2 → 3 | 2026-11-20 | 抓到：shell 在 `execve` 前展開、程式拿不到原字串 | — |
| wc 5-3 | 對 | 2 → 3 | 2026-11-20 | 抓到：zsh 報錯不執行、bash 原樣傳 | — |
| wc 7-1 | 對 | 2 → 3 | 2026-11-20 | 抓到：建立新檔才要權限。小修：寫出 `O_CREAT`／`O_RDONLY` | — |
| wc 7-2 | 對 | 2 → 3 | 2026-11-20 | 抓到：fd 3 是 `note.txt`、fd 1 是 `stdout` | — |
| 函式庫 10-1 | 對 | 1 → 2 | 2026-11-16 | 抓到：不一樣、基底 ＋ `0x1119`、基底不同、`ld.so` 第一次呼叫時填（11-12 寫反的結論改對） | — |
| hello 2 | 不完整 | 4 → 1 | 2026-11-14 | `libc.so.6` 對；**接起來的是執行時的 `ld.so`**，不是連結時的 `ld`——`ld` 只寫需求單。第 1 課卡住的同一處 | ✅ 過關（11-13） |
| hello 3 | 錯 | 4 → 1 | 2026-11-14 | 沒寫為什麼是 0（組譯器只看一個檔、不知道位址）；讓連結器知道的是**重定位項目** `R_X86_64_PLT32 puts-0x4`，不是符號表的 `*UND*`；`@GLIBC_2.2.5` 不在 `.o` 裡 | ✅ 過關（11-13） |
| gcc 3 | 對 | 4 → 5 | 2026-12-13 | 抓到：內嵌＋常數摺疊 | — |
| gcc 4 | 對 | 4 → 5 | 2026-12-13 | 抓到：速度 vs 大小、迴圈展開變大。小修：直接答「不對」；用暫存器通常讓程式變小 | — |
| GNU 5 | 對 | 4 → 5 | 2026-12-13 | 抓到：DCO、GPL、追得到責任。小修（第二次）：是「聲明有權」不是「賦予權力」 | — |
| interp 6 | 對 | 4 → 5 | 2026-12-13 | 抓到：`sh` 印的、核心不受 `r` 限制、`sh` 沒有讀權限、ELF 由核心映射。小修：核心交給 `sh` 的是路徑 | — |
| ELF 2 | 對（對話補答） | 4 → 5 | 2026-12-13 | 抓到：合併區段、打包成 `LOAD`、寫程式標頭；對話補答「核心不知道直譯器與映射方式，不能載入」 | — |
| ELF 3 | 對 | 4 → 5 | 2026-12-13 | 抓到：PIE → DYN、`-static` 不是 PIE → EXEC | — |
| ELF 5 | 對 | 4 → 5 | 2026-12-13 | 抓到：不是同一種問題、看 `Machine` | — |
| 字元 4 | 對 | 4 → 5 | 2026-12-13 | 抓到：`char` 有號、永遠假、改 `unsigned char` | — |
| 陣列 1-1 | 對 | 4 → 5 | 2026-12-13 | 抓到：走 `sizeof(T)` byte | — |
| 陣列 1-2 | 對 | 4 → 5 | 2026-12-13 | 抓到：`*(p+3)` | — |
| 陣列 1-3 | 對 | 4 → 5 | 2026-12-13 | 抓到：加法交換 | — |
| 陣列 6-1 | 對 | 4 → 5 | 2026-12-13 | 抓到：24 byte | — |
| 陣列 6-2 | 對 | 4 → 5 | 2026-12-13 | 抓到：6 個 | — |
| 陣列 6-3 | 對 | 4 → 5 | 2026-12-13 | 抓到：索引 6 | — |
| 陣列 6-4 | 對 | 4 → 5 | 2026-12-13 | 抓到：3 個 `00` | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | C資料 7 | 4 | 2026-11-13 |
| 2 | 組語 3（2 小題）、4-3、2（2 小題）、5（3 小題） | 4／2 | 2026-11-13 |
| 3 | wc 6-4 | 1 | 2026-11-13 |
| 4 | wc 1-1、1-2、2-1、2-3、4-1、5-1～5-3、7-1、7-2（10 小題） | 2 | 2026-11-13 |
| 5 | 函式庫 10-1 | 1 | 2026-11-13 |
| 6 | hello 2、3 | 4 | 2026-11-13 |
| 7 | gcc 3、4 | 4 | 2026-11-13 |
| 8 | GNU 5 | 4 | 2026-11-13 |
| 9 | interp 6 | 4 | 2026-11-13 |
| 10 | ELF 2、3、5 | 4 | 2026-11-13 |
| 11 | 字元 4 | 4 | 2026-11-13 |
| 12 | 陣列 1（3 小題）、6（4 小題） | 4 | 2026-11-13 |

---

## C資料：[C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html)

### C資料 7. `2147483648` 和 `0x80000000` 是同一個數，為什麼一個的型別是 `long`、一個是 `unsigned int`？`-1 < 0x80000000` 和 `-1 < 2147483648` 的結果各是什麼？為什麼？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 7 題](../small-project/s1-02-data-repr/quiz.md#7-2147483648-和-0x80000000-是同一個數為什麼一個的型別是-long一個是-unsigned-int-1--0x80000000-和--1--2147483648-的結果各是什麼為什麼)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#c資料-7-2147483648-和-0x80000000-是同一個數為什麼一個的型別是-long一個是-unsigned-int-1--0x80000000-和--1--2147483648-的結果各是什麼為什麼)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
2147483648: 10進位判斷是 int -> long -> long long 按順序找符合範圍的: long
0x80000000: 16進位判斷是 int -> unsigned int -> long -> unsigned long -> long long -> unsigned long long: unsigned int

-1 < 0x80000000 -> false: 兩個等級相同優先用無號: 所以變成false
-1 < 2147483648 -> true 有號long範圍更大,: 所以是true -1不變
```

> **批改**：**對**。四點都答到：十進位依 `int` → `long` → `long long` 找、選到 `long`；十六進位清單有 `unsigned int`、選到它；`-1 < 0x80000000` 是 `int` 對 `unsigned int`，等級相同、無號贏，所以為假；`-1 < 2147483648` 是 `int` 對 `long`，`-1` 轉成 `long` 還是 −1，所以為真。
>
> **參考答案**【[第四節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#四無號整數二進位與回繞)〈怎麼確定一個常數的型別？比較時以誰為準？〉】
>
> 核心關鍵：
> 1. 沒有後綴的常數依序嘗試、選第一個裝得下的型別。十進位的清單是 `int` → `long` → `long long`（不會變成無號），`2147483648` 超過 `INT_MAX`，所以是 `long`。
> 2. 十六進位的清單是 `int` → `unsigned int` → `long` → …，`0x80000000` 裝得進 `unsigned int`，所以是 `unsigned int`。
> 3. `-1 < 0x80000000` 為**假**：`int` 與 `unsigned int` 比較，`-1` 轉成 4294967295。
> 4. `-1 < 2147483648` 為**真**：`int` 與 `long` 比較，`-1` 轉成 `long` 還是 −1。
>
> 詳細說明：這題跟第 9 課作業 2-3 是同一個數字：`2147483648` 寫成十進位常數是 `long`，存進 `int` 才會變成 −2147483648。

---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 3. 有號與無號在哪裡決定

> `lt_s` 和 `lt_u` 的 `cmpl %esi, %edi` 一模一樣，gdb 也看到兩者的旗標完全相同（`[ SF IF ]`）。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 3 題](../small-project/s1-04-asm-basics/quiz.md#3-有號與無號在哪裡決定)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

實驗（筆記[第五節〈實驗：同一個 `cmp`、同一組旗標，`setl` 說是、`setb` 說否〉](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#五旗標與條件跳躍cmp-只負責比跳不跳由下一個指令決定)）：用 `-1` 和 `1` 呼叫兩個函式，在 `cmp` 剛做完時用 gdb 看旗標。

檔案 [`lt.c`](../small-project/s1-04-asm-basics/lt.c)：

```c
/* lt.c：用 -O2 編 */
int lt_s(int a, int b)           { return a < b; }
int lt_u(unsigned a, unsigned b) { return a < b; }
```

檔案 [`ltmain.c`](../small-project/s1-04-asm-basics/ltmain.c)：

```c
/* ltmain.c：另外一個檔，這樣 -O2 的 lt.c 不會被內嵌進 main */
#include <stdio.h>

int lt_s(int a, int b);
int lt_u(unsigned a, unsigned b);

int main(void)
{
    printf("lt_s(-1, 1) = %d\n", lt_s(-1, 1));
    printf("lt_u(-1, 1) = %d\n", lt_u(-1, 1));
    return 0;
}
```

```sh
gcc -O2 -g -c lt.c
gcc -O0 -g ltmain.c lt.o -o lt
./lt
gdb -q -batch -ex 'break *lt_s+8' -ex 'break *lt_u+8' -ex run \
    -ex 'x/i $pc' -ex 'info registers eflags' -ex continue \
    -ex 'x/i $pc' -ex 'info registers eflags' ./lt
```

`lt.c` 編出的組合語言：

```asm
lt_s:
	endbr64                 # 控制流程保護標記
	xorl	%eax, %eax      # %eax = 0
	cmpl	%esi, %edi      # 算 a − b，只設旗標、不存結果
	setl	%al             # 依旗標把 %al 設成 1 或 0（看哪些旗標是本題要答的）
	ret                     # 回傳 %eax
lt_u:
	endbr64
	xorl	%eax, %eax
	cmpl	%esi, %edi      # 完全一樣的比較
	setb	%al             # 依旗標把 %al 設成 1 或 0（看哪些旗標是本題要答的）
	ret
```

#### 組語 3-1. 為什麼一個回傳 1、一個回傳 0？

> 題目：為什麼一個回傳 1、一個回傳 0？

```
看有號 lt_s: -1 -1 = -2 SF = 1, OF =0 SF != OF 所以 a < b  爲真
看無號 lt_u: 4294967295 - 1 > 0 CF = 0 所以a<b爲假
```

> **批改**：**對**。旗標相同、差在讀旗標的條件：有號看 SF ≠ OF（SF = 1、OF = 0 → 成立），無號看 CF（CF = 0 → 不成立）。小修：寫出條件碼的名字會更完整——`lt_s` 是 `setl`、`lt_u` 是 `setb`。
>
> **參考答案**【[第五節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#五旗標與條件跳躍cmp-只負責比跳不跳由下一個指令決定)〈實驗：同一個 `cmp`、同一組旗標，`setl` 說是、`setb` 說否〉】
>
> 核心關鍵：
> 1. 兩個函式的旗標相同，差在**讀旗標的條件碼**：`lt_s` 用 `setl`（看 SF ≠ OF），`lt_u` 用 `setb`（看 CF）。
> 2. 這次 SF = 1、OF = 0，所以 `setl` 成立、回傳 1；CF = 0，所以 `setb` 不成立、回傳 0。

#### 組語 3-2. C 的「有號還是無號」在組合語言裡到底是在哪裡決定的？

> 題目：C 的「有號還是無號」在組合語言裡到底是在哪裡決定的？

```
由C決定是有號還是無號,C根據是有號還是無號 來決定組合語言要用什麼運算元, 例如lt_s是有號所以用setl
```

> **批改**：**對**。有號還是無號由 C 的型別決定，gcc 依型別選指令（`lt_s` 選 `setl`）。小修：選的是「指令」不是「運算元」；也可以補一句：CPU、暫存器、旗標本身都不分有號無號。
>
> **參考答案**【[第五節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#五旗標與條件跳躍cmp-只負責比跳不跳由下一個指令決定)〈實驗：同一個 `cmp`、同一組旗標，`setl` 說是、`setb` 說否〉】
>
> 核心關鍵：
> 1. 在**編譯時**由 gcc 依照 C 的型別選指令決定（`setl`／`setb`、`movslq`／`movl`、`sar`／`shr`）；CPU、暫存器、旗標裡都沒有「有號／無號」。

---

### 組語 4. 旗標與指令的排列

> 4-3 盒子 1｜過去的作答：[s1-04 quiz.md 第 4 題](../small-project/s1-04-asm-basics/quiz.md#4-旗標與指令的排列)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-4-旗標與指令的排列)、[11-09 複習](./2026-11-09-函式庫-多檔-組語.md#組語-4-旗標與指令的排列)

> `-O2` 的 `sum_to` 裡，`andl $1, %edi` 和 `je .L3` 中間夾了一個 `movl $1, %eax`。`je` 判斷的是哪個指令的結果？為什麼是它？如果中間夾的是 `addl $1, %eax`，會怎樣？為什麼？

用到的程式（第 1 課的檔案：[`sumto.c`](../small-project/s1-01-hello-compile/sumto.c)）：

```c
#include <stdio.h>

int sum_to(int n)
{
    int total = 0;
    for (int i = 1; i <= n; i++)
        total += i;
    return total;
}

int answer(void)
{
    return sum_to(100);
}

int main(void)
{
	printf("answer:%d\n", answer());
	return 0;
}
```

```sh
gcc -S -O2 -fno-asynchronous-unwind-tables sumto.c -o sumto2.s
```

`sum_to` 的 `-O2` 組合語言（`%edi` 是參數 `n`；註解只寫每行算什麼，不寫哪些指令改旗標，那是題目要問的）：

```asm
sum_to:
	endbr64
	testl	%edi, %edi            # 算 n & n
	jle	.L4                   # ≤ 0 就跳到 .L4（回傳 0）
	leal	1(%rdi), %ecx         # %ecx = %rdi + 1
	xorl	%edx, %edx            # %edx = 0（total）
	andl	$1, %edi              # %edi = %edi & 1
	movl	$1, %eax              # %eax = 1（i）
	je	.L3                   # 依旗標決定要不要跳到 .L3
	movl	$2, %eax              # %eax = 2
	movl	$1, %edx              # %edx = 1
	cmpl	%ecx, %eax            # 比較 %eax 與 %ecx
	je	.L1                   # 相等就跳 .L1
.L3:
	leal	1(%rdx,%rax,2), %edx  # %edx = %edx + %rax×2 + 1（一圈加兩個數）
	addl	$2, %eax              # %eax += 2
	cmpl	%ecx, %eax            # 比較 %eax 與 %ecx
	jne	.L3                   # 不相等就再一圈
.L1:
	movl	%edx, %eax            # 回傳值 = %edx
	ret
.L4:
	xorl	%edx, %edx
	movl	%edx, %eax            # 回傳 0
	ret
```

> 4-1 下次 12-09，今天不考（4-2 已依使用者要求刪除）。

#### 組語 4-3. 如果中間夾的是 `addl $1, %eax`，會怎樣？為什麼？

> 題目：如果中間夾的是 `addl $1, %eax`，會怎樣？為什麼？

```
變成判斷addl的結果, 因爲addl會改旗標
```

> **批改**：**對**。`addl` 會改旗標，`je` 判斷的就變成 `addl` 的結果。小修：講出後果——判斷的是「`%eax + 1` 是不是 0」，不再是「`n` 是不是奇數」，程式邏輯就壞了。
>
> **參考答案**【[第五節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#五旗標與條件跳躍cmp-只負責比跳不跳由下一個指令決定)〈哪些指令會改旗標〉】
>
> 核心關鍵：
> 1. `addl` 會改旗標，`je` 判斷的就變成 `addl`（`%eax + 1` 是不是 0）的結果，不再是 `n` 是不是奇數。
>
> 詳細說明：原本 `movl` 夾在中間沒事，是因為 `mov` 不改旗標。編譯器排指令時知道哪些會改旗標，所以敢把 `movl` 放進 `andl` 與 `je` 之間。

---

### 組語 2. 寫 32 位元暫存器與擴展

> `long widen_u(unsigned x) { return x; }` 只要一個 `movl %edi, %eax`，`long widen_s(int x) { return x; }` 卻要 `movslq %edi, %rax`。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 2 題](../small-project/s1-04-asm-basics/quiz.md#2-寫-32-位元暫存器與擴展)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

程式（筆記檔案：[`ops.c`](../small-project/s1-04-asm-basics/ops.c) 的其中兩個函式，不需要 `main`）與編譯指令：

```c
long widen_s(int x)       { return x; }
long widen_u(unsigned x)  { return x; }
```

```sh
gcc -S -O2 -fno-asynchronous-unwind-tables ops.c -o ops.s
```

```asm
widen_s:
	endbr64                 # 控制流程保護標記，跟計算無關
	movslq	%edi, %rax      # 把 4 byte 的 %edi 有號擴展成 8 byte 放進 %rax
	ret                     # 回傳 %rax
widen_u:
	endbr64
	movl	%edi, %eax      # 把 %edi 的 4 byte 複製到 %eax
	ret
```

#### 組語 2-1. 為什麼 `movl` 就足以完成前者？

> 題目：為什麼 `movl` 就足以完成前者？

```
因爲32位可以自動補0, 而且edi 是無號4byte , 返回值雖然是有號8byte,但是範圍比edi大的多,所以自動補0也沒有問題
```

> **批改**：**對**。寫 32 位元的名字會自動把高 32 位清成 0，`unsigned` 轉 `long` 本來就要補 0，所以一個 `movl` 就夠。
>
> **參考答案**【[第二節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#二暫存器cpu-裡的-16-個變數)〈寫低位的名字時，高位會怎樣？〉】
>
> 核心關鍵：
> 1. `unsigned` → `long` 是**零擴展**：高 32 位補 0。
> 2. 寫 32 位元的名字（`%eax`）時，CPU 會**自動把 `%rax` 的高 32 位清成 0**，所以一個 `movl %edi, %eax` 就完成了零擴展。

#### 組語 2-2. 如果改寫 16 位元的 `%ax`，同樣的理由還成立嗎？

> 題目：如果改寫 16 位元的 `%ax`，同樣的理由還成立嗎？

```
不行,只有32位元可以自動補0
```

> **批改**：**對**。只有寫 32 位元的名字才會自動清高位。小修：補上寫 16 位元時高位會**保留舊值**，所以要用 `movzwl` 這類指令。
>
> **參考答案**【[第二節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#二暫存器cpu-裡的-16-個變數)〈寫低位的名字時，高位會怎樣？〉】
>
> 核心關鍵：
> 1. 不成立。
> 2. 寫 16 位元（`%ax`）或 8 位元（`%al`）的名字時，高位**保留原本的值、不會清 0**；只有寫 32 位元名字才會清。所以要零擴展得用 `movzwl`／`movzbl`。

---

### 組語 5. 情境題：從一行反組譯推回 C

> 你在 kernel 的反組譯裡看到 `movq 24(%rdi,%rsi,8), %rax`，`%rdi` 是函式的第 1 個參數、`%rsi` 是第 2 個。推測它對應的 C 可能長怎樣。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 5 題](../small-project/s1-04-asm-basics/quiz.md#5-情境題從一行反組譯推回-c)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

#### 組語 5-1. 第 1 個參數最可能是指向什麼大小的元素的指標？

> 題目：第 1 個參數最可能是指向什麼大小的元素的指標？

```
long
```

> **批改**：**對**。`long`（8 byte）。小修：寫出根據——比例 `8` 加上 `movq` 讀 8 byte；指標或 `unsigned long` 也有可能。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#三指令的文法助憶符大小後綴運算元)「3. 運算元」的 `D(B,I,S)` 表】
>
> 核心關鍵：
> 1. `S` ＝ 8 而且是 `movq`（讀 8 byte）→ 指向 8 byte 元素的指標（`long`、`unsigned long` 或指標）。

#### 組語 5-2. 存取的是第幾個元素（用 `i` 表示）？

> 題目：存取的是第幾個元素（用 `i` 表示）？

```
a[i+3]
```

> **批改**：**對**。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#三指令的文法助憶符大小後綴運算元)〈上表其他五列：每一種用一個實際的 C 函式對照〉】
>
> 核心關鍵：
> 1. 位址 ＝ `a + i×8 + 24` ＝ `a + (i + 3)×8`，就是 `a[i + 3]`（`i` 是第 2 個參數）。

#### 組語 5-3. 如果同一個位置看到的是 `leaq` 而不是 `movq`，C 又會是什麼？

> 題目：如果同一個位置看到的是 `leaq` 而不是 `movq`，C 又會是什麼？

```
&a[i+3]
```

> **批改**：**對**。
>
> **參考答案**【[第四節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#四mov-與-lea搬資料-vs-算位址)〈`lea`：只算位址，不碰記憶體〉】
>
> 核心關鍵：
> 1. `lea` 不讀記憶體，只算出位址 `a + i×8 + 24`。
> 2. 對應 `&a[i + 3]`（就是 `a + i + 3`），結果是指標。

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 1｜過去的作答（第一次作答，含批改與參考答案）：[6-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-1-第-4-行和第-36-行各代表什麼結果為什麼第-36-行不算錯誤)、[6-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-2-第-35-行的-4096-和-15-各是什麼為什麼兩個數字不一樣引號裡的字串是傳進去的還是讀出來的)、[6-3 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-3-第-33-行的-at_fdcwd-是什麼意思回傳的-3-是什麼為什麼剛好是-3)、[6-4 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-4-第-40-行的回傳值為什麼是-第-41-行是不是系統呼叫)、[11-11 複習](./2026-11-11-函式庫-ELF.md#wc-6-strace-輸出怎麼讀2026-11-04-追加課後討論第-1-章)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#wc-6-strace-輸出怎麼讀2026-11-04-追加課後討論第-1-章)

用第 3 題的 `countch.c` 跑 `strace -o tr.txt ./countch fruit.txt n`（`fruit.txt` 用 `printf 'banana\nbandana\n' > fruit.txt` 建、`gcc -Wall countch.c -o countch` 編），`cat -n tr.txt` 裡有下面幾行（行號是 `cat -n` 加的）：

```text
     4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
    33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
    35	read(3, "banana\nbandana\n", 4096)      = 15
    36	read(3, "", 4096)                       = 0
    40	exit_group(0)                           = ?
    41	+++ exited with 0 +++
```

（`countch.c` 的完整原始碼見本檔 wc 3。）

> 6-1、6-3 下次 11-15，6-2 下次 11-14，今天不考。

#### wc 6-4. 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

> 題目：第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

```
40: 行程結束,kernel不需要回傳值給行程,因此打印了?
41: 不是,這是strace 自己打印出來的
```

> **批改**：**對**。第 40 行：行程結束了，沒有人收回傳值，所以印 `?`（11-12 方向寫反的這次改對）；第 41 行是 `strace` 自己印的。小修：講出關鍵詞——`exit_group` **不會返回**。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、`exit_group` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. `exit_group` **不會返回**（行程直接結束），所以沒有回傳值，`strace` 印 `?`。
> 2. 第 41 行**不是**系統呼叫，是 **`strace` 自己**報告行程結束、結束狀態 0。

---

### wc 1. `EOF` 與 `int`：用 `char` 接 `getchar()`

> 盒子 2｜過去的作答（第一次作答，含批改與參考答案）：[1-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#1-1-為什麼預設版只數到-2)、[1-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#1-2-為什麼--funsigned-char-版停不下來)

下面的 `charbug.c` 用 `char` 接 `getchar()` 的回傳值。用 `printf 'AB\xffCD' > ff.bin` 做一個 5 byte 的檔案（第 3 個 byte 是 `0xff`），在 x86-64 Ubuntu 上 `gcc -Wall charbug.c -o charbug && ./charbug < ff.bin`，只印出「讀到 2 個 byte」；改用 `gcc -Wall -funsigned-char charbug.c -o charbug_u` 編，`./charbug_u < ff.bin` 卻永遠停不下來。(1) 為什麼預設版只數到 2？(2) 為什麼 `-funsigned-char` 版停不下來？(3) `getchar` 為什麼要回傳 `int`，不能直接回傳 `char`？

```c
/* charbug.c */
#include <stdio.h>

int main(void)
{
    char c;                /* 錯誤示範：用 char 裝 getchar() 的回傳值 */
    long n = 0;

    while ((c = getchar()) != EOF)
        n++;
    printf("讀到 %ld 個 byte\n", n);
    return 0;
}
```

> 1-3 下次 11-14，今天不考。

#### wc 1-1. 為什麼預設版只數到 2？

> 題目：為什麼預設版只數到 2？

```
預設char是有號, xff就是-1, 所以被以爲是EOF 就停了下來 只有2各 就是AB
```

> **批改**：**對**。`0xff` 存進有號 `char` 變成 −1，跟 `EOF` 一樣，所以讀到第 3 個 byte 就停，只數到 `A`、`B`。
>
> **參考答案**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. `0xff`（255）存進有號 `char` 變成 **−1**（8 位元 `11111111` 用二補數讀）。
> 2. 比較時 `c` 提升成 `int` 還是 −1，跟 `EOF`（−1）相等，迴圈在第 3 個 byte 停下，只數到 `A`、`B`。
>
> 詳細說明：這題跟第 9 課的〈整數提升〉是同一件事：`c != EOF` 比較前，`c` 先提升成 `int`；有號 `char` 的 −1 提升後還是 −1。

#### wc 1-2. 為什麼 `-funsigned-char` 版停不下來？

> 題目：為什麼 `-funsigned-char` 版停不下來？

```
char強制變unsigned 永遠不可能是-1
```

> **批改**：**對**。無號 `char` 永遠不會是 −1，所以停不下來。小修：寫出機制——真的讀到檔尾時 `EOF`（−1）存進無號 `char` 變成 255，提升成 `int` 還是 255，跟 −1 永遠不相等。
>
> **參考答案**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. 真的讀到檔尾時，`getchar` 回傳 `EOF`（−1），存進**無號** `char` 變成 **255**。
> 2. 比較時 `c` 提升成 `int` 是 255（0～255 之間），永遠不等於 −1，迴圈停不下來。

---

### wc 2. `errno`：成功的呼叫不清 `errno`

> 盒子 2｜過去的作答（第一次作答，含批改與參考答案）：[2-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#2-1-good-開成功了errno-為什麼還是-2)、[2-3 quiz.md](../small-project/s1-08-wc-cat/quiz.md#2-3-同學把錯誤處理寫成下面第二段那樣fopen-失敗後先-printf開檔失敗n-再-perrorargv1這樣寫有什麼風險)

下面的 `stale.c` 在同一個資料夾執行（`ok.txt` 存在、`nofile.txt` 不存在：`echo hi > ok.txt`），編譯 `gcc -Wall stale.c -o stale && ./stale`，第二行印出「成功之後：good = 0x612d78eab2a0, errno = 2 (No such file or directory)」。(1) `good` 開成功了，`errno` 為什麼還是 2？(2) 所以要怎麼判斷一個函式有沒有失敗？什麼時候讀 `errno` 才有意義？(3) 同學把錯誤處理寫成下面第二段那樣：`fopen` 失敗後先 `printf("開檔失敗\n");` 再 `perror(argv[1]);`。這樣寫有什麼風險？

```c
/* stale.c */
#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *bad = fopen("nofile.txt", "r");      /* 失敗：設 errno */
    printf("失敗之後：bad = %p, errno = %d\n", (void *)bad, errno);

    FILE *good = fopen("ok.txt", "r");         /* 成功：不會把 errno 清成 0 */
    printf("成功之後：good = %p, errno = %d (%s)\n", (void *)good, errno, strerror(errno));

    errno = 0;                                 /* 要拿 errno 判斷，得自己先清 */
    FILE *good2 = fopen("ok.txt", "r");
    printf("先清 0 再成功：errno = %d\n", errno);

    fclose(good);
    fclose(good2);
    return 0;
}
```

```c
/* 同學的寫法（片段） */
FILE *fp = fopen(argv[1], "r");
if (fp == NULL) {
    printf("開檔失敗\n");
    perror(argv[1]);
    return 1;
}
```

> 2-2 下次 11-14，今天不考。

#### wc 2-1. `good` 開成功了，`errno` 為什麼還是 2？

> 題目：`good` 開成功了，`errno` 為什麼還是 2？

```
errno是全域的而且不會自動歸0,他還記得上一個nofile的錯誤
```

> **批改**：**對**。`errno` 不會自動清 0，留的是前一個 `fopen("nofile.txt")` 失敗的值。
>
> **參考答案**【[筆記第四節〈實驗：成功的呼叫不會把 `errno` 清成 0〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗成功的呼叫不會把-errno-清成-0)】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. 成功的呼叫**不會**把 `errno` 清成 0（`errno` 只在失敗時被設定）。
> 2. 所以那個 2（`ENOENT`）是**前一個** `fopen("nofile.txt")` 失敗時留下的舊值，跟 `good` 無關。

#### wc 2-3. 同學把錯誤處理寫成下面第二段那樣：`fopen` 失敗後先 `printf("開檔失敗\n");` 再 `perror(argv[1]);`。這樣寫有什麼風險？

> 題目：同學把錯誤處理寫成下面第二段那樣：`fopen` 失敗後先 `printf("開檔失敗\n");` 再 `perror(argv[1]);`。這樣寫有什麼風險？

```
printf如果出問題那 errno是printf的錯誤
```

> **批改**：**對**。`printf` 夾在中間可能改掉 `errno`，`perror` 就印出錯的原因。小修（**跟 11-10 第一次作答同一個小修，第二次**）：不是只有「`printf` 出問題」才會改，**成功的 `printf` 也可能改 `errno`**。C 標準允許函式庫函式**即使成功**也把 `errno` 改成非 0（只要文件沒說它會用 `errno`）。本機實測：`./en > /dev/null` 時，`strace` 看得到 `printf` 內部呼叫的 `ioctl(1, TCGETS, …) = -1 ENOTTY`，也就是 glibc 在檢查 `stdout` 是不是終端機時，裡面有一個系統呼叫失敗了；這版 glibc 有把 `errno` 還原，`printf` 之後讀到的還是 0，但標準沒有保證，換一版函式庫或換一個函式就不一定。所以規則是「失敗後馬上讀，中間不要夾任何函式呼叫」，不是「中間的函式沒出錯就沒事」。
>
> **參考答案**【[筆記第四節〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)與〈實驗：成功的呼叫不會把 `errno` 清成 0〉】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. `printf` 夾在 `fopen` 失敗和 `perror` 中間，它（或它內部呼叫的函式）可能改掉 `errno`。
> 2. `perror` 讀的是**當下**的 `errno`，所以可能印出錯的原因；修法是 `perror` 緊接在失敗後面，或先把 `errno` 存進變數再用。

---

### wc 4. 情境：`stdout`／`stderr` 與結束狀態

> 盒子 2｜過去的作答（第一次作答，含批改與參考答案）：[4-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#4-1-終端機上會看到哪幾行resulttxt-裡有什麼為什麼)

情境題：用第 3 題的 `countch`（`./countch 檔名 字元` 把「次數 檔名」用 `printf` 印到 `stdout`、回傳 0；開檔失敗時用 `perror(檔名)` 印到 `stderr`、回傳 1；完整原始碼在第 3 題），`printf 'banana\n' > fruit.txt` 之後執行 `./countch fruit.txt a > result.txt; ./countch nofile.txt a >> result.txt; echo "exit=$?"`。(1) 終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？(2) 用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在），GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果、一行錯誤和 `total`，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

> 4-2 下次 11-15，今天不考。

#### wc 4-1. 終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？

> 題目：終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？

```
nofile.txt: No such file or directory
exit=1

     1  6 fruit.txt

> 與 >> 都只有導入stdout, stderr還是在終端輸出
```

> **批改**：**對（改判，2026-11-13）**。改判說明：使用者指出作答的 `     1  6 fruit.txt` 是對自己 `quiz/q3/result.txt` 跑 `cat -n` 的結果（`1` 是 `cat -n` 加的行號），他的 `fruit.txt` 是兩行 `banana`，所以是 6。Claude 查證屬實（`cat -n quiz/q3/result.txt` 印出 `     1	6 fruit.txt`）。原批改說「寫成 `wc` 的格式」是看錯了：格式就是 `countch` 的「次數 檔名」，而且只有一行，**這題要考的「`result.txt` 只有第一次的 `stdout`，第二次失敗什麼都沒附加」是對的**。數字跟題目不同，只是因為用了不同內容的 `fruit.txt`：照題目的 `printf 'banana\n' > fruit.txt` 是 `3 fruit.txt`；作答時要照題目給的設定算，不要照自己資料夾裡的檔案。
>
> 原批改（大致對）：終端機上的兩行和理由都對；錯在 `result.txt` 的內容，寫成 `wc` 的格式，應為 `3 fruit.txt`。
>
> **參考答案**【[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結果寫-stdout錯誤寫-stderr)〈結果寫 `stdout`，錯誤寫 `stderr`〉】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. 終端機上：`nofile.txt: No such file or directory` 和 `exit=1`；`result.txt` 裡**只有一行**，是第一次執行印的「次數 檔名」（照題目的 `fruit.txt` 是 `3 fruit.txt`）；第二次開檔失敗，`stdout` 沒有輸出，`>>` 沒有附加任何東西。
> 2. `>`、`>>` 只把 fd 1（`stdout`）導進檔案；`perror` 寫的是 fd 2（`stderr`），沒被導走，所以還是出現在終端機上。

---

### wc 5. 情境：`argv` 與萬用字元

> 盒子 2｜過去的作答（第一次作答，含批改與參考答案）：[5-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#5-1-args-txt-txt-的-argc-是多少argv1argvargc-各是什麼為什麼-txt-和-txt-的結果不一樣)、[5-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#5-2-誰把-txt-換成檔名在什麼時候程式有沒有辦法知道使用者原本打的是-txt為什麼)、[5-3 quiz.md](../small-project/s1-08-wc-cat/quiz.md#5-3-換到一個沒有任何-txt-的資料夾執行-args-txt在-bash-和-zsh-下各會怎樣)

情境題：資料夾裡有 `a.txt`、`b.txt` 兩個檔案，用下面的 `args.c`。(1) `./args '*.txt' *.txt` 的 `argc` 是多少？`argv[1]`～`argv[argc]` 各是什麼？為什麼 `'*.txt'` 和 `*.txt` 的結果不一樣？(2) 誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？(3) 換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

```c
/* args.c */
#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++)
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    printf("argv[%d] = %p\n", argc, (void *)argv[argc]);   /* 最後一格固定是 NULL */
    return 0;
}
```

編譯：`gcc -Wall args.c -o args`

> 5-1～5-3 全部到期。

#### wc 5-1. `./args '*.txt' *.txt` 的 `argc` 是多少？`argv[1]`～`argv[argc]` 各是什麼？為什麼 `'*.txt'` 和 `*.txt` 的結果不一樣？

> 題目：`./args '*.txt' *.txt` 的 `argc` 是多少？`argv[1]`～`argv[argc]` 各是什麼？為什麼 `'*.txt'` 和 `*.txt` 的結果不一樣？

```
4
argc = 4
argv[0] = "./args"
argv[1] = "*.txt"
argv[2] = "a.txt"
argv[3] = "b.txt"
argv[4] = (nil)

因爲單引號在shell是純字符串, 而*.txt 會擴展
```

> **批改**：**對**。`argc` ＝ 4、五個 `argv` 都對；單引號不展開、沒引號的 `*.txt` 被換成兩個檔名。
>
> **參考答案**【[第二節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗把-argv-一格一格印出來)〈實驗：把 `argv` 一格一格印出來〉】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. `argc` ＝ 4：`argv[0]` ＝ `"./args"`、`argv[1]` ＝ `"*.txt"`、`argv[2]` ＝ `"a.txt"`、`argv[3]` ＝ `"b.txt"`、`argv[4]` ＝ `NULL`（`%p` 印成 `(nil)`）。
> 2. 單引號告訴 shell「不要展開」，`*.txt` 原樣變成一格；沒加引號的 `*.txt` 被 shell 換成符合的檔名，變成兩格。

#### wc 5-2. 誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？

> 題目：誰把 `*.txt` 換成檔名、在什麼時候？程式有沒有辦法知道使用者原本打的是 `*.txt`？為什麼？

```
是zsh
在shell 發起系統呼叫 執行程式之前

沒有辦法,因爲execve 在執行程式的時候 *.txt已經換成了a.txt, b.txt
```

> **批改**：**對**。shell 在 `execve` 之前展開；程式拿到的已經是展開後的字串，所以不知道原本打的是什麼。小修：不只 zsh，bash 也一樣是 shell 展開的。
>
> **參考答案**【[第二節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)〈誰把 `*.txt` 換成檔名：shell，在 `execve` 之前〉】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. **shell**（bash、zsh）展開的，時間是在呼叫 `execve` **之前**。
> 2. 程式沒辦法知道：`execve` 交給 kernel 的就是已經展開好的字串陣列，原本打的 `*.txt` 根本沒傳進來。

#### wc 5-3. 換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

> 題目：換到一個**沒有任何 `.txt`** 的資料夾執行 `../args *.txt`，在 bash 和 zsh 下各會怎樣？

```
zsh 會直接說沒有找到匹配的txt
bash則會把*.txt當成字符串送進去
argc = 2
argv[0] = "../q5/args"
argv[1] = "*.txt"
argv[2] = (nil)
```

> **批改**：**對**。zsh 報 `no matches found`、程式沒有執行；bash 把 `*.txt` 原樣傳進去，`argc` ＝ 2。
>
> **參考答案**【[第二節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)〈誰把 `*.txt` 換成檔名：shell，在 `execve` 之前〉的「沒有任何檔案符合時」】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. bash：沒有符合的就把 `*.txt` 原樣傳進去，`argc` ＝ 2、`argv[1]` ＝ `"*.txt"`。
> 2. zsh：預設報錯 `zsh: no matches found: *.txt`，**程式根本沒有執行**。

---

### wc 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

> 盒子 2｜過去的作答（第一次作答，含批改與參考答案）：[7-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#7-1-第一次的-openat-多了第-4-個參數-0666countch-開-fruittxt-那次openatat_fdcwd-fruittxt-o_rdonly--3沒有為什麼)、[7-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#7-2-第一次的-write-第一個參數是-3countch-最後印結果的-write1-4-fruittxtn-12-是-1為什麼不一樣各寫到哪裡)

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

一般使用者換成執行 `strace -o tr.txt ./savemsg /etc/passwd hi`，則是：

```text
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
```

> 7-3 下次 11-15，今天不考。

#### wc 7-1. 第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有，為什麼？

> 題目：第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有，為什麼？

```
因爲這次要建立檔案,所以要制定檔案的權限
,而那次fruit已經建立好了
```

> **批改**：**對**。要建立新檔才需要指定權限，`fruit.txt` 只是讀既有的檔案。小修：寫出旗標——`"w"` 帶 `O_CREAT`，只有帶 `O_CREAT` 時 `openat` 才有第 4 個參數；`countch` 用 `"r"`（`O_RDONLY`）。
>
> **參考答案**【[第八節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#fopen-的模式)〈`fopen` 的模式〉、[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. `"w"` 在檔案不存在時要**建立新檔**，所以旗標有 `O_CREAT`；有 `O_CREAT` 時 `openat` 才有第 4 個參數：新檔的權限（`0666`）。
> 2. `countch` 用 `"r"`（`O_RDONLY`）只讀既有的檔案，不會建立新檔，用不到權限，所以沒有第 4 個參數。

#### wc 7-2. 第一次的 `write` 第一個參數是 `3`，`countch` 最後印結果的 `write(1, "4 fruit.txt\n", 12)` 是 `1`，為什麼不一樣？各寫到哪裡？

> 題目：第一次的 `write` 第一個參數是 `3`，`countch` 最後印結果的 `write(1, "4 fruit.txt\n", 12)` 是 `1`，為什麼不一樣？各寫到哪裡？

```
因爲要輸出的目的不一樣
savemsg 是fd3 而fd3 我們可以看到就是note.txt
countch的fd是1, 代表他是要寫到stdout
```

> **批改**：**對**。fd 3 是 `openat` 開 `note.txt` 回傳的，寫到 `note.txt`；fd 1 是 `stdout`。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat`、`write` 那兩列】
>
> **核心關鍵**（答到這幾點就算對）：
> 1. `write` 的第 1 個參數是 fd：`3` 是 `openat` 開 `note.txt` 回傳的 fd，寫到 `note.txt`。
> 2. `1` 是 `stdout`，寫到標準輸出（沒有重新導向時是終端機）。

---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 10. 共用的 `.so`：格子裡的位址與實體頁（10-26 追問新增）

> 盒子 1｜過去的作答：[s1-07 quiz.md 第 10 題](../small-project/s1-07-libraries/quiz.md#10-共用的-so格子裡的位址與實體頁10-26-追問新增)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)
>

兩支程式 `m`、`n` 都連 `libshape.so`（兩支都沒有自己的 `area`），同時在跑。`libshape.so` 的 `calc()` 透過 `area@plt` 呼叫 `area()`。(1) 兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？(2) 兩個行程執行的 `area` 程式碼是同一份實體記憶體嗎？`/proc/<pid>/smaps` 裡哪個欄位、出現什麼數值可以證明？(3) 跳到那格裡的位址時，虛擬位址由誰翻成實體位址？翻譯用的表又是誰準備的？(4) 同學分別用 gdb 跑 `m` 和 `n`，`p area` 兩邊都印 `0x7ffff7fb7119`，他說「看吧，兩個行程的 `area` 在同一個位址」。這個推論哪裡有問題？

```c
/* shape.c */
long area(long w, long h)
{
    return w * h;
}

long calc(long w, long h)
{
    return area(w, h) + 1;
}
```
```c
/* m.c */
#include <stdio.h>
#include <unistd.h>

long calc(long w, long h);

int main(void)
{
    printf("m: calc(3, 4) = %ld\n", calc(3, 4));
    fflush(stdout);
    sleep(5);
    return 0;
}
```
```c
/* n.c */
#include <stdio.h>
#include <unistd.h>

long calc(long w, long h);

int main(void)
{
    printf("n: calc(5, 6) = %ld\n", calc(5, 6));
    fflush(stdout);
    sleep(5);
    return 0;
}
```
編譯與執行：`gcc -Wall -fPIC -c shape.c -o shape.pic.o && gcc -shared shape.pic.o -o libshape.so && gcc -Wall m.c -L. -lshape -Wl,-rpath,'$ORIGIN' -o m && gcc -Wall n.c -L. -lshape -Wl,-rpath,'$ORIGIN' -o n && ./m & ./n & wait`（檔案：[`shape.c`](../small-project/s1-07-libraries/examples/share/shape.c)、[`m.c`](../small-project/s1-07-libraries/examples/share/m.c)、[`n.c`](../small-project/s1-07-libraries/examples/share/n.c)）。`libshape.so` 的反組譯與重定位（`objdump -d --no-show-raw-insn libshape.so`、`readelf -r libshape.so`）：
```asm
    1156:	call   1050 <area@plt>                  ← calc 裡呼叫 area
0000000000001050 <area@plt>:
    1050:	endbr64                             ← 間接跳躍的保護標記，可以忽略
    1054:	jmp    *0x2fa6(%rip)        # 4000 <area+0x2ee7>   ← 照 0x4000 那格裡存的位址跳
```
```text
000000004000  000600000007 R_X86_64_JUMP_SLO 0000000000001119 area + 0
```

> 10-4 下次 11-26，今天不考；10-2、10-3 延到第 ③ 站。

#### 函式庫 10-1. 兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？

> 題目：兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？

```
不一樣
行程在啓動的時候,kernel會把檔案,ld.so映射到記憶體,ld.so會去看記憶體裏檔案的需求單,加載libshape.so庫到記憶體,而libshape.so的記憶體映射,也是一個base+位址,且都是虛擬記憶體,所以對於AB兩個行程,他們看到的area這個函式的虛擬記憶體位址是
不同的,但映射到的是相同的實體記憶體,只是本題在問題.got.plt存的那個area的記憶體位址是虛擬記憶體,因此不同

當呼叫calc會先藉由程式碼跳到1050,然後在跳到.got.plt area的位址,第一次到這裏的時候是跳到另一端 呼叫ld.so去找area虛擬記憶體位址的程式碼,找到以後ld.so會在把這個位址更新到.got.plt,

用當前libshape.so的base+0x1119(從重定位表獲得), 因爲不同行程呼叫libshape.so的base會不同,這也是導致第一個問題答案是不一樣
```

> **批改**：**對**。四點都答到：數字不一樣；裝的是這個行程裡的虛擬位址 ＝ `libshape.so` 的基底 ＋ `0x1119`（重定位那行）；兩個行程的基底不同；是 `ld.so` 在第一次呼叫時找到、寫回那格的。11-12 寫反的結論這次改對了。小修：第一段說 kernel 把 `libshape.so` 載入是不精確的——kernel 只映射執行檔和 `ld.so`，`libshape.so` 是 `ld.so` 自己 `mmap` 進來的（你後面也這樣寫了）。
>
> **參考答案**【[第九節第 7 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#7-函式那邊plt-跳板共用gotplt-每個行程各一份)〈函式那邊：PLT 跳板共用、`.got.plt` 每個行程各一份〉、[第九節第 8 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#8-ldso-填進格子的是什麼這個行程裡的虛擬位址)〈`ld.so` 填進格子的是什麼：這個行程裡的虛擬位址〉】
>
> 核心關鍵：
> 1. 不一樣。
> 2. 那格裝的是**這個行程裡的虛擬位址**：`libshape.so` 在這個行程的載入基底 ＋ `area` 在檔案裡的位置 `0x1119`（`R_X86_64_JUMP_SLOT` 那行）。
> 3. 兩個行程的載入基底不同（ASLR），所以數字不同。
> 4. 是 **`ld.so`** 在這個行程**第一次呼叫 `area` 時**（延遲綁定）算出來、寫進那格的；連結時的 `ld` 還不知道基底，填不出這個數字。

---

## hello：[hello.c怎麼變成能跑的程式-編譯的四個階段](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html)

### hello 2. `hello.i` 裡有 `printf` 的宣告，卻沒有它的程式碼。那它的程式碼在哪？是在哪個時間點、由誰把「呼叫 `printf`」和「`printf` 的程式碼」接起來的？

> ~~原題：`hello.i` 裡有 `printf` 的宣告，卻沒有它的程式碼。那它的程式碼在哪？是在哪個時間點、由誰把「呼叫 `printf`」和「`printf` 的程式碼」接起來的？~~
>
> 2026-11-13 使用者提出題意太寬，題目改寫（筆記〈自我測驗〉第 2 題已同步）。上面那行標題與下面的作答框是原題的作答歷程，保留不動；**自我練習請照下面的新題寫**，11-14 起的複習也考新題。
>
> **新題**：`hello.i` 裡有 `printf` 的宣告，卻沒有它的程式碼。(1) 那它的程式碼在哪？(2) `main` 裡的 `call puts@plt` 最後要跳到 `puts` 的**真正位址**，這個位址是在哪個時間點、由誰填進去的？(3) 為什麼連結時的 `ld` 填不出這個位址？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 2 題](../small-project/s1-01-hello-compile/quiz.md#2-helloi-裡有-printf-的宣告卻沒有它的程式碼那它的程式碼在哪是在哪個時間點由誰把呼叫-printf和printf-的程式碼接起來的)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
在libc.so.6裏
在連接的時候, ld會補上重定位printf這個符號,然後在dynamic section寫上需求單
```

> **批改**：**不完整**。程式碼在 `libc.so.6` 對；**時間點和負責的程式錯了**。連結時的 `ld` 只在執行檔裡**寫下需求單**（`NEEDED libc.so.6`）和「這裡要填 `puts` 的位址」的記號，**沒有把兩邊接起來**——它根本沒把 `libc.so.6` 的程式碼放進執行檔。真正接起來的是**執行時**的動態載入器 `ld-linux-x86-64.so.2`：`execve` 之後它先跑，照需求單打開 `libc.so.6`、映射進記憶體，再把 `puts` 的真正位址填進 `.got`。這是第 1 課就卡住的「`ld`（連結時）與 `ld.so`（執行時）的分工」，跟 10-07 以前錯在同一處。你今天函式庫 10-1 寫得很對（`ld.so` 第一次呼叫時填 `.got.plt`），這裡是同一件事，只是換成 `puts`。
>
> **參考答案**【[第五節](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html#五連結把洞接上但-puts-還是沒接完)〈2026-09-29 補充〉、[第六節](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html#六執行從-execve-到-write)、[第十節](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html#十三個名字很像的檔案ldld-linux-x86-64so2libcso6)】
>
> 核心關鍵：
> 1. 程式碼在 **`libc.so.6`**（`printf` 在本課被換成 `puts`）。
> 2. **執行時**由動態載入器 `ld-linux-x86-64.so.2` 接起來：`execve` 後它先跑，照需求單打開 `libc.so.6`、映射進記憶體，再把 `puts` 的真正位址填進 `.got`。
>
> 詳細說明：連結時 `ld` 做的是「準備」：確認 `libc.so.6` 裡真的有 `puts`、寫 `NEEDED`、留下要填的格子；執行時 `ld.so` 做的是「接線」。兩個名字很像，記法：`ld` 產生檔案，`ld.so` 是一個 `.so`，在行程裡跑。
>
> **使用者異議（2026-11-13），維持原判**：使用者認為題目太寬——`ld` 標記要在 `0x3fd0` 填 `puts` 的位址，也算「接起來」的一部分；並指出 `puts` 的位址要到第一次呼叫才由 `ld.so` 填進 `.got.plt`。逐點對照：
> 1. **有理的部分**：`ld` 確實做了一部分（留格子、寫重定位項目與需求單），原題「由誰接起來」沒有明問「真正位址由誰填」，題目已改寫（見筆記〈自我測驗〉第 2 題），下次照新題目考。
> 2. **維持原判的理由**：作答完全沒提到執行時與 `ld.so`，把「接起來」整個歸給連結時的 `ld`。`ld` 不可能填出 `puts` 的位址：`libc.so.6` 映射在哪裡要到執行時才決定（ASLR），連結時這個位址還不存在。這是本題要考的核心，不是題意寬窄的問題；10-07 也是同一處被爭論、修訂為「以執行時為主、連結時為前提」。
> 3. **「第一次呼叫才填」在本機不成立**：查證 `readelf -d hello` 有 `BIND_NOW`；gdb 停在程式的 `_start`（還沒呼叫任何 `printf`）時，`0x3fd0` 那格已經是 libc 的 `puts`（`0x00007ffff7c87cc0`），`starti` 時還是原值 `0x1030`。所以是 `ld.so` 在載入時就填好；第一次呼叫才填是延遲綁定，要 `-Wl,-z,lazy` 才會發生。不論哪一種，都是**執行時由 `ld.so`** 填，反而支持核心關鍵 2。

**自我練習**（不批改）

```
在libc.so.6
在執行的時間點,ld.so加載libc,然後直接把puts的位址寫進.got
連結的時候ld不可能直到puts的記憶體位址,根本就還沒有把libc映射到記憶體
```

---

### hello 3. `hello.o` 裡「呼叫 `puts`」的地方，要跳去的位址為什麼暫時是 0（空著）？什麼資訊讓連結器知道之後要把它填成什麼？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3-helloo-裡-call-指令後面的四個-byte-為什麼是-00-00-00-00什麼資訊讓連結器知道要把它填成什麼)（舊題目文字）、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md#hello-3-helloo-裡-call-指令後面的四個-byte-為什麼是-00-00-00-00什麼資訊讓連結器知道要把它填成什麼)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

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
0000000000000000       F *UND*  0000000000000000              puts@GLIBC_2.2.5
符號寫明他是glibc2.2.5的puts
```

> **批改**：**錯**。兩個核心關鍵都沒答到：
> 1. **為什麼是 0 沒寫**：組譯器一次只處理 `hello.s` 一個檔案，`puts` 在別的檔案（`libc.so.6`），組譯時不知道它的位址，只能先填 0 占位。
> 2. **讓連結器知道要填什麼的是「重定位項目」**，不是符號表：`objdump -r hello.o`（或 `readelf -r`）裡的 `13: R_X86_64_PLT32 puts-0x4`，意思是「位移 `0x13` 那 4 個 byte，將來填 `puts` 的位址（減 4）」。你貼的 `*UND* puts` 是**符號表**的一列，它只說「`puts` 這個名字在這裡沒有定義」，沒有說「要填在哪裡、怎麼算」。
>
> 另外，`puts@GLIBC_2.2.5` 這個版本標記**不會出現在 `hello.o`**：版本是連結時 `ld` 對照 `libc.so.6` 之後才寫進**執行檔**的。你貼的那一列應該是對執行檔跑 `objdump -T` 的結果，不是 `hello.o`。
>
> **參考答案**【[第四節](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html#四組譯機器碼裡的洞)】
>
> 核心關鍵：
> 1. 組譯器一次只處理 `hello.s` 這一個檔案，`puts` 的程式碼在別的檔案（`libc.so.6`），組譯時不知道它的位址，只能先填 0 占位。
> 2. 組譯器同時記下一筆**重定位項目** `13: R_X86_64_PLT32 puts-0x4`（「位移 0x13 的地方，將來填上 `puts` 的位址」）；連結器照這筆項目去找名叫 `puts` 的符號，把位址填進那 4 個 byte。
>
> 詳細說明：符號表和重定位表分工不同。符號表回答「有哪些名字、定義在哪」；重定位表回答「機器碼的哪幾個 byte 要改、改成哪個符號的位址」。連結器兩個都要讀：先用重定位項目知道要改哪裡，再用符號表找到 `puts` 的位址。

**自我練習**（不批改）

```
因爲hello.c沒有這個函式, 組譯器也不知道要跳到哪裏,所以填0

0000000000000013 R_X86_64_PLT32    puts-0x0000000000000004
要把puts填入位移0x13 00 00 00 00這個4byte的洞
```

---

## gcc：[gcc最佳化等級-O0到O3差在哪](../html/c/gcc最佳化等級-O0到O3差在哪.html)

### gcc 3. 在 `-O2` 下，`answer()` 連呼叫 `sum_to` 這件事都不見了，直接回傳 5050。編譯器做了哪兩件事才能做到？

**題目用到的程式**：`sumto.c`（檔案：[`sumto.c`](../small-project/s1-01-hello-compile/sumto.c)），
用 `gcc -O0 -S sumto.c` 與 `gcc -O2 -S sumto.c` 產生組合語言（`-S`：只編譯到組合語言 `.s` 就停）。

```c
#include <stdio.h>

int sum_to(int n)
{
    int total = 0;
    for (int i = 1; i <= n; i++)
        total += i;
    return total;
}

int answer(void)
{
    return sum_to(100);
}

int main(void)
{
	printf("answer:%d\n", answer());
	return 0;
}
```

`-O0` 與 `-O2` 的 `answer`（本機 gcc 13.3 實際輸出，刪掉組譯指示）：

```asm
# -O0
answer:
	endbr64
	pushq	%rbp
	movq	%rsp, %rbp
	movl	$100, %edi         # 第一個參數 = 100
	call	sum_to             # 呼叫 sum_to
	popq	%rbp
	ret                        # 回傳值就是 sum_to 留在 %eax 的結果

# -O2
answer:
	endbr64
	movl	$5050, %eax        # 回傳值直接設成 5050
	ret
```

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3--o2-下-answer-直接變成-movl-5050-eax編譯器做了哪兩件事才能做到)、[10-05 複習](./2026-10-05-gcc-陣列-GNU-C資料-字元.md)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
直接把sumto內嵌,然後因爲參數是常量,所以直接計算這是常量摺疊
```

> **批改**：**對**。內嵌＋常數摺疊。小修：講清楚常數摺疊做了什麼——在**編譯時**就把迴圈算完，得到 5050。
>
> **參考答案**【[第二節](../html/c/gcc最佳化等級-O0到O3差在哪.html#二實驗同一段程式不同等級編出什麼)〈「內嵌」是什麼〉】
>
> 核心關鍵：
> 1. **內嵌（inline）**：把 `sum_to` 的函式本體整段複製進 `answer()`，取代「呼叫」，參數 `n` 換成常數 100。
> 2. **常數摺疊（constant folding）**：內嵌後所有數字在編譯時都已知，編譯器在**編譯時**就把迴圈算完，得到 5050。

---

### gcc 4. 「最佳化等級越高，程式越小」對嗎？`-O2`／`-O3` 和 `-Os`／`-Oz` 的目標各是什麼？為什麼追求速度反而可能讓程式變大？

（2026-10-09 改寫的題目：原題「用本篇的數字說明」要求背數字，闔上筆記作答時無從引用。不用寫出確切的 byte 數。）

**題目用到的程式**：同上一題 gcc 3 的 `sumto.c`。同一份 `sumto.c` 用不同的最佳化等級各編成 `.o`，比 `.text` 區段（放機器碼的區段）的大小，例如：

```sh
gcc -O2 -c sumto.c -o sumto_O2.o   # -c：編譯成目的檔就停，不連結
size -A sumto_O2.o                 # -A：逐個區段列出大小，看 .text 那一列
```

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 4 題](../small-project/s1-01-hello-compile/quiz.md#4-最佳化等級越高程式越小對嗎用本篇的數字說明)、[10-05 複習](./2026-10-05-gcc-陣列-GNU-C資料-字元.md)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
-O2/O3 是對速度的最佳化
-Os/Oz 是對空間的最佳化

有些迴圈擴展,會導致代碼量增加, 另外因爲有的時候會不用函式堆疊儲存區域變數,改用暫存器,也可能在寫法上變複雜導致代碼量
增加
```

> **批改**：**對**。目標的區分（`-O2`／`-O3` 是速度、`-Os`／`-Oz` 是大小）和「迴圈展開讓程式變大」都對，「越高越小」不對的意思也看得出來。小修兩點：(1) 直接回答第一問：「不對」。(2) 第二個理由寫反了——把區域變數放在暫存器、不放堆疊，通常會讓程式**變小**（少了讀寫記憶體的指令），不是變大；會變大的是迴圈展開、向量化、內嵌。
>
> **參考答案**【[第二節](../html/c/gcc最佳化等級-O0到O3差在哪.html#二實驗同一段程式不同等級編出什麼)〈大小（`.text` 區段，`size -A` 實測）〉】
>
> 核心關鍵：
> 1. 不對：`-O2`／`-O3` 編出來的程式可能比 `-O0` 還大。
> 2. `-O2`／`-O3` 的目標是**速度**；`-Os`／`-Oz` 的目標才是**大小**。決定大小的是最佳化的目標，不是等級的數字。
> 3. 為了跑得快，編譯器會改寫迴圈（展開、一次處理好幾個元素、向量化）、內嵌函式，用更多指令換來更少的迴圈判斷與呼叫，也就是用空間換時間。

---

## GNU：[GNU是什麼-Linux核心與GNU工具的分工](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html)

### GNU 5. 你將來送 kernel patch 時要加的 `Signed-off-by:` 跟 GPL 有什麼關係？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 5 題](../small-project/s1-01-hello-compile/quiz.md#5-你將來送-kernel-patch-時要加的-signed-off-by-跟-gpl-有什麼關係)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md#gnu-5-你將來送-kernel-patch-時要加的-signed-off-by-跟-gpl-有什麼關係)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
這是DCO 賦予開發者能以相同授權發佈的權力, 以linux來說就是GP授權

除此之外這還有追責的作用,在出問題可以第一時間找到維護者
```

> **批改**：**對**。DCO 跟 GPL 的關係和「追得到責任」兩點都有。小修（**跟 10-30 同一個小修，第二次**）：DCO 不是「**賦予**」開發者權力，是開發者**聲明**「這段程式碼是我寫的，或我有權以 GPL-2.0 貢獻它」。另外追的是**著作權的來源**（出了著作權爭議查得到是誰聲明的），對象是寫 `Signed-off-by` 的每一個人，不只是維護者。
>
> **參考答案**【[第五節](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html#五gplgnu-最深遠的影響)】
>
> 核心關鍵：
> 1. `Signed-off-by:` 是 DCO（Developer Certificate of Origin，開發者原創聲明）：貢獻者**聲明**這段程式碼是自己寫的，或自己有權以專案的授權（kernel 是 GPL-2.0）貢獻它。
> 2. kernel 以 GPL-2.0 散布，每段併入的程式碼都必須能合法以 GPL-2.0 散布；DCO 讓每個 patch 都有人為來源負責，出了著作權爭議查得到是誰聲明的。

---

## interp：[ELF的interpreter是什麼-動態載入器與井字號驚嘆號](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html)

### interp 6. 情境題：一支腳本權限是 `---x--x--x`（只有執行權限），第一行是 `#!/bin/sh`，執行時出現 `/bin/sh: ./x.sh: Permission denied`。這個錯誤是誰印的？為什麼核心讀得到 `#!` 那一行，直譯器卻讀不到腳本？同樣只有執行權限的 ELF 執行檔為什麼就能跑？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 6 題](../small-project/s1-01-hello-compile/quiz.md#6-情境題一支腳本權限是----x--x--x只有執行權限第一行是-binsh執行時出現-binsh-xsh-permission-denied這個錯誤是誰印的為什麼核心讀得到--那一行直譯器卻讀不到腳本同樣只有執行權限的-elf-執行檔為什麼就能跑)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
1 sh印的

2 核心不受userspace的權限約束

3 因爲sh 沒有讀這個檔案的權限

4 核心把elf放到記憶體,而ld.so直接從記憶體裏面讀取,不受權限約束
```

> **批改**：**對**。錯誤是 `sh` 印的；核心讀 `#!` 不受 `r` 限制；`sh` 沒有讀的權限；ELF 由核心直接放進記憶體。小修：第 3 點講完整——核心交給 `sh` 的是**腳本的路徑**，`sh` 是以你的身分執行的普通行程，要自己 `open` 腳本，沒有 `r` 就被擋下。第 4 點不需要 `ld.so`：程式檔是核心映射的，不需要任何使用者行程打開它。
>
> **參考答案**【[第四節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#四跟腳本的--是同一個機制)〈交給直譯器的是「路徑」，不是內容：三個實驗〉的實驗三】
>
> 核心關鍵：
> 1. 錯誤是 **`/bin/sh`** 印的（訊息開頭就是它的名字），不是核心印的。
> 2. 核心在 `execve` 裡自己讀 `#!` 那一行，只檢查 `x`、不受 `r` 限制；核心交給 `sh` 的是**腳本路徑**，`sh` 是以你的身分執行的普通行程，要自己 `open` 腳本，沒有 `r` 就被擋下。
> 3. 只有 `x` 的 ELF 能跑，是因為程式檔由**核心直接映射進記憶體**，不需要任何使用者行程打開它。

---

## ELF：[ELF是什麼-可執行與可連結格式的兩種視角](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html)

### ELF 2. `readelf -l hello.o` 說 `There are no program headers in this file`，這代表什麼？連結器做了什麼才讓執行檔有程式標頭？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 2 題](../small-project/s1-01-hello-compile/quiz.md#2-readelf--l-helloo-說-there-are-no-program-headers-in-this-file這代表什麼連結器做了什麼才讓執行檔有程式標頭)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

**題目用到的實驗**（[ELF 第四節](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html#四名字的關鍵兩種視角)）：把 `hello.c` 只編譯不連結得到 `hello.o`，對它跑 `readelf -l`（`-l`：印程式標頭表）；再連結成執行檔，對執行檔跑同一個命令對照。

`hello.c`（檔案：[`hello.c`](../small-project/s1-01-hello-compile/hello.c)）：

```c
#include <stdio.h>

#define GREETING "hello, world"

int main(void)
{
	printf("%s\n", GREETING);
	return 0;
}
```

```sh
$ gcc -c hello.c          # -c：編譯＋組譯，停在 .o，不連結
$ readelf -l hello.o      # 題目裡的訊息就是這一步印的
$ gcc -o hello hello.o    # 連結成執行檔
$ readelf -l hello        # 對照
```

> 題目：`readelf -l hello.o` 說 `There are no program headers in this file`，這代表什麼？連結器做了什麼才讓執行檔有程式標頭？

```
代表這個檔案尚未經過ld連結
連接器將.o合成執行檔,並將section按權限合併成segment, 然後把這些寫到progrm header,並且補上符號重定位, 寫缺乏定義的依賴庫的需求單,這個過程就有program header的產生
```

> **批改**：**對（對話補答）**。作答時「這代表什麼」只寫了「還沒經過 `ld` 連結」，沒講核心能不能載入；11-13 在對話補答：「不能，沒有程式標頭，核心就不知道直譯器路徑，也不知道每個 segment 怎麼映射進記憶體」，正確，照規則判對。後半（合併區段、按權限打包成 segment、寫進程式標頭）作答時就對。
>
> **參考答案**【[第四節](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html#四名字的關鍵兩種視角)〈最有力的證據：`.o` 沒有執行視角〉】
>
> 核心關鍵：
> 1. 沒有程式標頭表 ＝ 沒有執行視角：`.o` 只給連結器用，核心還不能載入執行它（核心 `execve` 時讀的是程式標頭：`LOAD` 告訴它哪段檔案映射到哪裡、什麼權限，`INTERP` 告訴它要先載入哪個直譯器）。
> 2. 連結器先把多個 `.o` 的同類區段**合併**，再把權限相同的區段打包成載入段 `LOAD`（依分頁對齊），最後寫出程式標頭表。

---

### ELF 3. 本機一般 `gcc` 編出的執行檔，`Type` 為什麼是 DYN，跟 `libc.so.6` 同一類，而靜態版是 EXEC？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3-本機一般-gcc-編出的執行檔type-為什麼是-dyn跟-libcso6-同一類而靜態版是-exec)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md#elf-3-本機一般-gcc-編出的執行檔type-為什麼是-dyn跟-libcso6-同一類而靜態版是-exec)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
一般gcc 默認是pie 遵守alsr原則, 執行檔的記憶體位址每次執行不同

而-static 編出來的包含了 -no-pie的功能,執行檔的位址是固定的
```

> **批改**：**對**。預設產生 PIE（配合 ASLR，每次位址不同）→ DYN；`-static` 不是 PIE、位址固定 → EXEC。小修：ASLR 拼錯成 alsr。
>
> **參考答案**【[第三節](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html#三一種格式四種檔案)〈DYN／EXEC 跟「有沒有動態連結」無關：兩個反例〉】
>
> 核心關鍵：
> 1. `Type` 看的是**是不是 PIE**：本機 gcc 預設產生 PIE → DYN。
> 2. 不是 PIE（`-static` 版，固定位址）→ EXEC。

---

### ELF 5. 情境題：你把 Ubuntu（x86-64）上編好的程式複製到路由器（ARM），`file` 顯示它是 ELF，執行卻失敗。這跟 [interpreter 那篇](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html) 第五節「interpreter 不存在」是不是同一種問題？從檔頭的哪一欄可以看出來？

> 盒子 4｜過去的作答：[s1-01 quiz.md ELF 第 5 題](../small-project/s1-01-hello-compile/quiz.md#5-情境題你把-ubuntux86-64上編好的程式複製到路由器armfile-顯示它是-elf執行卻失敗這跟-interpreter-那篇-第五節interpreter-不存在是不是同一種問題從檔頭的哪一欄可以看出來)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

題目提到的「interpreter 不存在」實驗（interp 筆記[第五節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#五直譯器不存在時明明有檔案卻說找不到)）：把 `hello.c`（同上面 ELF 2）連結時故意把 interpreter 路徑改成不存在的檔案，再執行。
`-Wl,` 把後面的選項轉交給連結器 `ld`，`--dynamic-linker` 就是設定 `INTERP` 的選項：

```sh
$ gcc hello.c -o hello_badinterp -Wl,--dynamic-linker=/lib64/nope.so.2
$ ./hello_badinterp
```

> 題目：情境題：你把 Ubuntu（x86-64）上編好的程式複製到路由器（ARM），`file` 顯示它是 ELF，執行卻失敗。這跟 [interpreter 那篇](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html) 第五節「interpreter 不存在」是不是同一種問題？從檔頭的哪一欄可以看出來？

```
執行的時候核心一看到他的header 寫明machine是x86 就會直接拒絕, 所以與interpreter並不存在不是同一個問題
```

> **批改**：**對**。不是同一種問題；看檔頭的 `Machine`（x86-64）。小修：把理由講完——ELF 格式在哪台機器上都讀得懂，但裡面的**機器碼是給特定 CPU 的**。
>
> **參考答案**【[第三節](../html/c/ELF是什麼-可執行與可連結格式的兩種視角.html#三一種格式四種檔案)】
>
> 核心關鍵：
> 1. 不是同一種問題：ELF 格式在哪台機器上都讀得懂，但裡面的**機器碼是給特定 CPU 的**。
> 2. 看檔頭（`readelf -h`）的 **`Machine`** 欄位：它寫著 `Advanced Micro Devices X86-64`，跟 ARM 的 CPU 不符。

---

## 字元：[字元是什麼-char就是1byte的整數與ASCII和UTF-8](../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html)

### 字元 4. 情境題：你寫了一個函式，用 `char c` 一個一個 byte 讀一段 UTF-8 文字，並用 `if (c > 127)` 判斷「這是不是非 ASCII 的 byte」。在本機這個判斷會成立嗎？為什麼？該怎麼改？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 4 題](../small-project/s1-02-data-repr/quiz.md#4-情境題你寫了一個函式用-char-c-一個一個-byte-讀一段-utf-8-文字並用-if-c--127-判斷這是不是非-ascii-的-byte在本機這個判斷會成立嗎為什麼該怎麼改)、[2026-10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md#字元-4-情境題你寫了一個函式用-char-c-一個一個-byte-讀一段-utf-8-文字並用-if-c--127-判斷這是不是非-ascii-的-byte在本機這個判斷會成立嗎為什麼該怎麼改)、[10-13 複習](./2026-10-13-組語-字元.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

```
不會,本機的char是signed,  超過127 就是 -了,所以這個判斷永遠false

用unsigend char
```

> **批改**：**對**。本機 `char` 有號，非 ASCII 的 byte 讀成負數，`c > 127` 永遠為假；改用 `unsigned char`。
>
> **參考答案**【[第四節](../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html#四中文字一個-byte-裝不下utf-8-用-3-個-byte)〈判斷「是不是非 ASCII 的 byte」：用哪個型別、為什麼是 127〉】
>
> **核心關鍵**：
> 1. 不會成立：本機 `char` 有號（−128～127），UTF-8 的非 ASCII byte 是 `0x80`～`0xff`，用 `char` 讀變成負數，`c > 127` 永遠為假。
> 2. 改成 `unsigned char c`（或比較時寫 `(unsigned char)c > 127`），byte 照 0～255 讀，`> 127` 的意思才正確。

---

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 1. 指標的型別與指標運算

#### 陣列 1-1. `int *p` 和 `unsigned char *c` 存著同一個位址，為什麼 `p + 1` 和 `c + 1` 不一樣？

> 盒子 4｜過去的作答：[s1-03 quiz.md 1-1](../small-project/s1-03-arrays-pointers/quiz.md#1-1-int-p-和-unsigned-char-c-存著同一個位址為什麼-p--1-和-c--1-不一樣)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md#陣列-1-1-int-p-和-unsigned-char-c-存著同一個位址為什麼-p--1-和-c--1-不一樣)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

> 題目：`int *p` 和 `unsigned char *c` 存著同一個位址，為什麼 `p + 1` 和 `c + 1` 不一樣？

```
指標類型不同,位移的大小也不同 int是4byte char是 1byte
```

> **批改**：**對**。
>
> **參考答案**【[第二節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#二指標運算p--1-走一個元素不是一個-byte)〈`p[i]` 就是 `*(p + i)`〉】
>
> 核心關鍵：
> 1. `T *p` 的 `p + n` 走 `n × sizeof(T)` byte：`int *` 走 4，`unsigned char *` 走 1。

#### 陣列 1-2. `p[3]` 在 C 標準裡是怎麼定義的？

> 題目：`p[3]` 在 C 標準裡是怎麼定義的？

```
*(p+3)
```

> **批改**：**對**。
>
> **參考答案**【[第二節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#二指標運算p--1-走一個元素不是一個-byte)〈`p[i]` 就是 `*(p + i)`〉】
>
> 核心關鍵：
> 1. `p[3]` 的定義是 **`*(p + 3)`**（往後走 3 個元素，再取值）。

#### 陣列 1-3. 為什麼 `3[p]` 也能編譯，而且值跟 `p[3]` 一樣？

> 題目：為什麼 `3[p]` 也能編譯，而且值跟 `p[3]` 一樣？

```
p[3] = *(p+3) = *(3+p) = 3[p]
```

> **批改**：**對**。
>
> **參考答案**【[第二節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#二指標運算p--1-走一個元素不是一個-byte)〈`p[i]` 就是 `*(p + i)`〉】
>
> 核心關鍵：
> 1. `3[p]` ＝ `*(3 + p)`，加法可以交換，所以等於 `*(p + 3)` ＝ `p[3]`。

---

### 陣列 6. 情境題：讀懂 ASan 的區間

> ASan 報告裡有一行 `[16, 40) 'buf' (line 7) <== Memory access at offset 40 overflows this variable`，上面寫著 `WRITE of size 4`。
>
> 盒子 4｜過去的作答：[s1-03 quiz.md 第 6 題](../small-project/s1-03-arrays-pointers/quiz.md#6-情境題讀懂-asan-的區間2026-09-30-新增)、[10-05 複習](./2026-10-05-gcc-陣列-GNU-C資料-字元.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md)

#### 陣列 6-1. `buf` 佔幾個 byte？

> 題目：`buf` 佔幾個 byte？

```
24byte
```

> **批改**：**對**。
>
> **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈`[96, 101)` 怎麼讀：半開區間、偏移與影子 byte〉】
>
> 核心關鍵：
> 1. 區間以 byte 為單位、半開，長度 ＝ 40 − 16 ＝ **24 byte**。

#### 陣列 6-2. 如果它是 `int` 陣列，有幾個元素？

> 題目：如果它是 `int` 陣列，有幾個元素？

```
6
```

> **批改**：**對**。
>
> **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈`[96, 101)` 怎麼讀：半開區間、偏移與影子 byte〉】
>
> 核心關鍵：
> 1. 24 ÷ 4 ＝ **6 個** `int`。

#### 陣列 6-3. 這次寫到的是 `buf` 的第幾格（索引多少）？

> 題目：這次寫到的是 `buf` 的第幾格（索引多少）？

```
6
```

> **批改**：**對**。
>
> **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈`[96, 101)` 怎麼讀：半開區間、偏移與影子 byte〉】
>
> 核心關鍵：
> 1. (40 − 16) ÷ 4 ＝ **索引 6**（`buf[6]`，剛好超出結尾一格）。

#### 陣列 6-4. 影子 byte 那一列裡，`buf` 會是幾個什麼樣的影子 byte？

> 題目：影子 byte 那一列裡，`buf` 會是幾個什麼樣的影子 byte？

```
00 00 00
```

> **批改**：**對**。
>
> **參考答案**【[第七節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#七addresssanitizer在第一次越界的當下抓到它)〈`[96, 101)` 怎麼讀：半開區間、偏移與影子 byte〉】
>
> 核心關鍵：
> 1. 1 個影子 byte 代表 8 個 byte；24 byte ＝ 3 組，全部可以碰 → **3 個 `00`**。
