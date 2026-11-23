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
| [`examples/union-sizes/`](./examples/union-sizes/) | [`mix.c`](./examples/union-sizes/mix.c) | [第十節第 5 章](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#5-union-的成員大小不必相等全部從偏移-0-開始大小是最大的成員補到對齊)〈課後討論〉 | 成員 1、4、8、13 byte：偏移都是 0，`sizeof` 16（13 補到 `double` 的對齊 8） |

---

## 批改結果

> 第 1～3 題 2026-11-22 批改（不用寫程式的 8 小題）：對 1、大致對 4、不完整 3。答案都在本機實際跑過（`offsetof`／`sizeof`、`gcc -O2 -S`、`gcc -Wall -Wextra`、`reg.c` 由 Claude 在 scratchpad 執行，`hw3/` 不必建檔）。不是「對」的 7 小題要在各自的自我練習框重寫到過關；第 4 題（`report`）可以先寫。第 4-1 題 2026-11-23 批改：規格驗證 3 輪後全部符合，判對；第 4 階段 5 版後判定符合 good taste（11-23）。第 4-2 題 2026-11-23 批改：對（對話補答）。**作業全部完成（11-23）**。

| 題目 | 結果 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|
| 1-1 | 不完整 | `flag` 0、`seq` 8、`len` 16、`kind` 18、`sizeof` 24、`flag` 後補 7 對；`crc` 寫 19（實際 20）：`int` 要放在 4 的倍數，所以 padding 是 `kind` 後面補 1 byte（偏移 19），不是 `crc` 後面 | ✅ 過關（11-22） |
| 1-2 | 對 | 抓到：由大排到小 `long`→`int`→`short`→`char`→`char`，偏移 0／8／12／14／15、`sizeof` 16、陣列 72 → 48 byte | — |
| 1-3 | 不完整 | 代價「`packed` 會有沒對齊的存取，重排不會」對；`sizeof` 寫 23（實際 16）：`packed` 拿掉**所有** padding，就是欄位大小相加 1+8+2+1+4，跟重排一樣大 | ✅ 過關（11-22） |
| 2-1 | 不完整 | x1、x2、x3、x5、x6 的讀法對；x4 錯：`char const *` 跟 x1 一樣是「指向 const char 的指標」（`x4 =` 行、`*x4 =` 不行），不是 const 指標；x7 沒答（`x7` 是 4 個元素的陣列，每個元素是指向「收 `int`、回傳 `void`」函式的指標）。小錯：`*x5 = …` 不行（`*x5` 是函式，不能指定） | ✅ 過關（11-22） |
| 2-2 | 大致對 | 只有 A 警告對；警告的意思大致對（`name` 指的東西不能改、`my_len` 的 `char *` 卻允許改）；缺規則的方向：**加上 `const` 可以自動轉、拿掉 `const` 才警告**——作答寫的是 `const` 參數的承諾，沒講 `char *` → `const char *` 是「加」所以沒事 | ✅ 過關（11-22） |
| 3-1 | 大致對 | `qty` 4、`price` 8、`sizeof` 16 對；`salq $4, %rsi` 寫成 `it[1]`，正確是 `i * sizeof(struct item)`（＝ `i * 16`，`it[i]` 離 `it` 開頭幾個 byte），算的是位移量，不是元素 | ✅ 過關（11-22） |
| 3-2 | 大致對 | 機制對：`int` 跟 `long` 相乘，`int` 先轉成 `long`；但名字錯——這是**一般算術轉換**，不是整數提升（`int` 不做整數提升，第 9 課第十節第 10 章教過） | ✅ 過關（11-22） |
| 3-3 | 大致對 | A、B、C、E 對；D 寫 `0xbeef0000`（實際 `0xbeef3300`）：`byte[0]` 只有 1 byte，只清掉最低的 `0x44`，`0x33` 還在——當成清掉 `half[0]` 的 2 byte 了 | ✅ 過關（11-22） |
| 4-1 | 對 | 第 3 版（11-23）規格全部符合（24 條與參考解答逐 byte 相同、零警告、`-O2`／ASan＋UBSan 一致）；前兩輪：`n` 印原字串、空 `json` 多一行、`memcpy` 轉型、`putchar("\n")`、`%d` 印 `unsigned int`。品味：第 4 階段 5 版後判定符合 good taste（11-23） | — |
| 4-2 | 對 | 對話補答後判對：要改的是 `xml` 的 `begin`／`item`／`end`＋表裡加一列（原本漏寫加一列）；迴圈不用改；逗號印在每一筆前面、`sep` 從 `""` 開始（原本漏寫初值） | — |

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

**第 1 次（2026-11-22）**
```
1.
flag: 0
seq: 8
len: 16
kind:18
crc: 19
2. 24byte
3. 
flag: 7byte
crc後面:1byte
```

> **批改（2026-11-22）：不完整。** `flag`、`seq`、`len`、`kind` 的偏移、`sizeof` 24、`flag` 後面補 7 byte 都對；錯在 `crc`：寫 19，實際是 20。`int` 是 4 byte，要放在 4 的倍數上，`kind` 結束在 18，下一個 4 的倍數是 20，所以 **`kind` 後面（偏移 19）補 1 byte**，`crc` 佔 20～23，剛好結束在 24，尾巴不用補。你的版本 `sizeof` 也是 24，是因為 19＋4＝23 再補 1 到 8 的倍數，兩個錯剛好抵銷，數字湊對了，但位置錯了。
>
> 實測：
>
> ```text
> pkt: flag=0 seq=8 len=16 kind=18 crc=20 size=24 arr3=72
> ```
>
> **參考答案**【[筆記第二節〈對齊規則〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)】
>
> 核心關鍵：
> 1. 偏移：`flag` 0、`seq` 8、`len` 16、`kind` 18、`crc` 20；`sizeof(struct pkt)` 24。
> 2. padding：`flag` 後面 7 byte（偏移 1～7）、`kind` 後面 1 byte（偏移 19）；尾巴 0 byte。
>
> **詳細說明**：每個欄位放在自己大小的倍數上：`seq`（8 byte）要 8 的倍數 → 8；`len`（2）在 16 可以；`kind`（1）在 18；`crc`（4）要 4 的倍數，19 不是 → 20。最後 24 已經是最大對齊 8 的倍數，尾巴不補。共 8 byte padding，欄位本身只有 16 byte。

**自我練習**（不批改）

```
1.
flag: 0
seq: 8
len: 16
kind:18
crc: 20
2. 24byte
3. 
flag: 7byte
kind後面:1byte
```

### 1-2. 重排欄位讓 `sizeof` 最小：寫出你的順序、新的偏移與 `sizeof`。`struct pkt arr[3]` 重排前後各佔幾 byte？【筆記第二節】

**第 1 次（2026-11-22）**
```
struct pkt {
        long seq;
        int crc;
        short len;
	char flag;
	char kind;
};
1. offset:
seq: 0
crc: 8
len:12
flag: 14
kind: 15
padding: 16
2. size: 16byte
3. before arrange: 72bytes, after: 48bytes
```

> **批改（2026-11-22）：對。** 順序、偏移、`sizeof` 16、陣列 72 → 48 byte 全對。作答裡的「padding: 16」應該是指「結束在 16、沒有 padding」——這個順序剛好一個 byte 都不用補。
>
> 實測：
>
> ```text
> pkt2: seq=0 crc=8 len=12 flag=14 kind=15 size=16 arr3=48
> ```
>
> **參考答案**【[筆記第二節〈對齊規則〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#對齊規則每個欄位放在自己大小的倍數上)；〈實驗：同樣四個欄位，換個順序就差 8 byte〉】
>
> 核心關鍵：
> 1. 由大排到小：`seq`、`crc`、`len`，再兩個 `char`（兩個 `char` 誰先都可以）；偏移 0／8／12／14／15，`sizeof` 16。
> 2. `struct pkt arr[3]`：重排前 72 byte、重排後 48 byte。

### 1-3. 原本的順序加上 `__attribute__((packed))`，`sizeof` 是多少？跟 1-2 重排的結果比，讓 kernel 選擇重排而不是 `packed` 的是哪一個代價？寫一句。【筆記第二節〈尾巴的 padding 是為了陣列；`packed` 拿掉 padding 的代價〉】

寫完 1-1～1-3 跟 Claude 說，Claude 會用 `offsetof`／`sizeof` 實際印出來對答案。

**第 1 次（2026-11-22）**
```
1. 23byte
2. 重排不會產生未對齊的存取,packed會
```

> **批改（2026-11-22）：不完整。** 第二問對：`packed` 讓 `seq`、`crc` 這些欄位落在沒對齊的位址，重排不會。第一問錯：寫 23，實際是 **16**。`packed` 把**所有** padding 都拿掉（對齊降成 1），大小就是欄位相加 1＋8＋2＋1＋4＝16，尾巴也不補。23 看起來是「只拿掉尾巴、或只拿掉一處」的算法。
>
> 這題的重點正是這個數字：`packed` 16 跟重排 16 **一樣大**，省下的空間完全相同，所以 kernel 選重排——一樣省，卻沒有沒對齊存取的代價。
>
> 實測（`seq` 落在偏移 1、`crc` 在 12）：
>
> ```text
> packed: size=16 seq=1 crc=12
> ```
>
> **參考答案**【[筆記第二節〈尾巴的 padding 是為了陣列；`packed` 拿掉 padding 的代價〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#尾巴的-padding-是為了陣列packed-拿掉-padding-的代價)】
>
> 核心關鍵：
> 1. `sizeof` 16（欄位大小直接相加，沒有任何 padding）。
> 2. 代價：`packed` 的欄位可能在沒對齊的位址（這裡 `seq` 在偏移 1），存取變慢、有些架構會出錯，取它的位址當一般指標用也不安全；重排一樣是 16 byte，卻沒有這個代價。
>
> **詳細說明**：x86-64 讀沒對齊的 `long` 只是慢一點，但 ARM 等架構的某些指令遇到沒對齊的位址會出錯；`&p.seq` 拿去當 `long *` 用時，編譯器以為它是對齊的，gcc 用 `-Waddress-of-packed-member` 警告。kernel 只在描述硬體或網路封包、版面必須一個 byte 都不差時才用 `packed`。

**自我練習**（不批改）

```
16bytes
相比packed 重排不僅大小相同而且還有對齊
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

**第 1 次（2026-11-22）**
```
const char *x1 指向 const char 的指標, x1 = ... 行, *x1 = ... 不行
char *const x2 = buf; 指向char 的 const指標, x2 = ... 不行, *x2 = ... 行
const char *const x3 = buf; 指向 const char 的 const 指標, x3 = ... 不行, *x3 = ... 不行
char const *x4; 指向char 的 const指標, x4 = ... 不行, *x4 = ... 行
int (*x5)(const char *); 這是一個函式指標,返回int 參數是 指向const char 的指標, x5 = ... 行, *x5 = ... 行
int *x6(const char *); 這是一個返回 int指標的 函式 參數是 指向const char 的指標, x6 = ...不行, *x6 = ... 不行
void (*x7[4])(int);不會
```

> **批改（2026-11-22）：不完整。** x1、x2、x3 的讀法與「行不行」全對，x5、x6 的讀法也對。錯兩處：
>
> 1. **x4 錯**：`char const *x4` 跟 x1 **完全一樣**。`const` 修飾它左邊緊鄰的東西，左邊是 `char`，所以是「指向 const char 的指標」：`x4 = …` 行、`*x4 = …` 不行。要變成 const 指標，`const` 要在 `*` 的右邊（`char *const`，像 x2）。判斷看 `const` 在 `*` 的哪一邊：左邊（不管在 `char` 前後）擋 `*x`，右邊擋 `x`。
> 2. **x7 沒答**：照題目的讀法，從名字往外：`x7` → 往右 `[4]`：「`x7` 是 4 個元素的陣列」→ 碰到 `)`，回頭往左 `*`：「每個元素是指標」→ 出括號往右 `(int)`：「指向收一個 `int` 的函式」→ 最左邊 `void`：「回傳 `void`」。就是筆記 `fnptr.c` 裡 `binop_fn table[]` 那種「函式指標的陣列」，只是沒用 `typedef`。
>
> 小錯（題目只要求有 `const` 的寫兩問，x5 的 `const` 在參數裡、不修飾 `x5`，這點不列入判定）：`*x5 = …` **不行**。`*x5` 是 `x5` 指到的那個函式，函式不能被指定；能改的只有 `x5` 本身（`x5 = 另一個函式`）。x6 寫「都不行」對：x6 是函式，`x6` 與 `*x6` 都是函式，不能指定。
>
> **參考答案**【[筆記第六節〈`const`：不能透過這個名字寫〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#const不能透過這個名字寫)、[筆記第七節〈函式也有位址〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#函式也有位址)】
>
> 核心關鍵：
> 1. x1、x4：指向 const char 的指標；`xN =` 行、`*xN =` 不行。
> 2. x2：指向 char 的 const 指標；`x2 =` 不行、`*x2 =` 行。x3：兩個都 const，都不行。
> 3. x5：指標，指向「收 `const char *`、回傳 `int`」的函式；x6：函式，收 `const char *`、回傳 `int *`。
> 4. x7：4 個元素的陣列，每個元素是指向「收 `int`、回傳 `void`」函式的指標。

**自我練習**（不批改）

```
char const *x4; 一個指向 const char的指標, x4 = ... 行, *x4 = ... 不行
void (*x7[4])(int): 一個函式指標的陣列, 4個元素, 參數是int,返回值是void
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

**第 1 次（2026-11-22）**
```
1. A
2. A: 應該是說: char *s 指向一個不能修改的記憶體塊
3. 保證caller 我不會修改char * 指向的那格值
```

> **批改（2026-11-22）：大致對。** 只有 A 警告，對。警告的意思大致對：`name` 指的東西承諾不能改，交給收 `char *` 的 `my_len`，它就可以透過 `s` 改了——gcc 的原文是 `discards ‘const’ qualifier`，「把 `const` 丟掉了」。第三問缺的是**方向**：題目問的是「`char *` 交給 `const char *` 為什麼沒事」的規則，作答寫的是 `const` 參數的意思（函式承諾不改），沒講出規則本身：**加上 `const` 可以自動轉，拿掉 `const` 才警告**。D 是 `char *` → `const char *`，屬於「加」，所以沒事；A 是「拿掉」，所以警告。
>
> 實測（只有第 27 行，也就是 A）：
>
> ```text
> $ gcc -Wall -Wextra len.c -o len
> len.c: In function ‘main’:
> len.c:27:21: warning: passing argument 1 of ‘my_len’ discards ‘const’ qualifier from pointer target type [-Wdiscarded-qualifiers]
>    27 |         t += my_len(name);      /* A */
>       |                     ^~~~
> len.c:3:21: note: expected ‘char *’ but argument is of type ‘const char *’
>     3 | size_t my_len(char *s)
>       |               ~~~~~~^
> ```
>
> **參考答案**【[筆記第六節〈函式參數的 `const`：給呼叫者的承諾〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#函式參數的-const給呼叫者的承諾)】
>
> 核心關鍵：
> 1. 只有 A 有警告。
> 2. 警告：把 `const char *` 交給 `char *` 參數，丟掉了 `const`（`discards ‘const’ qualifier`）——函式可能透過它改掉不該改的東西。
> 3. 規則：指標轉換時**加上** `const` 是安全的、自動轉；**拿掉** `const` 才警告。
>
> **詳細說明**：加上 `const` 安全，是因為函式承諾得更多（只讀），呼叫者的東西不會被改；作答第三問寫的「保證 caller 不會修改」是這條規則的理由，不是規則本身。B 是 `char *` 給 `char *`、C 是 `const char *` 給 `const char *`，型別相同，都沒事。

**自我練習**（不批改）

```
1. A
2. A: 提示你要把 用 可變動char的指標,指向 const char
3.  指標規則: 加上const是安全的,因爲這只是他不會動指標指向的記憶體區塊, 如果是移除會有警告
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

**第 1 次（2026-11-22）**
```
1. qty:4,price:8
2. 16byte
3. it[1]
```

> **批改（2026-11-22）：大致對。** `qty` 4、`price` 8、`sizeof` 16 都對。第三問錯：`salq $4, %rsi` 是把 `i` 左移 4 位，也就是 `i × 16` ＝ **`i * sizeof(struct item)`**，算的是「`it[i]` 離陣列開頭 `it` 幾個 byte」，是一個**位移量**（數字），不是元素 `it[1]`。之後 `(%rsi,%rdi)` 把它加上 `%rdi`（`it`）才得到 `it[i]` 的開頭，再加上 4 或 8 就是 `qty`、`price`。
>
> **參考答案**【[筆記第三節〈`nth_score`：`struct` 的陣列〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#三組合語言怎麼存取-struct-的欄位)；`salq` 是左移，第 9 課第二節】
>
> 核心關鍵：
> 1. `qty` 偏移 4、`price` 偏移 8。
> 2. `sizeof(struct item)` 16。
> 3. `salq $4, %rsi` 算 `i * sizeof(struct item)`（＝ `i * 16`，`it[i]` 離 `it` 的 byte 數）。
>
> **詳細說明**：左移 4 位等於乘 2⁴＝16，所以從 `salq $4` 就能讀出元素大小是 16；`id`（2 byte）後面補 2 讓 `qty` 落在 4、`price` 落在 8、結束在 16。整個位址＝基底 `%rdi`＋元素位置 `i × 16`＋欄位偏移，跟筆記 `nth_score` 的拆法一樣（那裡 12 不是 2 的冪，才要用 `leaq` 拆成 `3i × 4`）。

**自我練習**（不批改）

```
1. qty: 4byte, price: 8byte
2. 16bytes
3. 位移量: i * sizeof(item)
```

### 3-2. 讀 `qty` 用的是 `movslq`（4 byte 符號擴展成 8 byte），不是 `movl`——決定這件事的是哪一個 C 的規則？寫一句。【第 4 課第二節〈寫低位的名字時，高位會怎樣？〉的 `movslq`；`int` 與 `long` 運算時的轉換見第 9 課第十節第 10 章〈整數提升的範圍〉】

**第 1 次（2026-11-22）**
```
整數提升, int與long相乘, int提升爲long
```

> **批改（2026-11-22）：大致對。** 機制寫對了：`int` 跟 `long` 相乘，`int` 先轉成 `long`，所以要把 4 byte 的 `qty` 變成 8 byte。但名字錯了：這叫**一般算術轉換**（usual arithmetic conversions），不是整數提升。整數提升只把**比 `int` 小**的型別（`char`、`short`）拉到 `int`，`int` 本身不做整數提升——[第 9 課第十節第 10 章〈整數提升的範圍〉](../../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#10-整數提升的範圍只有比-int-小的才提升結果的型別怎麼決定)教的就是這個區分。
>
> **參考答案**【[第 9 課第十節第 10 章〈整數提升的範圍〉](../../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#10-整數提升的範圍只有比-int-小的才提升結果的型別怎麼決定)；第 4 課第二節的 `movslq`】
>
> 核心關鍵：
> 1. `int` 與 `long` 一起運算時，一般算術轉換把 `int` 轉成 `long`（再做 64 位元乘法）。
>
> **詳細說明**：轉成 `long` 要補高 32 位；`int` 是有號的，所以補符號位（符號擴展），用 `movslq`。如果 `qty` 是 `unsigned int`，就會補 0（零擴展，寫 32 位元暫存器時高位自動清 0，用 `movl` 就夠）。`movl` 只讀 4 byte 進 32 位元暫存器，高位會變 0，負的 `qty` 就會算錯。

**自我練習**（不批改）

```
int 與 long計算要提升成long, 這叫一般算數轉換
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

**第 1 次（2026-11-22）**
```
A: 0x3344 0x1122
B: 0x44 0x11
C: 0xbeef3344
D: 0xbeef0000
E: 4
```

> **批改（2026-11-22）：大致對。** A、B、C、E 對，D 錯：寫 `0xbeef0000`，實際是 **`0xbeef3300`**。`byte[0]` 是 `uint8_t`，只有 1 byte，`r.byte[0] = 0` 只把最低位址的那個 byte（小端序下是最低位的 `0x44`）清成 0，旁邊的 `0x33` 不動。作答像是把它當成 `half[0] = 0`（清掉 2 byte）了。
>
> 實測：
>
> ```text
> $ gcc -Wall -Wextra reg.c -o reg && ./reg
> A: 0x3344 0x1122
> B: 0x44 0x11
> C: 0xbeef3344
> D: 0xbeef3300
> E: 4
> ```
>
> **參考答案**【[筆記第四節](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#四union同一段-byte幾種讀法)；[第 2 課第三節〈位元組順序〉](../../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#三位元組順序endianness)】
>
> 核心關鍵：
> 1. A `0x3344 0x1122`、B `0x44 0x11`、C `0xbeef3344`、D `0xbeef3300`、E `4`。
>
> **詳細說明**：三個成員都從偏移 0 開始。`0x11223344` 在小端序下記憶體是 `44 33 22 11`：`half[0]` 是前兩個 byte → `0x3344`，`byte[3]` 是最後一個 → `0x11`。`half[1] = 0xbeef` 改掉後兩個 byte（`ef be`），`word` 變 `0xbeef3344`；`byte[0] = 0` 只改第一個 byte，記憶體變 `00 33 ef be` → `0xbeef3300`。三個成員都是 4 byte，`sizeof` 4。

**自我練習**（不批改）

```
A: 0x3344 0x1122
B: 0x44 0x11
C: 0xbeef3344
D: 0xbeef3300
4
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

**第 1 次（2026-11-23）**
```
（程式寫在 hw4/report.c）
```

> **批改（2026-11-23）：對。** 評分版本是 11-23 的第 3 版。第 2 階段（規格驗證）跑了 3 輪，第 3 輪全部符合：題目的 9 條指令，加上自己設計的 15 條邊界，共 24 條，每條跟參考解答逐 byte 相同（`stdout`、`stderr`、`exit=` 分開比對）。自己設計的邊界包括：
> - `007`、`+5`、`' 9'`、`-0`、`0010`；
> - `4294967295`、`4294967296`、`2147483647`、`2147483648`（三種格式都測）；
> - 超出 `long` 的正負長字串，以及 `'5 '`、`0x10`、`1e3`、`''`；
> - 錯誤夾在中間（`json bad 3 bad`）、`json 0 0`；
> - 格式名 `text text`、`TEXT 1`、`'' 1`；
> - 10 個數。
>
> `-O0` 零警告，`-O2` 和 ASan＋UBSan 版本的 24 條也全部一致。
>
> 前兩輪的 bug：
> 1. 第 1 輪：三個 handler 的 `n` 都用 `%s` 印 `nums[nc]`，印的是原字串，不是轉換後的值。`007` 印成 `007`（`json` 因此不是合法的 JSON），`+5`、`' 9'`、`-0`、`0010` 也照原樣印出。第 2 輪改成印 `n`。
> 2. 第 1 輪：`json` 結尾一律印 `"\n]\n"`，沒有任何合法的數時，`[` 和 `]` 中間多一行空行。第 2 輪改成「有印過元素才補 `\n`」，卻寫成 `putchar("\n")`，有 `-Wint-conversion` 警告。字串常數的值是**位址**，`putchar` 取位址的最低 8 個 bit 當字元，實際印出 byte `0x8F`（`cat -A` 顯示 `M-^O`），換行沒印。結果有元素的 `json` 全錯，共 6 條。第 3 輪改成 `'\n'`。
> 3. 第 1 輪：`memcpy(np, &l, sizeof(*np))` 複製的是 `long` 在記憶體裡的前 4 個 byte。小端序的機器上剛好是低位，所以結果對；大端序的機器上全部會變成 0（坑 40，s1-09 犯過）。第 2 輪改成 `*np = l;`。
> 4. 第 2 輪：`unsigned int` 用 `%d` 印，`4294967295` 印成 `-1`，`2147483648` 印成 `-2147483648`（s1-09 2-1 第 1 輪錯在同一處）。第 3 輪改成 `%u`。
>
> **品味（good taste，第 3 階段）**
>
> 值得保留的：
> - 做到了規格第 6 點要練的東西：`struct` 裡放格式名和函式指標、表是 `const`、`check_format` 用 `sizeof` 算表的長度並在迴圈裡找、找到就 `return`。
> - 處理數字時完全沒有判斷格式的 `if`。
> - `get_num` 一個 `if` 寫完四種錯誤，只在成功時寫 `*np`。
>
> 要改的（新坑記進[踩坑紀錄](../../html/c/good-taste踩坑紀錄-我寫C時犯過的品味問題與改法.html)的坑 45；坑 5、18、25、28、29、34、40、44 是再犯）：
>
> 1. **操作表的粒度錯了：一個函式指標包下整件事，共用的迴圈抄進每一格**（新坑 45，跟坑 6 同類）。
>    - **違反**：[資料結構優先](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#3-資料結構優先)、[消除特殊情況](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#1-消除特殊情況)。
>    - **為什麼**：`text_handler`、`csv_handler`、`json_handler` 各有一份一模一樣的迴圈：呼叫 `get_num`、出錯就 `ret |= r; continue;`、回傳 `ret`。三種格式真正不同的只有「開頭印什麼、每個數印什麼、結尾印什麼」。現在的表把「格式」和「處理流程」綁在一起，所以：
>      - 規格改一條（例如錯誤之後要停），三個地方都要改；
>      - 加 `xml` 就要再抄第四份迴圈（4-2 問的就是這個）；
>      - 介面收的是字串陣列，`main` 只好寫 `(const char **)argv + 2` 轉型，還多一層只負責轉手的 `report_num`。
>
>      操作表放的應該是「**會因格式而不同的那幾步**」，跟 kernel 的 `file_operations` 一樣：迴圈只寫一次、放在表的外面（每個參數的處理照坑 13 抽成一個函式），它不知道格式是什麼，只呼叫 `of->begin()`、`of->item()`、`of->end()`。
>    - **改法**：見最後的片段。不需要的步驟填一個共用的空函式 `nop`，迴圈就不必檢查 `NULL`（[LWN 第 3 週導讀第 ① 段](../../html/lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.html)講的兩種做法之一）。
> 2. **`json` 的逗號用旗標 `first_success`＋`if/else`，結尾再一個 `if (first_success)` 補換行**（坑 5 再犯）。
>    - **違反**：[消除特殊情況](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#1-消除特殊情況)。
>    - **為什麼**：「第一個不加逗號」和「沒有元素時不補換行」是同一件事的兩個特例，你用兩個 `if` 分開補。前兩輪的 bug ② 都出在這裡：第 1 輪沒補、第 2 輪補錯。
>    - **改法**：把換行算進「每個元素前面」：
>      - 開頭只印 `[`，不換行；
>      - 每個元素印 `sep`、`\n`、兩個空白、`{…}`，`sep` 從 `""` 開始，印過一個就換成 `","`；
>      - 結尾一律印 `\n]`。
>
>      沒有元素時，自然就是 `[` 換行 `]` 兩行，不必任何 `if`。這跟 s1-08 作業 3-1 的 `sep = " "` 是同一招。
> 3. **`static`、`const` 加錯地方**（坑 34、18 再犯）。
>    - **違反**：[風格](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#6-風格)。
>    - **為什麼**：
>      - 所有函式和 `output_formats` 都只在這個檔案用，卻沒有 `static`。今天剛寫進準則速查的[第七節第 1 章〈命名〉](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#1-命名官方規則之外kernel-原始碼裡的慣例)講的就是這件事。
>      - `char *keyname` 指向字串常數，該是 `const char *`。
>      - 傳值的參數反而加了 `const`：`const int nums_count`、`const unsigned int i`。
>      - `output_formats[3]` 寫死了 3，初始化列表已經決定了長度，寫 `[]` 就好，加一列時不必改兩處。
> 4. **`sizeof` 比較的迴圈變數寫 `unsigned long`**（第 15、103 行，坑 44 再犯）。
>    - **違反**：[風格](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#6-風格)。
>    - **改法**：寫 `size_t`。
> 5. **`get_ones` 和 `get_num` 的小地方**。
>    - **違反**：[簡單、直接、短](../../html/c/Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.html#2-簡單直接短)。
>    - **為什麼**：
>      - `get_ones` 固定跑 32 圈，每圈 `if (((i >> t) & 1) == 1) counts++;`。`& 1` 的結果本來就是 0 或 1，可以直接加上去，而且讓 `x` 自己右移到 0 就停：`for (; x; x >>= 1) ones += x & 1;`。
>      - `get_num` 回傳 `1` 當錯誤，`ret |= r` 等於讓「解析失敗的代碼」剛好兼當程式的結束狀態，兩件事綁在一起。失敗回傳 `-1`，在呼叫端寫 `ret = 1;`，各管各的。
>      - `check_format` 其實是「找」，不是「檢查」，叫 `find_format` 比較準（坑 28 再犯）。
> 6. **排版**：第 91～93 行用空白縮排，其他行用 tab（坑 29 再犯）。`csv_handler`、`json_handler` 先 `printf` 再宣告 `int ret`，kernel 的寫法是把宣告放在區塊開頭。
>
> 另外兩個是過程上的坑，不是程式碼品味：第 1 輪的 `memcpy` 是坑 40 再犯；第 2 輪帶著 `-Wint-conversion` 警告就交了，是坑 25 再犯，交之前先用題目的 `gcc -Wall -Wextra` 編一次。
>
> 改法的片段（第 1、2 點）。整份程式用 `gcc -Wall -Wextra` 零警告，上面 24 條指令跟參考解答逐 byte 相同：
>
> ```c
> struct output_format {
> 	const char *name;
> 	void (*begin)(void);
> 	void (*item)(unsigned int n, int ones, const char *sep);
> 	void (*end)(void);
> };
>
> static void json_begin(void)
> {
> 	putchar('[');
> }
>
> static void json_item(unsigned int n, int ones, const char *sep)
> {
> 	printf("%s\n  {\"n\": %u, \"hex\": \"0x%x\", \"ones\": %d}",
> 	       sep, n, n, ones);
> }
>
> static void json_end(void)
> {
> 	puts("\n]");
> }
>
> static const struct output_format output_formats[] = {
> 	{ "text", nop,        text_item, nop },
> 	{ "csv",  csv_begin,  csv_item,  nop },
> 	{ "json", json_begin, json_item, json_end },
> };
>
> /* 處理一個參數：成功就印一筆並把 *sep 換成逗號，失敗回傳 1 */
> static int report_one(const struct output_format *of, const char *arg,
> 		      const char **sep)
> {
> 	unsigned int n;
>
> 	if (get_num(arg, &n) < 0) {
> 		fprintf(stderr, "report: '%s': not a valid unsigned int\n", arg);
> 		return 1;
> 	}
> 	of->item(n, get_ones(n), *sep);
> 	*sep = ",";
> 	return 0;
> }
>
> /* main：參數檢查、find_format 之後 */
> 	of->begin();
> 	for (int i = 2; i < argc; i++)
> 		ret |= report_one(of, argv[i], &sep);
> 	of->end();
> 	return ret;
> ```
>
> （2026-11-23 修正：原本的片段把解析、印錯誤、呼叫 `of->item` 全寫在 `main` 的迴圈裡，跟坑 13「`main` 只剩迴圈」衝突，使用者指出後改成上面抽出 `report_one` 的版本；24 條指令同樣跟參考解答逐 byte 相同。第 1 點的重點是「迴圈只寫一次、在表的外面」，不是「寫在 `main`」。）
>
> 第 4 階段：照上面 6 點改你自己的 `hw4/report.c`，改好說一聲。我每次都會重跑 24 條指令（規格不能改壞），再看一次品味。
>
> **第 4 階段（2026-11-23）：判定符合 good taste。** 一共改了 5 版：
> - 第 1 版：`json_use_sep` 在呼叫 `item` 之前就設，第一行變成 `[,`（新坑 46）。
> - 第 2 版：`json_item` 每次都重設 `sep = ""`，多筆時沒有逗號。
> - 第 3 版：規格全部符合，剩幾個小地方。
> - 第 4 版：`i >> 1` 沒有指定回去，造成無窮迴圈；`!get_num` 的判斷寫反（坑 25 再犯）。
> - 第 5 版：24 條指令在 `-O0`、`-O2`、ASan＋UBSan 三種編法下都跟參考解答逐 byte 相同。`-Wall -Wextra` 零警告，加上 `-Wstrict-prototypes -Wwrite-strings` 也零警告。
>
> 最後的形狀：
> - 操作表只放 `begin`／`item`／`end`，空的步驟共用 `nop`；
> - 迴圈只寫一次，每個參數交給 `report_one`；
> - `sep` 從 `""` 開始，印完一筆才換成 `","`；
> - `get_num` 照「0 成功、負數失敗」的慣例，呼叫端寫 `< 0`；
> - `static`、`const`、`(void)`、`size_t` 都用對了。
>
> 剩兩個很輕微的地方，沒有要求改：`main` 的宣告寫在第一個 `if` 後面；單一敘述的 `for` 加了大括號（坑 29）。

### 4-2. 如果要再加一個 `xml` 格式，你的程式要改哪幾個地方（列出來）？處理數字的那段程式碼要不要改（要／不要）？`json` 的逗號（最後一個不加）你是怎麼處理的（一句話說做法）？【筆記第七節〈操作表〉；逗號的處理是你自己的設計】

**第 1 次（2026-11-23）**
```
1.
增加
xml_begin
xml_item
xml_end

2. 不要

3. 都好都是在一開始決定加不加, 也就是是爲了上一個加,當前的不加逗號
```

> **批改（2026-11-23）：對。** 這題沒有拆小題，三問都答到了。第 1、3 問各漏寫一點，在對話裡補答正確，照「漏寫明顯懂的事實」的規則判對：
> - 第 1 問補答「表裡要加一列 `xml`」；
> - 第 3 問補答「`sep` 一開始是空字串」。
>
> 抓到的重點：
> - 處理數字的迴圈（`report_one`、`main`）完全不用動，這就是把格式做成操作表的目的；
> - 逗號是「替上一筆加的」，所以印在每一筆的**前面**，不印在後面，這樣就不必知道哪一筆是最後一筆。
>
> **參考答案**【[第 10 課筆記第七節〈操作表：裝滿函式指標的 `struct`〉](../../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html#七函式指標與操作表)；逗號是自己的設計】
>
> 核心關鍵：
> 1. 要改的地方：寫 `xml` 的 `begin`／`item`／`end` 三個函式（用不到的步驟填 `nop`），再在 `output_formats[]` 加一列 `{ "xml", … }`。只改這兩處。
> 2. 處理數字的那段程式碼：不要改。
> 3. 逗號的做法：每一筆的**前面**印 `sep`。`sep` 一開始是 `""`，印完一筆才換成 `","`，所以第一筆前面沒有逗號，最後一筆後面也不會多一個。
>
> 詳細說明：
> - 第 1 點：`find_format` 用迴圈加 `sizeof` 算表的長度，表裡多一列它就找得到，不用改。如果第 4-1 題用 `if`／`switch` 判斷格式，或者每個格式各寫一份迴圈（第 1 版的 `*_handler`），加一個格式就要改好幾個地方。第 4-1 題第 3 階段第 1 點講的就是這件事。
> - 第 3 點：如果逗號印在**後面**，就得先知道「這是不是最後一筆」。但後面的參數可能全部不合法，印到一半時還不知道。你的第 1 版因此多了 `first_success` 旗標和結尾的 `if`，兩個 bug 都出在那裡。改成印在前面，要判斷的只剩「是不是第一筆」，而 `sep` 的初值 `""` 本身就表示了這件事，不需要 `if`。s1-08 作業 3-1 的欄位空白也是用同一招（[踩坑紀錄坑 4、5](../../html/c/good-taste踩坑紀錄-我寫C時犯過的品味問題與改法.html#坑-45沒選選項和欄與欄之間的空白在印的時候才特判)）。
