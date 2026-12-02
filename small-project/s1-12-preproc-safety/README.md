# s1-12：前處理器與安全的 C

> 對應課程：第 ① 站第 12 課（C 補完第四課，第 ① 站最後一課）
> 課程筆記：[前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html)
> 自我測驗：題目列在同資料夾的 [quiz.md](./quiz.md) 當目錄；照 11-30 的規則，作業過關那天整份排進複習，第一次作答在 `review/`。

## 說明

> **題目標籤**（2026-11-24 使用者指定）：每個小題的標題開頭標明能不能用終端機——【預測題】看程式推出結果（值、輸出、哪一行錯、對錯與反例），**不准**實際編譯執行；【回想題】寫出筆記教過的事實或機制，**不准**用終端機、闔上筆記寫；【實測題】題目給任務（和要用的程式），**不給指令**，用哪些終端機指令、哪個工具查由你自己決定，作答框**只寫答案**；**不用寫程式**（只有第 10 題專案要寫程式）。實測題放在同一大題的預測題後面：先寫完前面的預測題再做。

- 第 1～9 題不用寫程式，答案寫在作答框裡；第 10 題寫程式，放在 `hw10/`（資料夾自己建）。
- **第 10 題是不擋進度的小專案**（2026-12-01 規則）：作業過關只看第 1～9 題；第 10 題照[專案練習](../../learning/專案練習.md)慢慢寫，寫好說一聲，照四個階段批改。
- 編譯一律用 `gcc -Wall -Wextra`，**有警告就要處理**。
- **寫程式的題目，驗證由 Claude 執行**：題目列出要跑的指令，你只要寫好程式、說一聲；Claude 編譯、執行，把實際輸出貼在批改裡。

**題型**：大多數小題只問**結果**（值、那一行、輸出），寫幾個值或一兩行就好，**不用附理由**。預測錯了，原因由 Claude 在批改裡補。（2026-12-02 起不出解釋題：沒有要寫理由的小題。）錯誤訊息類的答案，**寫出意思就可以**，不必背原文。

每題都標了答案的來源：
- 【筆記第 X 節】：本課教過，回筆記那一節找；節名是連結，點了直接跳到那一節。
- 【新觀念，先猜】：還沒教過，寫下你的猜測就好，猜錯不算錯。（本份作業沒有這種題目。）

**怎麼作答**：每個小題下面有作答框，直接寫在裡面（把 `YYYY-MM-DD` 換成作答日期）。批改與參考答案寫在作答框正下方，不重答；不是「對」的小題要在自我練習框練到過關。

---

## 筆記的範例程式

課程筆記裡每個實驗的原始碼都放在 [`examples/`](./examples/)，一個實驗一個子資料夾。**它們是範例，不是作業**；作業寫在 `hw10/`。

| 資料夾 | 檔案 | 筆記裡的位置 | 示範什麼 |
|---|---|---|---|
| [`examples/macro/`](./examples/macro/) | [`square.c`](./examples/macro/square.c)、[`twice.c`](./examples/macro/twice.c)、[`dowhile.c`](./examples/macro/dowhile.c)、[`dowhile2.c`](./examples/macro/dowhile2.c)、[`dowhile3.c`](./examples/macro/dowhile3.c)、[`hash.c`](./examples/macro/hash.c)、[`variadic.c`](./examples/macro/variadic.c)、[`vaopt.c`](./examples/macro/vaopt.c)（第三節〈可變參數巨集〉C23 那一條的補充） | [第二節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#二巨集的四個陷阱)、[第三節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#三-與-把參數變成字串把兩段黏成一個名字) | 括號、參數算兩次、多敘述巨集與 `if`／`else`、`do { … } while (0)`；`#` 與 `##`；可變參數巨集 `__VA_ARGS__`、`##__VA_ARGS__`、`__VA_OPT__` |
| [`examples/gnu/`](./examples/gnu/) | [`safemax.c`](./examples/gnu/safemax.c)、[`mixmax.c`](./examples/gnu/mixmax.c)、[`attr.c`](./examples/gnu/attr.c)、[`noattr.c`](./examples/gnu/noattr.c)、[`generic.c`](./examples/gnu/generic.c)、[`unqual.c`](./examples/gnu/unqual.c)、[`sametype.c`](./examples/gnu/sametype.c)、[`assert.c`](./examples/gnu/assert.c)、[`genmask.c`](./examples/gnu/genmask.c) | [第四節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#四gnu-擴充typeofstatement-expression__attribute__) | `typeof`＋`({ … })` 只算一次的 `max`、`(void)(&_a == &_b)` 型別檢查、`__attribute__`；編譯期型別檢查：`_Generic`、`__unqual_scalar_typeof`、`__same_type`、`static_assert`、`container_of` 的檢查、`BUILD_BUG_ON_ZERO` 與 `GENMASK` |
| [`examples/config/`](./examples/config/) | [`kconfig.h`](./examples/config/kconfig.h)、[`feature.c`](./examples/config/feature.c)、[`typo.c`](./examples/config/typo.c)、[`isen.c`](./examples/config/isen.c) | [第五節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#五條件編譯ifdef-與-kernel-的-is_enabled) | `#ifdef` 與 `IS_ENABLED`；打錯字只有 `if (IS_ENABLED(...))` 抓得到 |
| [`examples/inline/`](./examples/inline/) | `plain/`、`inl/`、`sinl/` 各有 `main.c`、`a.c`、`util.h` | [第六節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#六標頭檔裡的函式為什麼一定是-static-inline) | 標頭檔裡的函式：不加、只加 `inline`、`static inline` |
| [`examples/string/`](./examples/string/) | [`over.c`](./examples/string/over.c)、[`ncpy.c`](./examples/string/ncpy.c)、[`trunc.c`](./examples/string/trunc.c)、[`overlap.c`](./examples/string/overlap.c)、[`cat.c`](./examples/string/cat.c) | [第七節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#七字串函式的陷阱) | `strcpy` 寫爆、`strncpy` 不補 `'\0'`、`snprintf`／`strlcpy` 的回傳值、`memcpy` 重疊；`strncat` 的 `n` 怎麼算、`strcat`／`sprintf`／`gets`／`printf(dev)` 的編譯警告 |
| [`examples/smash/`](./examples/smash/) | [`vuln.c`](./examples/smash/vuln.c)、[`aslr.c`](./examples/smash/aslr.c) | [第八節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#八緩衝區溢位蓋掉返回位址以及三道防線) | 蓋掉返回位址跳進 `secret`；ASLR 每次位址不同 |

---

## 1. 巨集展開：三個新巨集

1-1～1-3 共用的程式 `expand.c`：

```c
#include <stdio.h>

#define DOUBLE(x)	x + x
#define AREA(w, h)	(w * h)
#define ABS(x)		((x) < 0 ? -(x) : (x))

int main(void)
{
	int k = -3;
	int a;

	printf("%d\n", 3 * DOUBLE(4));
	printf("%d\n", AREA(2 + 1, 4));
	a = ABS(--k);
	printf("%d %d\n", a, k);
	return 0;
}
```

### 1-1. 【預測題】前兩個 `printf` 各印多少？【筆記[第二節〈陷阱 ①〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-①參數沒加括號整體沒加括號)】

**第 1 次（YYYY-MM-DD）**

```
```

### 1-2. 【預測題】第三個 `printf` 印出的 `a`、`k` 各是多少？【筆記[第二節〈陷阱 ②〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-②參數被算兩次)】

**第 1 次（YYYY-MM-DD）**

```
```

### 1-3. 【預測題】只改 `DOUBLE`、`AREA` 那兩行，讓前兩個 `printf` 印出「真的乘起來」的結果（24 與 12），寫出改好的兩行。【筆記[第二節〈陷阱 ①〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-①參數沒加括號整體沒加括號)】

**第 1 次（YYYY-MM-DD）**

```
```

---

## 2. 抓錯：`SWAP` 碰上 `if`／`else`

2-1、2-2 用的程式 `swap.c`（`./swap` 不帶參數時 `argc` 是 1）：

```c
#include <stdio.h>

#define SWAP(a, b, tmp)	tmp = a; a = b; b = tmp

int main(int argc, char **argv)
{
	int x = argc * 10, y = 15, t;

	(void)argv;
	if (x > y)
		SWAP(x, y, t);
	else
		puts("already sorted");
	printf("%d %d\n", x, y);
	return 0;
}
```

### 2-1. 【預測題】用 `gcc -Wall -Wextra swap.c -o swap` 編譯，結果是什麼？成功的話寫出 `./swap` 印什麼；失敗的話寫出錯在哪一行、錯誤的意思。【筆記[第二節〈陷阱 ③〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-③好幾個敘述的巨集碰到沒加大括號的-if)】

**第 1 次（YYYY-MM-DD）**

```
```

### 2-2. 【預測題】只改巨集那一行，讓程式編得過、行為正確。寫出改好的那一行，以及改好後 `./swap` 與 `./swap a b` 各印出什麼。【筆記[第二節〈陷阱 ③〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#陷阱-③好幾個敘述的巨集碰到沒加大括號的-if)】

**第 1 次（YYYY-MM-DD）**

```
```

---

## 3. `#` 與 `##`

3-1、3-2 用的程式 `hash2.c`：

```c
#include <stdio.h>

#define VERSION		3
#define STR(x)		#x
#define XSTR(x)		STR(x)
#define CHECK(cond)	do { if (!(cond)) printf("check failed: %s\n", #cond); } while (0)
#define REG(name)	static int reg_##name = 0x##name

REG(10);
REG(ff);

int main(void)
{
	printf("%s %s\n", STR(VERSION), XSTR(VERSION));
	CHECK(reg_10 + reg_ff == 0x100);
	CHECK(reg_ff > reg_10);
	printf("%d %d\n", reg_10, reg_ff);
	return 0;
}
```

### 3-1. 【預測題】執行後印出哪幾行？【筆記[第三節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#三-與-把參數變成字串把兩段黏成一個名字)】

**第 1 次（YYYY-MM-DD）**

```
```

### 3-2. 【預測題】`gcc -E -P hash2.c` 之後，`REG(ff);` 那一行變成什麼？【筆記[第三節](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#三-與-把參數變成字串把兩段黏成一個名字)】

**第 1 次（YYYY-MM-DD）**

```
```

---

## 4. kernel 式的 `max`：只算一次、型別要一樣

4-1、4-2 用的程式 `tmax.c`（每行前面的 `/* N */` 是行號，不是程式的一部分）：

```c
/*  1 */ #include <stdio.h>
/*  2 */ 
/*  3 */ #define max(a, b) ({				\
/*  4 */ 	typeof(a) _a = (a);			\
/*  5 */ 	typeof(b) _b = (b);			\
/*  6 */ 	(void)(&_a == &_b);			\
/*  7 */ 	_a > _b ? _a : _b;			\
/*  8 */ })
/*  9 */ 
/* 10 */ int main(void)
/* 11 */ {
/* 12 */ 	int i = 2;
/* 13 */ 	short s = 3;
/* 14 */ 	int m;
/* 15 */ 
/* 16 */ 	m = max(i++, 1);
/* 17 */ 	printf("%d %d\n", m, i);
/* 18 */ 	m = max(i, 7);
/* 19 */ 	m = max(i, 'a');
/* 20 */ 	m = max(i, 5u);
/* 21 */ 	m = max(i, s);
/* 22 */ 	printf("%d\n", m);
/* 23 */ 	return 0;
/* 24 */ }
```

### 4-1. 【預測題】第 17 行的 `printf` 印出什麼？【筆記[第四節〈實驗：每個參數只算一次的 `max`〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗每個參數只算一次的-max)】

**第 1 次（YYYY-MM-DD）**

```
```

### 4-2. 【預測題】用 `gcc -Wall -Wextra` 編譯，第 18～21 行的四個 `max` 裡，哪幾行會出現 `comparison of distinct pointer types lacks a cast`（兩個指標型別不同）的警告？寫出行號。【筆記[第四節〈實驗：`(void)(&_a == &_b)` 是型別檢查〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗void_a--_b-是型別檢查)；[第 2 課延伸提問〈字元常數〉](../../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html#三c-的字元常數單引號而且型別是-int)】

**第 1 次（YYYY-MM-DD）**

```
```

---

## 5. 標頭檔裡的函式：另外兩種寫法

5-1 用的檔案：`util.h` 被 `a.c`、`b.c` 兩個檔案 `#include`，`a.c` 有呼叫 `is_even`，`b.c` 沒有呼叫。

```c
/* util.h */
#ifndef UTIL_H
#define UTIL_H

static int is_even(int v)
{
	return v % 2 == 0;
}

#endif
```

```c
/* a.c */
#include "util.h"

int a_check(int v)
{
	return is_even(v);
}
```

```c
/* b.c */
#include "util.h"

int b_answer(void)
{
	return 42;
}
```

5-2、5-3 用的檔案：另一個專案，`util.h` 改成只寫 `inline`，`a.c` 多了一行 `extern inline` 宣告：

```c
/* util.h */
#ifndef UTIL_H
#define UTIL_H

inline int is_even(int v)
{
	return v % 2 == 0;
}

#endif
```

```c
/* a.c */
#include "util.h"

extern inline int is_even(int v);

int a_check(int v)
{
	return is_even(v);
}
```

```c
/* main.c */
#include <stdio.h>
#include "util.h"

int a_check(int v);

int main(void)
{
	printf("%d %d\n", is_even(4), a_check(7));
	return 0;
}
```

5-3 用的 `nm` 類型字母對照表（完整的見[〈實用 C 工具〉第六節](../../html/c/實用C工具-常查的表放在同一頁.html#六nm-的符號類型字母tdbru全部-19-個)）：`T`／`t` 程式碼區（大寫全域、小寫 `static`）、`D`／`d` 已初始化資料、`B`／`b` 未初始化資料、`U` 未定義、`W`／`w` 弱符號；`nm` 沒有印出這個名字，就是 `.o` 裡沒有這個符號。

### 5-1. 【預測題】`gcc -Wall -Wextra -c a.c b.c` 會出現什麼警告？是編譯哪一個檔案時出現的？（沒有警告就寫「沒有」）【筆記[第六節〈實驗：同一個函式，三種寫法放進標頭檔〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個函式三種寫法放進標頭檔)】

**第 1 次（YYYY-MM-DD）**

```
```

### 5-2. 【預測題】`gcc -Wall -Wextra -O0 main.c a.c -o app` 成功還是失敗？成功的話 `./app` 印什麼？【筆記[第六節〈實驗：同一個函式，三種寫法放進標頭檔〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個函式三種寫法放進標頭檔)】

**第 1 次（YYYY-MM-DD）**

```
```

### 5-3. 【預測題】`-O0` 編出來的 `main.o`、`a.o`，`nm` 印出的 `is_even` 各是什麼類型字母（沒有就寫「沒有」）？【筆記[第六節〈實驗：同一個函式，三種寫法放進標頭檔〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個函式三種寫法放進標頭檔)】

**第 1 次（YYYY-MM-DD）**

```
```

---

### 5-4. 【實測題】（先寫完 5-1）用 5-1 的三個檔案（`static int is_even` 的 `util.h`、`a.c`、`b.c`），把 `a.c`、`b.c` 分別用 `-O0` 和 `-O2` 編成目的檔（`.o`）。四個目的檔裡各有沒有 `is_even` 這個符號？有的話類型字母是什麼？【筆記[第六節〈實驗：同一個函式，三種寫法放進標頭檔〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個函式三種寫法放進標頭檔)】

**第 1 次（YYYY-MM-DD）**

```
```

## 6. 條件編譯：`#if` 的層級與 `IS_MODULE`

6-1 用的程式 `level.c`，`kconfig.h` 就是筆記第五節那份（從 kernel 摘出的 `IS_ENABLED`；`IS_MODULE(option)` 是看 `option_MODULE` 有沒有定義成 1）：

```c
#include <stdio.h>
#include "kconfig.h"

int main(void)
{
#if CONFIG_LEVEL >= 2
	puts("verbose");
#elif defined(CONFIG_LEVEL)
	puts("quiet");
#else
	puts("off");
#endif
	if (IS_MODULE(CONFIG_NET))
		puts("net as module");
	if (IS_ENABLED(CONFIG_NET))
		puts("net on");
	return 0;
}
```

### 6-1. 【預測題】下面四種編譯方式各印出哪幾行？① `gcc level.c` ② `gcc -DCONFIG_LEVEL=1 -DCONFIG_NET_MODULE=1 level.c` ③ `gcc -DCONFIG_LEVEL=3 -DCONFIG_NET=1 level.c` ④ `gcc -DCONFIG_LEVEL -DCONFIG_NET_MODULE level.c`【筆記[第五節〈文法：七個指示詞〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#文法七個指示詞)；[第五節〈實驗：同一個開關，兩種寫法〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗同一個開關兩種寫法)】

**第 1 次（YYYY-MM-DD）**

```
```

---

### 6-2. 【實測題】gcc 自己預先定義了一批巨集（`#if`、`#ifdef` 可以拿來判斷）。(1) 本機的 gcc 不加任何選項時，一共預先定義了幾個巨集？`__x86_64__`、`__SIZEOF_LONG__` 各定義成什麼？(2) 加 `-O2` 之後，多了哪兩個巨集、少了哪一個？【筆記[第五節〈文法：七個指示詞〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#文法七個指示詞)；[第九節〈`gcc`：本課用到的選項〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#gcc本課用到的選項)】

**第 1 次（YYYY-MM-DD）**

```
```

## 7. 字串函式：`strncpy`、`snprintf`、`strlcpy`

7-1～7-3 用的程式 `str.c`（`dump` 把每個 byte 用十六進位印出來）：

```c
#include <stdio.h>
#include <string.h>

static void dump(const char *name, const char *p, size_t n)
{
	printf("%s:", name);
	for (size_t i = 0; i < n; i++)
		printf(" %02x", (unsigned char)p[i]);
	putchar('\n');
}

int main(void)
{
	char d[5], e[5];
	int n;
	size_t m;

	memset(e, '#', sizeof(e));
	strncpy(e, "linux", sizeof(e));
	dump("e", e, sizeof(e));

	n = snprintf(d, sizeof(d), "%s-%d", "cpu", 42);
	printf("n = %d, d = \"%s\"\n", n, d);

	m = strlcpy(d, "ab", sizeof(d));
	printf("m = %zu\n", m);
	dump("d", d, sizeof(d));
	return 0;
}
```

7-4 用的程式 `tag.c`（`memcpy` 照參數的長度複製，`tag` 只有 6 byte）：

```c
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
	char tag[6];

	if (argc < 2)
		return 1;
	memcpy(tag, argv[1], strlen(argv[1]) + 1);
	printf("tag = %s\n", tag);
	return 0;
}
```

### 7-1. 【預測題】`e` 的 5 個 byte 是什麼（用字元或 `00` 寫，例如 `l i 00 …`）？【筆記[第七節〈實驗：`strncpy` 的兩個怪行為〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗strncpy-的兩個怪行為)】

**第 1 次（YYYY-MM-DD）**

```
```

### 7-2. 【預測題】`n` 是多少？`snprintf` 之後 `d` 是什麼字串？【筆記[第七節〈實驗：`snprintf` 與 `strlcpy` 的回傳值能抓到截斷〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗snprintf-與-strlcpy-的回傳值能抓到截斷)】

**第 1 次（YYYY-MM-DD）**

```
```

### 7-3. 【預測題】`m` 是多少？`strlcpy` 之後 `d` 的 5 個 byte 是什麼？【筆記[第七節〈總表〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#總表)；[第七節〈實驗：`snprintf` 與 `strlcpy` 的回傳值能抓到截斷〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗snprintf-與-strlcpy-的回傳值能抓到截斷)】

**第 1 次（YYYY-MM-DD）**

```
```

---

### 7-4. 【實測題】`tag.c` 用三種方式編譯：① `-O0` ② `-O2` ③ `-O2 -U_FORTIFY_SOURCE`（`-U` 取消 Ubuntu 在 `-O1` 以上自動加的 `_FORTIFY_SOURCE`）。三個執行檔都用參數 `abcdefghijkl` 執行：各印出哪幾行？結束狀態各是多少？（結束狀態的意思查[〈實用 C 工具〉第七節](../../html/c/實用C工具-常查的表放在同一頁.html#七結束狀態與訊號編號01125126127128n)）【筆記[第七節〈實驗：`strcpy` 寫爆 8 byte 的陣列〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#實驗strcpy-寫爆-8-byte-的陣列)；[第八節〈防線一：canary（堆疊保護）〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#防線一canary堆疊保護)】

**第 1 次（YYYY-MM-DD）**

```
```

## 8. 從組合語言算出返回位址在哪

8-1～8-3 用的程式 `login.c`；8-1、8-2 用 `gcc -O0 -fno-stack-protector -no-pie` 編譯（`read` 故意寫成最多讀 128 byte，`user` 只有 24 byte）：

```c
#include <stdio.h>
#include <unistd.h>

static void login(void)
{
	long tries = 0;
	char user[24];
	ssize_t n;

	n = read(STDIN_FILENO, user, 128);
	tries++;
	printf("%zd %ld\n", n, tries);
}

int main(void)
{
	login();
	return 0;
}
```

`login` 的組合語言（`objdump -d --no-show-raw-insn`，註解是 Claude 加的）：

```asm
login:
	endbr64
	push   %rbp                 # 推舊的 %rbp
	mov    %rsp,%rbp
	sub    $0x30,%rsp
	movq   $0x0,-0x8(%rbp)      # tries = 0
	lea    -0x30(%rbp),%rax     # read 的第 2 個參數：user 的位址
	mov    $0x80,%edx           # 第 3 個參數：128
	mov    %rax,%rsi
	mov    $0x0,%edi            # 第 1 個參數：0（標準輸入）
	call   read
	mov    %rax,-0x10(%rbp)     # n = read 的回傳值
	addq   $0x1,-0x8(%rbp)      # tries++
	mov    -0x8(%rbp),%rdx
	mov    -0x10(%rbp),%rax
	mov    %rax,%rsi
	lea    格式字串,%rax
	mov    %rax,%rdi
	mov    $0x0,%eax
	call   printf
	nop
	leave
	ret
```

### 8-1. 【預測題】輸入從 `user[0]` 開始寫（從 0 算），第幾到第幾個 byte 會落在 `tries` 上？第幾到第幾個 byte 會落在返回位址上？【筆記[第八節〈堆疊上，陣列的「後面」是返回位址〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#堆疊上陣列的後面是返回位址)】

**第 1 次（YYYY-MM-DD）**

```
```

### 8-2. 【預測題】輸入是 48 個 `A`（`0x41`），`printf` 印出的 `tries`（用十六進位寫）是多少？【筆記[第八節〈堆疊上，陣列的「後面」是返回位址〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#堆疊上陣列的後面是返回位址)】

**第 1 次（YYYY-MM-DD）**

```
```

### 8-3. 【實測題】（2026-12-02 改寫：不出解釋題）改用 `-fno-stack-protector`、其他照 Ubuntu 預設（PIE 開著）編譯 `login.c`（編譯時的 `-Wstringop-overflow` 警告是故意的；程式執行後會停在 `read` 等輸入，按 Enter 結束）。(1) `login` 這個函式在執行檔裡的位址是多少？(2) 執行兩次，每次程式（`login` 執行檔）在記憶體裡的載入開頭位址各是多少？一樣嗎？(3) 第一次執行時，`login` 這個函式真正在哪個位址（十六進位）？【筆記[第八節〈防線二：ASLR（位址空間配置隨機化）〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#防線二aslr位址空間配置隨機化)】

**第 1 次（YYYY-MM-DD）**

```
```

---

## 9. 編譯期的型別檢查：`_Generic` 與 `static_assert`

### 9-1. 【預測題】下面的程式印出哪 6 個字元？【筆記[第四節〈編譯期的型別檢查〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#編譯期的型別檢查_generic__same_typestatic_assert)；[第 9 課第六節〈整數提升〉](../../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#六整數提升比-int-小的先變成-int)】

```c
#include <stdio.h>

#define KIND(x) _Generic((x),		\
	int:		'i',		\
	unsigned int:	'u',		\
	long:		'l',		\
	double:		'd',		\
	default:	'?')

int main(void)
{
	short s = 1;
	unsigned char uc = 200;
	unsigned int u = 1;
	float f = 1.0f;

	printf("%c%c%c%c%c%c\n", KIND(s), KIND(uc + 1), KIND(u + 1),
	       KIND(u + 1L), KIND(f), KIND(f * 2.0));
	return 0;
}
```

**第 1 次（YYYY-MM-DD）**

```
```

### 9-2. 【預測題】下面的程式用 `gcc -Wall -Wextra rec.c` 編譯，結果是什麼？編譯失敗的話寫出是第幾行、印出的訊息是什麼（寫出意思即可）；成功的話寫出印什麼。（`static_assert` 照抄 kernel 的定義；每行前面的 `/* N */` 是行號，不是程式的一部分）【筆記[第四節〈編譯期的型別檢查〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#編譯期的型別檢查_generic__same_typestatic_assert)；[第 10 課〈對齊規則〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)】

```c
/*  1 */ #include <stddef.h>
/*  2 */ #include <stdio.h>
/*  3 */ 
/*  4 */ #define static_assert(expr, ...) __static_assert(expr, ##__VA_ARGS__, #expr)
/*  5 */ #define __static_assert(expr, msg, ...) _Static_assert(expr, msg)
/*  6 */ 
/*  7 */ struct rec {
/*  8 */ 	short id;
/*  9 */ 	char flag;
/* 10 */ 	long val;
/* 11 */ };
/* 12 */ 
/* 13 */ static_assert(sizeof(struct rec) == 11);
/* 14 */ static_assert(offsetof(struct rec, val) == 8, "val must start at 8");
/* 15 */ 
/* 16 */ int main(void)
/* 17 */ {
/* 18 */ 	printf("%zu\n", sizeof(struct rec));
/* 19 */ 	return 0;
/* 20 */ }
```

**第 1 次（YYYY-MM-DD）**

```
```

---

## 10. `my_strscpy`：照 kernel 規格寫一個安全的字串複製

> 不擋進度的小專案（見上面〈說明〉）。程式寫在 `hw10/strscpy.c`。

**規格**：

1. 寫一個函式 `ssize_t my_strscpy(char *dst, const char *src, size_t size);`，行為照 kernel 的 `strscpy`（[第七節〈總表〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#總表)）：
   - 把 `src` 複製進 `dst`，最多複製 `size - 1` 個字元，**`size` > 0 時 `dst` 一定以 `'\0'` 結尾**；
   - 沒截斷：回傳複製了幾個字元（不含 `'\0'`）；
   - 截斷了，或 `size` 是 0：回傳 `-E2BIG`（`<errno.h>`，本機是 7）；`size` 是 0 時**不能寫** `dst`；
   - 最多只讀 `src` 的前 `size` 個 byte（`src` 可能沒有 `'\0'`，不能先 `strlen(src)`）；
   - 不能呼叫 `strcpy`、`strncpy`、`strlcpy`、`snprintf`、`strlen`、`memcpy`。
2. `main` 的用法：`./strscpy <size> <src>`
   - `size` 是 0～16 的十進位整數；`dst` 是一個 16 byte 的 `char` 陣列，呼叫前先把 16 個 byte 都填成 `'#'`（`0x23`）；
   - 印一行：`ret=<回傳值> dst=<dst 的前 size 個 byte，每個用兩位小寫十六進位，用一個空白隔開>`，`size` 是 0 時 `dst=` 後面什麼都沒有；結束狀態 0；
   - 參數個數不對、`size` 不是 0～16 的十進位整數（含空字串、多餘字元、負數）：在 stderr 印 `usage: <程式名> <size 0-16> <src>`，結束狀態 1，stdout 不印任何東西。
3. 用 `gcc -Wall -Wextra -O2` 編譯，零警告。

**驗證**（Claude 執行，你不必跑）：

```sh
./strscpy 8 eth0; echo "exit=$?"
./strscpy 5 eth0; echo "exit=$?"
./strscpy 4 eth0; echo "exit=$?"
./strscpy 1 eth0; echo "exit=$?"
./strscpy 0 eth0; echo "exit=$?"
./strscpy 6 ''; echo "exit=$?"
./strscpy 17 x; echo "exit=$?"
./strscpy; echo "exit=$?"
```

前兩行的正確輸出（示範格式）：

```text
ret=4 dst=65 74 68 30 00 23 23 23
exit=0
ret=4 dst=65 74 68 30 00
exit=0
```

### 10-1. 【實測題】寫好 `hw10/strscpy.c`，寫好說一聲。【規格；筆記[第七節〈總表〉](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#總表)】

**第 1 次（YYYY-MM-DD）**

```
```

