# 2026-11-22 複習：位元、多檔、組語、wc、組語二、GNU、hello、interp

> 依[複習排程](../learning/複習排程.md)出 2026-11-22 以前到期的全部題目（每天出完所有到期題），共 **15 列、16 個作答框**；沒有過期的題目。2026-11-21 應使用者要求提前建立。
>
> - **盒子 1**（11-21 錯或不完整，自我練習已過關）：位元 4-2、多檔 6-3、組語 6-2、wc 7-1、組語二 2-3。組語 6-2、組語二 2-3 昨天考的是變形題、錯在變形題，所以照**昨天的變形題**再考一次（標題的「原題」連結照舊連到原本的題目）。
> - **盒子 3**：wc 3-1、3-2、4-2、6-1、6-3、7-3。
> - **盒子 4～5 考變形題**：組語 16（盒子 4，原題兩個框，變形題照樣分 16-1、16-2，批改後拆成兩列）、GNU 1、hello 4、interp 4（盒子 5）。標題開頭寫「（變形題，[原題](…)）」，點「原題」跳到上次考原題的複習檔。答案都在本機實際跑過。
>
> **依新題型改寫**（多原因的「為什麼」改成只寫值、或只問一個機制）：wc 4-2、wc 7-3。筆記〈自我測驗〉的原題與核心關鍵同步改，盒子不變；標題裡標「（2026-11-22 依新題型改寫）」。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 批改結果（2026-11-22）

> 16 個作答框全部批改完：對 14、錯 2（wc 3-1 對話補答「在 `getc` 讀內容時出錯」，判對；hello 4 爭論後改判為對）。GNU 1、hello 4、interp 4 在盒子 5 又答對，**畢業**（不再排）。組語 16 原本是整題列，批改後拆成 16-1、16-2 各一列，各自升降。不對的要在自我練習框練到過關。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| 位元 4-2 | 對 | 1 → 2 | 2026-11-25 | 變數的位移量編譯時不知道值、所以沒警告；`-fsanitize=undefined`（11-21 錯的原因改對了） | — |
| 多檔 6-3 | 對 | 1 → 2 | 2026-11-25 | `c`／`5f`／`75` 三行與符號；第 2 問「算出位址、補洞」＝重定位（11-18、11-21 錯的改對了） | — |
| 組語 6-2 | 對 | 1 → 2 | 2026-11-25 | `movl`：`-m32` 的 `long` 4 byte | — |
| 組語 16-1 | 錯 | 4 → 1 | 2026-11-23 | `5 & 2 = 0`：`andl` 後 `%edi` ＝ 0（寫成 4）、ZF ＝ 1；`testl` 後 `%edi` ＝ 5 對，但 ZF 也是 1（兩個都寫 0）——ZF 看運算結果，不看暫存器 | ✅ 過關（11-22） |
| 組語 16-2 | 對 | 4 → 5 | 2026-12-22 | 5050、0；`jle` 看旗標，`n & 1` 對 100 是 0 → ZF ＝ 1 跳走 | — |
| wc 3-1 | 對 | 3 → 4 | 2026-12-06 | `fopen` 成功（目錄能打開）、錯在第一次 `getc` 讀內容（對話補答） | — |
| wc 3-2 | 對 | 3 → 4 | 2026-12-06 | `0 adir`、`exit=0`；錯誤被吞掉、看起來像正常（補充：結束狀態 0 讓呼叫者以為成功） | — |
| wc 4-2 | 錯 | 3 → 1 | 2026-11-23 | 終端機上是 `wc: nofile.txt: …` 那行錯誤（不是「回傳值」）；`report.txt` 3 行（漏 `total`）；「寄出」不印：`wc` 回傳 1、`&&` 只在 0 時執行右邊 | ✅ 過關（11-22） |
| wc 6-1 | 對 | 3 → 4 | 2026-12-06 | `ENOENT`＝沒有 preload 檔；0＝檔尾，不是失敗的 −1 | — |
| wc 6-3 | 對 | 3 → 4 | 2026-12-06 | 目前目錄、fd、最小沒用到的號碼 | — |
| wc 7-1 | 對 | 1 → 2 | 2026-11-25 | `"w"` 要建新檔所以要給新檔權限，`"r"` 不建檔（11-21 錯的改對了；補名字 `O_CREAT`） | — |
| wc 7-3 | 對 | 3 → 4 | 2026-12-06 | 0、31 byte、`exit=1`；`strerror` 依 `errno` 查表（程式叫的是 `perror`） | — |
| 組語二 2-3 | 對 | 1 → 2 | 2026-11-25 | `big` 有 `sub`；紅區 128 byte 放不下 `buf[200]`（11-21 錯的改對了） | — |
| GNU 1 | 對 | 5 → 畢業 | — | `Linux`、GNU（coreutils）；Alpine 用 Linux 核心，叫 Linux 沒錯 | — |
| hello 4 | 對（改判） | 5 → 畢業 | — | 沒產生 `m`、`cos`、`U` 對。改判：題目只問「關鍵詞組」、沒明問錯誤種類，`cos` 照字面答得通；版本號也移出核心關鍵（推不出來） | — |
| interp 4 | 對 | 5 → 畢業 | — | 1、0、0；`hi_s` 沒有 `INTERP`，kernel 直接跳到它自己的進入點 | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 位元 4-2，多檔 6-3，組語 6-2，wc 7-1，組語二 2-3 | 1 | 2026-11-22 |
| 2 | wc 3-1、3-2、4-2、6-1、6-3、7-3 | 3 | 2026-11-22 |
| 3 | 組語 16（2 框）——變形題 | 4 | 2026-11-22 |
| 4 | GNU 1、hello 4、interp 4——變形題 | 5 | 2026-11-22 |

---

## 位元：[位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html)

### 位元 4. `1 << 32`

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（4-2）

> 4-1、4-3 下次 11-28，今天不考。

下面的程式在本機沒有參數執行，`ushl(1, n)` 印出 `0x1`；但把同一個運算寫成常數 `1 << 32`，編譯時有警告、印出 `0`。

```c
#include <stdio.h>

unsigned int ushl(unsigned int x, int n)
{
	return x << n;
}

int main(int argc, char *argv[])
{
	int n = argc + 31;	/* 不給參數時 n = 32 */

	(void)argv;
	printf("0x%x\n", ushl(1, n));
	printf("%d\n", 1 << 32);
	return 0;
}
```

編譯：`gcc q4.c -o q4`（`1 << 32` 那行會有 `-Wshift-count-overflow` 警告）

#### 位元 4-2. 為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

```
因爲 編譯時 n是未知數,無法確定是否會觸發UB
gcc 加上 -fsanitize=undefined, 當觸發未定義行爲的時候就會警告
```

> **批改**：**對**。抓到：`n` 是變數，編譯時不知道它是 32，所以發不出警告（只有常數 `1 << 32` 編譯器自己算得到）；測試時加 `-fsanitize=undefined`，執行到時會報錯。上次錯的「原因寫成 UB」這次改對了。
>
> **參考答案**【[第五節〈實驗：位移量放在變數裡，編譯器沒辦法事先警告〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗位移量放在變數裡編譯器沒辦法事先警告)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 位移量放在變數裡，編譯時不知道它的值，所以沒辦法警告（常數才有 `-Wshift-count-overflow`）。
> 2. 測試時加 **`-fsanitize=undefined`**（UBSan），執行到時會報 `shift exponent 32 is too large for 32-bit type`。
>
> **詳細說明**：UBSan 的錯誤印在 `stderr`、程式照樣跑完；同一個原始碼位置只報一次。位移量來自外部輸入時，也要先檢查 `n < 寬度`。

---

## 多檔：[多檔案的C程式-標頭檔、static與extern、連結錯誤與make](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html)

### 多檔 6. 符號是什麼：`t.o` 的符號表裡有誰

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)

> 6-1 下次 12-18，6-2 下次 11-24，今天不考。

（2026-10-20 提問「符號代表什麼」追加，出處：[第一節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#一本課在做什麼編譯器一次只看一個-c)〈上面說的「符號」到底是什麼〉）下面的 `t.c` 用 `gcc -c t.c` 編成 `t.o`。

```c
#include <stdio.h>

long total = 0;
extern long limit;

void add(long n)
{
    long sum = total + n;
    total = sum;
}

int main(void)
{
    for (int i = 0; i < 3; i++)
        add(i);
    if (total > limit)
        puts("big");
    return 0;
}
```

編譯：`gcc -c t.c`（只編不連結；`limit` 沒有定義，連結會失敗，這題不用連結）

6-3 用的 6 行（本機 `gcc -c t.c` 後 `objdump -dr --no-show-raw-insn t.o` 的節錄，重定位那幾行拿掉了；`0x0(%rip)` 的 `0x0` 是組譯時先填的 0）：

```asm
   8:	mov    %rdi,-0x18(%rbp)      # add：把參數 n 存進堆疊
   c:	mov    0x0(%rip),%rdx        # add：讀 total
  1a:	mov    %rax,-0x8(%rbp)       # add：把 sum 存進堆疊
  4e:	addl   $0x1,-0x4(%rbp)       # main：i++
  5f:	mov    0x0(%rip),%rax        # main：讀 limit
  75:	call   7a <main+0x4e>        # main：呼叫 puts
```

#### 多檔 6-3. （2026-11-18 依新題型改寫）預測：上面 6 行，哪幾行底下會有重定位項目？各標著哪個符號名字？（承上）連結器替每個洞找到那個名字的定義之後，還要做哪一件事？寫一句。

```
c: total
5f: limit
75: puts

算出每個洞應該填的位址,補洞
```

> **批改**：**對**。第 1 問全對：`c`（`total`）、`5f`（`limit`）、`75`（`puts`）；第 2 問「算出每個洞應該填的位址、補洞」就是重定位。11-18、11-21 錯的第 2 問這次改對了。
>
> **參考答案**【[第一節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#一本課在做什麼編譯器一次只看一個-c)〈上面說的「符號」到底是什麼〉】核心關鍵：
>
> 1. 有重定位項目的是 `c`（`total`）、`5f`（`limit`）、`75`（`puts`）三行；`8`、`1a`、`4e`（`n`、`sum`、`i`）沒有。
> 2. 重定位：算出那個符號的最終位址，填進機器碼裡的洞。
>
> **詳細說明**：重定位類型（`R_X86_64_PC32`、`R_X86_64_PLT32`）是組譯器產生 `.o` 時就記好的，告訴連結器「怎麼算、填幾 byte」；連結器先做符號解析（找到名字的定義），再做重定位（填洞）。`limit` 找不到定義，所以這題真的連結會 `undefined reference to 'limit'`。

---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 6. 變形題：大小字尾、C 的 `long`、gdb 的 `x`

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（6-2 錯在變形題，照同一題再考）

> 6-1、6-3、6-4 下次 12-21，今天不考。

用到的程式：

```c
/* sizes.c */
#include <stdio.h>

long lv = 0x1122334455667788;
short sv = 0x1234;

void set(long *pl, short *ps, char *pc, long l, short s, char c)
{
	*pl = l;
	*ps = s;
	*pc = c;
}

int main(void)
{
	char cv;

	set(&lv, &sv, &cv, 5, 6, 7);
	printf("%ld %d %d\n", lv, sv, cv);
	return 0;
}
```

看組合語言：`gcc -O2 -fno-asynchronous-unwind-tables -S sizes.c`（看 `sizes.s` 裡的 `set`）；用 gdb：`gcc -g -O0 sizes.c -o sizes`、`gdb ./sizes`，`break main`、`run` 之後再下 `x` 命令。

#### 組語 6-2. （變形題，[原題](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#組語-6-2-本機-c-的-long-在組合語言裡對到哪個字尾)）改用 `gcc -m32 -O2 -fno-asynchronous-unwind-tables -S`（32 位元 x86，那裡 C 的 `long` 是 4 byte）編 `void set(long *pl, long l) { *pl = l; }`。預測：存進 `*pl` 的那個 `mov` 帶哪個字尾？

```
用movl
```

> **批改**：**對**。`movl`：32 位元 x86 的 C `long` 是 4 byte，字尾看的是運算元幾個 byte。
>
> **參考答案**【[第三節〈為什麼 `l` 叫 long 卻是 4 byte〉](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#為什麼-l-叫-long-卻是-4-byte組合語言的大小名稱和-c-的型別是兩套)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `movl`。
>
> **詳細說明**：本機 `gcc -m32 -O2 -fno-asynchronous-unwind-tables -S` 的輸出是 `movl %edx, (%eax)`。32 位元 x86（ILP32）的 `int`、`long`、指標都是 4 byte；x86-64 Linux（LP64）的 `long` 和指標才是 8 byte。

### 組語 16. 變形題：`and` 與 `test`

> 盒子 4｜過去的作答：[11-08 複習](./2026-11-08-組語.md)（原題的作答歷程從那裡往前連）

> 11-09 以前的整題列：兩個框全考，批改後拆成 16-1、16-2 各一列。

16-2 用的程式與組合語言：

程式（第 1 課的檔案：[`sumto.c`](../small-project/s1-01-hello-compile/sumto.c)）：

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

`sum_to` 的 `-O2` 組合語言（`%edi` 是參數 `n`）：

```asm
sum_to:
	endbr64
	testl	%edi, %edi            # 算 n & n，只設旗標
	jle	.L4                   # 結果 ≤ 0 就跳到 .L4（回傳 0）
	leal	1(%rdi), %ecx         # %ecx = %rdi + 1
	xorl	%edx, %edx            # %edx = 0（total）
	andl	$1, %edi              # %edi = %edi & 1，設旗標
	movl	$1, %eax              # %eax = 1（i），不改旗標
	je	.L3                   # 上一個設旗標的指令結果是 0 就跳 .L3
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

改法：把 `.s` 開頭那行換掉，跟另一個呼叫 `sum_to(atoi(argv[1]))` 的 `.c` 一起編（`gcc drv.c sum.s -o t`），`./t 100`。

#### 組語 16-1. （變形題，[原題](./2026-11-08-組語.md#組語-16-1-andl-1-edi-和-testl-1-edi-做完後旗標有什麼不同edi-有什麼不同)）`%edi` 原本是 5。預測：分別執行 `andl $2, %edi` 和 `testl $2, %edi`（各自從 5 開始），做完後 `%edi` 各是多少？ZF 各是 0 還是 1？

```
andl $2, %edi , %edi = 4, zf =0
testl $2, %edi, %edi = 5, zf = 0
```

> **批改**：**錯**。兩個 ZF 都錯，`andl` 的 `%edi` 也錯。5 是 `101`₂、2 是 `010`₂，兩個沒有共同的 1，**`5 & 2 = 0`**：
>
> - `andl $2, %edi`：結果寫回 `%edi`，`%edi` ＝ **0**；結果是 0，所以 **ZF ＝ 1**。
> - `testl $2, %edi`：算的也是 `5 & 2 = 0`，所以 **ZF ＝ 1**；但 `test` 只設旗標、不寫回，`%edi` 還是 **5**（這點你答對了）。
>
> 寫成 4 像是把 `& 2` 當成「留下第 2 位（值 4）」——`$2` 是**值 2**（第 1 位），不是第 2 位。ZF 寫 0，是把 ZF 當成「`%edi` 是不是 0」——ZF 看的是**這次運算的結果**，`test` 的結果沒寫進任何暫存器，但旗標照算。
>
> 本機實測（兩段各自從 5 開始，做完用 `pushfq` 讀出 ZF）：
>
> ```text
> and: edi=0 ZF=1
> test: edi=5 ZF=1
> ```
>
> **參考答案**【[第五節〈`cmp` 與 `test`〉](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#cmp-與-test)、〈[哪些指令會改旗標](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#哪些指令會改旗標)〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `andl $2, %edi`：`%edi` ＝ 0、ZF ＝ 1。
> 2. `testl $2, %edi`：`%edi` ＝ 5、ZF ＝ 1。
>
> **詳細說明**：`and` 和 `test` 算的是同一個 `&`，旗標完全一樣；差別只在 `and` 把結果寫回目的地、`test` 丟掉結果。ZF 是「運算結果是不是 0」，跟目的地暫存器現在的值無關。

**自我練習**（不批改）

```
andl $2, %edi, %edi = 0, zf = 1
testl $2, %edi, %edi = 5, zf = 1
```

#### 組語 16-2. （變形題，[原題](./2026-11-08-組語.md#組語-16-2-sum_to-的--o2-開頭為什麼一定要用-testl-edi-edi-而不能用-andl-1-edi-之類會改掉-edi-的指令中間的-andl-1-edi-卻可以改掉-edi)）大題裡的 `sum_to` `-O2` 組合語言，只改開頭那一行：把 `testl %edi, %edi` 換成 `andl %edi, %edi`，`sum_to(100)` 回傳多少？換成 `andl $1, %edi`，`sum_to(100)` 又回傳多少？決定這兩種改法結果不一樣的是哪一個條件？寫一句。

```
1. 5050, zf = 0, sf = 0, of = 0
2. 0, zf = 1, sf =0, of = 0
3. 是jle, 看(zf = 1 or sf != 0f)
```

> **批改**：**對**。5050、0 都對；條件寫「`jle` 看 ZF ＝ 1 或 SF ≠ OF」，加上你列的旗標（第二種 ZF ＝ 1）：`andl $1` 對 100 的結果是 `100 & 1 = 0`，ZF ＝ 1，`jle` 成立，跳到 `.L4` 回傳 0；`andl %edi, %edi` 的結果是 `n` 本身，旗標跟原本的 `testl` 一樣。
>
> 本機實測（把 `-O2` 的 `.s` 開頭那行換掉，跟 `drv.c` 一起編，`./t 100`）：
>
> ```text
> 5050
> 0
> ```
>
> **參考答案**【[第五節〈`cmp` 與 `test`〉](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#cmp-與-test)、〈[哪些指令會改旗標](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#哪些指令會改旗標)〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `andl %edi, %edi`：5050；`andl $1, %edi`：0。
> 2. 決定的條件：開頭那行的運算結果是不是 ≤ 0（`jle` 看的旗標）——`n & n` 就是 `n`（100，不跳），`n & 1` 對偶數是 0（ZF ＝ 1，跳到 `.L4` 回傳 0）。
>
> **詳細說明**：`andl %edi, %edi` 也會寫回 `%edi`，但寫回的值跟原來一樣，所以後面 `leal 1(%rdi)`、`andl $1, %edi` 還能用 `n`，結果不變；`andl $1, %edi` 不但讓旗標變成 ZF ＝ 1，還把 `%edi` 改成 0，就算沒跳，後面拿到的 `n` 也錯了。這就是原題「開頭一定要用 `test`」的理由：要的只是旗標，不能改掉 `n`。

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 3. `EOF` 的兩種原因：開目錄、`ferror`

> 盒子 3｜過去的作答：[11-15 複習](./2026-11-15-位元-wc-組語.md)

下面的 `countch.c` 數一個檔案裡某個字元有幾個。`mkdir adir && ./countch adir a` 印出「`adir: Is a directory`」、結束狀態 1。

```c
/* countch.c */
#include <stdio.h>

/* 用法：./countch 檔名 字元 —— 數這個檔案裡有幾個該字元 */
int main(int argc, char *argv[])
{
    if (argc != 3 || argv[2][0] == '\0' || argv[2][1] != '\0') {
        fprintf(stderr, "用法：%s 檔名 單一字元\n", argv[0]);
        return 2;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    int target = (unsigned char)argv[2][0];
    long hits = 0;
    int c;
    while ((c = getc(fp)) != EOF)
        if (c == target)
            hits++;

    if (ferror(fp)) {                 /* 迴圈停下來，是讀完了還是出錯？ */
        perror(argv[1]);
        fclose(fp);
        return 1;
    }
    fclose(fp);

    printf("%ld %s\n", hits, argv[1]);
    return 0;
}
```

編譯：`gcc -Wall countch.c -o countch`

#### wc 3-1. 錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？

```
之後發生
dir 是可以用fopen打開的,所以是在fopen之後出錯
```

> **批改**：**對**（對話補答）。作答框寫了「`fopen` 之後、目錄可以用 `fopen` 打開」；對話補答「在 `getc` 讀內容的時候出錯」，核心關鍵兩點都到了。
>
> **參考答案**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉、[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯誤發生在 `fopen` **之後**：`fopen` 成功（kernel 允許用唯讀打開目錄，`openat(…, O_RDONLY) = 3`）。
> 2. 錯誤發生在迴圈裡**第一次 `getc`** 讀內容的時候：目錄能打開，但不能當一般檔案讀內容。
>
> **詳細說明**：本機 `strace -e trace=openat,read ./countch adir a`：`openat(AT_FDCWD, "adir", O_RDONLY) = 3`、`read(3, …, 4096) = -1 EISDIR (Is a directory)`，接著 `perror` 印出 `adir: Is a directory`、`exited with 1`。`getc` 出錯時回傳 `EOF`、在 `fp` 上記下錯誤記號，`ferror` 事後檢查這個記號。

#### wc 3-2. 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

```
1. 
0, adir
exit = 0

2. 
錯誤發生在getc, 但是把打印錯誤的代碼拿掉,反而會讓人誤會 這個過程是正常的
adir 只是沒有內容的檔案
```

> **批改**：**對**。印出 `0 adir`、結束狀態 0；錯在把讀取錯誤吞掉、讓人以為正常（「adir 只是沒有內容的檔案」）。補充：不只是人會誤會，結束狀態 0 也讓呼叫者（腳本的 `&&`、`if`）以為成功。
>
> **參考答案**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉、[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `0 adir`，結束狀態 0。
> 2. 錯在：錯誤被靜靜吞掉——輸出 `0 adir` 看起來像正常結果（「這個檔案裡沒有 `a`」），結束狀態 0 又告訴呼叫者（shell 的 `&&`、腳本）成功了。
>
> **詳細說明**：`getc` 出錯和讀到檔尾都回傳 `EOF`，不檢查 `ferror` 就分不出來。本機實測刪掉 `if (ferror(fp)) { … }` 那段後：`./noferr adir a` 印 `0 adir`、`exit=0`，什麼錯誤訊息都沒有。

### wc 4. 情境：`stdout`／`stderr` 與結束狀態

> 盒子 3｜過去的作答：[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 4-1 下次 12-05，今天不考。

用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在）。GNU `wc one.txt nofile.txt nonl.txt` 遇到 `nofile.txt` 不會馬上停：兩個好檔案的結果、一行錯誤、`total` 都會印。

#### wc 4-2. （2026-11-22 依新題型改寫）預測：執行 `wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出`，終端機上會看到哪幾行？`report.txt` 有幾行？決定「寄出」印不印的是哪一個機制？寫一句。

```
1. 終端機會看到wc的回傳值
2. 兩行 分別是one.txt, nonl.txt的結果, 應該是2行
3. echo 會印wc的回傳值
```

> **批改**：**錯**。三問都不對：
>
> 1. 終端機上看到的是 **`wc: nofile.txt: No such file or directory`** 這一行錯誤訊息，不是「`wc` 的回傳值」——結束狀態不會被印出來，要 `echo $?` 才看得到。錯誤寫在 `stderr`（fd 2），`>` 只導走 `stdout`，所以它留在終端機上。
> 2. `report.txt` 有 **3 行**：`one.txt`、`nonl.txt`，加上 **`total`**——題目說了 `total` 會印，它也寫在 `stdout`。
> 3. 「寄出」**不印**：`wc` 有一個檔案失敗，最後回傳 1；`&&` 只在左邊結束狀態是 0 時才執行右邊。`echo` 不會印 `wc` 的回傳值，它只印參數「寄出」。
>
> 本機實測：
>
> ```text
> $ wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出; echo "exit=$?"
> wc: nofile.txt: No such file or directory
> exit=1
> $ wc -l < report.txt
> 3
> ```
>
> **參考答案**【[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉的「為什麼 `wc`、`cat` 遇到一個壞檔案不馬上停」；[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結果寫-stdout錯誤寫-stderr)〈結果寫 `stdout`，錯誤寫 `stderr`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 終端機上只有一行 `wc: nofile.txt: No such file or directory`（沒有「寄出」）；`report.txt` 有 3 行（`one.txt`、`nonl.txt`、`total`）。
> 2. 機制：`wc` 有一個檔案失敗，最後就回傳 1；`&&` 只在左邊的結束狀態是 0 時才執行右邊，所以「寄出」不印。
>
> **詳細說明**：`report.txt` 是 ` 1  2 12 one.txt`、` 0  4 17 nonl.txt`、` 1  6 29 total`；`total` 只算讀得到的兩個檔案。如果 `wc` 回傳 0，`&&` 就會把不完整的報告「寄出」——跟 wc 3-2「刪掉 `ferror` 後回傳 0」是同一種錯。

**自我練習**（不批改）

```
1. 看到 wc nofile.txt的錯誤信息 是stderr
2. 有三行, 兩個好檔案的結果,一個total
3. && 看左邊的回傳值是否爲0,是就執行右邊 echo 寄出, 但nofile會導致回傳值不爲0,所以不會印出
```

### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 3｜過去的作答：[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 6-2 下次 12-05，6-4 下次 11-23，今天不考。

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

#### wc 6-1. 第 4 行和第 36 行各代表什麼結果？為什麼第 36 行不算錯誤？

```
1. 
4: 找不到/etc/ld.so.preload
36: 讀到檔尾
2. 
kernel沒有回傳錯誤的值-1
```

> **批改**：**對**。第 4 行找不到 `/etc/ld.so.preload`（`access` 失敗、`ENOENT`）、第 36 行讀到檔尾；不算錯誤是因為回傳的不是代表失敗的 −1，0 就是規定好的「沒有資料了」。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 第 4 行：`access` **失敗**（`-1 ENOENT`）——沒有 `/etc/ld.so.preload`，所以不用預先載入任何函式庫。
> 2. 第 36 行：`read` 回傳 **0** ＝ 讀到檔案結尾。
> 3. 不算錯誤：0 不是代表失敗的回傳值，而是規定好的「沒有資料了」（檔尾），`getc` 因此回傳 `EOF`、迴圈正常結束。
>
> **詳細說明**：`strace` 一行的格式是 `名稱(參數…) = 回傳值`；失敗的寫成 `= -1 錯誤碼 (說明)`。第 4 行雖然是失敗，但對程式沒有影響：這個檔本來就不一定存在。

#### wc 6-3. 第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？

```
1. 在你當前的執行目錄
2. 是檔案描述符代表fruit.txt, 因爲0,1,2 都被stdin, stdout, stderr使用,所以調除了他們以外最小的
```

> **批改**：**對**。`AT_FDCWD` ＝ 相對路徑從目前目錄算；`3` 是代表 `fruit.txt` 的檔案描述符；0、1、2 被佔了，給的是沒用到的最小號碼。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `AT_FDCWD` 是 `openat` 的第 1 個參數 `dirfd`：相對路徑（`"fruit.txt"`）從**目前工作目錄**算起。
> 2. `3` 是 `openat` 回傳的**檔案描述符**（fd），之後 `read`、`close` 都用這個號碼指這個檔。
> 3. 剛好是 3：0、1、2 已經被 `stdin`、`stdout`、`stderr` 佔了，kernel 給的是**目前沒用到的最小號碼**。
>
> **詳細說明**：在子資料夾裡跑 `../countch fruit.txt n`，`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = -1 ENOENT`——路徑是從目前目錄（子資料夾）算的。`close(3)` 之後，下一次 `openat` 又可以拿到 3。

### wc 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

> 盒子 1（7-1）、盒子 3（7-3）｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（7-1）、[11-15 複習](./2026-11-15-位元-wc-組語.md)（7-3）

> 7-2 下次 12-05，今天不考。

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

一般使用者換成執行 `strace -o tr.txt ./savemsg /etc/passwd hi 2>err.txt`（錯誤訊息導到 `err.txt`），`tr.txt` 第 33 行以後是：

```text
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x8001 (flags O_WRONLY|O_LARGEFILE)
    36	close(3)                                = 0
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
```

（第 34～36 行是 `perror` 先檢查 fd 2 的開檔模式，見[第十節第 6 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)，這題不考。2026-11-10 修正：原本附的輸出省略了這三行，而且沒有 `2>err.txt`；直接在終端機跑會看到 `write(3, …)`，原因也在第 6 章。）

#### wc 7-1. 第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有，為什麼？

```
因爲fopen (w) 有建檔的權限, 而檔案需要有權限,因此用0666來指定檔案的權限,
fruit 是 fopen(r), 只需要read權限,不需要建立檔案,所以沒有
```

> **批改**：**對**。抓到：`"w"` 檔案不存在時要建立新檔，新檔要有權限，所以帶 `0666`；`"r"` 不建檔，所以沒有。上次錯的「`0666` 是寫入權限」這次改成「新檔的權限」了。補充名字：「要建立新檔」在旗標裡就是 **`O_CREAT`**，有它 `openat` 才看第 4 個參數。作答第一句「`fopen` (w) 有建檔的權限」用詞不準——不是「有權限建檔」，是「會建檔」。
>
> **參考答案**【[第八節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#fopen-的模式)〈`fopen` 的模式〉、[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `"w"` 在檔案不存在時要**建立新檔**，所以旗標有 `O_CREAT`；有 `O_CREAT` 時 `openat` 才有第 4 個參數：新檔的權限（`0666`）。
> 2. `countch` 用 `"r"`（`O_RDONLY`）只讀既有的檔案，不會建立新檔，用不到權限，所以沒有第 4 個參數。
>
> **詳細說明**：`"w"` 變成 `O_WRONLY|O_CREAT|O_TRUNC`：只寫、不存在就建立、存在就截成 0 byte。`0666` 對已經存在的檔案沒有作用；新檔實際是 `0664`，差在 umask（這裡沒教）。

#### wc 7-3. （2026-11-22 依新題型改寫）預測：一般使用者執行 `./savemsg /etc/passwd hi > out.txt 2> err.txt; echo "exit=$?"`，`out.txt`、`err.txt` 各有幾 byte？`exit=` 多少？`"Permission denied"` 這段字是哪一個函式、根據什麼產生的？寫一句。

```
1. out.txt: 0byte, err.txt: 31byte
2. 1
3. strerr 跟據 errno 找到對映的message產生
```

> **批改**：**對**。0 byte、31 byte、`exit=1` 全對；「`strerror` 根據 `errno` 查出說明」也對（你寫成 `strerr`，函式名是 `strerror`）。補充：程式呼叫的是 **`perror`**，`perror` 讀 `errno`、用 `strerror` 那張表查出 `"Permission denied"`，前面加上檔名和 `": "`，寫到 `stderr`。所以答 `perror` 或 `strerror` 都對：前者是程式叫的那個，後者是真正把數字翻成字的那個。
>
> **參考答案**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉、[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉最後一段】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `out.txt` 0 byte、`err.txt` 31 byte（`/etc/passwd: Permission denied` 加換行）、`exit=1`。
> 2. 是 **`perror`** 根據 **`errno`**（`EACCES`，13）查出來的說明字串（查表的是 `strerror`）。
>
> **詳細說明**：`>` 先建好空的 `out.txt`，程式沒寫 `stdout`，所以 0 byte；`err.txt` 的 31 byte 跟 `strace` 第 37 行 `write(2, …, 31)` 一樣。kernel 只回錯誤碼 `EACCES`，glibc 存進 `errno`、讓 `fopen` 回傳 `NULL`；翻成文字是 `perror`／`strerror` 做的，程式不必自己寫。（2026-11-22 批改時在核心關鍵 2 補「查表的是 `strerror`」）

---

## 組語二：[x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html)

### 組語二 2. 變形題：堆疊框的序言、`leave` 與紅區

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（2-3 錯在變形題，照同一題再考）

> 2-1、2-2 下次 12-21，今天不考。

用到的程式：

```c
/* frames.c */
#include <stdio.h>

int small(int a)
{
	int t = a * 2;

	return t + 1;
}

int big(int a)
{
	volatile char buf[200];

	buf[0] = a;
	return buf[0];
}

int caller(int a)
{
	int t = small(a);

	return t + 1;
}

int main(void)
{
	printf("%d\n", caller(1) + big(2));
	return 0;
}
```

編譯：`gcc -O0 -g -fcf-protection=none -fno-stack-protector frames.c -o frames`（後兩個選項拿掉 `endbr64` 和堆疊保護，讓組合語言短一點）

`caller` 的組合語言（`disassemble caller`，本機實測）：

```asm
push   %rbp               # 序言第 1 行
mov    %rsp,%rbp          # 序言第 2 行
sub    $0x18,%rsp
mov    %edi,-0x14(%rbp)   # 參數 a 存進堆疊
mov    -0x14(%rbp),%eax
mov    %eax,%edi          # 準備 small 的參數
call   small
mov    %eax,-0x4(%rbp)    # t = small(a)
mov    -0x4(%rbp),%eax
add    $0x1,%eax          # 回傳 t + 1
leave
ret
```

#### 組語二 2-3. （變形題，[原題](./2026-11-07-函式庫-C資料-組語二.md#組語二-2-3-add3-把區域變數放在-rsp-下面沒有-sub-rspmain-卻要-sub-0x10rsp為什麼)）預測：`-O0` 的 `small`、`big` 兩個函式（都不呼叫別的函式），哪一個的序言後面有 `sub $…,%rsp`？決定它要 `sub`、另一個不用的，是哪一個限制？寫一句。

```
1. big有
2. 是ABI的紅區, rsp底下有128byte可以自由給函式使用,而開始big的buf超過,有200byte, 所以rsp需要往下調整因此sub
```

> **批改**：**對**。`big` 有 `sub`；紅區只有 128 byte，`buf[200]` 放不下，所以 `big` 要把 `%rsp` 往下移，`small` 用紅區就夠。上次錯的這次改對了。
>
> **參考答案**【[第四節〈上圖 `add3` 的變數在 `%rsp` 的「下面」：紅區〉](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html#上圖-add3-的變數在-rsp-的下面紅區)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `big` 有 `sub`，`small` 沒有。
> 2. 限制是紅區只有 128 byte：`%rsp` 下面 128 byte 內葉函式可以直接用，`buf[200]` 放不下。
>
> **詳細說明**：本機 `disassemble`：`small` 是 `push %rbp`、`mov %rsp,%rbp`、`mov %edi,-0x14(%rbp)`；`big` 多了 `sub $0x68,%rsp`。只有葉函式（不呼叫別人）能用紅區：呼叫別的函式時 `call` 會把返回位址推到 `%rsp` 下面，蓋掉那塊。

---

## GNU：[GNU是什麼-Linux核心與GNU工具的分工](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html)

### GNU 1. 變形題：「Linux」指的是什麼

> 盒子 5｜過去的作答：[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)（原題的作答歷程從那裡往前連）

#### GNU 1. （變形題，[原題](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gnu-1-linux這個詞嚴格說指的是什麼那-gccbashglibc-屬於誰為什麼-fsf-主張叫-gnulinux)）(1) 預測：在本機 Ubuntu 24.04 執行 `uname -s` 印出什麼？`ls --version | head -1` 的括號裡是哪個專案？(2) 對或錯：「Alpine Linux 的 `ls` 是 BusyBox、C 函式庫是 musl，沒有 GNU coreutils 也沒有 glibc；它不是 GNU/Linux，所以嚴格說它不能叫 Linux。」錯的話寫一句理由。

```
1. Linux,gnu
2. 他不能叫linux不對, 他的kernel是linux
```

> **批改**：**對**。(1) `uname -s` 印 `Linux` 對；`ls` 的括號是 **`GNU coreutils`**（你寫 `gnu`，抓到是 GNU 的工具；完整的專案名是 coreutils）。(2) 判「錯」、理由「kernel 是 Linux」對：「Linux」嚴格說就是那個核心，跟使用者空間用不用 GNU 無關。盒子 5 又答對，**畢業**。
>
> 本機實測：
>
> ```text
> $ uname -s
> Linux
> $ ls --version | head -1
> ls (GNU coreutils) 9.4
> ```
>
> **參考答案**【[第三節](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html#三gnu-缺的那一塊核心以及gnulinux之爭)〈GNU 缺的那一塊：核心，以及「GNU/Linux」之爭〉、[第四節](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html#四不是-gnu-的-linux你已經遇過了)〈不是 GNU 的 Linux：你已經遇過了〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `uname -s` 印 `Linux`（核心的名字）；`ls` 屬於 **GNU coreutils**。
> 2. 錯：「Linux」嚴格說指的是核心，Alpine 用的是 Linux 核心，所以叫 Linux 完全正確；它不是 **GNU**/Linux，是因為使用者空間換成了 BusyBox 和 musl。
>
> **詳細說明**：`uname -s` 問的是 kernel，所以不管上面跑的是 GNU 還是 BusyBox 都印 `Linux`。FSF 主張叫 GNU/Linux，是因為一般發行版的使用者空間大多是 GNU 的東西（coreutils、bash、glibc、gcc）；Alpine 這種把它們全換掉的，就是「Linux 但不是 GNU」的例子，跟 Android 一樣。

---

## hello：[hello.c怎麼變成能跑的程式-編譯的四個階段](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html)

### hello 4. 變形題：`U` 符號與真正的連結失敗

> 盒子 5｜過去的作答：[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)（原題的作答歷程從那裡往前連）

下面的 `m.c` 呼叫數學函式庫的 `cos`（`x` 來自 `argc`，編譯器沒辦法事先算好）：

```c
/* m.c */
#include <math.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
	double x = argc;

	printf("%f\n", cos(x));
	return 0;
}
```

本機 Ubuntu 24.04、gcc 13.3，先 `gcc -Wall m.c -o m`（沒加 `-lm`），再 `gcc -Wall m.c -o m -lm`。

#### hello 4. （變形題，[原題](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#hello-4-連結完成後-nm-hello-仍然顯示-u-putsglibc_225這是連結失敗嗎為什麼)）預測：(1) 沒加 `-lm` 那次，有沒有產生 `m`？錯誤訊息裡是哪個關鍵詞組（照原文寫）？(2) 加了 `-lm` 編成功之後，`nm m | grep cos` 印出的那一行，符號種類的字母是哪一個？`cos` 後面接的版本是什麼？

```
1. 沒有, cos
2. U
3. GLIBC_2.2.5
```

> **批改（改判，2026-11-22）：對**（原判大致對，使用者第三次爭論後改判）。題目只問「錯誤訊息裡是哪個關鍵詞組」，沒有講明要的是「表示錯誤種類的那個詞組」；`cos` 確實是訊息裡的關鍵字，照題目字面是說得通的答法。核心關鍵要求的點題目沒有明問，就不能扣分（`CLAUDE.md`〈要考理由，題目就要明問〉）。前兩次「不用背整段」「題目沒問原因」的理由不成立，這一次的理由成立。盒子 5 又答對，**畢業**。
>
> 以後出這類題目，要明問「這是哪一種錯誤（寫出訊息裡說明錯誤種類的那幾個字）」。
>
> **批改**（原判）：**大致對**。沒有產生 `m` 對；`nm` 的字母 `U`、版本 `GLIBC_2.2.5` 都對。缺的是錯誤訊息的關鍵詞組：題目要「照原文寫」，答案是 **`undefined reference to `cos'`**（連結器 `ld` 報的），只寫 `cos` 沒寫出是哪一種錯誤。這個詞組就是用來分辨「真正的連結失敗」和「`nm` 看到 `U`」的：前者是 `ld` 找不到定義、不產生執行檔；後者是連結成功、等 `ld.so` 執行時再接。
>
> 本機實測：
>
> ```text
> $ gcc -Wall m.c -o m; echo "exit=$?"
> /usr/bin/ld: /tmp/ccLda4Ij.o: in function `main':
> m.c:(.text+0x2b): undefined reference to `cos'
> collect2: error: ld returned 1 exit status
> exit=1
> $ gcc -Wall m.c -o m -lm && nm m | grep cos
>                  U cos@GLIBC_2.2.5
> ```
>
> **參考答案**【[第五節〈連結：把洞接上，但 `puts` 還是沒接完〉](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html#五連結把洞接上但-puts-還是沒接完)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1.（改判後）沒加 `-lm`：**沒有**產生 `m`；訊息裡的關鍵字（`cos`，或說明錯誤種類的 `undefined reference to`）——以下是原本的寫法：沒加 `-lm`：**沒有**產生 `m`，錯誤是 `undefined reference to `cos'`（`ld` 找不到 `cos` 的定義）。寫中文「連結時找不到 `cos` 的定義」也算對：要答到的是**錯誤的種類**，不是背英文原文（2026-11-22 使用者第二次爭論後補這句；只寫 `cos` 仍然沒答到種類，判定維持）。
> 2. 加了 `-lm`：`nm` 那一行是 `U`。
>
> （2026-11-22 依使用者意見改寫核心關鍵 2：版本 `GLIBC_2.2.5` 移出核心關鍵。理由：版本號是每個函式各自的，從課程內容推不出來——本機 `exp`、`log`、`pow` 是 `GLIBC_2.29`，`cos` 是 `GLIBC_2.2.5`，只能類比 `puts` 用猜的。這一問出題時就不該放。判定不變：仍是大致對，缺的是核心關鍵 1 的 `undefined reference to`。）
>
> **詳細說明**：本機 `nm` 那一行是 `U cos@GLIBC_2.2.5`。`cos` 在 `libm.so.6`，不在 `libc.so.6`，不加 `-lm` 連結器就找不到；加了之後 `cos` 跟 `puts` 一樣，連結時只記下「要 `libm` 的 `cos`、版本 `GLIBC_2.2.5`」，所以 `nm` 照樣顯示 `U`——連結成功的 `U` 不是錯誤，是留給 `ld.so` 執行時接上的洞。`x` 來自 `argc`，所以 gcc 沒辦法在編譯時把 `cos(x)` 算成常數、省掉呼叫。

---

## interp：[ELF的interpreter是什麼-動態載入器與井字號驚嘆號](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html)

### interp 4. 變形題：誰有 `INTERP` 段

> 盒子 5｜過去的作答：[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)（原題的作答歷程從那裡往前連）

```c
/* hi.c */
#include <stdio.h>

int main(void)
{
	puts("hi");
	return 0;
}
```

編譯兩個版本：`gcc hi.c -o hi`（一般的動態連結）、`gcc -static hi.c -o hi_s`（靜態連結）。

#### interp 4. （變形題，[原題](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#interp-4-為什麼靜態連結的程式沒有-interpreter-也能跑ld-linux-x86-64so2-自己又為什麼不需要-interpreter)）(1) 預測三個數字：`readelf -l hi | grep -c INTERP`、`readelf -l hi_s | grep -c INTERP`、`readelf -l /lib64/ld-linux-x86-64.so.2 | grep -c INTERP`。(2) 對或錯：「`./hi_s` 執行時，kernel 還是先把 `ld-linux-x86-64.so.2` 載進來，再由它跳到 `hi_s` 的進入點。」錯的話寫一句正確的過程。

```
1.
readelf -l hi | grep -c INTERP: 1
readelf -l hi_s | grep -c INTERP: 0
readelf -l /lib64/ld-linux-x86-64.so.2 | grep -c INTERP: 0
2.
錯, hi_s是-static編譯,他不需要先載入ld.so,代碼已經在hi_s裏面了
```

> **批改**：**對**。1、0、0 全對；判「錯」、理由「`-static` 不需要先載入 `ld.so`，程式碼已經在 `hi_s` 裡」對。完整的過程是：kernel 看 `hi_s` 沒有 `INTERP` 段，就直接把它映射進記憶體、跳到 **`hi_s` 自己的進入點**，中間沒有 `ld.so`。盒子 5 又答對，**畢業**。
>
> 本機實測：
>
> ```text
> $ readelf -l hi | grep -c INTERP
> 1
> $ readelf -l hi_s | grep -c INTERP
> 0
> $ readelf -l /lib64/ld-linux-x86-64.so.2 | grep -c INTERP
> 0
> ```
>
> **參考答案**【[第一節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#一它寫在執行檔的哪裡)〈它寫在執行檔的哪裡〉、[第二節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#二執行時發生什麼事)〈執行時發生什麼事〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 1、0、0。
> 2. 錯：`hi_s` 沒有 `INTERP` 段，kernel 不載入 `ld.so`，直接跳到 `hi_s` 自己的進入點；用到的 libc 程式碼連結時已經複製進 `hi_s`。
>
> **詳細說明**：`ld.so` 自己也沒有 `INTERP`——它就是那個要被載入的直譯器，不能再要求別人先載入它；所以它可以直接執行（`/lib64/ld-linux-x86-64.so.2 ./hi`）。
