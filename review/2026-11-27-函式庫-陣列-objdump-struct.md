# 2026-11-27 複習：函式庫、陣列、objdump、struct

> 依[複習排程](../learning/複習排程.md)出 2026-11-27 以前到期的全部題目（每天出完所有到期題），共 **17 列、17 個作答框**；沒有過期的題目。
>
> - **盒子 1**：函式庫 8-3、13-4，陣列 2-1～2-3，objdump 3（11-26 變形題沒答對、自我練習過關，照同一個變形題再考一次）。
> - **盒子 2**：struct 1-1、1-3、2-2、2-3、3-4、4-1、4-2、5-1、5-3、5-5、6-1（照第 10 課自我測驗的原題，11-24 第一次作答）。
>
> **每個小題標了能不能用終端機**：【預測題】看程式推結果，不准編譯執行；【回想題】闔上筆記寫。今天沒有實測題。struct 的原題沒有標籤，今天補上。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 批改結果（2026-11-27）

> 17 個作答框全部批改完：對 13（struct 2-3 對話補答 `ret`、struct 3-4 改判）、大致對 1（陣列 2-2）、不完整 2（函式庫 8-3、struct 5-5）。不是「對」的 3 小題 11-27 自我練習全部過關。不是「對」的 4 小題要在自我練習框重寫到過關。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| 函式庫 8-3 | 不完整 | 1 → 1 | 2026-11-28 | `%rax`＝0 對；但 `mov (%rax),%eax` 是照位址 0 去讀 → segfault，寫成 `eax = 0` | ✅ 過關（11-27） |
| 函式庫 13-4 | 對 | 1 → 2 | 2026-11-30 | 失敗、`area`（11-26 錯成 `sq`） | — |
| 陣列 2-1 | 對 | 1 → 2 | 2026-11-30 | `48 8`、`10.0` | — |
| 陣列 2-2 | 大致對 | 1 → 1 | 2026-11-28 | 錯的那行對；呼叫那行少一個 `)` 編不過，`n` 又用 `int`（跟 `size_t i` 比較有 `-Wsign-compare` 警告，跟 11-26 錯在同一處） | ✅ 過關（11-27） |
| 陣列 2-3 | 對 | 1 → 2 | 2026-11-30 | `…a28`、`…a50` | — |
| objdump 3 | 對 | 1 → 2 | 2026-11-30 | 出錯；`NEEDED` ×2＋`RUNPATH $ORIGIN/lib`；`not found` | — |
| struct 1-1 | 對 | 2 → 3 | 2026-12-04 | 8；5、不是 4 的倍數 | — |
| struct 1-3 | 對 | 2 → 3 | 2026-12-04 | 16（`long b; char a; char c;`）；`packed` 10 | — |
| struct 2-2 | 對 | 2 → 3 | 2026-12-04 | 16、偏移 12 | — |
| struct 2-3 | 對 | 2 → 3 | 2026-12-04 | `movl %edi, %eax`＋`ret`（`ret` 對話補答）；`x` 在 `%rdi` 低 32 位，不用 `shrq` | — |
| struct 3-4 | 對 | 2 → 3 | 2026-12-04 | 錯、少於 200 萬；兩邊讀到同一個值、重複算到同一個新值（改判：原判大致對，「重複計數」沒講反，`volatile` 那半句題目沒問） | — |
| struct 4-1 | 對 | 2 → 3 | 2026-12-04 | `00 00 10 41`、4 | — |
| struct 4-2 | 對 | 2 → 3 | 2026-12-04 | `v.kind = K_FLOAT;` | — |
| struct 5-1 | 對 | 2 → 3 | 2026-12-04 | 函式指標 vs 回傳 `int *` 的函式 | — |
| struct 5-3 | 對 | 2 → 3 | 2026-12-04 | `random_read`＋`devices[]` 一列 | — |
| struct 5-5 | 不完整 | 2 → 1 | 2026-11-28 | 兩個 `8` 對；加了 `close` 後重編是 `jmp *16(%rax)`（`read` 被推到 16），寫成「變成 open」 | ✅ 過關（11-27） |
| struct 6-1 | 對 | 2 → 3 | 2026-12-04 | `0x78`、`0x78` | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 函式庫 8-3、13-4，陣列 2-1～2-3，objdump 3——同一個變形題 | 1 | 2026-11-27 |
| 2 | struct 1-1、1-3、2-2、2-3、3-4、4-1、4-2、5-1、5-3、5-5、6-1 | 2 | 2026-11-27 |

---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 8. 變形題：`tick@plt` 與 `.got.plt` 那一格

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#函式庫-8-變形題tickplt-與-gotplt-那一格)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)（原題用 `liblogger.so` 的 `log_msg`）

> 8-1、8-2 下次 12-26，今天不考。

`libcounter.so` 的 `run2()` 呼叫 `tick()` 兩次，`tick()` 讀寫全域變數 `calls`；主程式 `drive.c` 只呼叫 `run2()`。（檔案：[`counter.c`](../small-project/s1-07-libraries/examples/counter/counter.c)、[`drive.c`](../small-project/s1-07-libraries/examples/counter/drive.c)）

```c
/* counter.c */
#include <stdio.h>

int calls = 0;

void tick(const char *who)
{
	calls = calls + 1;
	printf("%s %d\n", who, calls);
}

void run2(void)
{
	tick("first");
	tick("second");
}
```

```c
/* drive.c */
void run2(void);

int main(void)
{
	run2();
	return 0;
}
```

編譯：`gcc -Wall -fPIC -c counter.c -o counter.pic.o && gcc -shared counter.pic.o -o libcounter.so && gcc -Wall drive.c -L. -lcounter -Wl,-rpath,'$ORIGIN' -o drive`

`objdump -d --no-show-raw-insn libcounter.so` 的三段（`objdump` 原本在 `jmp`、`mov` 右邊印的 `# …` 註解拿掉了，中文註解是加上去的）：

```asm
0000000000001060 <tick@plt>:
    1060:	endbr64                            ← 間接跳躍的保護標記，可以忽略
    1064:	jmp    *0x2f96(%rip)               ← 跳到「%rip 加 0x2f96 那格裡存的位址」
    106a:	nopw   0x0(%rax,%rax,1)            ← 不做事的填充指令

0000000000001139 <tick>:
    1139:	endbr64
    ...
    1149:	mov    0x2e80(%rip),%rax           ← 從 %rip 加 0x2e80 的地方讀 8 byte 放進 %rax
    1150:	mov    (%rax),%eax                 ← 照 %rax 裡的位址讀 4 byte（calls 的值）
    1152:	lea    0x1(%rax),%edx              ← %edx = calls + 1
    ...

0000000000001185 <run2>:
    ...
    1197:	call   1060 <tick@plt>             ← 第一次呼叫 tick（參數 "first"）
    ...
    11a6:	call   1060 <tick@plt>             ← 第二次呼叫 tick（參數 "second"）
```

`readelf -SW libcounter.so` 的幾個區段、`readelf -r libcounter.so` 的兩個重定位項目：

```text
  [11] .plt              PROGBITS        0000000000001020 001020 000030 10  AX  0   0 16
  [13] .plt.sec          PROGBITS        0000000000001060 001060 000020 10  AX  0   0 16
  [22] .got              PROGBITS        0000000000003fc0 002fc0 000028 08  WA  0   0  8
  [23] .got.plt          PROGBITS        0000000000003fe8 002fe8 000028 08  WA  0   0  8
000000003fd0  000600000006 R_X86_64_GLOB_DAT 000000000000401c calls + 0
000000004000  000700000007 R_X86_64_JUMP_SLO 0000000000001139 tick + 0
```

`objdump -s -j .got.plt libcounter.so`（檔案裡的內容，每行開頭是位址，後面每 4 byte 一組）：

```text
 3fe8 003e0000 00000000 00000000 00000000  .>..............
 3ff8 00000000 00000000 30100000 00000000  ........0.......
 4008 40100000 00000000                    @.......
```

#### 函式庫 8-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-3-全域變數為什麼不能用這種第一次用到才查的方式一定要載入時就把-got-那格填好)）假設 `ld.so` 把 `calls` 那一格（`0x3fd0`，在檔案裡是 0）也留到「第一次用到才填」，載入時不填。執行到 `1150` 那行 `mov (%rax),%eax` 時，`%rax` 是多少、這一行的結果是什麼？決定「函式可以延後填、變數不行」的是哪一件事？寫一句。

```
1. 0, eax = 0
2. 函式可以跳到jmp程式碼,讓ld.so去找正確的位址, mov只有做寫入的動作,ld.so介入不了
```

> **批改**：**不完整**。`%rax`＝0 對了（11-26 算錯的那格這次對了），機制那句也大致寫到（函式先跳到跳板，`ld.so` 有機會介入；變數 `ld.so` 介入不了），但**這一行的結果**錯了：
>
> - `mov (%rax),%eax` 不是「把 `%rax` 放進 `%eax`」，括號表示**照 `%rax` 裡的位址去讀記憶體**。`%rax` 是 0，就是去讀位址 0；位址 0 所在的那一頁沒有對映 → **segfault**，`%eax` 根本拿不到值。這跟 11-26 自我練習寫的「segfault」是同一件事，這次寫成 `eax = 0`。
> - 小地方：`mov 0x2e80(%rip),%rax` 是**讀**那一格，不是寫入；你要講的「中間沒有地方讓 `ld.so` 插手」是對的。
>
> **參考答案**【[第九節第 4 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#4-plt-存函式位址got-存變數位址嗎plt-是跳板以及延遲綁定)〈PLT 存函式位址、GOT 存變數位址嗎？PLT 是跳板，以及延遲綁定〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `%rax` ＝ 0（那格沒填，就是檔案裡的 0）；這一行去讀位址 0 → segfault。
> 2. 決定的是：函式呼叫經過 PLT 跳板，第一次可以先轉進 `ld.so`；變數是 `mov` 直接讀 GOT 那格，沒有地方讓 `ld.so` 插手。

**自我練習**（不批改）

```
1. rax = 0 , 對0位址取值,是禁止,所以segfault
2. 函式可以用jmp 跳到程式碼調用ld.so, 但 mov不行,整個過程只有讀寫,ld.so調用不了
```

### 函式庫 13. 變形題：兩個 `.so`，讀到時清單裡有誰

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#函式庫-13-變形題兩個-so讀到時清單裡有誰)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13---as-needed讀到-so-那一刻的清單)（原題用一個 `libtxt.so`）

> 13-1、13-2 下次 12-26，13-3 下次 12-10，今天不考。

三個檔案：`area()` 呼叫 `sq()`，`main.c` 只呼叫 `area`；另外有一個什麼都不呼叫的 `none.c`（檔案：[`examples/order2/`](../small-project/s1-07-libraries/examples/order2/)）：

```c
/* sq.c */
long sq(long x)
{
	return x * x;
}
```

```c
/* area.c */
long sq(long x);

long area(long side)
{
	return sq(side);
}
```

```c
/* main.c */
#include <stdio.h>

long area(long side);

int main(void)
{
	printf("%ld\n", area(7));
	return 0;
}
```


```c
/* none.c */
int main(void)
{
	return 0;
}
```

做成兩個 `.so`（`libarea.so` 做的時候**沒有**連 `libsq.so`，所以 `sq` 在 `libarea.so` 裡是未定義符號）：`gcc -Wall -fPIC -shared sq.c -o libsq.so && gcc -Wall -fPIC -shared area.c -o libarea.so`。Ubuntu 的 gcc 預設傳 `--as-needed`。

13-4 用的靜態函式庫：`libsq.a` 只有 `sq.o`，`libarea.a` 只有 `area.o`，建法：`gcc -Wall -c sq.c area.c && ar rcs libsq.a sq.o && ar rcs libarea.a area.o`。

#### 函式庫 13-4. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13-4-把-libtxtso-換成同樣三個-o-做成的-libtxta並刪掉-libtxtsogcc--wall--l--wl--no-as-needed--ltxt-mainc--o-app_a-會成功嗎為什麼)）改回上面 13-4 用的 `libsq.a`、`libarea.a`（`.so` 刪掉）。`gcc -Wall -L. -Wl,--no-as-needed -lsq -larea main.c -o app_a` 會成功嗎？失敗的話，`undefined reference to` 的是哪個符號？

```
不會
area
```

> **批改**：**對**。失敗、`undefined reference to 'area'`（11-26 錯成 `sq`，這次對了）。
>
> **參考答案**【[第九節第 15 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#15-ld-還沒讀到-maino怎麼知道誰需要什麼未定義符號清單與---as-needed)〈`ld` 還沒讀到 `main.o`，怎麼知道誰需要什麼〉、[第二節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#順序ld-由左往右只掃一次)〈順序：`ld` 由左往右只掃一次〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 失敗，`undefined reference to 'area'`。
>
> **詳細說明**：`ld` 由左往右讀；讀 `libsq.a`、`libarea.a` 時還沒人需要任何符號，一個 `.o` 都不拉，讀到 `main.c` 才出現未定義的 `area`，`ld` 不回頭。`--no-as-needed` 只管 `.so` 要不要寫進 `NEEDED`，跟 `.a` 無關。

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 2. 變形題：`double` 陣列傳進 `average`

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#陣列-2-變形題double-陣列傳進-average)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-陣列傳進函式之後)（原題用筆記的 `decay.c`，`int a[10]`）

有人寫了一個算平均的函式，參數還特地寫成 `double t[6]`（檔案：[`temps.c`](../small-project/s1-03-arrays-pointers/examples/temps/temps.c)），編譯：`gcc -Wall -Wextra -O0 temps.c -o temps && ./temps`（gcc 會給一個警告，但照樣編出執行檔）。

```c
/* temps.c */
#include <stdio.h>

double average(double t[6])
{
	size_t n = sizeof t / sizeof t[0];
	double sum = 0;

	for (size_t i = 0; i < n; i++)
		sum += t[i];
	return sum / n;
}

int main(void)
{
	double t[6] = {10, 20, 30, 40, 50, 60};

	printf("%zu %zu\n", sizeof t, sizeof t[0]);
	printf("%.1f\n", average(t));
	printf("%p %p %p\n", (void *)t, (void *)(t + 1), (void *)(&t + 1));
	return 0;
}
```

#### 陣列 2-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-1-int-a10-在-main-裡-sizeof-a-是-40傳進-void-fint-a-之後-sizeof-a-變成-8為什麼)）`./temps` 的第一行、第二行各印什麼？

```
48, 8
10.0
```

> **批改**：**對**。`48 8`、`10.0`：參數 `double t[6]` 其實是 `double *t`，`sizeof t` 是 8，`n`＝1，只加了第一個 10。
>
> **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 第一行 `48 8`；第二行 `10.0`。

#### 陣列 2-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-2-這件事對怎麼設計接收陣列的函式有什麼影響)）`average` 算錯了。指出錯的是哪一行，再寫出改好的兩行：改好的 `average` 函式頭（`double average(…)` 那一行），和改好的 `main` 裡呼叫 `average` 的那一行（2026-11-26 題目措辭改清楚，內容沒變）。

```
1. size_t n = sizeof t / sizeof t[0]; 這行 sizeof t 是 8byte
2. double average(double *t, int n)
3. printf("%.1f\n", average(t, sizeof(t)/sizeof(t[0]));
```

> **批改**：**大致對**。錯的那一行對了（11-26 指成函式頭，這次對了），傳長度進去的方向也對；但兩行改法都有問題：
>
> - **呼叫那一行少一個 `)`**：`printf(` `average(` `sizeof(` `)` `sizeof(` `)` `)` `;`——`average` 關掉了，`printf` 沒關，編不過。
> - **`n` 又寫成 `int`**：11-26 批改講過，`n` 跟迴圈的 `size_t i` 比較，用題目的 `-Wall -Wextra` 本機實測會警告：`comparison of integer expressions of different signedness: ‘size_t’ … and ‘int’ [-Wsign-compare]`。長度用 `size_t`（`sizeof` 算出來本來就是 `size_t`）。你 11-26 的自我練習寫的是 `size_t`（拼成 `siz_t`）。
>
> **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯的是 `size_t n = sizeof t / sizeof t[0];`（在函式裡 `t` 是指標，`n` 變成 1）。
> 2. 函式頭：`double average(const double *t, size_t n)`；呼叫：`printf("%.1f\n", average(t, sizeof t / sizeof t[0]));`（並刪掉函式裡算 `n` 的那行）。
>
> **詳細說明**：`const` 沒寫不扣。本機用 `size_t n` 改好後零警告、印 `35.0`。

**自我練習**（不批改）

```
1. size_t n = sizeof t / sizeof t[0];t是指標, 8/8 = 1
2. double average(double *t, size_t n)
以及
printf("%.1f\n", average(t, sizeof t/ sizeof t[0]));
```

#### 陣列 2-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-3-a-和-a-印出來的位址一樣它們差在哪裡)）第三行的第一個 `%p` 印出 `0x7ffe53208a20`，第二個、第三個各是多少？

```
0x7ffe53208a28
0x7ffe53208a50
```

> **批改**：**對**。`t + 1` 走一個 `double`（8）→ `…a28`；`&t + 1` 走一整個陣列（48＝`0x30`）→ `…a50`（11-26 寫成 `a70`，這次對了）。
>
> **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈`a` 和 `&a`：位址一樣，型別不一樣〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `0x7ffe53208a28`、`0x7ffe53208a50`。

## objdump：[objdump能不能代替ldd找依賴庫-需求單與實際載入](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html)

### objdump 3. 變形題：只把執行檔複製走

> 盒子 1｜過去的作答：[11-26 複習](./2026-11-26-函式庫-wc-組語-C資料-陣列-objdump.md#objdump-3-變形題只把執行檔複製走)（同一個變形題）、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)（原題是沒寫 `rpath`）

在 `/home/me/proj/` 下做 `lib/libfoo.so` 和用它的 `app`，這次有寫 `rpath`（檔案：[`examples/origin/`](../small-project/s1-01-hello-compile/examples/origin/)）：

```c
/* foo_v1.c */
const char *foo_version(void)
{
	return "v1";
}
```

```c
/* main.c */
#include <stdio.h>

const char *foo_version(void);

int main(void)
{
	printf("%s\n", foo_version());
	return 0;
}
```

```sh
cd /home/me/proj
gcc -Wall -fPIC -shared foo_v1.c -o lib/libfoo.so
gcc -Wall main.c -Llib -lfoo -Wl,-rpath,'$ORIGIN/lib' -o app
./app                       # 印 v1
mkdir -p /home/me/elsewhere
cp app /home/me/elsewhere/  # 只複製 app，沒有複製 lib/
cd /home/me/elsewhere
```

#### objdump 3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)）在 `/home/me/elsewhere` 裡：(1) `./app` 印 `v1` 還是出錯？(2) `objdump -p app | grep -E 'NEEDED|RUNPATH'` 印出哪幾行（寫每行的值）？(3) `ldd ./app | grep foo` 印出什麼？

```
1. 出錯
2. needed: libfoo.so
   needed: libc.so.6
   runpath: $ORIGIN/lib

3. libfoo.so -> not found
```

> **批改**：**對**。(1) 出錯：`$ORIGIN` 執行時換成 `app` 所在的 `/home/me/elsewhere`，那裡沒有 `lib/`；(2) `NEEDED libfoo.so`、`NEEDED libc.so.6`、`RUNPATH $ORIGIN/lib`（11-26 漏的 `libc.so.6` 這次有）；(3) `libfoo.so => not found`（箭頭是 `=>`，寫成 `->` 不扣）。
>
> **參考答案**【[第四節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#四找不到函式庫時兩者各看到什麼)〈找不到函式庫時兩者各看到什麼〉、[函式庫筆記第五節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#方法二-wl-rpath把路徑寫進執行檔)〈方法二：`-Wl,-rpath`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 出錯（`error while loading shared libraries: libfoo.so`）。
> 2. `NEEDED libfoo.so`、`NEEDED libc.so.6`、`RUNPATH $ORIGIN/lib`。
> 3. `libfoo.so => not found`。

## struct：[struct與函式指標-記憶體版面與對齊、union、enum、const與操作表](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)

### struct 1. 尾巴的 padding 與 `packed`

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#1-尾巴的-padding-與-packed)（11-24 第一次作答）

> 1-2 下次 11-28，今天不考。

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

#### struct 1-1. 【預測題】`struct tail t[2];` 的 `(char *)&t[1].i - (char *)&t[0]` 是多少？假設 `struct tail` 尾巴不補、大小是 5，`t[1].i` 從陣列開頭 `&t[0]` 算起的偏移會是多少？它是不是 4 的倍數？

```
1. 8byte
2. 5byte
3. 不是
```

> **批改**：**對**。8；5，不是 4 的倍數。
>
> **參考答案**【[第二節〈尾巴的 padding 是為了陣列〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 8。
> 2. 5，不是 4 的倍數（沒對齊）。

#### struct 1-3. 【預測題】下面這個 `struct` 是 24 byte。只能調整欄位順序（不准用 `packed`），`sizeof` 最小能到多少？寫出一個順序。原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？

```c
struct s {
	char a;
	long b;
	char c;
};
```

**第 1 次（2026-11-27）**

```
1. 16byte
2. long b, char a, char c
3. 10byte
```

> **批改**：**對**。16（`long b; char a; char c;`，兩個 `char` 相鄰，8＋1＋1＝10，補到 8 的倍數）；`packed` 是 10。
>
> **參考答案**【[第二節〈實驗：同樣四個欄位，換個順序就差 8 byte〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#實驗同樣四個欄位換個順序就差-8-byte)、〈尾巴的 padding 是為了陣列〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 最小 16，順序要讓兩個 `char` 相鄰，例如 `long b; char a; char c;`（`char a; char c; long b;` 也是 16）。
> 2. `packed` 是 10。

### struct 2. 從組合語言看欄位存取

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#2-從組合語言看欄位存取)（11-24 第一次作答）

> 2-1 下次 11-28，今天不考。

下面是 `access.c` 的兩個函式與它們的 `-O2` 組合語言（`gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none access.c`；檔案：[`access.c`](../small-project/s1-10-struct-fnptr/examples/access/access.c)）。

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

#### struct 2-2. 【預測題】把 `struct rec` 的 `char tag;` 改成 `long tag;`，其他不變。`sizeof(struct rec)` 變成多少？`score` 的偏移變成多少？

```
1.16byte
2. 12byte
```

> **批改**：**對**。`tag` 佔 0～7、`id` 8～11、`score` 12～15，`sizeof` 16。
>
> **參考答案**【[第二節〈對齊規則〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)、第三節】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `sizeof` 是 16。
> 2. `score` 的偏移是 12。

#### struct 2-3. 【預測題】再寫一個 `int get_x_val(struct point p) { return p.x; }`，同樣用 `-O2` 編譯，它的組合語言是哪幾行？

```
movl %edi %eax
```

> **批改**：**對**（對話補答）。作答只寫了 `movl %edi, %eax`，漏了 `ret`，對話裡補答 `ret`，照規則判對。`x` 在偏移 0，傳值時落在 `%rdi` 的低 32 位，`movl` 直接取低 4 byte，不用像 `y` 那樣 `shrq $32`（本機 `-O2` 實測就是這兩行）。
>
> **參考答案**【[第三節〈`get_y_val`：`struct` 整個傳值〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)】
>
> **核心關鍵**（答到這點就算對）：
>
> 1. `movl %edi, %eax` 接 `ret`，沒有 `shrq`。

### struct 3. `const` 與 `volatile`

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#3-const-與-volatile)（11-24 第一次作答）

> 3-1～3-3 下次 11-28，今天不考。

#### struct 3-4. 【預測題】對或錯？「把共用的計數器宣告成 `volatile int`，兩條執行緒各做 `count++` 100 萬次，結果一定是 200 萬。」錯的話，用一句話寫出結果會怎樣、是哪一步出事。

```
錯,
應該會低於200萬
因爲沒有鎖,所以兩條執行緒有可能會讀到重複的counter,導致重複計數
```

> **批改**：**對**（2026-11-27 改判，原判大致對）。錯、少於 200 萬；出事的步驟是兩條執行緒讀到同一個舊值、各自算出同一個新值（例如都算到 6）寫回，有一次加 1 遺失——你說的「重複計數」就是這個意思。
>
> **改判說明**：使用者爭論兩點，都成立：
>
> - 「重複計數」指的是兩邊重複算到同一個 6，跟「低於 200 萬」一致，不是講反。原判把它讀成「多算」是我讀錯。
> - 題目只問「結果會怎樣、是哪一步出事」，沒問 `volatile` 為什麼救不了；照「核心關鍵要求的每一點，題目都要明確問到」不能扣。核心關鍵已把那半句移到詳細說明（筆記同步）。
>
> **參考答案**【[第十節第 3 章〈3-2〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯。
> 2. 結果會少於 200 萬；出事的是 `count++` 的「讀、加 1、寫回」被另一條執行緒插進來：兩邊讀到同一個舊值，各自寫回同一個新值，有一次加 1 遺失。
>
> **詳細說明**：`volatile` 只保證每次都真的讀寫記憶體，不保證這三步不被打斷（不是原子操作）；題目沒問 `volatile` 為什麼救不了，沒寫不扣（2026-11-27 改判後從核心關鍵移到這裡）。筆記的 `lostinc.c` 實測結果不到 200 萬，而且每次跑都不一樣。

### struct 4. `union` 與 `enum`

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#4-union-與-enum)（11-24 第一次作答）

> 4-3 下次 11-28，今天不考。

#### struct 4-1. 【預測題】寫 `w.f = 9.0f;` 之後，用 `w.u` 讀是 `0x41100000`。在 x86 上用 `w.b[0]`～`w.b[3]` 讀，依序是哪四個 byte？`sizeof(union word)` 是多少？

```c
union word {
	uint32_t u;
	float f;
	unsigned char b[4];
};
```

**第 1 次（2026-11-27）**

```
1. 00 00 10 41
2. 4byte
```

> **批改**：**對**。小端序：最低位址放最低位 byte，`00 00 10 41`；`sizeof` 4。
>
> **參考答案**【[第四節](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `00 00 10 41`。
> 2. `sizeof` 是 4。

#### struct 4-2. 【預測題】下面的程式想印出 `float 1.5`，實際印出 `int 1069547520`。指出錯的那一行，寫出改好的那一行。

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

**第 1 次（2026-11-27）**

```
1. v.kind = K_INT;
2. v.kind = K_FLOAT;
```

> **批改**：**對**。最後寫的是 `f`，`kind` 卻標成 `K_INT`；改成 `v.kind = K_FLOAT;`。
>
> **參考答案**【[第四節〈tagged union〉段落](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯在 `v.kind = K_INT;`：最後寫的是 `f`，`kind` 卻說是 `int`。
> 2. 改成 `v.kind = K_FLOAT;`。

### struct 5. 函式指標與操作表

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#5-函式指標與操作表)（11-24 第一次作答）

> 5-2、5-4 下次 11-28，今天不考。

5-3 用的 `devread.c`（筆記第七節，檔案：[`devread.c`](../small-project/s1-10-struct-fnptr/examples/devops/devread.c)）：有一張操作表，`main` 用 `find_dev` 在 `devices[]` 裡用 `strcmp` 找名字，找到那一列再呼叫 `dev->read(buf, sizeof(buf))`；`main` 和 `find_dev` 裡沒有任何裝置的名字。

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

#### struct 5-1. 【回想題】`int (*op)(int, int);` 和 `int *op(int, int);` 各宣告了什麼？各用一句話寫。

```
int (*op)(int, int); 宣告了函式指標 返回值 int, 參數 (int, int)
int *op(int, int); 宣告函式 返回值 int *,  參數 (int, int)
```

> **批改**：**對**。前者是函式指標，後者是回傳 `int *` 的函式宣告。
>
> **參考答案**【[第七節〈函式也有位址〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#函式也有位址)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `int (*op)(int, int);`：`op` 是指標，指向「收兩個 `int`、回傳 `int`」的函式。
> 2. `int *op(int, int);`：`op` 是函式（的宣告），回傳 `int *`。

#### struct 5-3. 【回想題】要加一個新裝置 `random`，要改哪幾個地方？列出來就好（不用寫程式碼）。

```
1. devices 增加random { .name = "random", .read = random_read}
2. 增加 size_t random_read(unsigned char *buf, size_t n) 這個function 的定義
```

> **批改**：**對**。寫 `random_read`、在 `devices[]` 加一列；只列這兩處，等於說了 `main`、`find_dev` 不用改。
>
> **參考答案**【[第七節〈操作表：裝滿函式指標的 `struct`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 寫一個 `random_read` 函式。
> 2. 在 `devices[]` 加一列 `{ .name = "random", .read = random_read }`；`main`、`find_dev` 都不用改。

#### struct 5-5. 【預測題】`indirect.c`（檔案：[`indirect.c`](../small-project/s1-10-struct-fnptr/examples/fnptr/indirect.c)）的 `dev_read`，`-O2` 編成下面的組合語言。兩個 `8` 各是哪個欄位的偏移？如果在 `struct ops` 的 `open` **前面**再加一個 `int (*close)(void);`，`jmp` 那一行會變成什麼？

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

**第 1 次（2026-11-27）**

```
1. movq 8(%rax), %rax: 這個是dev的ops
jmp	*8(%rax): 是 ops 的 read的偏移

2. 變成open
```

> **批改**：**不完整**。兩個 `8` 都對（`ops` 在 `struct dev` 的偏移、`read` 在 `struct ops` 的偏移），但第二問錯了：
>
> - 題目問的是**重新編譯之後** `jmp` 那一行變成什麼。`close` 加在最前面，佔偏移 0～7，`open` 被推到 8、`read` 被推到 16。`dev_read` 呼叫的還是 `read`，所以編譯器照新的偏移產生 `jmp *16(%rax)`（本機實測）。
> - 「變成 open」是把 `jmp *8(%rax)` 這一行當成**不會變**，再問偏移 8 現在放誰；但組合語言是編譯器照 `struct` 的定義算出來的，定義一改，偏移就跟著改。（只有「舊的 `.o` 沒重編、跟新的 `struct` 混著連」才會跳到 `open`，那是 ABI 不相容的 bug，不是這題問的。）
>
> **參考答案**【[第七節〈組合語言：間接呼叫 `call *`〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#組合語言間接呼叫-call-)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 第一個 `8` 是 `ops` 在 `struct dev` 的偏移；第二個 `8` 是 `read` 在 `struct ops` 的偏移。
> 2. 加了 `close` 之後變成 `jmp *16(%rax)`。

**自我練習**（不批改）

```
1.
第一個8是ops
第二個8是read

2. 
*16(%rax), read變成偏移16byte
```

### struct 6. 位元的位置與端序

> 盒子 2｜過去的作答：[quiz.md](../small-project/s1-10-struct-fnptr/quiz.md#6-位元的位置與端序)（11-24 第一次作答）

> 6-2、6-3 下次 11-28，今天不考。

```c
unsigned int x = 0x12345678;
unsigned int a = x & 0xff;
unsigned int b = *(unsigned char *)&x;
```

#### struct 6-1. 【預測題】在 x86（小端序）上，`a`、`b` 各是多少？

```
a = 0x78
b = 0x78
```

> **批改**：**對**。`a` 取值的低 8 位，`b` 讀最低位址那個 byte；小端序兩者碰巧都是 `0x78`。
>
> **參考答案**【[第十節第 1 章〈1-2〉](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-2-第幾位是值的概念低位址是記憶體的概念)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `a` = `0x78`，`b` = `0x78`。
