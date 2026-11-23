# 寫 C 程式碼要照什麼準則？—— Linus 的 good taste 與 kernel coding style 速查

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 8 課・延伸（參考型）
> 日期：2026-11-06
> 情境：第 8 課作業 2-1 寫 `mywc`，同一份程式改了七、八版，每一版都依 Linus 的「good taste」批改。使用者問「我的 `mywc` 跟參考答案哪個比較符合 good taste」「函式只做一件事，所以我的不好嗎？」，接著要一份整理好的準則，**只拿來查，不出題**。
> 對應檔案：準則一的「本課實例」都取自 [`small-project/s1-08-wc-cat/hw2/mywc.c`](../small-project/s1-08-wc-cat/hw2/mywc.c) 的各版本（使用者的作業，進 git）；排版設定是 [`small-project/.clang-format`](../small-project/.clang-format)（Linux kernel 原檔，進 git）。
> 適用範圍：kernel coding style 依 2026-11-06 從 kernel.org 抓的 torvalds/linux 主線 `Documentation/process/coding-style.rst`（1294 行，22 節加附錄）；`clang-format` 是 VS Code C/C++ 擴充套件內建的 23.1.1 版。

> **本篇只放原則**：我自己真的踩過的坑（第 8 課作業起，每條附出處與改法）、以及對品味的追問與爭論，集中記在[〈good taste 踩坑紀錄〉](./good-taste踩坑紀錄-我寫C時犯過的品味問題與改法.md)；本篇第二節的「本課實例」是用來說明準則的例子。

> **這是「參考型」筆記，不是拿來背的。** 用法是：寫完一段 C、或批改說「品味不好」時，打開第二節的檢查清單對照；想知道某條規則的原文與理由，查第三節。依使用者要求，本篇**不出自我測驗、不排複習**。

**一句話結論：good taste 是「怎麼想」——先想資料怎麼放、讓邊界情況變成一般情況、流程從上往下一路讀完；kernel coding style 是「怎麼寫」——tab 縮排、K&R 大括號、80 欄、一行一個宣告、錯誤用 `goto` 集中處理。前者要靠判斷，後者交給工具（`clang-format`、`checkpatch.pl`）檢查。**

---

## 目錄

- [一、兩個來源：good taste 與 coding-style.rst 差在哪](#一兩個來源good-taste-與-coding-stylerst-差在哪)
- [二、good taste 的六條準則（附本課實例）](#二good-taste-的六條準則附本課實例)
- [三、kernel coding style 全部 22 節速查](#三kernel-coding-style-全部-22-節速查)
- [四、工具：哪些交給機器檢查](#四工具哪些交給機器檢查)
- [五、批改時的檢查清單](#五批改時的檢查清單)
- [六、本課的最終版 `mywc.c`](#六本課的最終版-mywcc)
- [七、課後討論](#七課後討論)

---

## 一、兩個來源：good taste 與 coding-style.rst 差在哪

| | good taste（品味） | kernel coding style |
|---|---|---|
| 是什麼 | Linus 在訪談、郵件裡講的**思考方式** | kernel 原始碼樹裡的一份**規格文件** `Documentation/process/coding-style.rst` |
| 管什麼 | 資料結構、特殊情況、流程、要不要抽象 | 縮排、大括號、空白、命名、註解、巨集、錯誤處理的寫法 |
| 怎麼檢查 | 只能靠人判斷（code review） | 大部分可以用工具檢查（第四節） |
| 違反時 | 程式能跑，但難改、容易藏 bug | 程式能跑，但 patch 會被維護者退回 |
| 出處 | 2016 年 TED 訪談的鏈結串列例子、2006 年 Git 郵件列表「爛程式設計師擔心程式碼…」 | coding-style.rst 以 Linus 的第一人稱寫成（「this is what goes for anything that I have to be able to maintain」：凡是我要維護的東西都照這個來） |

兩者有重疊：coding-style.rst 第 6 節（函式要短）、第 7 節（`goto` 集中出口）其實就是 good taste 的「簡單、直接」寫成條文。

Linus 這個人、TED 的鏈結串列例子（`**indirect` 刪節點，含完整原始碼與實測）、Git 怎麼體現「資料結構優先」，已經寫在 [Linus是怎樣的工程師第四節〈品味：消掉特例的程式碼（實測）〉](../linux/Linus是怎樣的工程師-務實、品味、資料結構與不破壞使用者空間.md#四品味消掉特例的程式碼實測)與[第五節〈資料結構優先：Git 是怎麼來的〉](../linux/Linus是怎樣的工程師-務實、品味、資料結構與不破壞使用者空間.md#五資料結構優先git-是怎麼來的)，這裡不重複。

---

## 二、good taste 的六條準則（附本課實例）

這六條是本課程批改程式碼的標準（`CLAUDE.md`「批改程式碼以 Linus Torvalds 的 good taste 為準則」）。每條的「本課實例」都是 `mywc` 改版過程中真的出現過的寫法；完整的實測輸出寫在[作業 2-1 的批改](../small-project/s1-08-wc-cat/README.md)裡。

### 1. 消除特殊情況

**準則**：用更好的資料表示法或寫法，讓邊界情況變成一般情況，而不是多加 `if` 去補。

**為什麼**：每個特殊情況都是一條要另外測試、另外維護的路。兩份「差不多」的程式碼會慢慢長得不一樣，bug 只修到其中一份。

**本課實例**：

- 只有一個檔案時另外走一條路（不印 `total`）——它跟迴圈跑一圈做的事一模一樣：

  ```c
  /* 有特殊情況 */
  if (argc == 2)
          return wc_count(argv[1], &lines, &words, &bytes);
  for (int i = 1; i < argc; i++) {
          ...
  }
  print_total();
  ```

  真正的規則是「超過一個檔案才印總計」，寫成迴圈後面一個條件就好：

  ```c
  /* 沒有特殊情況 */
  for (int i = 1; i < argc; i++)
  	return_val |= wc_count(argv[i], &total_lines, &total_words, &total_bytes);
  if (argc > 2)
  	printf("%7ld %7ld %7ld total\n", total_lines, total_words, total_bytes);
  ```

- 經典例子：從鏈結串列刪節點，用 `struct node **` 指著「指向目標的那個指標」，刪第一個節點不必特判（見 [Linus 筆記第四節](../linux/Linus是怎樣的工程師-務實、品味、資料結構與不破壞使用者空間.md#四品味消掉特例的程式碼實測)）。

**怎麼發現**：同一段程式碼出現兩次、只差一點點；或某個 `if` 只為了某個邊界值存在。問自己「這個特例跟一般情況差在哪？能不能讓一般情況順便涵蓋它？」

### 2. 簡單、直接、短

**準則**：函式只做一件事；巢狀不超過三層；錯誤早點 `return` 或 `goto out`，不要層層包在 `else` 裡；主線從上往下一路讀完。

**為什麼**：讀程式的人腦袋同時只記得住大約 7 件事（coding-style.rst 第 6 節原文：「A human brain can generally easily keep track of about 7 different things」）。巢狀每多一層、出口每多一個，要記的狀態就多一件。

**本課實例**：錯誤處理的標籤**只給失敗的路走**，成功的路在標籤前就 `return 0`：

```c
	if (fp == NULL) {
		err = errno;
		goto err_handle;
	}
	...（數）
	if (ferror(fp))
		err = errno;
	if (fp != stdin)
		fclose(fp);
	if (err != 0)
		goto err_handle;

	...（印、累加）
	return 0;

err_handle:
	fprintf(stderr, "mywc: %s: %s\n",
		filename ? filename : "standard input", strerror(err));
	return 1;
```

讀到 `goto err_handle` 就知道「這裡失敗了」，讀到 `return 0` 就知道「成功到此結束」。反例是改版途中出現過的寫法：成功的路也掉進標籤，再靠 `errno` 是不是 0 分辨——不但多一個要追的狀態，還因為 `errno` 不會自己清 0 而把後面所有檔案都判成失敗（見[第 8 課筆記第四節〈實驗：成功的呼叫不會把 `errno` 清成 0〉](./寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#實驗成功的呼叫不會把-errno-清成-0)）。

**「只做一件事」要看站在哪一層**：`wc_count` 裡有開檔、數、印、累加四個步驟，但從呼叫者（`main`）看，它做的是「處理一個檔案」這一件事。coding-style.rst 第 6 節給的量尺是：一到兩個螢幕（80×24）、長度跟複雜度與縮排層數成反比、區域變數不超過 5～10 個。違反「一件事」的是**同時做兩件不相干的事**（例如順便解析選項、順便印總計）。

### 3. 資料結構優先

**準則**：先想資料怎麼放，好的資料結構會讓程式碼自然變簡單。

**為什麼**：Linus 2006 年在 Git 郵件列表的話：「Bad programmers worry about the code. Good programmers worry about data structures and their relationships.」（爛程式設計師擔心程式碼；好程式設計師擔心資料結構和它們之間的關係。）

**本課實例**：行數、字數、byte 數總是一起出現，可以綁成一個型別：

```c
struct counts {
	long lines;
	long words;
	long bytes;
};

	struct counts total = { 0 };	/* 沒寫到的成員一律補 0 */
```

- `= { 0 }` 一次清 0 所有成員，「`long a, b = 0;` 只初始化 `b`」這種 bug 不可能發生。
- 函式參數從 4 個（檔名＋三個指標）變成 2 個；加總、印出都只對「一個東西」做。
- 判斷值不值得：三個值總是一起被宣告、傳遞、加總、印出時就值得；只是剛好放在一起的變數不必硬綁。

**另一個面向：一個值只代表一件事**。改版途中用 `""` 同時表示「檔名」與「讀 stdin、不印名字」，結果 `printf` 多印一個空白、`./mywc ""` 被誤當成 stdin。「沒有名字」用 `NULL` 表示——它不可能是使用者打的參數。

### 4. 不過度設計

**準則**：不寫用不到的抽象、參數、彈性；解決真實的問題，不解決想像中的問題。

**為什麼**：每一層抽象都要讀的人跳過去看。抽象的價值要等到「有兩個以上的地方需要它」或「需要單獨換掉它」才出現。

**本課實例**：參考答案把 `mywc` 拆成 `count()`、`print_counts()`、`wc_file()` 三個函式，讀的時候要在三個函式之間跳；使用者的版本一個函式從上往下讀完。在目前的需求下，**使用者的版本比較好**。等第 3 題要加 `-l`／`-w`／`-c`、「印哪幾欄」變成單一檔案與 `total` 都要用的邏輯時，再把「印」拆出去才有理由。

**怎麼發現**：問「這個函式／參數／型別現在有幾個使用者？」只有一個、而且拆出來沒有讓原處更好讀，就先不要拆。

### 5. 錯誤處理與正確性

**準則**：系統呼叫與函式庫的回傳值要檢查；`errno` 只在回傳值表示失敗時才有意義；短讀短寫、資源釋放都要顧到；不碰未定義行為。

**為什麼**：good taste 不只是好看。「能跑」的程式在測試沒涵蓋的路上出錯，才是最難抓的 bug。

**本課實例**（全部是 `mywc` 改版途中真的出現、並實測過的）：

| 寫法 | 問題 | 正確寫法 |
|---|---|---|
| `long a, b, c = 0;` | `= 0` 只屬於 `c`，`a`、`b` 是堆疊上的舊資料（`total_words` 印出 `126878963415794`）；`-Wall -O0` 不警告，`-O2` 才有 `-Wmaybe-uninitialized` | 一行一個，各自初始化；或 `struct … = { 0 }` |
| `strcmp(name, "-") == 0 \|\| name == NULL` | `\|\|` 由左往右算，`NULL` 先進了 `strcmp`，segfault（`exit=139`） | `name == NULL \|\| strcmp(name, "-") == 0`：先檢查指標再用它 |
| `err = errno; if (err != 0)`（成功的路也經過） | 成功的呼叫不會把 `errno` 清成 0，上一個檔案的 `ENOENT` 讓後面全部被判成失敗 | 先看回傳值（`NULL`、`ferror`），失敗當下才 `err = errno` |
| `ferror` 時直接 `return 1` | 沒有 `fclose`，每個壞檔案漏一個 fd（`ulimit -n 6` 下第 4 個起 `Too many open files`） | 先關檔再處理錯誤 |
| `printf("%s", filename)`，`filename` 可能是 `NULL` | 未定義行為，glibc 印 `(null)`，別的 C 函式庫可能 segfault | `filename ? filename : "standard input"` |
| `putchar("\n")` | `"\n"` 是字串（位址），被轉成 `int`，只寫出最低一個 byte：`0x1b`（ESC）。`-Wint-conversion` 已經警告 | `putchar('\n')`；**有警告就先別跑** |

### 6. 風格

**準則**：命名清楚、不用匈牙利命名法（Hungarian notation，把型別編進名字，例如 `iCount`、`szName`）；依 kernel coding style 排版。

**為什麼**：風格統一，讀的人就不必在格式上分心；kernel 的 patch 不合風格會直接被退回。

**怎麼做**：排版交給 `clang-format`（第四節），剩下工具管不到的自己注意：一行一個宣告、`if`／`else` 一邊有大括號另一邊也要有、不留註解掉的舊程式碼、`fprintf(stdout, …)` 寫成 `printf(…)`。全部條文見第三節。

**品味問題不改變對錯判定**：本課程的成績表「結果」仍以題目要求與核心關鍵判定，品味意見另外寫（`CLAUDE.md`「批改」一節）。

---

## 三、kernel coding style 全部 22 節速查

依 2026-11-06 的主線 `coding-style.rst`，**全部 22 節加附錄都列出**。「寫使用者空間的 C 時」一欄標明本課程的作業要不要照做：「照做」＝作業也照這條；「kernel 專用」＝牽涉 kernel 內部 API（`kmalloc`、`printk`、Kconfig…），寫 kernel 之前先知道就好。

| 節 | 原文標題 | 規則（重點） | 理由（原文的說法） | 寫使用者空間的 C 時 |
|---|---|---|---|---|
| 1 | Indentation | tab 縮排，一個 tab 8 格；`switch` 與 `case` 對齊同一欄；一行只放一個敘述、一行只放一個賦值；不用逗號省大括號；除了註解與 Kconfig，縮排一律用 tab；行尾不留空白 | 縮排是為了看清楚區塊從哪開始、到哪結束；8 格很快就推到右邊，正好警告你巢狀太深：「if you need more than 3 levels of indentation, you're screwed anyway」（超過 3 層就已經完蛋了） | 照做 |
| 2 | Breaking long lines and strings | 一行以 80 欄為準；超過的拆成合理的幾段，續行明顯往右縮（常見是對齊左括號）；**使用者看得到的字串（如 `printk` 訊息）不要拆** | 拆了字串就 `grep` 不到 | 照做 |
| 3 | Placing Braces and Spaces | K&R：`if`／`switch`／`for`／`while`／`do` 的 `{` 放在行尾，`}` 自己一行；**只有函式**的 `{` 另起一行；`} else {`、`} while (…);` 接在同一行；單一敘述不加大括號，但 `if`／`else` 只要有一邊需要，兩邊都加；迴圈裡不只一個簡單敘述時要加 | K&R 這樣寫，而且省空行（「the supply of new-lines on your screen is not a renewable resource」）；函式特別，因為 C 不能巢狀定義函式 | 照做 |
| 3.1 | Spaces | `if`、`switch`、`case`、`for`、`do`、`while` 後面加空白；`sizeof`、`typeof`、`alignof`、`__attribute__` 後面不加；括號內側不加空白；`*` 貼著變數名（`char *p`）；二元、三元運算子兩邊加空白；一元運算子、`++`／`--`、`.`／`->` 不加 | 關鍵字和函式長得不一樣，一眼分得出來 | 照做 |
| 4 | Naming | 區域變數短而直接（`i`、`tmp`）；全域變數與全域函式要有描述性的名字（`count_active_users()`，不是 `cntusr()`）；不用大小寫混合、不用匈牙利命名法；避免 master/slave、blacklist/whitelist 等用詞 | C 是簡樸的語言；怕區域變數名字搞混，代表函式太長了（「function-growth-hormone-imbalance syndrome」：函式生長激素失調症） | 照做 |
| 5 | Typedefs | 不要對結構和指標用 `typedef`（`vps_t a;` 看不出是什麼，`struct virtual_container *a;` 看得出來）；只有 5 種情況可以：完全不透明的物件、明確的整數型別、sparse 型別檢查、跟 C99 等價的 `u8`/`u32` 等、跟使用者空間共用的 `__u32` 等 | `typedef` 不會讓程式更好讀，只會把資訊藏起來 | 照做（`struct counts` 就不要 `typedef`） |
| 6 | Functions | 函式要短，只做一件事；一到兩個螢幕（80×24）；長度跟複雜度和縮排層數成反比；區域變數不超過 5～10 個；函式之間空一行；6.1：宣告要寫參數名字、不用 `extern`、屬性有固定順序 | 人腦一次只記得住約 7 件事；兩週後你也要看得懂自己寫的東西 | 照做（6.1 的屬性順序是 kernel 專用） |
| 7 | Centralized exiting of functions | 有多個出口又要做共同的清理時，用 `goto` 跳到函式尾端；不需要清理就直接 `return`；標籤名說明它做什麼（`out_free_buffer:`），不要 `err1:`、`err2:`；小心「one err bug」：一個標籤釋放所有東西，有些路上那東西還是 `NULL`，要拆成多個標籤 | 無條件跳躍好讀、少巢狀、修改時不會漏改某個出口 | 照做 |
| 8 | Commenting | 註解說「做什麼（WHAT）」和「為什麼」，不說「怎麼做（HOW）」；函式本體裡盡量不寫註解，寫在函式開頭；多行註解用 `/*` 、每行 ` * `、`*/` 的格式；資料要註解，所以一行只宣告一個變數 | 程式碼本身要讓人看得出怎麼運作；用註解解釋寫爛的程式碼是浪費時間 | 照做（kernel-doc 格式是 kernel 專用） |
| 9 | You've made a mess of it | 編輯器的預設排版不可靠：emacs 要另外設定、GNU `indent` 加 `-kr -i8`、或用 `scripts/Lindent`、`clang-format`、EditorConfig | 「indent is not a fix for bad programming」：排版工具救不了爛程式 | 照做（本課程用 `clang-format`，見第四節） |
| 10 | Kconfig configuration files | `config` 底下縮一個 tab，help 文字再多兩個空白；危險的功能在提示字串標明（`DANGEROUS`） | — | kernel 專用 |
| 11 | Data structures | 會被建立它的單一執行緒以外看到的資料結構，一定要有參考計數（reference count）；鎖（lock）不能取代參考計數 | kernel 沒有垃圾回收；別的執行緒找得到你的資料結構、你卻沒有計數，幾乎一定有 bug | 觀念照做（多執行緒是第 ④ 站） |
| 12 | Macros, Enums and RTL | 常數巨集與 `enum` 標籤用大寫；一組相關常數用 `enum`；像函式的巨集優先改成 `inline` 函式；多個敘述的巨集包在 `do { … } while (0)`；避免：改變控制流程的巨集、依賴特定名字區域變數的巨集、當左值用的巨集、沒加括號的運算式、巨集裡的區域變數撞名 | 巨集長得像函式卻不照函式的規則走，讀的人會被騙 | 照做 |
| 13 | Printing kernel messages | 訊息拼字正確、簡潔、不加句號；不要把數字括起來 `(%d)`；用 `dev_err()`、`pr_err()` 等，正常運作時保持安靜（用 `pr_debug`） | — | kernel 專用（「錯誤訊息要能 `grep`、正常時安靜」的精神照做） |
| 14 | Allocating memory | 用 `kmalloc_obj(*p, …)` 這類寫法，用 `*p` 而不是寫出型別名；`void *` 回傳值不要轉型；配置失敗不必再印訊息 | 指標型別改了、`sizeof` 忘了改，就是 bug；C 保證 `void *` 能轉成任何指標 | 精神照做：`p = malloc(sizeof(*p))`、不轉型 `malloc` 的回傳值 |
| 15 | The inline disease | 超過 3 行的函式不要加 `inline`；只用一次的 `static` 函式也不必加，gcc 會自己內嵌 | `inline` 太多讓 kernel 變大、指令快取變差，整體變慢 | 照做 |
| 16 | Function return values and names | 名字是動作或命令的函式，回傳錯誤碼（0 成功、`-Exxx` 失敗）；名字是述詞（判斷）的函式，回傳布林（非 0 成功）；回傳計算結果的函式（例如回傳指標）不受此限，用 `NULL` 或 `ERR_PTR` 表示失敗 | 兩種表示法混用是很難找的 bug 來源，C 編譯器分不出整數和布林 | 照做（`wc_count` 回傳 0／1，名字是動作，符合） |
| 17 | Using bool | `bool` 就是 C99 的 `_Bool`，只有 0 或 1，不用 `!!`；用 `true`／`false` 而不是 1／0；在乎大小與對齊的結構不要用 `bool`；很多布林值時合成位元欄位或 `flags` | 可讀性；`bool` 的大小隨架構不同 | 照做（`in_word` 可以是 `bool`，要 `#include <stdbool.h>`） |
| 18 | Don't re-invent the kernel macros | 用現成的 `ARRAY_SIZE`、`sizeof_field`、`min()`／`max()` 等，不要自己再寫一份 | — | kernel 專用（精神：先找標準函式庫有沒有） |
| 19 | Editor modelines and other cruft | 原始碼裡不要放編輯器設定（`-*- mode: c -*-`、`/* vim:set sw=8 noet */`） | 每個人有自己的編輯器設定，原始碼不該蓋掉它 | 照做 |
| 20 | Inline assembly | C 做得到就不要用組合語言；常用的片段包成小函式；大段的放 `.S` 檔；多個指令每個一行、用 `\n\t` 結尾 | — | 照做（課程目前沒用到） |
| 21 | Conditional Compilation | `.c` 裡盡量不要 `#if`／`#ifdef`，改在標頭檔提供空的替代函式；整個函式編掉，不要編掉半個運算式；用 `IS_ENABLED(CONFIG_…)` 放在一般的 `if` 裡；長的 `#endif` 後面註明條件 | `#ifdef` 讓邏輯難以追蹤；`IS_ENABLED` 讓編譯器仍然檢查被關掉的那段 | 精神照做（`IS_ENABLED` 是 kernel 專用） |
| 22 | Do not crash the kernel | 少用 `panic()`；新程式碼不要用 `BUG()`／`BUG_ON()`，改用 `WARN_ON_ONCE()` 並盡量能恢復；`WARN` 只用在「不該發生」的情況；`BUILD_BUG_ON()` 可以用 | 要不要讓系統當掉應該由使用者決定，不是開發者；「懶得寫錯誤處理」不是用 `BUG()` 的理由 | kernel 專用（精神：錯誤要處理，不要直接 `abort()`） |
| 附錄 | References | K&R《The C Programming Language》第二版、Kernighan 與 Pike《The Practice of Programming》、GNU 手冊、WG14、Greg Kroah-Hartman 2002 年 OLS 的 coding style 演講 | — | 前兩本值得讀 |

**查原文**：kernel 原始碼樹的 `Documentation/process/coding-style.rst`，或線上版 <https://www.kernel.org/doc/html/latest/process/coding-style.html>。開頭第一段 Linus 就說了：先把 GNU coding standards 印出來，**不要讀**，燒掉——kernel 的風格跟 GNU 的不一樣。

> 課後討論：[第七節第 1 章〈命名：官方規則之外，kernel 原始碼裡的慣例〉](#1-命名官方規則之外kernel-原始碼裡的慣例)（第 4 節 Naming 的延伸）

---

## 四、工具：哪些交給機器檢查

| 工具 | 檢查什麼 | 檢查不了什麼 | 本課程的狀態 |
|---|---|---|---|
| `gcc -Wall -Wextra` | 型別不合（`-Wint-conversion` 抓到 `putchar("\n")`）、有號無號比較等 | 大多數邏輯錯誤 | 每題都要開；**有警告就先別跑** |
| `gcc -Wall -O2` | 加上最佳化才有的資料流分析：`-Wmaybe-uninitialized`（`-O0` 抓不到沒初始化的變數，`-O2` 抓得到） | 同上 | 懷疑有沒初始化的變數時另外用 `-O2` 編一次 |
| `clang-format` | 縮排、大括號位置、空白、80 欄換行、指標的 `*` 位置 | 一行一個宣告、`if`／`else` 大括號一致、註解掉的程式碼、命名、所有 good taste 的事 | `small-project/.clang-format` 是 kernel 原檔，VS Code 按 Ctrl+Shift+I 就會套用 |
| `scripts/checkpatch.pl` | kernel 的風格檢查腳本：除了排版，還檢查一行多個宣告、`if`／`else` 大括號、`printk` 寫法、拼字等數百條規則 | good taste | **未實測**：要從 kernel 原始碼樹拿到這支 perl 腳本，到 K0 寫 patch 時再實際用 |

**`clang-format` 怎麼找到設定**：VS Code C/C++ 擴充套件的 `C_Cpp.clang_format_style` 預設是 `file`，從目前檔案的資料夾一路往上層找 `.clang-format`；找不到時用 `C_Cpp.clang_format_fallbackStyle`，預設 `Visual Studio`（4 個空白縮排、`{` 另起一行）。在 `small-project/` 底下會找到 kernel 的設定。確認讀到的是哪份設定：

```sh
# 在 small-project 底下任一資料夾執行，印出最後生效的設定（只看三項）
~/.vscode/extensions/ms-vscode.cpptools-1.35.6-linux-x64/LLVM/bin/clang-format --style=file --dump-config | grep -E "^(UseTab|IndentWidth|BreakBeforeBraces):"
```

```text
BreakBeforeBraces: Custom
IndentWidth:     8
UseTab:          Always
```

- `UseTab: Always`、`IndentWidth: 8`：tab 縮排、一層 8 格（第 1 節）。
- `BreakBeforeBraces: Custom`：大括號位置照設定檔裡的 `BraceWrapping` 細項，其中 `AfterFunction: true`、`AfterControlStatement: false`，也就是只有函式的 `{` 另起一行（第 3 節）。
- 存檔時自動排版：在 VS Code 的 `settings.json` 加 `"[c]": { "editor.formatOnSave": true }`。

---

## 五、批改時的檢查清單

寫完一段 C、交作業前，從上到下對一次（1～4 是正確性，5～9 是 good taste，10 是風格）：

1. `gcc -Wall -Wextra` 沒有警告？懷疑有沒初始化的變數時，`-O2` 也編一次。
2. 每個系統呼叫與函式庫呼叫的回傳值都檢查了？`errno` 只在回傳值表示失敗之後才讀？
3. 每個開啟的資源（`FILE *`、fd、`malloc`）在**每一條**路上都有釋放，包括錯誤的路？
4. 會不會把 `NULL` 傳給 `%s`、`strcmp`？用指標之前先檢查？
5. 有沒有同一段程式碼寫了兩次、只差一點？（→ 準則 1）
6. 有沒有只為了某個邊界值存在的 `if`？能不能讓一般情況涵蓋它？（→ 準則 1）
7. 巢狀超過三層？錯誤的出口能不能改成 `goto`，讓主線從上往下讀完？（→ 準則 2）
8. 一起出現的幾個值，該不該綁成 `struct`？一個變數有沒有身兼兩種意思？（→ 準則 3）
9. 有沒有只有一個使用者、拆出來也沒讓原處更好讀的函式或參數？（→ 準則 4）
10. 跑過 `clang-format`？一行一個宣告、`if`／`else` 大括號一致、沒有註解掉的舊程式碼？（→ 第三節）

---

## 六、本課的最終版 `mywc.c`

上面的實例最後收斂成這份（檔案：[`hw2/mywc.c`](../small-project/s1-08-wc-cat/hw2/mywc.c)，使用者的作業，2026-11-06 版）。`gcc -Wall -Wextra`（`-O0`、`-O2`）沒有警告，`clang-format` 排過沒有差異，題目的測試輸出跟 `LC_ALL=C wc` 逐 byte 相同：

```c
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>

static int wc_count(const char *filename, long *lines, long *words, long *bytes)
{
	int err = 0;
	int in_word = 0;
	int c;
	long byte_count = 0;
	long line_count = 0;
	long word_count = 0;
	FILE *fp = stdin;

	if (filename != NULL && strcmp(filename, "-") != 0)
		fp = fopen(filename, "r");
	if (fp == NULL) {
		err = errno;
		goto err_handle;
	}

	while ((c = fgetc(fp)) != EOF) {
		byte_count++;
		if (c == '\n')
			line_count++;
		if (isspace(c) || !isprint(c)) {
			in_word = 0;
		} else if (!in_word) {
			in_word = 1;
			word_count++;
		}
	}

	if (ferror(fp))
		err = errno;
	if (fp != stdin)
		fclose(fp);
	if (err != 0)
		goto err_handle;

	printf("%7ld %7ld %7ld", line_count, word_count, byte_count);
	if (filename != NULL)
		printf(" %s", filename);
	putchar('\n');

	*lines += line_count;
	*words += word_count;
	*bytes += byte_count;

	return 0;

err_handle:
	fprintf(stderr, "mywc: %s: %s\n",
		filename ? filename : "standard input", strerror(err));
	return 1;
}

int main(int argc, char *argv[])
{
	int return_val = 0;
	long total_lines = 0;
	long total_words = 0;
	long total_bytes = 0;

	if (argc == 1)
		return wc_count(NULL, &total_lines, &total_words, &total_bytes);

	for (int i = 1; i < argc; i++)
		return_val |= wc_count(argv[i], &total_lines, &total_words,
				       &total_bytes);

	if (argc > 2)
		printf("%7ld %7ld %7ld total\n", total_lines, total_words,
		       total_bytes);

	return return_val;
}
```

```sh
gcc -Wall -Wextra mywc.c -o mywc
```

對照六條準則：沒有特殊情況（準則 1）；錯誤只有一個出口、主線從上往下讀（準則 2）；`NULL` 只代表「不印名字」、給人看的名字另外處理（準則 3）；沒有多餘的函式（準則 4）；回傳值、`errno`、`fclose`、`NULL` 都顧到（準則 5）；kernel 排版（準則 6）。唯一還可以考慮的是把三個計數綁成 `struct counts`（準則 3），值不值得留到第 3 題再判斷。

## 七、課後討論

追問與延伸討論集中在這一節，正文被問到的地方放一行連結指過來。這篇是放原則的參考筆記，課後討論不出自我測驗。

- [第 1 章](#1-命名官方規則之外kernel-原始碼裡的慣例)：命名：官方規則之外，kernel 原始碼裡的慣例

### 1. 命名：官方規則之外，kernel 原始碼裡的慣例

> 2026-11-23 課後提問：「告訴我kernel對於函式 變數 全域變數等命名方式」
> 正文出處：[第三節〈kernel coding style 全部 22 節速查〉](#三kernel-coding-style-全部-22-節速查)的第 4 節 Naming、第 5 節 Typedefs、第 7 節 Centralized exiting、第 12 節 Macros、第 16 節 Function return values and names 那幾列

#### 官方文件寫的（正文第三節已列，這裡整理成一張表）

| 對象 | 規則 | 例子 |
|---|---|---|
| 所有名字 | 全部小寫、底線分字；不用大小寫混合（`CountUsers`）、不用匈牙利命名法（`iCount`、`szName`） | `count_active_users` |
| 區域變數 | 短而直接 | `i`、`tmp`、`ret`、`p` |
| 全域函式、全域變數 | 有描述性，看名字就知道做什麼 | `count_active_users()`，不是 `cntusr()` |
| 常數巨集、`enum` 成員 | 全部大寫 | `MAX_ERRNO`、`DCACHE_OP_HASH` |
| 像函式的巨集 | 可以小寫，但最好改成 `static inline` 函式 | — |
| `goto` 標籤 | 照它做的事取名 | `out_free_buffer:`，不要 `err1:` |
| 函式名與回傳值 | 名字是**動作**的回傳錯誤碼（0／`-Exxx`）；名字是**判斷**的回傳 `bool` | `add_work()` 回 `int`；`pci_is_bridge()` 回 `bool` |
| `typedef` | 不替 `struct`、指標取別名 | 寫 `struct inode *`，不寫 `inode_t` |

#### 原始碼裡的慣例（文件沒寫）

下面的例子都是 2026-11-23 在本機 Ubuntu 的 kernel 標頭檔套件（`/usr/src/linux-hwe-7.0-headers-7.0.0-43/include/linux/`）用 `grep` 找到的，行號是那個版本的。

| 慣例 | 意思 | 例子（檔案：行號） |
|---|---|---|
| 子系統前綴 | 全域的名字以所屬子系統開頭；C 沒有命名空間（namespace），整個 kernel 的全域名字共用一個空間，前綴就是手工的命名空間 | `pci_is_bridge()`（`pci.h`:769）、`ext4_`、`tcp_`、`vfs_` |
| 檔案內部一律 `static` | 沒加 `static` 的名字會變成 `GLOBAL` 符號、可能跟別的檔案撞名（[多檔筆記第四節](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#四符號表o-之間靠名字接起來)）；加了 `static`，名字就可以短 | `static int show(...)` 這種短名字只會出現在檔案內部 |
| 全域變數很少 | 真的要全域的，帶前綴、在標頭檔用 `extern` 宣告；少數歷史很久的例外名字很短 | `extern unsigned long volatile ... jiffies;`（`jiffies.h`:86） |
| `__` 開頭 | 「低一層」的版本：通常少做檢查或不拿鎖，呼叫的人自己負責 | `__f_setown()`／`f_setown()`（`fs.h`:1392、1393）、`__msecs_to_jiffies()`（`jiffies.h`:490） |
| `_locked` 結尾 | 通常表示呼叫前已經拿著鎖 | `bpf_set_dentry_xattr_locked()`（`bpf_lsm.h`:53） |
| `is_locked` 結尾 | 不一樣：這是**判斷**「有沒有上鎖」，回傳真假 | `bit_spin_is_locked()`（`bit_spinlock.h`:105） |
| `struct` 欄位的縮寫前綴 | 欄位名帶所屬 `struct` 的縮寫，`grep i_size` 不會撈到別的 `struct` 的 `size`；舊慣例，新的 `struct` 不一定照做 | `inode` 的 `i_size`（`fs.h`:799）、`dentry` 的 `d_op`（`dcache.h`:108）、`file` 的 `f_pos` |
| 操作表 | `<物件>_operations` 或 `<物件>_ops` | `file_operations`、`seq_operations`、`regulator_ops`（[LWN 導讀第 3 週第三節第 2 段](../lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.md#第-2-段method-dispatch最單純的操作表)） |

**`__` 開頭在使用者空間不要用**：C 標準把 `__` 開頭（以及 `_` 加大寫字母開頭）的名字保留給「實作」——編譯器和標準函式庫。kernel 不連 libc，自己就是實作，所以可以用；你寫的使用者空間程式（課程作業）用了，可能跟 glibc 或 gcc 內部的名字撞到。

**寫作業時怎麼套用**：照第一張表就好；第二張表是讀 kernel 原始碼時用來猜名字意思的——看到 `__foo()` 先想「這是少了檢查或鎖的版本，真正的入口是 `foo()`」，看到 `foo_locked()` 先去找呼叫它的地方拿了哪把鎖。

