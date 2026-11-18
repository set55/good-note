# s1-10：`struct`、`union`、`enum`、`const` 與函式指標

> 對應課程：第 ① 站第 10 課（C 補完第二課）
> 課程筆記：[struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html)
> 自我測驗：寫在同資料夾的 [quiz.md](./quiz.md)

## 說明

- 每一題一個資料夾（`hw1/`～`hw4/`），程式檔自己建。
- 編譯一律用 `gcc -Wall -Wextra`，**有警告就要處理**。
- **寫程式的題目，驗證由 Claude 執行**：題目列出要跑的指令，你只要寫好程式、說一聲；Claude 編譯、執行，把實際輸出貼在批改裡。先過規格，再評 good taste（`CLAUDE.md`「批改」的四個階段）。
- 寫程式的題目排在最後（第 4 題）；第 1～3 題不用寫程式。

**題型**（2026-11-18 照新題型重出）：大多數小題只問**結果**（值、那一行、偏移、輸出），寫幾個值或一兩行就好，**不用附理由**；寫著「哪一個機制？寫一句」的小題才寫理由，而且只要一句。預測錯了，原因由 Claude 在批改裡補。

每題都標了答案的來源：
- 【筆記第 X 節】：本課教過，回筆記那一節找。
- 【新觀念，先猜】：還沒教過，寫下你的猜測就好，猜錯不算錯。

**「先預測」的題目，一定要先把預測寫進作答框，再執行。** 預測錯了沒關係，批改時會講原因。

**怎麼作答**：每個小題下面有作答框，直接寫在裡面（把 `YYYY-MM-DD` 換成作答日期）。程式碼寫在 `hw4/` 的 `.c` 檔裡。批改與參考答案寫在作答框正下方，不重答。

---

## 筆記的範例程式

課程筆記裡每個實驗的原始碼都放在 [`examples/`](./examples/)，一個實驗一個子資料夾。**它們是範例，不是作業**；作業寫在 `hw1/`～`hw4/`。

| 資料夾 | 檔案 | 筆記裡的位置 | 示範什麼 |
|---|---|---|---|
| [`examples/layout/`](./examples/layout/) | [`layout.c`](./examples/layout/layout.c) | [第二節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#實驗同樣四個欄位換個順序就差-8-byte)〈實驗：同樣四個欄位，換個順序就差 8 byte〉 | `offsetof`、`_Alignof`、padding 在哪裡、由大排到小省 8 byte、`-Wpadded` |
| [`examples/packed/`](./examples/packed/) | [`packed.c`](./examples/packed/packed.c) | [第二節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)〈尾巴的 padding 是為了陣列〉 | 尾巴 padding 讓陣列元素對齊；`packed` 與 `-Waddress-of-packed-member` |
| [`examples/bitfield/`](./examples/bitfield/) | [`bitfield.c`](./examples/bitfield/bitfield.c) | [第二節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#位元欄位讓編譯器替你做位移與遮罩)〈位元欄位〉 | 用位元欄位拼出 `st_mode` 的 `0100754`；放不下的值被截斷 |
| [`examples/access/`](./examples/access/) | [`access.c`](./examples/access/access.c)、[`main.c`](./examples/access/main.c)、[`set_group.gdb`](./examples/access/set_group.gdb) | [第三節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位) | `4(%rdi)`、傳值的 `struct` 在暫存器裡、`struct` 陣列的定址、位元欄位的讀—改—寫；`main.c`＋`set_group.gdb`：[第十節第 2 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#2-set_group-的組合語言逐條看讀改寫的-6-步與每一步的值) 用 gdb 逐條印出 `set_group` 每一步的值 |
| [`examples/union/`](./examples/union/) | [`union.c`](./examples/union/union.c) | [第四節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法) | 成員共用位址；`float` 的位元；tagged union |
| [`examples/enum/`](./examples/enum/) | [`enum.c`](./examples/enum/enum.c) | [第五節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#enum一組有名字的-int-常數) | 列舉值、`-Wswitch`、C 不檢查範圍 |
| [`examples/const/`](./examples/const/) | [`constbad.c`](./examples/const/constbad.c)、[`qualifier.c`](./examples/const/qualifier.c)、[`castaway.c`](./examples/const/castaway.c) | [第六節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#六const-與-volatile) | 四種 `const` 宣告各擋什麼；`-Wdiscarded-qualifiers`；拿掉 `const` 的 UB 在 `-O0`／`-O2` 不同 |
| [`examples/volatile/`](./examples/volatile/) | [`volatile.c`](./examples/volatile/volatile.c) | [第六節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#volatile每一次讀寫都要真的去碰記憶體)〈`volatile`〉 | 有沒有 `volatile` 的等待迴圈與重複寫入 |
| [`examples/merge/`](./examples/merge/) | [`merge.c`](./examples/merge/merge.c) | [第十節第 3 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)〈3-1〉 | 一般變數的兩次讀、兩次 `+1` 被合併，`volatile` 不會 |
| [`examples/lostinc/`](./examples/lostinc/) | [`lostinc.c`](./examples/lostinc/lostinc.c) | [第十節第 3 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)〈3-2〉 | 兩條執行緒各 `vcount++` 100 萬次，結果不到 200 萬：`volatile` 不保證原子性 |
| [`examples/storebuf/`](./examples/storebuf/) | [`sb.c`](./examples/storebuf/sb.c)、[`sb_fence.c`](./examples/storebuf/sb_fence.c) | [第十節第 3 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#3-volatile-不做什麼不能合併不保證原子性不保證多核心之間的順序)〈3-3〉 | 寫入緩衝區讓「先寫後讀」兩邊都讀到 0；加記憶體屏障後變 0 次 |
| [`examples/fnptr/`](./examples/fnptr/) | [`fnptr.c`](./examples/fnptr/fnptr.c)、[`badcmp.c`](./examples/fnptr/badcmp.c)、[`indirect.c`](./examples/fnptr/indirect.c) | [第七節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#七函式指標與操作表) | 函式指標的宣告與呼叫、`qsort` 的比較函式、相減會溢位、`call *`／`jmp *` |
| [`examples/devops/`](./examples/devops/) | [`devread.c`](./examples/devops/devread.c) | [第七節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#操作表裝滿函式指標的-struct)〈操作表〉 | 模仿 `/dev/zero`、`/dev/null` 的操作表 |
| [`examples/endian-mask/`](./examples/endian-mask/) | [`value_bytes.c`](./examples/endian-mask/value_bytes.c)、[`lowbyte.c`](./examples/endian-mask/lowbyte.c) | [第十節第 1 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#1-描述硬體暫存器是什麼遮罩看的是值不是位址所以不受端序影響)〈課後討論〉 | 遮罩對值運算、不受端序影響；透過指標讀最低位址的 byte 才受端序影響；`movl`＋`movzbl %al` vs `movzbl (位址)` |
| [`examples/constops/`](./examples/constops/) | [`poke.c`](./examples/constops/poke.c) | [第十節第 4 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#4-操作表的-const-加在哪放在哪加在變數上載入後才變唯讀)〈課後討論〉 | 硬改 `const` 操作表的函式指標：PIE 下表在 `.data.rel.ro`、RELRO 後唯讀 → segfault；拿掉 `const` 就被改掉；`-fno-pie -no-pie` 時在 `.rodata` |

---

## 1. 手算一個封包 `struct` 的版面

不用寫程式。下面的 `struct` 在本機（x86-64）編譯：

```c
struct pkt {
	char flag;
	long seq;
	short len;
	char kind;
	int crc;
};
```

### 1-1. 先預測：每個欄位的偏移（`offsetof`）是多少？`sizeof(struct pkt)` 是多少？哪裡補了 padding、各補幾 byte？【筆記第二節〈對齊規則〉、〈實驗：同樣四個欄位，換個順序就差 8 byte〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 1-2. 重排欄位讓 `sizeof` 最小：寫出你的順序、新的偏移與 `sizeof`。`struct pkt arr[3]` 重排前後各佔幾 byte？【筆記第二節】

**第 1 次（YYYY-MM-DD）**
```
```

### 1-3. 原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？跟 1-2 重排的結果比，讓 kernel 選擇重排而不是 `packed` 的是哪一個代價？寫一句。【筆記第二節〈尾巴的 padding 是為了陣列；`packed` 拿掉 padding 的代價〉】

寫完 1-1～1-3 跟 Claude 說，Claude 會用 `offsetof`／`sizeof` 實際印出來對答案。

**第 1 次（YYYY-MM-DD）**
```
```

---

## 2. 讀宣告：`const` 與函式指標

不用寫程式。

### 2-1. 用中文說出下面每一行宣告的 `x1`～`x7` 是什麼；有 `const` 的，說出「`xN = …` 行不行」「`*xN = …` 行不行」。【筆記第六節〈`const`：不能透過這個名字寫〉、第七節〈函式也有位址〉】

```c
const char *x1;
char *const x2 = buf;
const char *const x3 = buf;
char const *x4;
int (*x5)(const char *);
int *x6(const char *);
void (*x7[4])(int);
```

（`buf` 是某個 `char` 陣列；`x7` 那一行從名字往外讀：先往右，碰到括號再往左。）

**第 1 次（YYYY-MM-DD）**
```
```

### 2-2. 先預測：下面用 `gcc -Wall -Wextra len.c -o len` 編譯，A～D 哪幾行會有警告？警告說的是什麼（一句話）？再寫一句：決定「把 `char *` 交給 `const char *` 參數沒事」的是哪一條規則？【筆記第六節〈函式參數的 `const`：給呼叫者的承諾〉】

```c
#include <stddef.h>

size_t my_len(char *s)
{
	size_t n = 0;

	while (s[n])
		n++;
	return n;
}

size_t c_len(const char *s)
{
	size_t n = 0;

	while (s[n])
		n++;
	return n;
}

int main(void)
{
	const char *name = "abc";
	char buf[] = "xyz";
	size_t t = 0;

	t += my_len(name);	/* A */
	t += my_len(buf);	/* B */
	t += c_len(name);	/* C */
	t += c_len(buf);	/* D */
	return (int)t;
}
```

**第 1 次（YYYY-MM-DD）**
```
```

---

## 3. 從組合語言反推版面；預測 `union` 的輸出

### 3-1. 下面的函式用 `gcc -O2 -S -fno-asynchronous-unwind-tables -fcf-protection=none item.c` 編譯。從組合語言讀出：`qty`、`price` 的偏移各是多少？`sizeof(struct item)` 是多少？`salq $4, %rsi` 算的是 C 裡的什麼（寫成式子）？【筆記第三節〈`nth_score`：`struct` 的陣列〉；`salq` 是左移，見第 9 課第二節】

```c
struct item {
	short id;
	int qty;
	long price;
};

long line_total(struct item *it, long i)
{
	return it[i].qty * it[i].price;
}
```

```asm
line_total:
	salq	$4, %rsi
	movslq	4(%rsi,%rdi), %rax
	imulq	8(%rsi,%rdi), %rax
	ret
```

（`imulq 來源, %rax`：`%rax = %rax × 來源`，來源可以是記憶體。）

**第 1 次（YYYY-MM-DD）**
```
```

### 3-2. 讀 `qty` 用的是 `movslq`（4 byte 符號擴展成 8 byte），不是 `movl`——決定這件事的是哪一個 C 的規則？寫一句。【第 4 課第二節〈寫低位的名字時，高位會怎樣？〉的 `movslq`；`int` 與 `long` 運算時的轉換見第 9 課第十節第 10 章〈整數提升的範圍〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 3-3. 先預測：下面的程式印出 A～E 各是什麼？只寫值。【筆記第四節；位元組順序見第 2 課第三節】

```c
#include <stdio.h>
#include <stdint.h>

union reg {
	uint32_t word;
	uint16_t half[2];
	uint8_t byte[4];
};

int main(void)
{
	union reg r;

	r.word = 0x11223344;
	printf("A: 0x%04x 0x%04x\n", r.half[0], r.half[1]);
	printf("B: 0x%02x 0x%02x\n", r.byte[0], r.byte[3]);
	r.half[1] = 0xbeef;
	printf("C: 0x%08x\n", r.word);
	r.byte[0] = 0;
	printf("D: 0x%08x\n", r.word);
	printf("E: %zu\n", sizeof(r));
	return 0;
}
```

在 `hw3/` 建 `reg.c` 照抄這段（編譯：`gcc -Wall -Wextra reg.c -o reg`），**先在作答框寫預測**，寫完跟 Claude 說，Claude 執行並批改。

**第 1 次（YYYY-MM-DD）**
```
```

---

## 4. `report`：用操作表換輸出格式

在 `hw4/` 寫 `report.c`，編譯：`gcc -Wall -Wextra report.c -o report`。

**用法**：`./report FORMAT N...`——對每個十進位的非負整數 `N`，印出它的十進位、十六進位、1 的個數，輸出格式由 `FORMAT` 決定（`text`、`csv`、`json`）。

**規格**：

1. 參數少於 2 個（沒有 `FORMAT` 或沒有任何 `N`）：印 `usage: report FORMAT N...` 到 `stderr`，回傳 2。
2. `FORMAT` 不是 `text`、`csv`、`json` 之一：印 `report: unknown format '<FORMAT>'` 到 `stderr`，`stdout` 什麼都不印，回傳 2。
3. 每個 `N` 用 `strtol(s, &end, 10)` 轉；沒有數字、後面有多餘的字元、超出範圍、或不在 0～`UINT_MAX` 之間，印 `report: '<原字串>': not a valid unsigned int` 到 `stderr`，**跳過它、繼續下一個**，最後回傳 1。合法的存進 `unsigned int`。
4. 輸出（`stdout`），以 `./report <格式> 12 255` 為例：

   `text`：每個數一行，沒有標題。

   ```text
   12: hex=0xc ones=2
   255: hex=0xff ones=8
   ```

   `csv`：第一行是標題 `n,hex,ones`（即使後面沒有任何合法的數也要印）。

   ```text
   n,hex,ones
   12,0xc,2
   255,0xff,8
   ```

   `json`：第一行 `[`、最後一行 `]`；每個數一行，前面兩個空白，**除了最後一個，每個後面都有逗號**；沒有任何合法的數時印 `[` 和 `]` 兩行。

   ```text
   [
     {"n": 12, "hex": "0xc", "ones": 2},
     {"n": 255, "hex": "0xff", "ones": 8}
   ]
   ```

   `n` 印的是轉換後的值（輸入 `007` 印 `7`）；`hex` 是小寫、`0x` 開頭（`0` 印 `0x0`）。
5. 全部成功回傳 0。
6. **結構要求**（這一題要練的就是這個）：
   - 定義一個 `struct`，裡面有格式的名字和**函式指標**（幾個、參數怎麼設計自己決定），每個格式填一列，放在一張**宣告成 `const` 的表**裡。
   - 用迴圈在表裡找 `FORMAT`；找到之後，處理數字的那段程式碼**只透過函式指標**輸出，不能出現 `if`／`switch` 去判斷現在是哪個格式。
   - 可以用的函式：前幾課教過的（`printf`、`fprintf`、`puts`、`putchar`、`strtol`、`strcmp`）。

### 4-1. 寫好 `report.c`。【規格；筆記第七節〈操作表：裝滿函式指標的 `struct`〉；數 1 的個數見第 9 課作業 2】

驗證由 Claude 執行，會跑的指令（你也可以自己跑跑看，不用貼輸出）：

```sh
cd hw4
./report text 0 12 255 4294967295; echo "exit=$?"
./report csv 12 007 255; echo "exit=$?"
./report json 12 255 1; echo "exit=$?"
./report json 1; echo "exit=$?"
./report json x -1 4294967296 '' 3.5; echo "exit=$?"
./report csv 5 bad 6; echo "exit=$?"
./report xml 1; echo "exit=$?"
./report text; echo "exit=$?"
./report; echo "exit=$?"
```

**第 1 次（YYYY-MM-DD）**
```
```

### 4-2. 如果要再加一個 `xml` 格式，你的程式要改哪幾個地方（列出來）？處理數字的那段程式碼要不要改（要／不要）？`json` 的逗號（最後一個不加）你是怎麼處理的（一句話說做法）？【筆記第七節〈操作表〉；逗號的處理是你自己的設計】

**第 1 次（YYYY-MM-DD）**
```
```
