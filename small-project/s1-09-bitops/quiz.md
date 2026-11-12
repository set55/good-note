# s1-09 自我測驗作答

> 第 ① 站第 9 課的自我測驗寫在這裡。題目從筆記複製過來；批改完後，最新版的參考答案也寫在筆記每題下面。
>
> **怎麼寫**：直接在每題下面的空白區塊裡作答，**闔上筆記、用自己的話**（把 `YYYY-MM-DD` 換成作答日期）。寫完跟 Claude 說「幫我批改」。
> 批改與參考答案會寫在你的答案下方，**不重答**：不是「對」的小題要在批改下方的自我練習框重寫，練到 Claude 判定算對才過關；全部過關後整份才進複習排程。
>
> **複習**：間隔複習的作答寫在 repo 根目錄的 [`review/`](../../review/README.md)（每天一個檔），排程見 [複習排程](../../learning/複習排程.md)。本檔只放第一次作答。
>
> **順序**：讀完筆記 → 寫[作業](./README.md) → 作業不對的小題練到過關 → 再寫這份測驗。

## 目錄

| 測驗 | 對應筆記 | 狀態 |
|---|---|---|
| [第 9 課：位元運算與型別轉換](#未答第-9-課位元運算與型別轉換) | [位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數](../../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#自我測驗) | 未答 |

---

## 未答：第 9 課：位元運算與型別轉換

> 題目來自 [位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html](../../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html)。
> 每題拆成小題（`N-M`），每個小題各有一個作答框；題目用到的程式碼附在每個大題的開頭。批改寫在該小題的作答框正下方。

### 1. `~` 一個 `unsigned char`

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

#### 1-1. 為什麼 `if` 永遠不成立？

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-2. gcc 的警告 `comparison of promoted bitwise complement of an unsigned value with constant` 裡的 promoted 指的是什麼？

**第 1 次（YYYY-MM-DD）**
```
```

#### 1-3. 要怎麼改才對？

**第 1 次（YYYY-MM-DD）**
```
```

### 2. 右移與除以 2

下面三個函式的 `-O2` 組合語言如下（編譯：`gcc -O2 -S -fno-asynchronous-unwind-tables rshift.c`；`endbr64` 已省略；檔案：[`rshift.c`](./examples/shift/rshift.c)）。

```c
int sar1(int x) { return x >> 1; }
unsigned int shr1(unsigned int x) { return x >> 1; }
int div2(int x) { return x / 2; }
```

```asm
sar1:
	movl	%edi, %eax        # %eax = x
	sarl	%eax              # 算術右移 1 位
	ret
shr1:
	movl	%edi, %eax        # %eax = x
	shrl	%eax              # 邏輯右移 1 位
	ret
div2:
	movl	%edi, %eax        # %eax = x
	shrl	$31, %eax         # %eax = x 的最高位移到最低位
	addl	%edi, %eax        # %eax = %eax + x
	sarl	%eax              # 算術右移 1 位
	ret
```

#### 2-1. `sar1(-7)` 和 `div2(-7)` 各回傳多少？為什麼不一樣？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-2. 為什麼 `div2` 比 `sar1` 多了 `shrl $31` 和 `addl` 兩行？

**第 1 次（YYYY-MM-DD）**
```
```

#### 2-3. 為什麼 `shr1` 用的是 `shrl` 而不是 `sarl`？

**第 1 次（YYYY-MM-DD）**
```
```

### 3. 情境：驅動程式裡的忙碌檢查

你在讀一段驅動程式，看到下面的判斷，作者想在「裝置沒有忙碌」時才送下一個命令。

```c
#define DEV_BUSY	(1u << 4)

	if (status & DEV_BUSY == 0)
		send_next_command();
```

#### 3-1. 這段程式在 `status` 是 0（不忙）和 `0x10`（忙）時各會怎麼走？為什麼？

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-2. 要怎麼改？

**第 1 次（YYYY-MM-DD）**
```
```

#### 3-3. 如果要把「忙不忙」存成 0 或 1 的整數，為什麼要寫 `!!(status & DEV_BUSY)` 而不是 `status & DEV_BUSY`？

**第 1 次（YYYY-MM-DD）**
```
```

### 4. `1 << 32`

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

#### 4-1. 為什麼兩個結果不一樣？

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-2. 為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

**第 1 次（YYYY-MM-DD）**
```
```

#### 4-3. 寫位元運算為什麼建議用無號型別（例如 kernel 的 `BIT(nr)` 用 `UL(1)`）？

**第 1 次（YYYY-MM-DD）**
```
```

### 5. 浮點數

`float` 存 16777216.0f 和 16777217.0f 會得到同樣的 32 個位元（`0x4b800000`）；`0.1f` 印 20 位小數是 `0.10000000149011611938`。

#### 5-1. 為什麼 16777217 存不進去？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-2. `0.1f` 為什麼不是 0.1？

**第 1 次（YYYY-MM-DD）**
```
```

#### 5-3. kernel 為什麼在 x86 上用 `-mno-sse -mno-80387` 這類選項編譯，不讓 gcc 產生浮點指令？

**第 1 次（YYYY-MM-DD）**
```
```

### 6. 情境：`st_mode` 的類型欄位與權限位元（11-11 課後討論第 2 章追加）

（2026-11-11 課後討論第 2 章延伸）情境題：用 `lstat` 讀到某個檔案的 `st_mode`，存在 `unsigned int m` 裡，`m` 是 `0120777`。用到的定義如下（[第十節第 2 章](../../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)）：

```c
/* 本機 /usr/include/linux/stat.h 的定義（節錄） */
#define S_IFMT  00170000
#define S_IFLNK	 0120000
#define S_IFREG  0100000
#define S_ISREG(m)	(((m) & S_IFMT) == S_IFREG)
#define S_IRWXU 00700
#define S_IRUSR 00400
```

#### 6-1. `m & S_IFMT` 是多少（用八進位寫）？這是哪一種檔案？為什麼要先 `& S_IFMT` 再看？

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-2. 同學判斷「是不是一般檔案」寫成 `if (m & S_IFREG)`，這個 `m` 會不會成立？為什麼這樣寫是錯的、`S_ISREG` 的寫法是對的？（從「`S_IFMT` 是遮罩、`S_IFREG` 是類型欄位的一個值」說明）

**第 1 次（YYYY-MM-DD）**
```
```

#### 6-3. `m & S_IRWXU`、`m & S_IRUSR` 各是多少？為什麼判斷「擁有者能不能讀」可以直接看 `m & S_IRUSR` 是不是 0，判斷類型卻不行？

**第 1 次（YYYY-MM-DD）**
```
```
