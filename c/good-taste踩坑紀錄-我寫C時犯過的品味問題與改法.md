# good taste 踩坑紀錄：我寫 C 時犯過的品味問題與改法

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 8 課起・延伸（踩坑紀錄）
> 建立日期：2026-11-10
> 情境：第 8 課作業四題（`mycat`、`mywc`、`mywc -lwc`、`tohex`）每一份都照 Linus 的 good taste 批改、改了好幾輪。使用者要把**自己真的踩過的坑**集中成一篇，之後**所有跟 good taste 有關的討論都記在這裡**；原則本身留在[〈Linus 的 good taste 與 kernel coding style 速查〉](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md)。
> 對應檔案：坑的出處是 [`small-project/s1-08-wc-cat/`](../small-project/s1-08-wc-cat/README.md) 的作業 `hw1/`～`hw4/`（使用者的作業，進 git）；`tohex` 第 4 階段每一輪的驗證紀錄在 [`learning/學習進度.md`](../learning/學習進度.md) 第五節。

> **這是紀錄，不出自我測驗、不排複習**（2026-11-10 使用者確認）。準則速查第二節的「本課實例」照舊保留，用來說明準則；這裡收的是完整的踩坑經過。

**一句話結論：我踩過的坑大多是同一件事的不同樣子——同一個規則寫在兩個地方（特殊情況、重複的錯誤處理、拆成兩半的一行輸出），以及「改了一邊、忘了另一邊」。看到「差不多的程式碼出現兩次」就停下來想：能不能只寫一次？**

---

## 目錄

- [一、這篇怎麼用：跟準則速查的分工](#一這篇怎麼用跟準則速查的分工)
- [二、坑的總表](#二坑的總表)
- [三、特殊情況與重複：同一件事寫了兩次](#三特殊情況與重複同一件事寫了兩次)
- [四、資料怎麼放：一個值、一組值、一張表](#四資料怎麼放一個值一組值一張表)
- [五、函式的分工與介面](#五函式的分工與介面)
- [六、錯誤處理與正確性](#六錯誤處理與正確性)
- [七、改程式時的坑：改了定義、沒改呼叫端](#七改程式時的坑改了定義沒改呼叫端)
- [八、不過度設計與風格](#八不過度設計與風格)
- [九、討論紀錄](#九討論紀錄)

---

## 一、這篇怎麼用：跟準則速查的分工

| | [準則速查](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md) | 本篇（踩坑紀錄） |
|---|---|---|
| 放什麼 | Linus 的六條準則、kernel coding style 22 節、工具 | **我自己**的程式裡真的出現過的寫法 |
| 怎麼長 | 原則很少變動 | 每次批改、討論到品味就**往後加** |
| 怎麼用 | 想知道「規則是什麼、為什麼」 | 寫完程式、交作業前，掃一遍總表，看有沒有又犯同一個坑 |

**每個坑的格式**：出處（哪一題、第幾輪）→ 我的寫法 → 為什麼不好 → 改法 → 對應準則速查的哪一條。坑的編號照發現的順序往後加、**不重排**（別的地方可能連過來）；新的坑放進它所屬的那一節，總表照編號加一列。

**以後的規則**（`CLAUDE.md`「批改」一節）：批改程式碼的品味意見、使用者對品味的追問與爭論，結論都記到這篇；同一個坑再犯時，在原本那一條補「再犯」紀錄，不另開新條。

---

## 二、坑的總表

| # | 坑 | 一句話改法 | 準則 | 出處 |
|---|---|---|---|---|
| 1 | 「沒有參數」另外抄一份讀 `stdin` 的迴圈 | 沒參數＝只有一個 `-`，走同一條路 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 1-1 |
| 2 | 同一段錯誤處理寫兩次 | 失敗時只記 `err`，最後印一次 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 1-1 |
| 3 | 只有一個檔案時另走一條路（不印 `total`） | 規則是「超過一個才印總計」：迴圈後一個 `if` | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 2-1 |
| 4 | 「沒選選項」在印的時候才特判 | 解析完選項時就設成三欄全選 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 3-1 |
| 5 | 欄與欄之間的空白用旗標追蹤 | `sep` 從 `""` 開始，印完一欄換成 `" "` | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 3-1 |
| 6 | 六種型別寫成四個幾乎一樣的 `*_to_hex` | 一個迴圈＋每種型別一個小解析函式 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 4-1 第 1 輪 |
| 7 | 錯誤訊息散在每個解析函式裡 | 解析函式只回傳錯誤種類，訊息集中成一張表、一個地方印 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 4-1 第 2 輪 |
| 8 | 用 `""` 同時表示「檔名」和「讀 stdin、不印名字」 | 一個值只代表一件事：沒有名字用 `NULL` | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 2-1 |
| 9 | 三個總是一起出現的數字各自是變數 | 綁成 `struct counts`，`= { 0 }` 一次清 0 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 2-1 |
| 10 | 用三個 `if` 對應 `l`／`w`／`c` | 字串 `"lwc"` 跟 `enum` 同順序，`strchr` 的位置就是索引 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 3-1 |
| 11 | 型別壓成四類，之後再 `strcmp` 找回是哪一種 | 一種型別要知道的事（名字、大小、怎麼解析）做成一張表，只判斷一次 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 4-1 第 1 輪 |
| 12 | 一個指標先指 `long` 再改指 `int`／`short` | 解析函式直接寫進 `union` 裡該型別的成員 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 4-1 第 1 輪 |
| 13 | 整個程式塞在 `main` | 「處理一個檔案」抽成函式，`main` 只剩迴圈 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 1-1 |
| 14 | 三類 byte 硬塞進兩個分支 | 每類 byte 做一件事：空白切字、可印開字、其他不動 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 2-3 |
| 15 | 同一行輸出拆在兩個函式裡印 | 一行只由一個地方印 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 4-1 第 4 輪 |
| 16 | 印 byte 的函式：永遠回傳 0、參數型別逼呼叫端轉型 | 回傳 `void`；參數用 `const void *`，在函式裡轉一次 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 4-1 第 1 輪 |
| 17 | 參數順序跟慣例相反：`(len, ptr)`、`(max, min)` | 照慣例：指標在前長度在後；範圍寫 `(min, max)` | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 4-1 第 4、5 輪 |
| 18 | 只讀的字串參數沒加 `const`；傳值參數反而加 `const` | `const` 加在指標指向的東西上，不加在傳值的參數上 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 4-1 第 2～5 輪 |
| 19 | 先 `fopen` 再判斷參數是不是 `-` | 先決定 `fp` 是什麼，需要時才開 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 1-1 |
| 20 | 讀到一半出錯，部分的數字照樣加進 `total` | 先數進區域變數，成功才加到總計 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 2-1 |
| 21 | 失敗時還是寫了輸出參數 | 輸出參數只在成功時寫 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 4-1 第 3 輪 |
| 22 | `sizeof` 該用的地方寫死 8／4／2 | 用 `sizeof`：C 標準沒保證 `long` 是 8 byte | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 4-1 第 1 輪 |
| 23 | 抄範例裡沒作用的一行（`errno = saved;`） | 每一行都要說得出它在做什麼，說不出就刪 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 1-1 |
| 24 | 改了函式的參數順序，呼叫端沒跟著改 | 改簽名先 `grep` 所有呼叫處；同型別的參數傳反編譯器不會警告，要靠測試 | — | 4-1 第 5 輪 |
| 25 | 改完沒先編譯、看警告就交 | 用題目的 `-Wall -Wextra` 編一次，有警告先處理 | — | 4-1 第 3、5 輪 |
| 26 | 改寫時舊的程式碼沒刪乾淨（殘留的 `fprintf`） | 重構完逐個函式看一遍，「這件事現在誰負責」只有一個答案 | — | 4-1 第 3 輪 |
| 27 | 宣告了用不到的東西（`struct`、表格裡的死欄位） | 用不到就刪 | [不過度設計](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#4-不過度設計) | 3-1、4-1 第 3 輪 |
| 28 | 名字看不出用途（`lwc`、`re`、`temp_ret`、`c_type`） | 名字說「它是什麼」：`show`、`out`、`err`、`name` | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 3-1、4-1 第 4 輪 |
| 29 | 排版：tab／空格混用、大括號位置不一致、超過 80 欄、註解掉的舊程式碼 | 交給 `clang-format`；舊程式碼交給版本控制 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 1-1、4-1 第 1 輪 |

---

## 三、特殊情況與重複：同一件事寫了兩次

這一類是我最常踩的。共同的代價：**兩份「差不多」的程式碼會慢慢長得不一樣，bug 只修到其中一份**。

#### 坑 1：「沒有參數」另外抄一份讀 `stdin` 的迴圈

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)（`mycat`）。
- **我的寫法**：`argc == 1` 時另外寫一個讀 `stdin` 的迴圈；抄過去的那份**沒有 `ferror` 檢查**。
- **為什麼不好**：「沒有參數」其實就是「只有一個參數 `-`」。多一份程式碼就多一個會漏改的地方，這裡已經漏了。
- **改法**：`if (argc == 1) return cat_one("-");`，跟有參數時走同一個函式。

#### 坑 2：同一段錯誤處理寫兩次

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)。
- **我的寫法**：開檔失敗、讀檔失敗各寫一段一字不差的「印訊息、設回傳值」。
- **為什麼不好**：兩種失敗的差別只在「`errno` 從哪裡來」，後面要做的事一樣。
- **改法**：失敗當下只記 `err = errno`，函式最後統一印一次：

  ```c
  	if (err) {
  		fprintf(stderr, "mycat: %s: %s\n", name, strerror(err));
  		return 1;
  	}
  	return 0;
  ```

#### 坑 3：只有一個檔案時另走一條路

- **出處**：[作業 2-1](../small-project/s1-08-wc-cat/README.md#2-1-寫好-mywcc執行下面每一行貼上完整輸出含-exit再貼上把-mywc-換成-lc_allc-wc-的輸出逐行比對三個數字欄寬不同是正常的有不一樣的找出原因修好再貼最後一次的結果筆記第七節wc-數的三個數字多個檔案標準輸入錯誤)（`mywc`），之後在 3-1 又出現一次（`argc > 2` 用錯了量）。
- **我的寫法**：`if (argc == 2) return wc_count(argv[1], …);`，其他情況才跑迴圈、印 `total`。
- **為什麼不好**：它跟迴圈跑一圈做的事一模一樣，唯一差別是「不印 `total`」。
- **改法**：真正的規則是「超過一個檔案才印總計」，寫在迴圈**後面**：`if (nfiles > 1) print_total(…);`。

#### 坑 4、5：「沒選選項」和「欄與欄之間的空白」在印的時候才特判

- **出處**：[作業 3-1](../small-project/s1-08-wc-cat/README.md#3-1-寫好之後執行下面每一行貼上完整輸出並跟-lc_allc-wc-的同一行比對數字與欄的順序筆記第七節wc-的全部選項選項怎麼從-argv-拆出來是你自己的設計用到第二節的-argvij)（`mywc -l -w -c`）。
- **我的寫法**：`print_wc` 裡用 `all_print` 判斷「沒選任何選項」，再用旗標追蹤「前面印過欄了沒」來決定要不要加空白。
- **改法**：「沒選 ＝ 三欄全選」在**解析完選項時**設一次，印的函式就只剩一種情況；分隔符用「第一欄前面印空字串、之後印空白」：

  ```c
  static void print_wc(const char *name, const long n[3], const int show[3])
  {
  	const char *sep = "";

  	for (int i = 0; i < 3; i++) {
  		if (!show[i])
  			continue;
  		printf("%s%7ld", sep, n[i]);
  		sep = " ";
  	}
  	if (name)
  		printf(" %s", name);
  	putchar('\n');
  }
  ```

#### 坑 6：六種型別寫成四個幾乎一樣的函式

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明)（`tohex`）第 1 輪品味評論。
- **我的寫法**：`int_to_hex`、`float_to_hex`、`double_to_hex`…，每個都有自己的迴圈、兩種錯誤訊息、`ret`、呼叫印出函式；`float` 與 `double` 版只差 `strtof`／`strtod` 和大小。
- **為什麼不好**：真正因型別而不同的只有「字串怎麼變成數值」，其他全是重複。
- **改法**：一個迴圈（`to_hex`）＋每種型別一個小的解析函式，用坑 11 的表把兩者接起來。

#### 坑 7：錯誤訊息散在每個解析函式裡

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 2 輪。
- **我的寫法**：五個 `parse_*` 各自 `fprintf(stderr, …)`。
- **改法**：解析函式只**回傳錯誤種類**（`enum`），訊息做成一張以錯誤種類為索引的表，在一個地方印：

  ```c
  static const char *const err_msg[] = {
  	[ERR_FORMAT_INVALID] = "tohex: '%s': not a valid %s\n",
  	[ERR_OUTRANGE] = "tohex: '%s': out of range for %s\n",
  	[ERR_CHAR_INVALID] = "tohex: '%s': %s needs exactly one byte\n"
  };
  ```

  改成這樣後第 3 輪踩到坑 26：`parse_float` 裡還留著一個舊的 `fprintf`，超出範圍時印兩次。

---

## 四、資料怎麼放：一個值、一組值、一張表

Linus 那句「好程式設計師擔心資料結構」在這幾題裡的意思是：**資料放對了，坑 1～7 那種重複和特判會自己消失**。

#### 坑 8：一個值同時代表兩件事

- **出處**：[作業 2-1](../small-project/s1-08-wc-cat/README.md#2-1-寫好-mywcc執行下面每一行貼上完整輸出含-exit再貼上把-mywc-換成-lc_allc-wc-的輸出逐行比對三個數字欄寬不同是正常的有不一樣的找出原因修好再貼最後一次的結果筆記第七節wc-數的三個數字多個檔案標準輸入錯誤)。
- **我的寫法**：`filename` 是「要開的檔名、也是要印的名字」，再讓 `""` 多一個意思「讀 stdin、但不要印名字」。
- **為什麼不好**：多出的意思沒有在每個用到 `filename` 的地方處理，於是出了兩個 bug：沒參數時 `printf` 多印一個空白、`./mywc ""` 被誤當成 stdin。
- **改法**：「沒有名字」用 `NULL` 表示，它不可能是使用者打的參數。

#### 坑 9：三個總是一起出現的數字各自是變數

- **出處**：[作業 2-1](../small-project/s1-08-wc-cat/README.md#2-1-寫好-mywcc執行下面每一行貼上完整輸出含-exit再貼上把-mywc-換成-lc_allc-wc-的輸出逐行比對三個數字欄寬不同是正常的有不一樣的找出原因修好再貼最後一次的結果筆記第七節wc-數的三個數字多個檔案標準輸入錯誤)。
- **我的寫法**：`lines`／`words`／`bytes`、`total_*`、函式的三個指標參數。
- **改法**：

  ```c
  struct counts {
  	long lines;
  	long words;
  	long bytes;
  };

  	struct counts total = { 0 };	/* 沒寫到的成員一律補 0 */
  ```

  `long a, b, c = 0;` 只初始化 `c` 的 bug 就不可能發生；函式參數從 4 個變 2 個。

#### 坑 10：用三個 `if` 把字母對到欄

- **出處**：[作業 3-1](../small-project/s1-08-wc-cat/README.md#3-1-寫好之後執行下面每一行貼上完整輸出並跟-lc_allc-wc-的同一行比對數字與欄的順序筆記第七節wc-的全部選項選項怎麼從-argv-拆出來是你自己的設計用到第二節的-argvij)。
- **改法**：字串跟 `enum` 用同一個順序，字母在字串裡的位置就是陣列索引：

  ```c
  enum { LINES, WORDS, BYTES, NCOUNTS };
  static const char opt_letters[] = "lwc";
  	…
  	const char *pos = strchr(opt_letters, *p);
  	if (!pos)
  		return -1;			/* 不認得的選項 */
  	show[pos - opt_letters] = 1;
  ```

#### 坑 11、12：型別資訊散掉、用一個指標換來換去

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 1 輪。
- **我的寫法**：`get_type` 把六種型別壓成四類，丟掉「到底是哪一種」，之後只好再 `strcmp(argv[1], …)` 四次找回來；印的時候 `p` 先指 `long` 的變數，再用 `if` 改指 `int`、`short` 的。
- **改法**：先問「一種型別要知道哪些事」——名字、大小、怎麼解析——做成一張表，`main` 只查一次；解析函式直接寫進 `union` 裡對的成員，`&v` 就是那個變數的位址，不必換指標：

  ```c
  union u {
  	char c;
  	short s;
  	int i;
  	long l;
  	float f;
  	double d;
  };

  struct rule {
  	const char *name;
  	size_t size;
  	int (*parse)(union u *out, const char *val);
  };

  static const struct rule rules[] = {
  	{ "char", sizeof(char), parse_char },
  	{ "short", sizeof(short), parse_short },
  	…
  };
  ```

  這一步做完，坑 6、7 的重複也跟著消失：迴圈只有一個，差別全在表裡。

---

## 五、函式的分工與介面

#### 坑 13：整個程式塞在 `main`

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)。
- **改法**：「處理一個檔案」是一個完整的動作，抽成 `cat_one()`；`main` 只剩「每個參數做一次、有失敗就回 1」：

  ```c
  	for (int i = 1; i < argc; i++)
  		ret |= cat_one(argv[i]);
  ```

#### 坑 14：三類 byte 硬塞進兩個分支

- **出處**：[作業 2-3](../small-project/s1-08-wc-cat/README.md#2-3-說明你的程式怎麼數字數用-printf--a--bctndn-這-10-個-byte逐個-byte-寫出你的程式裡跟數字有關的變數怎麼變例如現在在不在一個字裡面的變數字數最後字數為什麼是-3再用-printf-ax01b-x02n-這-6-個-byte-同樣逐個走一遍字數為什麼是-1highbin-裡有-0xff0xfe-和中文的-byte你傳給-isspaceisprint-的值是什麼型別範圍是多少為什麼不能直接傳-char筆記第七節wc-數的三個數字第三種-byte第三節)。
- **我的寫法**：「空白」和「不可印」併成同一個 `if`，但兩者該做的事不同（一個切字、一個什麼都不做）。
- **改法**：每類 byte 做一件事，行為直接寫在程式碼上：

  ```c
  		if (isspace(c)) {
  			in_word = 0;		/* 空白：切字 */
  		} else if (isprint(c) && !in_word) {
  			in_word = 1;		/* 可印：開始一個新字 */
  			word_count++;
  		}
  		/* 其他 byte：什麼都不改 */
  ```

#### 坑 15：同一行輸出拆在兩個函式裡印

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 輪。
- **我的寫法**：`to_hex` 印 `"short 1 "`，`print_bytes` 接著印 `"(2 bytes)\n"`。
- **為什麼不好**：讀 `to_hex` 看不出這一行最後長什麼樣；`print_bytes` 偷偷依賴「呼叫我之前游標停在行中間」。
- **改法**：一行只由一個地方印，`print_bytes` 只管 byte：

  ```c
  		printf("%s %s (%zu bytes)\n", r->name, argv[i], r->size);
  		print_bytes(&v, r->size);
  ```

#### 坑 16：印 byte 的函式介面

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 1 輪。
- **我的寫法**：函式永遠回傳 0；參數是 `unsigned char *`，5 個呼叫處都要轉型；名字叫 `stdout_print`；用 `*(p + i)`；印 `value` 時算 `byte_length - 1 - i`。
- **改法**：回傳 `void`；參數 `const void *`，在函式裡轉一次；叫 `print_bytes`；寫 `p[i]`；倒數用 `for (size_t i = len; i-- > 0;)`，不必另外算索引。

#### 坑 17：參數順序跟慣例相反

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4、5 輪。
- **我的寫法**：`print_bytes(size_t byte_length, const void *addr)`、`parse_decimal(…, long max, long min)`。
- **為什麼不好**：C 的慣例是指標在前、長度在後（`memcpy(dst, src, n)`、`fwrite(ptr, size, n, fp)`、`write(fd, buf, count)`），範圍寫「小、大」（`clamp(x, lo, hi)`）。跟慣例相反，呼叫的人很容易傳反——坑 24 就是這樣來的。
- **改法**：`print_bytes(const void *addr, size_t len)`、`parse_decimal(…, long min, long max)`。

#### 坑 18：`const` 加錯位置

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 2～5 輪（第 5 輪的討論見[第九節](#九討論紀錄)）。
- **我的寫法**：只讀的字串參數寫 `char *val`；改的時候又把傳值參數也加上 `const`（`const int err_code`、`const long min`）。
- **改法**：`const` 要加在**指標指向的東西**上（`const char *val`），那是對呼叫者的保證：你的字串不會被改。傳值參數本身加 `const` 對外沒有作用（函式拿到的是複本，連函式型別都不算進去），kernel 不這樣寫。

---

## 六、錯誤處理與正確性

這一類不只是好看：每一個都是「測試剛好沒測到」的 bug。

#### 坑 19：先 `fopen` 再判斷是不是 `-`

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)。
- **我的寫法**：不管參數是什麼都先 `fopen`，再 `if (strcmp(name, "-") == 0) fp = stdin;`。
- **為什麼不好**：參數是 `-` 時還是去開一個叫 `-` 的檔案；萬一真的存在，開出來的 `FILE *` 被 `stdin` 蓋掉，永遠不會關（資源洩漏），後面的 `fclose` 關到的是 `stdin`。
- **改法**：先決定 `fp` 是什麼，需要時才開：`FILE *fp = strcmp(name, "-") == 0 ? stdin : fopen(name, "r");`；關檔時 `if (fp != stdin) fclose(fp);`。

#### 坑 20、21：失敗了還是動到輸出

- **出處**：坑 20 是 [作業 2-1](../small-project/s1-08-wc-cat/README.md#2-1-寫好-mywcc執行下面每一行貼上完整輸出含-exit再貼上把-mywc-換成-lc_allc-wc-的輸出逐行比對三個數字欄寬不同是正常的有不一樣的找出原因修好再貼最後一次的結果筆記第七節wc-數的三個數字多個檔案標準輸入錯誤)；坑 21 是 [作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 輪。
- **我的寫法**：坑 20：`wc_count` 透過指標直接改呼叫者的 `lines`／`words`／`bytes`，`ferror` 時雖然不印，`main` 照樣加進 `total`（讀到第 100 個 byte 才出錯的檔案，會把 100 加進總計；題目的測試剛好測不到）。坑 21：解析失敗時也寫了 `*out`。
- **改法**：先算進區域變數，**確定成功才寫到外面**：

  ```c
  	*out = temp;	/* 放在所有錯誤檢查之後 */
  	return SUCCESS;
  ```

#### 坑 22：大小寫死 8／4／2

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 1 輪。
- **為什麼不好**：假設了 `long` 是 8 byte，C 標準沒保證（64 位元 Windows 是 4）。
- **改法**：一律 `sizeof`，而且放進表裡（坑 11 的 `size` 欄）。

#### 坑 23：抄範例裡沒作用的一行

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)。
- **我的寫法**：照筆記的 `openfail.c` 寫了 `errno = saved;`。
- **為什麼不好**：範例需要它，是因為存起來之後中間呼叫了 `printf`（可能改掉 `errno`），呼叫 `perror` 前要放回去；我的程式直接把 `saved` 傳給 `strerror`，這一行等於什麼都沒做。
- **改法**：每一行都要說得出它在做什麼；說不出來，就是不懂它為什麼在那裡，先查清楚再決定留不留。

（2-1 改版途中另外踩過六個正確性的坑：`long a, b, c = 0;`、`NULL` 先進了 `strcmp`、成功的路也讀 `errno`、`ferror` 時漏 `fclose`、印 `NULL` 字串、`putchar("\n")`。它們已經整理在準則速查[第二節第 5 條](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性)的表裡，這裡不重抄。）

---

## 七、改程式時的坑：改了定義、沒改呼叫端

`tohex` 第 4 階段改了十一次，有三次是**照品味評論改完，反而把規格改壞**。這一類不是寫法的品味，是改程式的習慣。

#### 坑 24：改了參數順序，呼叫端沒跟著改

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 8、9 次驗證（2026-11-10）。
- **發生了什麼**：
  - `parse_decimal` 改成 `(min, max)`，三個呼叫端還傳 `(MAX, MIN)` → 所有整數都被判 out of range；修了 `short`、`int` 之後，`long` 那一行又漏了一次。
  - `print_bytes` 改成 `(addr, len)`，呼叫端還是 `print_bytes(r->size, &v)` → 把 1 當位址讀，segfault。
- **為什麼危險**：`min`、`max` 兩個參數型別一樣，傳反了**編譯器不會警告**，只有跑起來才知道；`print_bytes` 那次因為一邊是指標、一邊是整數，gcc 有警告。
- **改法**：改函式簽名時，先 `grep -n '函式名(' *.c` 列出所有呼叫處，一個一個對；改完跑一遍測試。這也是坑 17 要照慣例排參數的原因：照慣例，就比較不會傳反。

#### 坑 25：改完沒先編譯、看警告

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 次（7 個警告）、第 8 次（8 個警告）驗證。
- **改法**：交之前用題目指定的 `gcc -Wall -Wextra` 編一次，**有警告就先別跑**。

#### 坑 26：重構時舊的程式碼沒刪乾淨

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 次驗證。
- **發生了什麼**：照坑 7 把錯誤訊息集中印之後，`parse_float` 裡還留著一個舊的 `fprintf`，超出範圍時同一個錯誤印兩次；同一次還把印 byte 的第二個迴圈寫成 `int i = p`（拿指標當起點），`value:` 後面全空。
- **改法**：重構完逐個函式看一遍，對每一件事問「現在誰負責」，答案只能有一個。

---

## 八、不過度設計與風格

#### 坑 27：宣告了用不到的東西

- **出處**：[作業 3-1](../small-project/s1-08-wc-cat/README.md#3-1-寫好之後執行下面每一行貼上完整輸出並跟-lc_allc-wc-的同一行比對數字與欄的順序筆記第七節wc-的全部選項選項怎麼從-argv-拆出來是你自己的設計用到第二節的-argvij)（宣告了沒用到的 `struct string_array`）、[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 輪（範圍改成直接傳給 `parse_decimal` 之後，表格裡的 `max`／`min` 欄變成沒人讀的死欄位）。
- **改法**：用不到就刪。死欄位比沒有更糟：讀的人會以為它有用，去找誰在讀它。

#### 坑 28：名字看不出用途

- **出處**：[作業 3-1](../small-project/s1-08-wc-cat/README.md#3-1-寫好之後執行下面每一行貼上完整輸出並跟-lc_allc-wc-的同一行比對數字與欄的順序筆記第七節wc-的全部選項選項怎麼從-argv-拆出來是你自己的設計用到第二節的-argvij)（`lwc`、`lwb`）、[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 輪（`re`、`temp_ret`、`union u temp`、`origin_value`、`c_type`）。
- **改法**：名字說「它是什麼」：`show`（要不要印）、`n`（數到多少）、`out`、`err`、`v`、`arg`、`name`。`temp` 什麼都沒說。

#### 坑 29：排版

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)（註解掉的除錯碼、`{` 位置）、[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 1 輪（tab 與空格混用、函式的 `{` 有的在同一行有的在下一行、6 行超過 80 欄、單一敘述的 `for` 加大括號）；第 5 輪還有 `printf(…,r->name` 逗號後少空白。
- **改法**：排版交給 `clang-format`（準則速查第四節）；舊程式碼交給版本控制，不要註解掉留著。

---

## 九、討論紀錄

使用者對品味意見的追問、爭論與結論，照時間往後加。

#### 2026-11-10：「你不是說不變的參數加 `const` 嗎？」（坑 18）

- **背景**：第 5 輪我說「只讀不寫的 `char *val` 要寫成 `const char *`」，使用者照這個原則把傳值參數也加了 `const`（`const int err_code`、`const long min`）。
- **結論**：兩種 `const` 位置不同、意思不同。本機實測：

  ```c
  void f(int x);                  /* 宣告：沒有 const */
  void f(const int x)             /* 定義：加了 const，型別仍然相容，零警告 */
  {
  	x = 5;                      /* error: assignment of read-only parameter 'x' */
  }

  void g(const char *s)
  {
  	s[0] = 0;                   /* error: assignment of read-only location '*s' */
  }
  ```

  - `const char *s` 保護的是**呼叫者的字串**，是函式型別的一部分，看簽名就知道可以放心把字串交出去。
  - `const int x` 只保護函式裡的**複本**，不算進函式型別，對呼叫者沒有任何保證。
- **判定**：傳值參數加 `const` 不是錯，是風格選擇；kernel 不這樣寫（讓簽名變長、沒有資訊量，還讓那一行超過 80 欄）。這一點不擋收尾，使用者最後選擇拿掉。我第 5 輪的說法不夠精確，應該說「**指標指向的資料**不會被改，就加 `const`」。

---

> 新增坑或討論時：坑放進所屬的節、編號往後接，總表加一列；同一個坑再犯，在原條目補一行「再犯：出處」。
