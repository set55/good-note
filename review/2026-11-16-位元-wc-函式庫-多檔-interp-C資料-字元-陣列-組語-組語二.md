# 2026-11-16 複習：位元、wc、函式庫、多檔、interp、C資料、字元、陣列、組語、組語二

> 依[複習排程](../learning/複習排程.md)出 2026-11-16 到期的全部題目（每天出完所有到期題），共 **18 題、29 個作答框**，沒有過期的。2026-11-15 應使用者要求提前建立。
> 盒子 1：位元 1-1、1-3、4-1、4-2、5-2、5-3、6-1（11-15 不是「對」，已自我練習過關）；盒子 2：wc 6-4、函式庫 10-1（11-13 作答）；盒子 3：函式庫 7-3、7-4、多檔 1-3（11-09 作答）；盒子 4：interp 2、3，C資料 3、8、11，字元 3，陣列 3，組語 1、10，組語二 5（11-02 作答）。
> 陣列 3、組語 1、組語 10、組語二 5 是 11-09 以前的整題列，這次小題全考，批改後拆成小題各一列、各自升降。
> **排序**：盒子小的排前面——位元是昨天剛錯、剛練過的，排最前面。
> **題目更新**：位元 1-1 照 11-15 改寫後的新題（明問「把 `c` 換成任何 `unsigned char` 的值，為什麼也都不會成立」）。函式庫 7-3 只考 7-3、7-4，題目補上【前提】（7-1 的 `app` 連結成功）。
> 題目照原題複製，用到的程式碼都附在題目裡，「過去的作答」連到之前的作答（含批改與參考答案）。
>
> **怎麼寫**：闔上筆記，每題寫 1～2 句關鍵句就好。可以分幾次寫，寫完一部分就可以先說「幫我批改」。複習不重答，批改會直接附參考答案。
> 已拆小題的題目，每個小題一個作答框，每個小題各自排程。

## 批改結果（2026-11-16）

> 29 個小題全部批改完：對 27（位元 4-2、C資料 3 對話補答）、大致對 1（陣列 3-3）、不完整 1（字元 3；11-16 拆成 3-1 錯、3-2 與 3-3 對）。
> 11-15 不對的位元 1-1、1-3、4-1、5-2、5-3、6-1 這次全部答對。字元 3 是第四次把 `sizeof('A')` 寫成 1。
> 陣列 3、組語 1、組語 10、組語二 5 原本是整題列，批改後拆成小題各一列，各自升降。不對的（字元 3、陣列 3-3）要在自我練習框練到過關。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| 位元 1-1 | 對 | 1 → 2 | 2026-11-19 | 提升是 `~` 觸發的、32 位翻成 `0xffffff0f`、任何值高 24 位都翻成 1（11-15 的錯改對）。小修：結尾筆誤寫成 `0x000000f0` | — |
| 位元 1-3 | 對 | 1 → 2 | 2026-11-19 | 截 `~c` 的結果（11-15 轉錯邊改對） | — |
| 位元 4-1 | 對 | 1 → 2 | 2026-11-19 | UB；CPU 執行時 vs 編譯器常數摺疊。小修：只取位移量最低 5 位、編譯器算出 0 | — |
| 位元 4-2 | 對（對話補答） | 1 → 2 | 2026-11-19 | UBSan 對；漏寫的「編譯時不知道 `n`」對話補答正確 | — |
| 位元 5-2 | 對 | 1 → 2 | 2026-11-19 | 無限循環、23 位、**捨入**（11-15 寫截斷改對）。小修：循環節 `0011`、往上捨入是因為丟掉的位超過一半 | — |
| 位元 5-3 | 對 | 1 → 2 | 2026-11-19 | 浮點暫存器進 kernel 不存、kernel 一用就蓋掉 | — |
| 位元 6-1 | 對 | 1 → 2 | 2026-11-19 | `0120000`、符號連結、只留類型 4 位再比（11-15 的「前三 byte」改對） | — |
| wc 6-4 | 對 | 2 → 3 | 2026-11-23 | `exit_group` 不返回；第 41 行是 `strace` 印的 | — |
| 函式庫 10-1 | 對 | 2 → 3 | 2026-11-23 | 不一樣、ASLR 基底不同、`ld.so` 第一次呼叫時填、基底 ＋ `0x1119` | — |
| 函式庫 7-3 | 對 | 3 → 4 | 2026-11-30 | 3；執行檔的 `verbose` 優先。小修：講出找符號的順序 | — |
| 函式庫 7-4 | 對 | 3 → 4 | 2026-11-30 | 0；`static` 不經 GOT | — |
| 多檔 1-3 | 對 | 3 → 4 | 2026-11-30 | `cltq` 用 `%eax` 重寫 `%rax`、高 32 位在這一條被蓋掉（11-02、11-09 漏的這次到了）。小修：是符號擴展，不是「補 0」 | — |
| interp 2 | 對 | 4 → 5 | 2026-12-16 | `ld` 連結時、`ld.so` 執行時各做的事都到。小修：`INTERP` 也是 `ld` 寫的 | — |
| interp 3 | 對 | 4 → 5 | 2026-12-16 | 相同、不同、交的是路徑；自己跑了實驗對照 | — |
| C資料 3 | 對（對話補答） | 4 → 5 | 2026-12-16 | 無號為主、`-Wsign-compare` 對；漏寫的「`-1` 變成 2³² − 1 > 5」對話補答正確 | — |
| C資料 8 | 對 | 4 → 5 | 2026-12-16 | 2³² − 1、補 1 由來源型別、255 | — |
| C資料 11 | 對 | 4 → 5 | 2026-12-16 | 三點都到。小修：型別看標準不看範圍 | — |
| 字元 3-1（`'A'`） | 錯 | 4 → 1 | 2026-11-17 | `sizeof('A')` 寫成 1，應是 4（C 的字元常數是 `int`）；跟 10-04、10-07、10-22 錯在同一處（第四次）。（11-16 拆小題：原本整題判不完整） | ✅ 過關（11-16） |
| 字元 3-2（`"A"`） | 對 | 4 → 5 | 2026-12-16 | `'A'` ＋ `'\0'` ＝ 2（11-16 拆小題） | — |
| 字元 3-3（`"字"`） | 對 | 4 → 5 | 2026-12-16 | UTF-8 3 byte ＋ `'\0'` ＝ 4（11-16 拆小題） | — |
| 陣列 3-1 | 對 | 4 → 5 | 2026-12-16 | 堆疊、`.rodata` | — |
| 陣列 3-2 | 對 | 4 → 5 | 2026-12-16 | 堆疊可寫、`.rodata` 不可寫。小修：有對映但 `r--p` | — |
| 陣列 3-3 | 大致對 | 4 → 4 | 2026-11-30 | 找位址、查落在哪一段對；用 `info files` 看不到權限、也找不到堆疊，應用 `info proc mappings` 看 `r--p` | ✅ 過關（11-16） |
| 組語 1-1 | 對 | 4 → 5 | 2026-12-16 | 讀記憶體 vs 只放位址 | — |
| 組語 1-2 | 對 | 4 → 5 | 2026-12-16 | `*(a+i)`、`a+i`。小修：寫明 `rdi` 是 `int *` | — |
| 組語 1-3 | 對 | 4 → 5 | 2026-12-16 | `x + 2x`。小修：`lea` 不碰記憶體（11-02 同一個小修） | — |
| 組語 10-1 | 對 | 4 → 5 | 2026-12-16 | 數字本身 vs 當位址去讀 | — |
| 組語 10-2 | 對 | 4 → 5 | 2026-12-16 | `x`、`*p` | — |
| 組語 10-3 | 對 | 4 → 5 | 2026-12-16 | 有括號的會當，位址沒有對映 | — |
| 組語二 5-1 | 對 | 4 → 5 | 2026-12-16 | 參數還沒存進堆疊、看 `%rdi`、`%rsi`、`%rdx` | — |
| 組語二 5-2 | 對 | 4 → 5 | 2026-12-16 | `%rsp` 指的返回位址 | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 位元 1-1、1-3、4-1、4-2、5-2、5-3、6-1 | 1 | 2026-11-16 |
| 2 | wc 6-4、函式庫 10-1 | 2 | 2026-11-16 |
| 3 | 函式庫 7-3、7-4，多檔 1-3 | 3 | 2026-11-16 |
| 4 | interp 2、3，C資料 3、8、11，字元 3，陣列 3（3 小題），組語 1（3 小題）、10（3 小題），組語二 5（2 小題） | 4 | 2026-11-16 |

---

### 位元 1. `~` 一個 `unsigned char`

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[1-1 quiz.md](../small-project/s1-09-bitops/quiz.md#1-1-為什麼-if-永遠不成立)、[1-2 quiz.md](../small-project/s1-09-bitops/quiz.md#1-2-gcc-的警告-comparison-of-promoted-bitwise-complement-of-an-unsigned-value-with-constant-裡的-promoted-指的是什麼)、[1-3 quiz.md](../small-project/s1-09-bitops/quiz.md#1-3-要怎麼改才對)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 1-2 下次 11-18，今天不考。

下面的程式想檢查「`c` 的每一位翻過來是不是 `0x0F`」。

```c
#include <stdio.h>

int main(void)
{
	unsigned char c = 0xF0;

	if (~c == 0x0F)
		printf("相等\n");
	else
		printf("不相等\n");
	return 0;
}
```

編譯：`gcc -Wall -Wextra q1.c -o q1`

#### 位元 1-1. 為什麼 `if` 永遠不成立？把 `c` 換成任何一個 `unsigned char` 的值，為什麼也都不會成立？

> 題目：為什麼 `if` 永遠不成立？把 `c` 換成任何一個 `unsigned char` 的值，為什麼也都不會成立？

```
~c= 0xffffff0f ~= 0x0000000f

換成其他也不會成立,因爲unsigned char 碰上 運算子會變成int, 而因爲unsigned char只有1byte 因此上位byte自動補0 而經過
~ 一定會被換成0xffffff 所以與0x000000f0 一定不同
```

> **批改**：**對**。三個核心關鍵都到：`c` 碰到 `~` 先提升成 `int`（高 24 位補 0）；`~` 翻 32 位得 `0xffffff0f`；換成任何 `unsigned char`，高 24 位都是 0、翻過來都是 1，所以永遠不等於 `0x0F`。11-15 錯的「為什麼變 `int`」這次改對了（是 `~` 這個運算子觸發提升，不是跟 `0x0F` 比較）。小修：最後一句「與 `0x000000f0` 一定不同」是筆誤，要比的是 `0x0000000f`；也可以直接說「結果一定是負數」。
>
> **參考答案**【[第六節〈實驗：`sizeof`、`~`、`<<`、加法〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗sizeof加法)】
>
> 核心關鍵：
>
> 1. `c` 參加 `~` 運算前先**整數提升**成 `int`：`0x000000F0`。
> 2. `~` 翻的是 32 位，得到 `0xFFFFFF0F`（−241），不等於 `0x0F`。
> 3. 不管 `c` 是多少，提升後高 24 位都是 0、翻過來都是 1，結果一定是負數，所以**永遠不成立**。
>
> 詳細說明：本機 `promote.c` 實測：`~c = -241 (0xffffff0f)`、`~c == 0x0F → 0`。比較前沒有「截回 8 位」這一步，截斷只發生在存回小型別或轉型時。

#### 位元 1-3. 要怎麼改才對？

> 題目：要怎麼改才對？

```
(unsigned char)~c, 強制取最低的那個byte
```

> **批改**：**對**。截的是 `~c` 的結果，對了（11-15 轉錯邊的這次改對）。小修：寫完整的比較式 `(unsigned char)~c == 0x0F`；「取最低的那個 byte」的說法對。
>
> **參考答案**【[第六節〈實驗：`sizeof`、`~`、`<<`、加法〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗sizeof加法)】
>
> 核心關鍵：
>
> 1. 把結果截回 8 位再比：`(unsigned char)~c == 0x0F`。
>
> 詳細說明：也可以寫 `(~c & 0xFF) == 0x0F`。轉型 `0x0F` 沒用：比較的兩邊都會先整數提升成 `int`，問題在左邊多出來的 24 個 1。

---

### 位元 4. `1 << 32`

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[4-1 quiz.md](../small-project/s1-09-bitops/quiz.md#4-1-為什麼兩個結果不一樣)、[4-2 quiz.md](../small-project/s1-09-bitops/quiz.md#4-2-為什麼編譯器對-ushl1-n-沒有警告要怎麼在測試時抓到它)、[4-3 quiz.md](../small-project/s1-09-bitops/quiz.md#4-3-寫位元運算為什麼建議用無號型別例如-kernel-的-bitnr-用-ul1)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 4-3 下次 11-18，今天不考。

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

#### 位元 4-1. 為什麼兩個結果不一樣？

> 題目：為什麼兩個結果不一樣？

```
位移量超過類型的大小是未定義的行爲,實作因對象而會有差
ushl 是CPU在實作,cpu只能位移31位,超過31爲會迴歸, 32位就是0, 所以ushl 的 n = 32 1<<n == 1<<0
但是1 << 32 這是常數摺疊, gcc在編譯階段就直接做出來了
```

> **批改**：**對**。兩個核心關鍵都到：位移量 ≥ 寬度是 UB；`ushl` 是 CPU 執行時算、`1 << 32` 是編譯器在編譯時算（常數摺疊），所以結果不同。小修兩點：(1)「超過 31 會迴歸」講精確一點——x86 的 32 位元位移指令**只取位移量的最低 5 位**（`n & 31`），32 的最低 5 位是 0，所以等於沒移；(2) 把編譯器算出的值寫出來：**0**。
>
> **參考答案**【[第五節〈實驗：位移量放在變數裡，編譯器沒辦法事先警告〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗位移量放在變數裡編譯器沒辦法事先警告)】
>
> 核心關鍵：
>
> 1. 位移量 ≥ 型別寬度（32）是**未定義行為**，標準沒規定答案。
> 2. `ushl(1, n)` 在執行時由 CPU 算：x86 的 32 位元位移只看位移量的最低 5 位，32 的最低 5 位是 0，等於沒移 → `0x1`；常數 `1 << 32` 是編譯器在編譯時算的，算出 0。
>
> 詳細說明：同一個運算式，在哪裡算、結果就不一樣——這就是 UB。`ushl` 編出來是 `sall %cl, %eax`。

#### 位元 4-2. 為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

> 題目：為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

```
編譯時加入-fsanitize=undefined 可以抓到未定義的行爲
```

> **批改**：**對（對話補答）**。後半（`-fsanitize=undefined`）作答時就對；前半漏寫，11-16 對話補答「執行以前 `n` 不確定，無法確定位移量有沒有超過 31」，正確，照規則判對。小修：這也是為什麼常數 `1 << 32` 有警告（`-Wshift-count-overflow`）、變數沒有——警告只能在編譯時已知值時發出。
>
> **參考答案**【[第五節〈實驗：位移量放在變數裡，編譯器沒辦法事先警告〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗位移量放在變數裡編譯器沒辦法事先警告)】
>
> 核心關鍵：
>
> 1. 位移量放在變數裡，編譯時不知道它的值，所以沒辦法警告（常數才有 `-Wshift-count-overflow`）。
> 2. 測試時加 **`-fsanitize=undefined`**（UBSan），執行到時會報 `shift exponent 32 is too large for 32-bit type`。
>
> 詳細說明：UBSan 的錯誤印在 `stderr`、程式照樣跑完；同一個原始碼位置只報一次。位移量來自外部輸入時，也要先檢查 `n < 寬度`。

---

### 位元 5. 浮點數

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[5-1 quiz.md](../small-project/s1-09-bitops/quiz.md#5-1-為什麼-16777217-存不進去)、[5-2 quiz.md](../small-project/s1-09-bitops/quiz.md#5-2-01f-為什麼不是-01)、[5-3 quiz.md](../small-project/s1-09-bitops/quiz.md#5-3-kernel-為什麼在-x86-上用--mno-sse--mno-80387-這類選項編譯不讓-gcc-產生浮點指令)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 5-1 下次 11-18，今天不考。

`float` 存 16777216.0f 和 16777217.0f 會得到同樣的 32 個位元（`0x4b800000`）；`0.1f` 印 20 位小數是 `0.10000000149011611938`。

#### 位元 5-2. `0.1f` 為什麼不是 0.1？

> 題目：`0.1f` 為什麼不是 0.1？

```
0.1 轉換成二進制是 0.0001100011 無限循環
float的有效位數只能放23位元, 因此必須往23位舍入
因此會大於0.1
```

> **批改**：**對**。無限循環、有效數字 23 位存不下、要**捨入**（11-15 寫成截斷的這次改對），都到了。小修兩點：(1) 0.1 的二進位是 `0.0001100110011…`（`0011` 一直循環），你寫的 `0.0001100011` 少了一段；(2)「因此會大於 0.1」的「因此」不成立——捨入可以往上也可以往下，這裡往上是因為被丟掉的位是 `1100…`、超過一半，才進位成 `0x3dcccccd`。
>
> **參考答案**【[第七節〈實驗：把 `float` 拆成三段〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#實驗把-float-拆成三段)】
>
> 核心關鍵：
>
> 1. 0.1 的二進位是**無限循環**小數（`0.000110011…`，`0011` 一直循環）。
> 2. 有效數字只有 23 位，存不下無限循環，只能**捨入**，存進去的是最接近的值（`0x3dcccccd`），比 0.1 大一點點。
>
> 詳細說明：所以 `0.1 + 0.2 == 0.3` 是假，比較浮點數要看差的絕對值是否小於容許誤差。`double` 的 0.1 也不精確，只是誤差在小數第 18 位。

#### 位元 5-3. kernel 為什麼在 x86 上用 `-mno-sse -mno-80387` 這類選項編譯，不讓 gcc 產生浮點指令？

> 題目：kernel 為什麼在 x86 上用 `-mno-sse -mno-80387` 這類選項編譯，不讓 gcc 產生浮點指令？

```
因爲如果用浮點數的暫存器,kernel在使用前需要儲存userspace使用的值,以便用完以後把暫存器恢復成userspace使用的
,整數就是這樣做的,但浮點數大整數太多,所以最後kernel爲了快就不儲存浮點數了,代價就是他自己也不能用
```

> **批改**：**對**。兩個核心關鍵都到：浮點暫存器是使用者行程的狀態，kernel 為了快進來時不存；所以 kernel 自己一用就會蓋掉使用者的值（你寫的「要用就得先存、用完恢復」＋「代價是自己也不能用」）。也用上了整數暫存器的對照（進 kernel 會存進 `pt_regs`）。小修：「浮點數大整數太多」應是「浮點／向量暫存器又多又大」；可以補真的要用時包在 `kernel_fpu_begin()`／`kernel_fpu_end()` 之間。
>
> **參考答案**【[第七節〈kernel 為什麼不用浮點數〉](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#kernel-為什麼不用浮點數)】
>
> 核心關鍵：
>
> 1. 浮點／向量暫存器屬於**使用者行程**的狀態；行程進入 kernel 時，kernel 為了快不會把這一大組暫存器存起來。
> 2. kernel 自己一用就會蓋掉使用者行程的浮點值，所以叫 gcc 完全不要產生浮點指令。
>
> 詳細說明：真的要用時包在 `kernel_fpu_begin()`／`kernel_fpu_end()` 之間（會先存使用者的浮點狀態，期間關搶占，不能用太久）；需要小數時改用定點數。對照：整數暫存器一進 kernel 就存進 `pt_regs`，所以 kernel 可以放心用（[第十節第 11 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#11-整數和浮點暫存器都是兩邊共用的硬體差別在進-kernel-時存不存)）。

---

### 位元 6. 情境：`st_mode` 的類型欄位與權限位元（11-11 課後討論第 2 章追加）

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[6-1 quiz.md](../small-project/s1-09-bitops/quiz.md#6-1-m--s_ifmt-是多少用八進位寫這是哪一種檔案為什麼要先--s_ifmt-再看)、[6-2 quiz.md](../small-project/s1-09-bitops/quiz.md#6-2-同學判斷是不是一般檔案寫成-if-m--s_ifreg這個-m-會不會成立為什麼這樣寫是錯的s_isreg-的寫法是對的從s_ifmt-是遮罩s_ifreg-是類型欄位的一個值說明)、[6-3 quiz.md](../small-project/s1-09-bitops/quiz.md#6-3-m--s_irwxum--s_irusr-各是多少為什麼判斷擁有者能不能讀可以直接看-m--s_irusr-是不是-0判斷類型卻不行)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 6-2 下次 11-18、6-3 下次 11-18，今天不考。

（2026-11-11 課後討論第 2 章延伸）情境題：用 `lstat` 讀到某個檔案的 `st_mode`，存在 `unsigned int m` 裡，`m` 是 `0120777`。用到的定義如下（[第十節第 2 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)）：

```c
/* 本機 /usr/include/linux/stat.h 的定義（節錄） */
#define S_IFMT  00170000
#define S_IFLNK	 0120000
#define S_IFREG  0100000
#define S_ISREG(m)	(((m) & S_IFMT) == S_IFREG)
#define S_IRWXU 00700
#define S_IRUSR 00400
```

#### 位元 6-1. `m & S_IFMT` 是多少（用八進位寫）？這是哪一種檔案？為什麼要先 `& S_IFMT` 再看？

> 題目：`m & S_IFMT` 是多少（用八進位寫）？這是哪一種檔案？為什麼要先 `& S_IFMT` 再看？

```
0120000
這是符號鏈接
因爲因爲S_IFMT會留下13~16位,其他都歸0 我們就可以看出來他是那個檔案了
```

> **批改**：**對**。`0120000`、符號連結；先 `& S_IFMT` 是為了只留類型那 4 位、其他（權限、特殊位元）歸 0 再比對——11-15 寫成「前三 byte」的這次改對了。小修：你數的「13～16 位」是從 1 數起；筆記與 kernel 習慣從 0 數，叫**位元 15～12**，寫的時候講明是哪一種數法。
>
> **參考答案**【[第十節第 2 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)】
>
> 核心關鍵：
>
> 1. `m & S_IFMT` ＝ `0120000`，等於 `S_IFLNK`，是**符號連結**。
> 2. `S_IFMT` 是類型那 4 位（位元 15～12）的遮罩；先 `&` 才能把權限、特殊位元清掉，只留下類型欄位來比對。
>
> 詳細說明：`0120777` 的低 9 位 `777` 是權限、類型欄位是 `1010`₂。本機 `lstat` 一個符號連結實測 `mode=0120777`、`m&S_IFMT=0120000`。

---

### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 2｜過去的作答（第一次作答與之前的複習，含批改與參考答案）：[quiz.md 第 6 題](../small-project/s1-08-wc-cat/quiz.md)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md)、[11-13 複習](./2026-11-13-C資料-組語-wc-函式庫-hello-gcc-GNU-interp-ELF-字元-陣列.md)（6-4）、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 6-1 下次 11-22、6-2 下次 11-21、6-3 下次 11-22，今天不考。


用第 3 題的 `countch.c` 跑 `strace -o tr.txt ./countch fruit.txt n`（`fruit.txt` 用 `printf 'banana\nbandana\n' > fruit.txt` 建、`gcc -Wall countch.c -o countch` 編），`cat -n tr.txt` 裡有下面幾行（行號是 `cat -n` 加的）：

```text
     4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
    33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
    35	read(3, "banana\nbandana\n", 4096)      = 15
    36	read(3, "", 4096)                       = 0
    40	exit_group(0)                           = ?
    41	+++ exited with 0 +++
```

`countch.c` 完整原始碼（編譯：`gcc -Wall countch.c -o countch`）：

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

#### wc 6-4. 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

> 題目：第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

```
40:這是因爲行程結束的系統呼叫,行程既然都結束了,自然不會有kernel的回傳,因此打印?
41: 不是,這只是strace打印出來的
```

> **批改**：**對**。`exit_group` 讓行程結束、不會返回，所以沒有回傳值；第 41 行不是系統呼叫，是 `strace` 自己印的。小修：第 41 行講完整——`strace` 報告「行程結束了、結束狀態是 0」。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、`exit_group` 那一列】
>
> 核心關鍵：
>
> 1. `exit_group` **不會返回**（行程直接結束），所以沒有回傳值，`strace` 印 `?`。
> 2. 第 41 行**不是**系統呼叫，是 **`strace` 自己**報告行程結束、結束狀態 0。

---

### 函式庫 10. 共用的 `.so`：格子裡的位址與實體頁（10-26 追問新增）

> 盒子 2｜過去的作答：[s1-07 quiz.md 第 10 題](../small-project/s1-07-libraries/quiz.md#10-共用的-so格子裡的位址與實體頁10-26-追問新增)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-13 複習](./2026-11-13-C資料-組語-wc-函式庫-hello-gcc-GNU-interp-ELF-字元-陣列.md)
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


#### 函式庫 10-1. 兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？

> 題目：兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？

```
不一樣, m 跟 n兩個行程在各自的ld.so載入.so到記憶體位址就不同了,因爲虛擬記憶體的aslr位址每次都不同

是ld.so, 在第一此call area的時候ld.so找到各自area的位址後,寫入到.got.plt

base + 0x1119
```

> **批改**：**對**。四點都到：不一樣；兩個行程的 `libshape.so` 載入位址不同（ASLR）；是 `ld.so` 在第一次呼叫 `area` 時找到位址、寫回 `.got.plt`；用基底 ＋ `0x1119` 算。小修：把「那格裝的是**這個行程裡的虛擬位址**」明講出來，「兩樣東西」寫完整：`libshape.so` 在這個行程的載入基底，和重定位那行的 `0x1119`。
>
> 本機實測（2026-11-16，確認 `libshape.so` 真的是延遲綁定）：`readelf -d libshape.so` 沒有 `BIND_NOW`（`m` 有，但那只管 `m` 自己的格子）；gdb 停在 `m` 的 `main`、還沒呼叫 `calc` 時，那格是 `0x7ffff7fb7030`（基底 `0x7ffff7fb6000` ＋ `0x1030`，回 PLT 去找 `ld.so` 的位址），`calc` 跑完之後變成 `0x7ffff7fb7119`（`area`）。
>
> **參考答案**【[第九節第 7 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#7-函式那邊plt-跳板共用gotplt-每個行程各一份)〈函式那邊：PLT 跳板共用、`.got.plt` 每個行程各一份〉、[第九節第 8 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#8-ldso-填進格子的是什麼這個行程裡的虛擬位址)〈`ld.so` 填進格子的是什麼：這個行程裡的虛擬位址〉】
>
> 核心關鍵：
> 1. 不一樣。
> 2. 那格裝的是**這個行程裡的虛擬位址**：`libshape.so` 在這個行程的載入基底 ＋ `area` 在檔案裡的位置 `0x1119`（`R_X86_64_JUMP_SLOT` 那行）。
> 3. 兩個行程的載入基底不同（ASLR），所以數字不同。
> 4. 是 **`ld.so`** 在這個行程**第一次呼叫 `area` 時**（延遲綁定）算出來、寫進那格的；連結時的 `ld` 還不知道基底，填不出這個數字。

---

### 函式庫 7. 兩份同名全域變數：接 `.so` 為什麼不算重複定義（10-25 追問新增）

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 7 題](../small-project/s1-07-libraries/quiz.md#7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)（10-29 第一次作答）、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)、[11-06 複習](./2026-11-06-函式庫-GNU-C資料-組語-字元-hello.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)、[11-09 複習](./2026-11-09-函式庫-多檔-組語.md)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md)（7-1、7-2）

> 7-1 下次 11-19、7-2 下次 11-19，今天不考。

`libconf.so` 和主程式 `app.c` 都定義了 `verbose`。(1) `gcc -Wall app.c -L. -lconf -Wl,-rpath,'$ORIGIN' -o app` 會不會出現 `multiple definition`？為什麼？改成 `gcc -Wall app.c conf.pic.o -o app2` 呢？差別在 `ld` 怎麼處理 `.so` 和 `.o`。(2) 能連結成功的那一個，`./app` 會印出 `get_verbose() = ` 多少？用執行時 `ld.so` 怎麼找符號解釋。(3) 把 `conf.c` 第一行改成 `static int verbose = 0;`，重做 `libconf.so`，不重新連結就執行 `./app`，印出多少？為什麼跟 (2) 不同？

```c
/* conf.c */
int verbose = 0;

int get_verbose(void)
{
    return verbose;
}
```
```c
/* app.c */
#include <stdio.h>

int verbose = 3;
int get_verbose(void);

int main(void)
{
    printf("get_verbose() = %d\n", get_verbose());
    return 0;
}
```
做函式庫：`gcc -Wall -fPIC -c conf.c -o conf.pic.o && gcc -shared conf.pic.o -o libconf.so`（檔案：[`conf.c`](../small-project/s1-07-libraries/examples/pic/conf.c)、[`app.c`](../small-project/s1-07-libraries/examples/pic/app.c)）

#### 函式庫 7-3. 能連結成功的那一個，`./app` 會印出 `get_verbose() = ` 多少？用執行時 `ld.so` 怎麼找符號解釋。

> 題目：能連結成功的那一個，`./app` 會印出 `get_verbose() = ` 多少？用執行時 `ld.so` 怎麼找符號解釋。【前提：7-1 的 `app`（`-lconf` 接 `libconf.so`）連結成功】

```
3

ld.so 看到main與.so都有定義verbose會優先選擇main的, 然後.so 的.got verbose那格就會被寫入main verbose的位址
```

> **批改**：**對**。印 3；`ld.so` 找 `verbose` 時執行檔優先，`libconf.so` 的 GOT 那格填的是執行檔那份的位址。小修：把找符號的**順序**講出來——先找執行檔、再照 `NEEDED` 的順序找各個 `.so`，第一個找到的贏（符號插入）；不是「兩邊都有時特別偏好 `main`」。
>
> **參考答案**【[第四節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#為什麼不能直接用固定距離counter-最後不一定是這一份)〈為什麼不能直接用固定距離：`counter` 最後不一定是這一份〉、[第九節第 2 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#2-兩份-counter接-so-為什麼不算重複定義)〈兩份 `counter`：接 `.so` 為什麼不算重複定義〉】
>
> 核心關鍵：
>
> 1. 印 `get_verbose() = 3`。
> 2. `ld.so` 找符號**先找執行檔、再依 `NEEDED` 順序找各個 `.so`**，第一個找到的贏（符號插入）；所以 `libconf.so` 的 GOT 裡 `verbose` 那格填的是執行檔那份的位址，`get_verbose` 經過 GOT 讀到 3。
>
> 詳細說明：`LD_DEBUG=bindings ./app` 會看到 `binding file …/libconf.so to ./app: normal symbol 'verbose'`。`libconf.so` 自己那份（初值 0）一直在記憶體裡，只是沒人用。

#### 函式庫 7-4. 把 `conf.c` 第一行改成 `static int verbose = 0;`，重做 `libconf.so`，不重新連結就執行 `./app`，印出多少？為什麼跟 7-3 不同？

```
那就是0
因爲靜態變數, .so的verbose只有 .so的函式能用
而.so在編好的時候 get_verbose就會直接使用 static的 verbose, 不通過.got
```

> **批改**：**對**。印 0；`static` 讓 `verbose` 只有 `.so` 自己看得到，編 `.so` 時 `get_verbose` 就直接讀自己那份、不經過 GOT。小修：「直接使用」講成機制——用 `%rip` 加固定距離讀；可以補一句 `static` 讓符號變 `LOCAL`，`ld.so` 根本不會拿它去跟執行檔的 `verbose` 配對。
>
> **參考答案**【[第四節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#為什麼不能直接用固定距離counter-最後不一定是這一份)〈為什麼不能直接用固定距離：`counter` 最後不一定是這一份〉】
>
> 核心關鍵：
>
> 1. 印 `get_verbose() = 0`。
> 2. `static` 讓 `verbose` 變成 `LOCAL`，別人不可能插入：編譯器直接用 `%rip` 加固定距離讀 `.so` 自己那份，不經過 GOT，`ld.so` 也不會把它接到執行檔的 `verbose`。
>
> 詳細說明：執行檔不用重新連結也會變：`get_verbose` 的程式碼在 `.so` 裡，換掉 `.so` 就換了讀法。

---

### 多檔 1. 忘了宣告：`square(100000)` 印出 1410065408

> 盒子 3｜過去的作答：[s1-06 quiz.md 第 1 題](../small-project/s1-06-multi-file/quiz.md#1-忘了宣告square100000-印出-1410065408)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#多檔-1-忘了宣告square100000-印出-1410065408)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#多檔-1-忘了宣告square100000-印出-1410065408)、[11-09 複習](./2026-11-09-函式庫-多檔-組語.md)

> 1-1 下次 11-23、1-2 下次 11-23，今天不考。

`main.c` 沒有 `square` 的宣告，`gcc -c main.c` 只有一個警告，連結也成功，但 `square(100000)` 印出 1410065408 而不是 10000000000。為什麼編譯器會產生錯的程式？為什麼連結器沒有發現兩邊型別不一樣？`main.o` 裡的 `cltq` 在這個錯誤裡扮演什麼角色？

```c
/* mathx.c */
long square(long x)
{
    return x * x;
}
```
```c
/* main.c */
#include <stdio.h>

int main(void)
{
    long r = square(100000);
    printf("%ld\n", r);
    return 0;
}
```
```asm
# objdump -dr --no-show-raw-insn main.o（main 的一部分）
  c:	mov    $0x186a0,%edi         # 第 1 個參數 = 100000
 11:	mov    $0x0,%eax
 16:	call   1b <main+0x1b>        # 呼叫 square（位址連結時才填）
			17: R_X86_64_PLT32	square-0x4
 1b:	cltq                         # 把 %eax 符號擴展成 %rax（= movslq %eax,%rax）
 1d:	mov    %rax,-0x8(%rbp)       # 存進 r
```
編譯與執行：`gcc -c main.c && gcc -c mathx.c && gcc -o calc main.o mathx.o && ./calc`

#### 多檔 1-3. `main.o` 裡的 `cltq` 在這個錯誤裡扮演什麼角色？

```
因爲main.c 沒有spuare的宣告,所以main預設square的回傳值是int
所以雖然square 真的把答案算出來了,也放到rax了(0x2540BE400)
但是main 會認爲只有用eax(0x540BE400), 所以用cltq, 把eax擴展稱rax 自動補0, 把原本正確的上面32位元改掉
雖然錯誤的原因不是cltq, 但造成錯誤的結果
```

> **批改**：**對**。兩個核心關鍵都到：`call` 回來時 `%rax` 裡是正確的 `0x2540BE400`；`main` 以為回傳 `int`，用 `cltq` 拿 `%eax` 重寫整個 `%rax`，高 32 位元的正確結果就在這一條被蓋掉；它是結果、不是根因。11-02、11-09 漏掉的「截斷就發生在 `cltq`」這次講到了，也沒再扯到 `printf`。小修：「自動補 0」不精確——`cltq` 是**符號擴展**，照第 31 位補；這題 `0x540BE400` 的第 31 位是 0 才補 0（換成 `square(50000)` 就補 1、印出負數）。另外可以講出它為什麼存在：要把 `int` 存進 `long r`。
>
> **參考答案**【[第二節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#實驗忘了宣告square100000-印出-1410065408)〈實驗：忘了宣告〉】
>
> 核心關鍵：
>
> 1. `cltq` 把回傳的 `%eax` 擴展成 `%rax` 存進 `long r`：只保留低 32 位元。
> 2. 所以 `square` 留在 `%rax` 高 32 位元的正確結果（`0x2`）被蓋掉，截斷就發生在這一條；它是「猜成 `int`」的結果，不是根因。
>
> 詳細說明：`cltq` 是**符號擴展**（＝ `movslq %eax,%rax`），高 32 位元照第 31 位元補。如果 `main` 有正確的宣告（回傳 `long`），就不會有 `cltq`，直接 `mov %rax,-0x8(%rbp)`。

---

### interp 2. `ld` 和 `ld.so`（`ld-linux-x86-64.so.2`）各在什麼時間點、做什麼事？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 2 題](../small-project/s1-01-hello-compile/quiz.md#2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md#interp-2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#interp-2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#interp-2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
ld 在連接的時候 組合.o成爲執行檔, 根據section的權限組合載入段segment, 然後做符號連結,符號重定位,並且加入需求單NEEDED
ld.so在執行的時候,核心看到program header的直譯器路徑把ld.so映射到記憶體,然後ld.so開始動態載入 NEEDED的庫到記憶體,
把該重定位的符號重定位, 寫到.got, 最後跳進start
```

> **批改**：**對**。四點都到：`ld` 在連結時合併 `.o`、打包載入段、重定位、寫 `NEEDED`；`ld.so` 在執行時由核心照程式標頭的直譯器路徑啟動，載入 `NEEDED` 的函式庫、把位址填進 `.got`，最後跳進 `_start`。小修兩點：(1) 直譯器路徑（`INTERP`）也是 `ld` 寫進去的，可以列在 `ld` 那邊；(2)「符號連結」容易跟檔案系統的符號連結（symlink）混淆，`ld` 做的叫**符號解析**（把每個名字配到定義）。
>
> **參考答案**【[第二節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#二執行時發生什麼事)〈「跳進程式」是什麼意思：進入點（entry point）〉、[第 1 課第五節](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html#五連結把洞接上但-puts-還是沒接完)】
>
> 核心關鍵：
>
> 1. `ld`：**連結時**（`gcc` 的最後一步，只做一次）合併各 `.o` 的區段、決定每個符號的位址、把 `call` 的洞填上。
> 2. 位址在共享函式庫裡的符號（例如 `puts`），`ld` 填不了真實位址，只寫需求單：`NEEDED libc.so.6`、`INTERP` 路徑。連結完 `ld` 就結束，執行時不會出現。
> 3. `ld.so`：**執行時**（每次執行都做）由核心先啟動，依 `NEEDED` 找到函式庫（含間接依賴）映射進記憶體。
> 4. `ld.so` 把 `puts` 等符號的真實位址填進 `.got`（接線），最後跳到程式的進入點 `_start`（不是 `main`）。

---

### interp 3. 腳本的 `#!/bin/sh` 和 ELF 的 interpreter，哪裡相同、哪裡不同？用 `#!/bin/cat` 的實驗說明「核心把什麼交給直譯器」。

題目說的 `#!/bin/cat` 實驗（筆記[第四節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#四跟腳本的--是同一個機制)開頭）：寫一支第一行是 `#!/bin/cat` 的腳本，給它執行權限，再用 `./` 直接執行它。

腳本 `catscript` 的完整內容（兩行）：

```text
#!/bin/cat
這一行會被 cat 印出來
```

建檔與執行的指令：

```sh
printf '#!/bin/cat\n這一行會被 cat 印出來\n' > catscript
chmod +x catscript
./catscript
```

（執行結果不附，因為會洩漏答案。）

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md#interp-3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#interp-3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#interp-3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
相同: 都是核心優先載入的程式
不同: 啓動的提示不同, 腳本是 腳本內文的#!. elf是program header 的 interpreter 路徑, 做的事也不同
sh: 原本腳本的執行路徑 會被改寫到execve的參數內,變成sh的路徑參數
ld.so: 就是負責映射NEEDED庫到記憶體,並且重定位符號到.got, 然後跳入 start


./catscript                                                                                                            ok | base py | at 23:41:21
#!/bin/cat
這一行會被 cat 印出來

cat catscript                                                                                                          ok | base py | at 23:41:16
#!/bin/cat
這一行會被 cat 印出來

當我們直接執行腳本的時候, 打印出的效果與 我們用cat去打印他, 這正是證明 執行腳本的時候 會使用直譯器#!/bin/cat
然後 把catscript的路徑給他, 最後的到跟cat catscript一樣的效果
```

> **批改**：**對**。三點都到：相同是核心在 `execve` 時先啟動直譯器；不同是寫在哪（第一行的 `#!` vs 程式標頭的直譯器路徑）；核心交給直譯器的是**腳本的路徑**（變成直譯器的命令列參數），你實際跑了 `./catscript` 和 `cat catscript` 對照、輸出一樣，就是證據。小修：「都是核心優先載入的程式」講精確一點——核心不先跑檔案本身，而是先啟動直譯器；證據可以點出關鍵：連 `#!/bin/cat` 那一行都被印出來，表示是 `cat` 拿著路徑自己把整個檔案打開讀的。
>
> **參考答案**【[第四節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#四跟腳本的--是同一個機制)〈交給直譯器的是「路徑」，不是內容：三個實驗〉】
>
> 核心關鍵：
>
> 1. 相同：核心在 `execve` 時讀到「請先執行這支程式」，先啟動直譯器，而不是檔案本身。
> 2. 不同：寫的地方（文字檔第一行的 `#!` vs 程式標頭的 `INTERP`）。
> 3. 核心交給直譯器的是**腳本的路徑（當作命令列參數）**：實際執行的是 `/bin/cat ./catscript`，`cat` 用這個路徑自己打開檔案，才把整個檔案（含第一行）印出來。

---

### C資料 3. `int n = -1; unsigned int len = 5;`，`n < len` 為什麼是假？只加 `-Wall` 編譯，gcc 會不會提醒你？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 3 題](../small-project/s1-02-data-repr/quiz.md#3-int-n---1-unsigned-int-len--5n--len-為什麼是假只加--wall-編譯gcc-會不會提醒你)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-3-int-n---1-unsigned-int-len--5n--len-為什麼是假只加--wall-編譯gcc-會不會提醒你)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

**題目用到的程式**：筆記[第七節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#七陷阱有號和無號混在一起比較) `signs.c` 的最後一段（`n < len` 那段），抽出來成為能單獨編譯的版本：

```c
#include <stdio.h>

int main(void)
{
    int n = -1;
    unsigned int len = 5;

    if (n < len)
        printf("n < len\n");
    else
        printf("n < len is FALSE (n=%d, len=%u)\n", n, len);
    return 0;
}
```

```sh
$ gcc -Wall -o signcmp signcmp.c
$ ./signcmp
```

> 題目：`int n = -1; unsigned int len = 5;`，`n < len` 為什麼是假？只加 `-Wall` 編譯，gcc 會不會提醒你？

```
因爲兩個同級 以 無號爲主, 所以int轉unsigned int, 故爲false
不會,要加-Wsign-compare
```

> **批改**：**對（對話補答）**。等級相同、無號為主、`int` 轉成 `unsigned int` 對；`-Wall` 不會提醒、要 `-Wsign-compare`（或 `-Wextra`）對。漏寫的「`-1` 轉成無號是多少」11-16 對話補答「2³² − 1 > 5」，正確，照規則判對。小修：可以補一句為什麼是 2³² − 1——轉換時位元不變（`0xffffffff`），只是換成無號讀法。
>
> **參考答案**【[第四節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#四無號整數二進位與回繞)〈怎麼確定一個常數的型別？比較時以誰為準？〉、[第六節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#六有號與無號之間的轉換位元不變換個讀法)、[第七節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#七陷阱有號和無號混在一起比較)】
>
> 核心關鍵：
>
> 1. 比較之前做一般算術轉換：`int` 和 `unsigned int` 等級相同，無號贏，`n` 被轉成 `unsigned int`。
> 2. 轉換時位元不變、換成無號讀法：`-1`（`0xffffffff`）變成 4294967295 > 5，所以 `n < len` 為假。
> 3. 只加 `-Wall` **不會**提醒（C 的 `-Wall` 不含 `-Wsign-compare`），要加 `-Wextra`（或直接 `-Wsign-compare`）。

---

### C資料 8. `signed char c = -1; unsigned int u = c;` 之後 `u` 是多少？擴展時新補的高位是 0 還是 1，由哪個型別決定？如果把 `c` 改宣告成 `unsigned char c = 0xff;`，`u` 又是多少？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 8 題](../small-project/s1-02-data-repr/quiz.md#8-signed-char-c---1-unsigned-int-u--c-之後-u-是多少擴展時新補的高位是-0-還是-1由哪個型別決定如果把-c-改宣告成-unsigned-char-c--0xffu-又是多少)、[10-05 複習](./2026-10-05-gcc-陣列-GNU-C資料-字元.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-8-signed-char-c---1-unsigned-int-u--c-之後-u-是多少擴展時新補的高位是-0-還是-1由哪個型別決定如果把-c-改宣告成-unsigned-char-c--0xffu-又是多少)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
2^32 - 1
是1 , 由來源型別決定

255
```

> **批改**：**對**。2³² − 1；補 1，由來源型別決定；改成 `unsigned char` 是 255。小修：第二點寫完整——`signed char` 是有號的，所以做**符號擴展**（符號位是 1 就補 1），補完再以無號讀。
>
> **參考答案**【[第六節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#六有號與無號之間的轉換位元不變換個讀法)】
>
> 核心關鍵：
>
> 1. `u` = **4294967295**（`0xffffffff`，2³² − 1）。
> 2. 擴展時補什麼由**原本的型別**決定：`signed char` 是有號的，做符號擴展，符號位是 1 就補 1；補完再以無號讀。
> 3. 改成 `unsigned char c = 0xff`：原本的型別無號 → 零擴展補 0 → `0x000000ff` = **255**。

---

### C資料 11. `unsigned x`、`unsigned int x`、`signed x` 各是什麼型別？為什麼 `char` 和 `signed char` 在本機的範圍完全一樣，gcc 卻說它們是不同型別、宣告衝突？情境題：同事在錯誤訊息裡看到 `long unsigned int`，說「我明明寫的是 `unsigned long`，gcc 是不是把型別搞錯了？」你怎麼回答？

> 盒子 4｜過去的作答：2026-10-06 在對話裡作答、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#c資料-11-unsigned-xunsigned-int-xsigned-x-各是什麼型別為什麼-char-和-signed-char-在本機的範圍完全一樣gcc-卻說它們是不同型別宣告衝突情境題同事在錯誤訊息裡看到-long-unsigned-int說我明明寫的是-unsigned-longgcc-是不是把型別搞錯了你怎麼回答)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-11-unsigned-xunsigned-int-xsigned-x-各是什麼型別為什麼-char-和-signed-char-在本機的範圍完全一樣gcc-卻說它們是不同型別宣告衝突情境題同事在錯誤訊息裡看到-long-unsigned-int說我明明寫的是-unsigned-longgcc-是不是把型別搞錯了你怎麼回答)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
unsigned int x, unsigned int x, signed int x

因爲char在不同的平臺實現不太一樣,所以C把char獨立出來一個型別

沒有long unsigned int = unsigned long , 都是一樣的,順序隨意
```

> **批改**：**對**。三點都到：`unsigned int`、`unsigned int`、`signed int`；`char` 的有號無號各平台不同，所以 C 把它定成獨立的型別；`long unsigned int` 跟 `unsigned long` 一樣、順序隨意。小修：(1) 第二點補一句「型別相不相同看標準的規定，不看範圍」，才回答到題目的「範圍完全一樣，為什麼還是不同型別」；(2) 情境題開頭的「沒有」講成「gcc 沒搞錯」，gcc 印型別時固定用自己的寫法（大小在前、有號無號居中、`int` 放最後）。
>
> **參考答案**【[第一節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#一位元組與型別大小)〈`unsigned` 單獨寫就是 `unsigned int`：整數型別的所有寫法〉】
>
> 核心關鍵：
>
> 1. `unsigned x`、`unsigned int x` 都是 `unsigned int`；`signed x` 是 `int`（＝ `signed int`）。
> 2. `char` 有號還是無號，C 標準交給平台決定（x86-64 有號、ARM 通常無號），標準沒辦法把它定成 `signed char` 或 `unsigned char` 其中之一，所以 `char` 是**第三個獨立的型別**。型別相不相同看標準的規定，不看範圍。
> 3. gcc 沒搞錯：`unsigned long` 和 `long unsigned int` 是同一個型別。指定字的順序不重要、有其他指定字時 `int` 可以省略，gcc 印型別時用它自己的固定寫法。

---

### 字元 3. `sizeof('A')`、`sizeof("A")`、`sizeof("字")` 在本機各是多少？分別解釋為什麼。

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 3 題](../small-project/s1-02-data-repr/quiz.md#3-sizeofasizeofasizeof字-在本機各是多少分別解釋為什麼)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-22 複習](./2026-10-22-組語-C資料-objdump-字元-陣列.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#字元-3-sizeofasizeofasizeof字-在本機各是多少分別解釋為什麼)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
'A' 1byte 一個char就是1byte
"A" 2byte 一個A char + \0 char
"字" 4byte 一個 utf8編碼 用了3byte + \0 char 
```

> **2026-11-16 拆成三個小題各自排程**（使用者要求：出錯都在 `'A'`）：3-1 `sizeof('A')` 錯 → 盒子 1；3-2 `sizeof("A")`、3-3 `sizeof("字")` 對 → 盒子 5。下面原本的整題判定「不完整」保留當歷程。
>
> **批改**：**不完整**（盒子 4 → 1）。`"A"` 2 byte、`"字"` 4 byte 對；**`sizeof('A')` 錯**：是 **4**，不是 1。在 C 裡，單引號的字元常數 `'A'` 型別是 **`int`**，只是寫 65 的另一種方式；`sizeof(char)` 才是 1（C++ 的 `'A'` 才是 `char`）。**跟 10-04、10-07、10-22 錯在同一處，這是第四次答成 1**（10-26、11-02 答對過）。記法：單引號裡的東西是「一個整數」，C 沒有後綴的整數常數都是 `int`。
>
> 本機實測（2026-11-16）：`printf("%zu %zu %zu\n", sizeof('A'), sizeof("A"), sizeof("字"));` 印 `4 2 4`。
>
> **參考答案**【[第三節](../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html#三c-的字元常數單引號而且型別是-int)、[第四節](../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html#四中文字一個-byte-裝不下utf-8-用-3-個-byte)】
>
> 核心關鍵：
>
> 1. `sizeof('A')` = 4：在 C 裡，字元常數 `'A'` 的型別是 `int`（C++ 才是 `char`）。
> 2. `sizeof("A")` = 2：`'A'` 加上結尾的 `'\0'`。
> 3. `sizeof("字")` = 4：UTF-8 用 3 byte 表示「字」，再加上 `'\0'`。
>
> 詳細說明：字串常數是 `char` 陣列，`sizeof` 量的是整個陣列，含 `'\0'`；`strlen` 才不算 `'\0'`（`strlen("字")` 是 3）。「字」的 UTF-8 是 `e5 ad 97`。

**自我練習**（不批改）

```
'A' 4byte 單引號字元常數就是int
"A" 2byte 一個A char + \0 char
"字" 4byte 一個 utf8編碼 用了3byte + \0 char 
```

---

### 陣列 3. `char s1[]` 與 `char *s2`

> 盒子 4｜過去的作答：[s1-03 quiz.md 第 3 題](../small-project/s1-03-arrays-pointers/quiz.md#3-1-char-s1--hi-和-char-s2--hi-的-hi-分別在記憶體的哪裡)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#陣列-3-char-s1-與-char-s2)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

**題目用到的程式**：`strings.c`（檔案：[`strings.c`](../small-project/s1-03-arrays-pointers/strings.c)，筆記[第四節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#四字串以-0-結尾的-char-陣列)）：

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

```sh
$ gcc -Wall -g -O0 -o strings strings.c
$ ./strings
$ gdb ./strings          # 3-3 用
```

#### 陣列 3-1. `char s1[] = "hi";` 和 `char *s2 = "hi";` 的 `"hi"` 分別在記憶體的哪裡？

```
s1是存在main的堆疊上,stack
s2 存在.rodata上
```

> **批改**：**對**。`s1` 的 `"hi"` 在 `main` 的堆疊上（`s1` 自己的 3 byte）；`s2` 指向的 `"hi"` 在 `.rodata`。
>
> **參考答案**【[第四節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#四字串以-0-結尾的-char-陣列)、[第五節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#五c-不檢查邊界越界的三種下場)開頭的表格】
>
> 核心關鍵：
>
> 1. `char s1[] = "hi";`：`"hi"` 在**堆疊**上（`s1` 是一個 3 byte 的區域陣列）。
> 2. `char *s2 = "hi";`：`"hi"` 是字串常數，在 **`.rodata`**；`s2` 只是指向它的指標。

#### 陣列 3-2. 為什麼改 `s1[0]` 沒事，改 `s2[0]` 卻 segfault？

> 題目：為什麼改 `s1[0]` 沒事，改 `s2[0]` 卻 segfault？

```
stack 有w的權限
但是rodata沒有
```

> **批改**：**對**。堆疊那一頁可寫、`.rodata` 那一頁不可寫。小修：把後半講完——`.rodata` 那頁**有對映、但權限是 `r--p`**，寫進去時 CPU 拒絕，核心送出 `SIGSEGV`；「有對映但不能寫」跟組語 10-3「根本沒有對映」是兩種不同的 segfault 原因。
>
> **參考答案**【[第四節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#四字串以-0-結尾的-char-陣列)、[第五節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#五c-不檢查邊界越界的三種下場)開頭的表格】
>
> 核心關鍵：
>
> 1. `s1` 的副本在堆疊上，那一頁是 `rw-p`，可以寫。
> 2. `s2` 指向 `.rodata`，分頁權限是 `r--p`：**有對映**但**不允許寫**，CPU 拒絕，核心送出 `SIGSEGV`。

#### 陣列 3-3. 你會怎麼在 gdb 裡確認 3-2 的答案？

> 題目：你會怎麼在 gdb 裡確認 3-2 的答案（改 `s1[0]` 沒事、改 `s2[0]` 卻 segfault 的原因）？

```
先找出s1,s2指向的地址  x/3xb s1 , x/3xb s2
然後在用info files看位址落在哪裏就可以知道在哪個區段
```

> **批改**：**大致對**（盒子留在 4）。主線對：先拿到位址、再查它落在哪一段。但 **`info files` 確認不到 3-2 的答案**：
>
> 1. `info files` 列的是**執行檔與函式庫的區段**（`.rodata`、`.text`…）和位址範圍，**沒有權限**；3-2 的答案是「那一頁不可寫」，要看的是權限，得用 **`info proc mappings`**（`r--p` vs `rw-p`）。11-02 你寫的就是 `info proc mappings`，這次換掉了。
> 2. 堆疊不是區段，`info files` 裡**找不到 `s1` 的位址**：本機實測 `print &s1` 是 `0x7fffffffd445`，`info files` 的清單裡沒有任何一行涵蓋它；`s2` 的 `0x555555556008` 落在 `0x0000555555556000 - 0x0000555555556094 is .rodata`。
> 3. `x/3xb s1` 印的是那 3 個 byte 的**內容**（位址只是附在左邊）；拿位址直接用 `print s2`、`print &s1`。
>
> **參考答案**【[第四節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#四字串以-0-結尾的-char-陣列)、[第五節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#五c-不檢查邊界越界的三種下場)開頭的表格】
>
> 核心關鍵：
>
> 1. 讓程式當在 `s2[0] = 'H';`，用 `print s2` 拿到位址。
> 2. 用 `info proc mappings` 找到那個位址所在的那一段，看它的**權限是 `r--p`**。
>
> 詳細說明：`.rodata` 跟 `.text` 一樣不可寫，差別是 `.text` 可執行（`r-xp`）、`.rodata` 不可執行（`r--p`）。`s1` 對照 `[stack]` 那一段（`rw-p`）。

**自我練習**（不批改）

```
找出s2 的位址, print s2
然後用 info proc mappings找出這個位址的權限
```

---

### 組語 1. `mov` 與 `lea`

> `movl (%rdi,%rsi,4), %eax` 和 `leaq (%rdi,%rsi,4), %rax` 括號裡寫的一模一樣。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 1 題](../small-project/s1-04-asm-basics/quiz.md#1-mov-與-lea)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-21 複習](./2026-10-21-字元-objdump-陣列-組語-interp-ELF-GNU.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-1-mov-與-lea)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

（`%rdi` 是第 1 個參數、`%rsi` 是第 2 個參數。）

#### 組語 1-1. 兩個指令做的事差在哪？

```
movl 把記憶體位址存的值 複製進eax
leaq 把記憶體位址 存到 rax
```

> **批改**：**對**。`movl` 用算出來的位址去讀記憶體、把值放進 `%eax`；`leaq` 只把位址數字放進 `%rax`。小修：明講 `leaq` **不讀記憶體**。
>
> **參考答案**【[第四節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#四mov-與-lea搬資料-vs-算位址)〈`lea`：只算位址，不碰記憶體〉】
>
> 核心關鍵：
>
> 1. `movl` 先算出位址 `a + i×4`，再**去記憶體讀**那個位址的 4 byte，放進 `%eax`。
> 2. `leaq` 只把算出來的**位址數字本身**放進 `%rax`，**不讀記憶體**。

#### 組語 1-2. 各對應 C 的什麼寫法？

> 題目：`movl (%rdi,%rsi,4), %eax` 和 `leaq (%rdi,%rsi,4), %rax` 各對應 C 的什麼寫法？

```
*(rdi + rsi)
rdi + rsi
```

> **批改**：**對**。`*(rdi + rsi)` 就是 `a[i]`、`rdi + rsi` 就是 `&a[i]`——**前提是 `rdi` 是 `int *`**，C 的指標加法會自己乘 4。小修：把這個前提寫出來，或直接寫 `a[i]`／`&a[i]`；不寫型別的話，讀的人會當成兩個整數相加，那就少了 ×4（整數要寫成 `rdi + rsi*4`）。
>
> **參考答案**【[第四節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#四mov-與-lea搬資料-vs-算位址)〈`lea`：只算位址，不碰記憶體〉】
>
> 核心關鍵：
>
> 1. `movl (%rdi,%rsi,4), %eax` ↔ `a[i]`（就是 `*(a + i)`，`a` 是 `int *`）。
> 2. `leaq (%rdi,%rsi,4), %rax` ↔ `&a[i]`（就是 `a + i`，結果是指標）。

#### 組語 1-3. 為什麼 gcc 會拿 `lea` 來算 `x * 3` 這種跟位址無關的東西？

`long times3(long x) { return x * 3; }` 用 `gcc -S -O2` 編出來是：

```asm
times3:
	endbr64                       # 給 CPU 的控制流程保護標記，跟計算無關
	leaq	(%rdi,%rdi,2), %rax       # 這一行就是本題要解釋的
	ret                           # 回傳 %rax
```

> 題目：為什麼 gcc 會拿 `lea` 來算 `x * 3` 這種跟位址無關的東西？

```
因爲rax = rdi + 2rdi = 3rdi 剛好符合 3*x
而且位址的計算本來就是數字計算而已
```

> **批改**：**對**。`(%rdi,%rdi,2)` ＝ x ＋ 2x ＝ 3x；位址計算本來就只是算數字。小修（11-02 同一個小修）：明講 `lea` **不碰記憶體**——這是它能拿來做算術的關鍵，算出來的數不是合法位址也不會 segfault。
>
> **參考答案**【[第四節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#四mov-與-lea搬資料-vs-算位址)〈`lea` 被拿來做算術〉】
>
> 核心關鍵：
>
> 1. `lea` 只算 D ＋ B ＋ I × S 這個數字、不碰記憶體，所以算的東西不必是位址。
> 2. `x * 3` ＝ `x + x×2`，正好寫成 `leaq (%rdi,%rdi,2), %rax`，一個指令做完。
>
> 詳細說明：另外兩個好處：`lea` **不改旗標**（`add` 會），而且結果可以放到另一個暫存器。

---

### 組語 10. 暫存器 vs 記憶體運算元

> `mov %rdi,%rax` 和 `mov (%rdi),%rax` 只差一對括號。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 10 題](../small-project/s1-04-asm-basics/quiz.md#10-暫存器-vs-記憶體運算元2026-10-06-課後提問新增)、[10-13 複習](./2026-10-13-組語-字元.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-10-暫存器-vs-記憶體運算元)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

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

```asm
copy_val:
	endbr64
	mov	%rdi,%rax       # 沒有括號（第 1 個參數在 %rdi）
	ret                 # 回傳 %rax
deref:
	endbr64
	mov	(%rdi),%rax     # 有括號
	ret
```

#### 組語 10-1. 兩個指令各拿 `%rdi` 裡的數字做什麼？

```
mov %rdi,%rax: 把rdi內存的值複製到rax
mov (%rdi),%rax: 拿出rdi存的記憶體位址,讀這個位址存的值,並將這個值複製到rax
```

> **批改**：**對**。沒括號是複製數字本身；有括號是把數字當位址、去記憶體讀那裡的值。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#三指令的文法助憶符大小後綴運算元)〈上表第一列 `(B)` 的 `(%rdi)`：`%rdi` 和 `(%rdi)` 差在哪？〉】
>
> 核心關鍵：
>
> 1. `mov %rdi,%rax`：把 `%rdi` 裡的**數字本身**複製到 `%rax`，不碰記憶體。
> 2. `mov (%rdi),%rax`：把那個數字**當成位址**，去記憶體讀那裡的 8 byte，放進 `%rax`。

#### 組語 10-2. 各對應 C 的什麼寫法？

> 題目：`mov %rdi,%rax` 和 `mov (%rdi),%rax` 各對應 C 的什麼寫法？

```
rax = rdi;

rax = *rdi;
```

> **批改**：**對**。括號就是 C 的 `*`。小修：寫成題目程式裡的樣子更清楚——`return x;` 與 `return *p;`。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#三指令的文法助憶符大小後綴運算元)〈上表第一列 `(B)` 的 `(%rdi)`：`%rdi` 和 `(%rdi)` 差在哪？〉】
>
> 核心關鍵：
>
> 1. `%rdi` ↔ 用變數的值 `x`（`return x;`）。
> 2. `(%rdi)` ↔ 用指標指向的值 `*p`（`return *p;`）。

#### 組語 10-3. 如果 `%rdi` 裡是 1234，哪一個會 segfault，為什麼？

```
mov (%rdi),%rax: 這個, 因爲找不到對映的記憶體位址
```

> **批改**：**對**。有括號那個會當：把 1234 當位址去讀，那個位址沒有對映。小修：講完整——行程在 `0x4d2` 那裡**沒有對映任何分頁**，CPU 讀不到，核心送 `SIGSEGV`；第一個只是複製數字，不會當。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#三指令的文法助憶符大小後綴運算元)〈上表第一列 `(B)` 的 `(%rdi)`：`%rdi` 和 `(%rdi)` 差在哪？〉】
>
> 核心關鍵：
>
> 1. `mov (%rdi),%rax` 會 segfault；第一個只是複製數字，不會。
> 2. 它把 1234（`0x4d2`）當成位址去讀，行程在那個位址**沒有對映任何分頁**，所以收到 SIGSEGV。

---

### 組語二 5. 情境題：停在函式的第一條指令

> 盒子 4｜過去的作答：[s1-05 quiz.md 第 5 題](../small-project/s1-05-asm-calls/quiz.md#5-情境題停在函式的第一條指令)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語二-5-情境題停在函式的第一條指令)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

你用 `break *add3` 停在 `add3` 的第一條指令（還沒執行 `push %rbp`），gdb 顯示 `add3 (a=0, b=0, c=0)`，可是 `main` 明明傳的是 1、2、3。

完整原始碼（檔案：[`frame.c`](../small-project/s1-05-asm-calls/frame.c)）與編譯指令（同組語二 1）：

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

`break *add3` 的 gdb 指令：`gdb -batch -ex 'break *add3' -ex run ./frame`

```asm
add3:
  endbr64                 ← 停在這裡
  push   %rbp
  mov    %rsp,%rbp
  mov    %rdi,-0x18(%rbp)
  mov    %rsi,-0x20(%rbp)
  mov    %rdx,-0x28(%rbp)
  ...
```

#### 組語二 5-1. 為什麼 gdb 印錯？這時候要看真正的參數，該看哪裡？

```
因爲區域變數還沒放到函式堆疊上
可以看rdi rsi rdx
```

> **批改**：**對**。參數還沒存進堆疊、真正的參數在 `%rdi`、`%rsi`、`%rdx`。小修兩點：(1) 把 gdb 的行為講出來——gdb 照除錯資訊去 `add3` 堆疊上的 `-0x18(%rbp)` 那幾格讀 `a`、`b`、`c`，序言還沒跑，那幾格是舊值；(2) 存進去的是**參數**（`a`、`b`、`c`），不是「區域變數」（`s` 才是區域變數）。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html#三call-與-ret用-gdb-一條一條走)】
>
> 核心關鍵：
>
> 1. gdb 照除錯資訊去堆疊上的 `-0x18(%rbp)` 等位置讀參數（`-O0` 的除錯資訊只記堆疊那一格）。
> 2. 停在第一條指令時序言還沒跑，參數還沒存進那幾格 → 讀到的是舊值。
> 3. 真正的參數在 `%rdi`、`%rsi`、`%rdx`（`info registers rdi rsi rdx`）。

#### 組語二 5-2. 同一個時間點，你想知道「是誰呼叫了 `add3`」，可是不能用 `bt`。根據本課，你會看哪個暫存器指的位址？看到的值代表什麼？

```
可以看rsp, 看到的代表返回位址,這個位址可以讓我們查到呼叫者是誰
```

> **批改**：**對**。看 `%rsp` 指的那 8 byte，是返回位址，可以查出呼叫者。小修：講出返回位址是什麼——呼叫者裡 **`call` 下一條指令**的位址（`x/gx $rsp` 看、`info symbol` 查它在 `main` 裡）。
>
> **參考答案**【[第三節](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html#三call-與-ret用-gdb-一條一條走)〈停在函式入口時，怎麼知道是誰呼叫的〉】
>
> 核心關鍵：
>
> 1. 看 `%rsp` 指的那 8 byte（`x/gx $rsp`）。
> 2. 那是返回位址：`ret` 會跳回去的地方，也就是呼叫者裡 `call` 下一條指令的位址。
