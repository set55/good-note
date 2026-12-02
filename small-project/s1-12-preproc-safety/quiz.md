# s1-12 自我測驗作答

> ⚠️ **這份測驗不在這裡寫，而且按節排進複習**（2026-12-01 使用者指定）：作業過關到哪一節，下面〈按節排進複習〉表裡那一節的測驗小題就在當天排進[複習排程](../../learning/複習排程.md)（盒子 1，隔天考），第一次作答在 [`review/`](../../review/README.md) 當天的複習檔裡。一節「完成」＝作業裡出處標了這一節的小題全部作答完、都是「對」或自我練習已過關（第 10 題寫程式不算）。下面的題目留著當目錄。
>
> 第 ① 站第 12 課的自我測驗。題目從筆記複製過來；參考答案寫在筆記每題下面（HTML 版預設收起）。
>
> **順序**：讀完筆記 → 寫[作業](./README.md) → 作業不對的小題練到過關 → 自我測驗排進複習。

## 按節排進複習

> 每次批改作業、判定自我練習過關時，Claude 重算這張表：「要過關的作業小題」全部過關，那一列的測驗小題就排進複習排程，狀態改成「已排 MM-DD」。

| 節 | 測驗小題 | 要過關的作業小題 | 狀態 |
|---|---|---|---|
| 第二節（巨集的四個陷阱） | 1-1、1-2、1-3、2-1、2-2、2-3 | 1-1、1-2、1-3、2-1、2-2 | 未排 |
| 第四節（GNU 擴充、編譯期型別檢查） | 7-1、7-2、7-3 | 4-1、4-2、9-1、9-2 | 未排 |
| 第五節（條件編譯） | 4-1、4-2、4-3 | 6-1、6-2 | 未排 |
| 第六節（`static inline`） | 3-1、3-2、3-3 | 5-1、5-2、5-3、5-4 | 未排 |
| 第七節（字串函式） | 5-1、5-2、5-3 | 7-1、7-2、7-3、7-4 | 未排 |
| 第八節（緩衝區溢位） | 6-1、6-2、6-3 | 7-4、8-1、8-2、8-3 | 未排 |

第三節（`#` 與 `##`）只有作業（3-1、3-2），沒有測驗小題。每個測驗小題的出處只有一節，所以不會有「要兩節都完成」的情況。作業 7-4 的出處是第七、八兩節，兩列都要它過關。

> 2026-12-02 作業修整：加了 4 個實測題（5-4、6-2、7-4，8-3 從解釋題改寫）；測驗裡的解釋題（1-3、3-3、4-3、6-3、7-3）排進複習之前改寫成 ①～④（`CLAUDE.md`〈⚠️ 不出解釋題〉）。

## 目錄

| 測驗 | 對應筆記 | 狀態 |
|---|---|---|
| [第 12 課：前處理器與安全的 C](#未答第-12-課前處理器與安全的-c) | [前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html#自我測驗) | 按節排進複習（見上表） |

---

## 未答：第 12 課：前處理器與安全的 C

> 題目來自 [前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html](../../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html)。
> 每題拆成小題（`N-M`），題目只寫一次，寫在小題的 `####` 標題裡；整題共用的程式碼附在大題開頭。
>
> **題目標籤**（2026-11-24 使用者指定）：【預測題】看程式推出結果，**不准**實際編譯執行；【回想題】寫出筆記教過的事實或機制，**不准**用終端機、闔上筆記寫；【實測題】可以（或必須）到終端機實際操作。
>
> 大多數小題只問**結果**（值、那一行、反例），寫幾個值或一兩行就好；寫著「哪一個機制？寫一句」的小題才寫理由，而且只要一句。

### 1. 巨集展開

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

#### 1-1. 【預測題】第 1、2 個 `printf` 各印多少？

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-2. 【預測題】只改 `HALF` 那一行，讓前兩行印出「把引數真的除以 2」的結果（8 與 20），寫出改好的那一行。

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-3. 【回想題】第 3 個 `printf` 的 `TRIPLE(k++)` 為什麼不能用？決定它出問題的是巨集的哪一個性質？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

### 2. 多個敘述的巨集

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

#### 2-1. 【預測題】不給任何參數執行（`./a.out`），印出哪幾行？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-2. 【預測題】把巨集改成 `#define LOG_AND_COUNT(msg)	{ puts(msg); count++; }`，再在 `LOG_AND_COUNT("got args");` 下面加兩行 `else` ／ `puts("no args");`。編譯的結果是什麼（成功，或錯在哪一行、錯誤訊息的意思）？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-3. 【預測題】只改巨集那一行，讓 2-2 的程式能編過、行為正確，寫出那一行。

**第 1 次（YYYY-MM-DD）**
```
```

### 3. 標頭檔裡的函式

`util.h` 被 `x.c`、`y.c` 兩個檔案 `#include`，兩個檔案都呼叫 `twice(3)`，用 `gcc -O0 x.c y.c -o app` 編譯連結。`util.h` 裡 `twice` 的定義分別寫成下面三種：

```c
/* A */ int twice(int v) { return v * 2; }
/* B */ inline int twice(int v) { return v * 2; }
/* C */ static inline int twice(int v) { return v * 2; }
```

> 3-3 用的 `nm` 類型字母對照表（完整的見[〈實用 C 工具〉第六節](../../html/c/實用C工具-常查的表放在同一頁.html#六nm-的符號類型字母tdbru全部-19-個)）：`T`／`t` 程式碼區（大寫全域、小寫 `static`）、`D`／`d` 已初始化資料、`B`／`b` 未初始化資料、`U` 未定義、`W`／`w` 弱符號。

#### 3-1. 【預測題】A、B、C 各是：成功，還是失敗？失敗的寫出是編譯還是連結失敗，以及錯誤的關鍵字（例如 `multiple definition`、`undefined reference`）。

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-2. 【預測題】B 改成用 `-O2` 編譯，結果會變嗎？

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-3. 【回想題】C 用 `-O0` 編譯後，`nm x.o | grep twice` 印出什麼類型字母？決定「兩個 `.o` 都有 `twice` 卻不會撞名」的是哪一件事？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

### 4. 條件編譯

用第五節的 `kconfig.h`（`IS_ENABLED` 從 kernel 摘出的那幾行），`net.c` 如下：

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

#### 4-1. 【預測題】分別用 `gcc net.c`、`gcc -DCONFIG_DEBUG=1 net.c`、`gcc -DCONFIG_DEBUG_MODULE=1 net.c` 編譯執行，各印出哪幾個字母？

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-2. 【預測題】把 `puts("A");` 和 `puts("C");` 都打錯成 `put("A");`、`put("C");`，用 `gcc -Wall net.c`（不定義任何 `CONFIG_`）編譯，哪一行會出現 `implicit declaration of function ‘put’`？

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-3. 【回想題】kernel 建議用 `if (IS_ENABLED(...))` 代替 `#ifdef`，決定它比較好的是哪一件事？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

### 5. 字串函式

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

#### 5-1. 【預測題】`strncpy` 之後，`a` 的 6 個 byte、`b` 的 6 個 byte 各是什麼（用字元或 `00` 寫，例如 `a b c 00 …`）？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-2. 【預測題】`printf` 印出什麼？`snprintf` 之後（`strlcpy` 之前）`c` 是什麼字串？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-3. 【預測題】對或錯：「`strlcpy` 回傳的值小於 `sizeof(c)`，就表示沒有截斷。」錯的話給一個反例。

**第 1 次（YYYY-MM-DD）**
```
```

### 6. 緩衝區溢位

某個程式的函式 `parse` 用 `-O0 -fno-stack-protector -no-pie` 編譯，開頭是：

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

#### 6-1. 【預測題】輸入從 `buf[0]` 開始寫，第幾個 byte 到第幾個 byte（從 0 算）會落在返回位址上？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-2. 【預測題】同一個程式改成 Ubuntu 預設選項重編（canary、PIE 都開），用 6-1 算出的攻擊輸入執行，程式在哪一個時間點、印出什麼訊息結束（寫出訊息的意思即可）？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-3. 【回想題】canary 擋得住「蓋返回位址」，決定它擋得住的是哪一件事？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

### 7. 編譯期的型別檢查

7-1 用的程式 `pairs.c`：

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

#### 7-1. 【預測題】`pairs.c` 印出哪 4 個數字？

**第 1 次（YYYY-MM-DD）**
```
```

#### 7-2. 【預測題】`gcc gm2.c && ./a.out` 印出什麼？`gcc -DSWAP gm2.c` 的結果是什麼（成功，或失敗的訊息意思）？

**第 1 次（YYYY-MM-DD）**
```
```

#### 7-3. 【回想題】`_Static_assert` 本身不能寫在運算式裡，`BUILD_BUG_ON_ZERO` 能放進 `GENMASK` 的加法裡，決定它能放進去的是哪一件事？寫一句。

**第 1 次（YYYY-MM-DD）**
```
```

