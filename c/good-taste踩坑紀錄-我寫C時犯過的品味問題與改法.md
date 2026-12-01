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
| 5 | 欄與欄之間的空白用旗標追蹤 | `sep` 從 `""` 開始，印完一欄換成 `" "` | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 3-1、s1-10 4-1（再犯：`json` 逗號用 `first_success` 旗標） |
| 6 | 六種型別寫成四個幾乎一樣的 `*_to_hex` | 一個迴圈＋每種型別一個小解析函式 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 4-1 第 1 輪 |
| 7 | 錯誤訊息散在每個解析函式裡 | 解析函式只回傳錯誤種類，訊息集中成一張表、一個地方印 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | 4-1 第 2 輪 |
| 8 | 用 `""` 同時表示「檔名」和「讀 stdin、不印名字」 | 一個值只代表一件事：沒有名字用 `NULL` | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 2-1 |
| 9 | 三個總是一起出現的數字各自是變數 | 綁成 `struct counts`，`= { 0 }` 一次清 0 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 2-1 |
| 10 | 用三個 `if` 對應 `l`／`w`／`c` | 字串 `"lwc"` 跟 `enum` 同順序，`strchr` 的位置就是索引 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 3-1 |
| 11 | 型別壓成四類，之後再 `strcmp` 找回是哪一種 | 一種型別要知道的事（名字、大小、怎麼解析）做成一張表，只判斷一次 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 4-1 第 1 輪 |
| 12 | 一個指標先指 `long` 再改指 `int`／`short` | 解析函式直接寫進 `union` 裡該型別的成員 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | 4-1 第 1 輪 |
| 13 | 整個程式塞在 `main` | 「處理一個檔案」抽成函式，`main` 只剩迴圈 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 1-1、s1-09 1-1（再犯） |
| 14 | 三類 byte 硬塞進兩個分支 | 每類 byte 做一件事：空白切字、可印開字、其他不動 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 2-3 |
| 15 | 同一行輸出拆在兩個函式裡印 | 一行只由一個地方印 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 4-1 第 4 輪 |
| 16 | 印 byte 的函式：永遠回傳 0、參數型別逼呼叫端轉型 | 回傳 `void`；參數用 `const void *`，在函式裡轉一次 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 4-1 第 1 輪 |
| 17 | 參數順序跟慣例相反：`(len, ptr)`、`(max, min)` | 照慣例：指標在前長度在後；範圍寫 `(min, max)` | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 4-1 第 4、5 輪 |
| 18 | 只讀的字串參數沒加 `const`；傳值參數反而加 `const` | `const` 加在指標指向的東西上，不加在傳值的參數上 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 4-1 第 2～5 輪、s1-09 1-1 第 4 階段（再犯）、s1-09 2-1（再犯）、s1-10 4-1（再犯）、11-25 複習 struct 5-2（再犯） |
| 19 | 先 `fopen` 再判斷參數是不是 `-` | 先決定 `fp` 是什麼，需要時才開 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 1-1 |
| 20 | 讀到一半出錯，部分的數字照樣加進 `total` | 先數進區域變數，成功才加到總計 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 2-1 |
| 21 | 失敗時還是寫了輸出參數 | 輸出參數只在成功時寫 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 4-1 第 3 輪 |
| 22 | `sizeof` 該用的地方寫死 8／4／2 | 用 `sizeof`：C 標準沒保證 `long` 是 8 byte | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | 4-1 第 1 輪 |
| 23 | 抄範例裡沒作用的一行（`errno = saved;`） | 每一行都要說得出它在做什麼，說不出就刪 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | 1-1 |
| 24 | 改了函式的參數順序，呼叫端沒跟著改 | 改簽名先 `grep` 所有呼叫處；同型別的參數傳反編譯器不會警告，要靠測試 | — | 4-1 第 5 輪、s1-09 2-1 第 4 階段（再犯：參數 `v` 改名 `arg`，第 17、18、37 行沒改） |
| 25 | 改完沒先編譯、看警告就交 | 用題目的 `-Wall -Wextra` 編一次，有警告先處理 | — | 4-1 第 3、5 輪、s1-09 1-1 第 4 階段（再犯）、s1-09 2-1 第 4 階段第 3 版（再犯：編譯失敗就交）、s1-09 1-1 第 4 階段第 3 版（再犯：`char *t` 的 3 個警告就交）、s1-09 1-1 第 4 階段第 5 版（再犯：`int i` 比 `sizeof` 的 `-Wsign-compare`）、s1-10 4-1 第 2 版（再犯：`putchar("\n")` 的 `-Wint-conversion`）、s1-10 4-1 第 4 階段第 1 版（再犯：沒跑題目的 `json 12 255 1` 就交，第一行變 `[,`）、s1-10 4-1 第 4 階段第 4 版（再犯：`i >> 1` 的 `-Wunused-value`） |
| 26 | 改寫時舊的程式碼沒刪乾淨（殘留的 `fprintf`） | 重構完逐個函式看一遍，「這件事現在誰負責」只有一個答案 | — | 4-1 第 3 輪、s1-09 2-1 第 4 階段（再犯：拿掉 `memcpy` 後 `<string.h>` 沒刪） |
| 27 | 宣告了用不到的東西（`struct`、表格裡的死欄位） | 用不到就刪 | [不過度設計](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#4-不過度設計) | 3-1、4-1 第 3 輪 |
| 28 | 名字看不出用途（`lwc`、`re`、`temp_ret`、`c_type`） | 名字說「它是什麼」：`show`、`out`、`err`、`name` | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 3-1、4-1 第 4 輪、s1-09 2-1（`v`、`l`）、s1-09 1-1 第 4 階段第 4 版（`special_c`、`set_n`）、s1-10 4-1（`check_format`） |
| 29 | 排版：tab／空格混用、大括號位置不一致、超過 80 欄、註解掉的舊程式碼 | 交給 `clang-format`；舊程式碼交給版本控制 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | 1-1、4-1 第 1 輪、s1-09 2-1 第 4 階段（`// int l = 39;`）、s1-09 1-1 第 4 階段第 7 版（`types[]` 一行 99 欄）、s1-10 4-1（再犯：tab／空白混用） |
| 30 | 「值 → 字元」寫成 8 個 `if`／`else if`，比對右移過的值、每支都重複同一句指定 | 用規格上的常數：`switch` 每個 `case` 直接 `return`，或 `{值, 字元}` 表＋迴圈 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | s1-09 1-1、s1-09 1-1 第 4 階段第 2、4 版（再犯：拿掉 `?`；索引仍寫 `[010]`） |
| 31 | 原地改寫輸入值（`mode = mode >> 9`），後面的常數都要心算扣掉位移 | 原始值不改，每次用規格上的遮罩從它取 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | s1-09 1-1 |
| 32 | 迴圈裡用 `j == 0` 特判某一組（其他人的 `t`／`T`） | 每組的差異放進表格欄位，迴圈沒有特例 | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | s1-09 1-1 |
| 33 | 先寫一個字元再回頭覆蓋，索引用 `9 - 3 * j` 推；`'\0'` 另外寫（漏寫、寫錯格） | 每一格只寫一次：`*p++` 照輸出順序寫，最後 `*p = '\0'` | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | s1-09 1-1 第 1、2 輪、s1-09 2-1（再犯）、s1-09 1-1 第 4 階段第 2 版（再犯：`'\0'` 又漏了） |
| 34 | 只在本檔用、不會改的查表陣列寫成一般全域變數 | 寫成 `static const` | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | s1-09 1-1、s1-10 4-1（再犯：函式與操作表沒 `static`） |
| 35 | `mode & mask == mask` 沒加括號（`==` 比 `&` 優先） | 測試位元直接寫 `if (mode & mask)`；要比對整個欄位才寫 `(mode & mask) == val`，括號一定加 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | s1-09 1-1 草稿 |
| 36 | 迴圈裡 `if` 套 `if` 套 `if`，最內層才做事 | 條件用 `&&` 合併，或換掉迴圈的單位讓條件消失；巢狀不超過三層 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | s1-09 1-1 草稿 |
| 37 | 迴圈的單位選錯：逐個位元跑，再用 `j % 3 == 0` 挑出每組的 `x` | 輸出是「三組、每組三個字元」，迴圈就跑三組，每組依序寫 `r`、`w`、第 3 個字元 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | s1-09 1-1 草稿 |
| 38 | 同一組的資料拆成兩個平行陣列（`l_special[]`、`u_special[]`），靠同一個索引對齊 | 一組一列的 `struct` 陣列 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | s1-09 1-1 第 4 階段 |
| 39 | 多一個「找到了沒」的旗標變數（`first_one = -1`），其實目標變數本身的 0 就能表示 | 用目標變數自己的初值判斷，或換一個不需要狀態的算法（`x & -x`） | [消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況) | s1-09 2-1 |
| 40 | 用 `memcpy` 拷 `long` 的前 4 個 byte 當成轉成 32 位元 | 範圍檢查過就直接指定 `unsigned int x = val;`；`memcpy` 拷的是記憶體順序，跟位元組順序有關 | [錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性) | s1-09 2-1、s1-10 4-1 第 1 版（再犯） |
| 41 | 要一個位元樣式，卻借一個意思不相干的常數轉型得到（`(uint32_t)INT_MIN` 當「只有最高位是 1」） | 直接寫出要的東西：`1u << 31` 或 `0x80000000u` | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | s1-09 2-1 第 4 階段 |
| 42 | 用了 C 函式庫的內部名字（`__S_ISUID`、`__S_IEXEC`），跟公開名字（`S_IRUSR`）混用 | 用公開的 `S_ISUID`、`S_IXUSR`；兩個底線開頭的名字是保留給實作的 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | s1-09 1-1 第 4 階段第 4 版 |
| 43 | 同一個算式在 `if`、`else` 兩個分支各寫一次 | 分支前算一次存成變數，兩邊都用它 | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | s1-09 1-1 第 4 階段第 4 版 |
| 44 | 用 `unsigned long` 代替 `size_t`（`sizeof` 比較的迴圈變數） | 大小、索引一律寫 `size_t`，不要寫死「這台機器上剛好一樣」的型別 | [風格](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#6-風格) | s1-09 1-1 第 4 階段第 7 版、s1-10 4-1（再犯） |
| 45 | 操作表的函式指標包下整件事（每個格式一個 handler），共用的解析迴圈抄進每一格 | 表裡只放因格式而不同的步驟（`begin`／`item`／`end`），迴圈寫一次、只透過函式指標輸出 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | s1-10 4-1 |
| 46 | 某個格式專用的狀態（`json_use_sep`）寫成全域變數，由 `main` 去設 | 狀態跟著用它的人走：當參數傳給 `item`（`sep`），或由 `report_one` 管；共用的迴圈不知道有哪些格式 | [資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先) | s1-10 4-1 第 4 階段第 1 版 |
| 47 | 陣列參數保留 `[6]`（`double average(double t[6], size_t n)`），看起來像收一個 6 格陣列，其實是指標 | 照編譯器實際的意思寫：`const double *t, size_t n` | [簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短) | [11-28 複習陣列 2-2](../review/2026-11-28-函式庫-陣列-struct-位元-wc-字元.md#陣列-2-變形題double-陣列傳進-average)（再犯：12-01 複習陣列 2-2） |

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

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（2026-11-23）：`json` 的逗號用 `first_success` 旗標＋`if/else`，結尾再用 `if (first_success)` 補換行；第 1 輪沒補（空 `json` 多一行）、第 2 輪補成 `putchar("\n")`，兩個 bug 都出在這裡。改法同一招：`sep` 從 `""` 開始、換行算進每個元素前面、結尾一律印 `\n]`。
- **再犯**：[11-25 複習 struct 5-2](../review/2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#struct-5-2-預測題下面的程式檔案badcmpc編譯gcc--wall--wextra-badcmpc--o-badcmp執行結果是--7-0-5-42-2147483647--2147483648把-2147483648-排到最後指出錯的那一行寫出改好的那一行)（2026-11-25）：`qsort` 比較函式寫 `int *x = (int *)a;`，把 `const void *` 的 `const` 轉掉；改成 `int x = *(const int *)a;` 直接取值。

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

#### 坑 32：迴圈裡用 `j == 0` 特判某一組

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩)
- **我的寫法**：三組特殊位元用同一個迴圈，但其他人那組的字母是 `t`／`T`，於是在迴圈裡 `if (j == 0) { ch_s = 't'; ch_S = 'T'; }`。
- **為什麼不好**：三組的差別（看哪一位、特殊位元是誰、換成哪兩個字母）是**資料**，卻被寫成程式碼裡的分支；再多一種差別就再多一個 `if`。
- **改法**：一組一列，差別都是欄位，迴圈裡沒有特例：

  ```c
  static const struct {
  	int shift;
  	unsigned int special;
  	char with_x, without_x;
  } groups[] = {
  	{ 6, 04000, 's', 'S' },		/* 擁有者 + setuid */
  	{ 3, 02000, 's', 'S' },		/* 群組 + setgid */
  	{ 0, 01000, 't', 'T' },		/* 其他人 + sticky */
  };
  ```

#### 坑 39：多一個「找到了沒」的旗標變數

- **出處**：[s1-09 作業 2-1](../small-project/s1-09-bitops/README.md#2-1-寫好-bitsc規格筆記第二節第三節)
- **我的寫法**：`int first_one = -1; uint32_t lowest = 0;`，迴圈裡 `if (first_one == -1) first_one = lowest = 1u << j;`——`first_one` 只用來記「找到第一個 1 了沒」。
- **為什麼不好**：`lowest` 從 0 開始，「還是 0」本身就表示「還沒找到」；多一個變數等於把同一件事記兩次，兩個要一起維護（而且這一行還把 2147483648 存進 `int` 的 `first_one`）。跟[坑 5](#坑-45沒選選項和欄與欄之間的空白在印的時候才特判) 用旗標追蹤「印過第一欄了沒」是同一類：用一個額外的狀態去補一個本來可以由資料表示的事實。
- **改法**：最少可以改成 `if (lowest == 0) lowest = 1u << j;`；更好的是換一個不需要狀態的算法——2-2 學的 `x & -x` 就是「只留最低的 1」，`lowest` 一個運算式算完，迴圈裡沒有任何跟它有關的變數。

#### 坑 43：同一個算式在兩個分支各寫一次

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩) 第 4 階段第 4 版
- **我的寫法**：
  ```c
  if (mode & specials[i].set_n) {
  	*p++ = (mode & (__S_IEXEC >> 3 * i)) ? specials[i].withx : specials[i].withoutx;
  } else {
  	*p++ = (mode & (__S_IEXEC >> 3 * i)) ? 'x' : '-';
  }
  ```
- **為什麼不好**：「這一組有沒有 `x`」是同一件事，卻寫了兩次；要改名字或位移就得改兩處，漏一處兩個分支就不一樣，而且行變得很長。
- **改法**：分支前算一次：`int x = mode & (S_IXUSR >> 3 * i);`，兩個分支都寫 `x ? … : …`。分支只留「真的不一樣」的部分（用哪兩個字母）。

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

#### 坑 30：「值 → 字元」寫成一長串 `if`／`else if`

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩)
- **我的寫法**：檔案類型 7 種加「其他」，寫成 8 個 `if (file_type == 010) … else if …`。
- **為什麼不好**：比對的是右移過的值（`010`），跟規格的 `0100000` 對不上，讀的人要心算；`lslformat[0] = …` 重複了 8 次，對照關係散在 16 行裡。
- **改法**：兩種都好，挑一種（選法見〈討論紀錄〉2026-11-12）。`switch`：

  ```c
  static char type_letter(unsigned int mode)
  {
  	switch (mode & 0170000) {
  	case 0100000: return '-';
  	case 0040000: return 'd';
  	case 0120000: return 'l';
  	case 0020000: return 'c';
  	case 0060000: return 'b';
  	case 0010000: return 'p';
  	case 0140000: return 's';
  	default:      return '?';
  	}
  }
  ```

  或寫成表：

  ```c
  static const struct {
  	unsigned int bits;
  	char letter;
  } types[] = {
  	{ 0100000, '-' }, { 0040000, 'd' }, { 0120000, 'l' }, { 0020000, 'c' },
  	{ 0060000, 'b' }, { 0010000, 'p' }, { 0140000, 's' },
  };

  static char type_letter(unsigned int mode)
  {
  	for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++)
  		if ((mode & 0170000) == types[i].bits)
  			return types[i].letter;
  	return '?';
  }
  ```

- **再犯**：s1-09 作業 1-1 第 4 階段第 2 版（2026-11-13）把 `c ? c : '?'` 拿掉，表上沒有的類型寫進 `'\0'`，整行只剩原字串；第 4 版索引仍寫 `[010]`，改成 `[S_IFREG >> 12] = '-'`（〈討論紀錄〉11-12「用 `ftypes[16]`…」）。

#### 坑 31：原地改寫輸入值，後面的常數都要扣掉位移

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩)
- **我的寫法**：處理完 9 個權限位元後 `mode = mode >> 9;`，接著 `(mode >> j) & 1` 看特殊位元、`mode >> 3` 看類型。
- **為什麼不好**：同一個變數前後代表兩個不同的東西（原始模式／右移過 9 位的模式），每一個常數都要記得「已經移過了」，跟規格上的 `04000`、`0170000` 對不起來，改其中一段時很容易算錯。
- **改法**：原始值不動，每次用規格上的遮罩直接取：`mode & 04000`、`mode & 0170000`、`(mode >> 6) & 07`。

#### 坑 36：`if` 套 `if` 套 `if`，最內層才做事

- **出處**：s1-09 作業 1-1 第 4 階段草稿（2026-11-12 對話）
- **我的寫法**：`for` 裡面 `if (j % 3 == 0) { if (mode & … ) { if (c == 'x') { … } } }`，共四層。
- **為什麼不好**：kernel coding style 說超過三層縮排就該重寫；三個條件其實是「同時成立才做」，寫成巢狀只是把一個條件拆成三層，讀的人要一路往右追。
- **改法**：用 `&&` 合成一個條件；更好的是換掉迴圈的單位（坑 37），條件自己消失。

#### 坑 37：迴圈的單位選錯，再用 `j % 3 == 0` 挑出要特別處理的那幾圈

- **出處**：s1-09 作業 1-1 第 4 階段草稿（2026-11-12 對話）
- **我的寫法**：迴圈逐個位元跑 9 圈，再用 `j % 3 == 0`（每組的 `x` 那一位）挑出要處理特殊位元的 3 圈，用 `j / 3` 找是哪一組。
- **為什麼不好**：特殊位元是「每組一個」，輸出也是「三組、每組三個字元」；迴圈卻以位元為單位，於是每組的事要靠 `%`、`/` 算回來，還多一個只對三分之一的圈成立的 `if`——資料的形狀跟迴圈的形狀對不上。
- **改法**：迴圈跑三組，每組依序寫 `r`、`w`、第 3 個字元（參考解答的 `groups[]`）；`j % 3`、`j / 3`、`9 - j` 全部消失。

#### 坑 38：同一組的資料拆成兩個平行陣列

- **出處**：s1-09 作業 1-1 第 4 階段重寫版
- **我的寫法**：`static const char l_special[3] = { 't', 's', 's' };`、`static const char u_special[3] = { 'T', 'S', 'S' };`，用同一個索引分別去查。
- **為什麼不好**：「這一組有 `x` 時印什麼、沒有時印什麼」是同一筆資料，拆成兩個陣列後，只能靠「兩邊用同一個索引」維持對應——第 4 階段有三輪都把字串位置（3、6、9）當成這兩個陣列的索引，讀到陣列外面。資料綁在一起，索引就只有一種意思。
- **改法**：`static const struct { unsigned int special; char with_x, without_x; } groups[] = { { 04000, 's', 'S' }, … };`，而且照輸出的順序排。

## 五、函式的分工與介面

#### 坑 13：整個程式塞在 `main`

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)。
- **改法**：「處理一個檔案」是一個完整的動作，抽成 `cat_one()`；`main` 只剩「每個參數做一次、有失敗就回 1」：

  ```c
  	for (int i = 1; i < argc; i++)
  		ret |= cat_one(argv[i]);
  ```

- **再犯**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩)（2026-11-12）：解析、組字串、查類型全在 `main`；改法同上，抽出 `parse_mode()` 與 `mode_string()`。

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

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（2026-11-23）：`char *keyname` 指向字串常數沒加 `const`；傳值的 `const int nums_count`、`const unsigned int i` 反而加了。

#### 坑 45：操作表的函式指標包下整件事，共用的流程抄進每一格

- **出處**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（`report`，2026-11-23 第 3 階段）。
- **我的寫法**：`struct output_format { char *keyname; int (*handler)(const char *nums[], int nums_count); }`。`text_handler`、`csv_handler`、`json_handler` 各自跑一次「`get_num` → 出錯就 `ret |= r; continue;` → 印一行」的迴圈。
- **為什麼不好**：三種格式真正不同的只有「開頭、每個數、結尾印什麼」。現在格式和處理流程綁在同一個函式指標裡，所以：
  - 規格改一條（錯誤之後要停、訊息換字），三個地方都要改；
  - 加一個格式就要多抄一份迴圈；
  - 介面收字串陣列，`main` 還得寫 `(const char **)argv + 2` 轉型。

  這跟[坑 6](#坑-6六種型別寫成四個幾乎一樣的函式) 是同一件事，只是重複的部分藏在函式指標後面，看起來已經「用了操作表」。
- **改法**：表裡只放**會因格式而不同的那幾步**，跟 kernel 的 `file_operations` 一樣，共用的流程留在呼叫端、只寫一次：

  ```c
  struct output_format {
  	const char *name;
  	void (*begin)(void);
  	void (*item)(unsigned int n, int ones, const char *sep);
  	void (*end)(void);
  };
  ```

  不需要的步驟填共用的空函式 `nop`，迴圈就不必檢查 `NULL`。迴圈寫一次：`of->begin();`，每個參數交給 `report_one()`（解析、出錯印訊息、成功呼叫 `of->item()`），最後 `of->end();`；`main` 只剩 `ret |= report_one(of, argv[i], &sep);`（[坑 13](#坑-13整個程式塞在-main)）。這樣加 `xml` 只要寫幾個小函式、在表裡加一列。

#### 坑 46：某個格式專用的狀態寫成全域變數，由共用的迴圈去設

- **出處**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 4 階段第 1 版（2026-11-23）。
- **我的寫法**：`static int json_use_sep = 0;`。`main` 的迴圈在呼叫 `of->item(n)` **之前**寫 `if (!json_use_sep) json_use_sep = 1;`，`json_item` 再讀它決定要不要印逗號。
- **為什麼不好**：
  - 操作表的意義是讓共用的迴圈**不知道有哪些格式**，現在 `main` 卻要替 `json` 維護一個只有 `json` 用的變數，等於格式的細節又漏回迴圈裡。加 `xml` 時如果也要分隔符，就得再加一個全域變數、再改 `main`。
  - 狀態和用它的地方離得遠，順序錯了也看不出來。這一版就是先設成 1 才呼叫 `item`，第一筆也印了逗號，有元素的 `json` 第一行全部變成 `[,`。
- **改法**：分隔符是「每一筆要印什麼」的輸入，當參數傳給 `item`（`void (*item)(unsigned int n, int ones, const char *sep)`），由 `report_one` 在**印完之後**才把 `*sep` 換成 `","`；不用分隔符的格式忽略這個參數就好。

#### 坑 47：陣列參數寫成 `t[6]`，看起來像陣列、其實是指標

- **出處**：[11-28 複習陣列 2-2](../review/2026-11-28-函式庫-陣列-struct-位元-wc-字元.md#陣列-2-變形題double-陣列傳進-average)（2026-11-28）。
- **我的寫法**：`double average(double t[6], size_t n)`（已經多收一個 `n`，答案是對的）。
- **為什麼不好**：函式參數寫成 `double t[6]`，編譯器把它當成 `double *t`，`[6]` 被完全忽略：不檢查呼叫端給的是不是 6 格，函式裡 `sizeof t` 也是 8。原題的 bug（`sizeof t / sizeof t[0]` 算出 1）就是被這個 `[6]` 騙出來的。現在 `n` 也傳進來了，`[6]` 還寫在那裡，讀的人要猜兩者哪個才算數；呼叫端傳 10 格、`n` 給 10，函式頭卻寫 6。
- **改法**：`double average(const double *t, size_t n)`：只拿到一個指標和一個長度，函式頭就照實寫；`const` 告訴呼叫者不會改它的陣列。kernel 的函式也都這樣寫（例如 `memcpy(void *dest, const void *src, size_t count)`）。
- **再犯**：[12-01 複習陣列 2-2](../review/2026-12-01-函式庫-陣列-struct-位元-多檔-C資料.md#陣列-2-變形題double-陣列傳進-average)（2026-12-01）：同一題又寫 `double average(double t[6], size_t n)`。

---

## 六、錯誤處理與正確性

這一類不只是好看：每一個都是「測試剛好沒測到」的 bug。

- **再犯**：s1-09 作業 1-1 第 4 階段重寫版（2026-11-12）：`int print_mode(char *arg)`，`arg` 只讀卻沒加 `const`。

- **再犯**：s1-09 作業 2-1（2026-11-13）：`int print_bits(char *v)`，`v` 只讀沒加 `const`，函式也沒有 `static`。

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

#### 坑 33：先寫一個字元再回頭覆蓋；字串結尾的 `'\0'` 另外寫

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩)（第 1、2 輪的 bug）
- **我的寫法**：先把 9 個字元填成 `rwx`／`-`，再用 `lslformat[9 - 3 * j]` 推回第 3 個字元的位置、覆蓋成 `s`／`S`／`t`／`T`；`'\0'` 跟填字分開，第 1 輪陣列只有 10 格、沒放 `'\0'`（`printf("%s")` 讀出界），第 2 輪寫成 `lslformat[11] = '\0'`（11 格的陣列有效索引是 0～10，寫出界）。
- **為什麼不好**：一格寫兩次、位置靠算式推，字串的結尾又在別的地方處理——三件事要對齊，任何一件錯了，輸出常常還是「看起來對」（陣列後面那格剛好是 0），只有 ASan 抓得到。
- **改法**：照輸出的順序，每一格只寫一次，結尾跟著寫：

  ```c
  	char *p = out;		/* out 至少 11 格：10 個字元＋'\0' */

  	*p++ = type_letter(mode);
  	for (…每一組…) {
  		*p++ = rwx & 04 ? 'r' : '-';
  		*p++ = rwx & 02 ? 'w' : '-';
  		*p++ = …第 3 個字元，一次決定…;
  	}
  	*p = '\0';
  ```

  另外：輸出「看起來對」不代表沒有記憶體錯誤，交作業前用 `-fsanitize=address,undefined` 跑一次，也用 `-O2` 編一次看警告（`-Warray-bounds` 只在開最佳化時才出現）。

- **再犯**：s1-09 作業 2-1（2026-11-13）：`binary` 從右往左填、先寫 `'0'` 再覆蓋成 `'1'`，位置用 `l--`、`(l + 1) % 5 == 0` 推；`'\0'` 另外寫在 `[39]`，第 1、2 輪陣列只有 39 格、根本沒放 `'\0'`（ASan：`READ of size 40`）。改法同上：`j` 從 31 往下，`*p++` 照輸出順序寫。

- **再犯**：s1-09 作業 1-1 第 4 階段第 2 版（2026-11-13）：改成 `*p++` 以後忘了最後的 `*p = '\0'`，第 11 格沒初始化；一般編譯剛好是 0 看不出來，ASan 也抓不到（沒出界），用 `-ftrivial-auto-var-init=pattern` 編才印出 `0xFE`。

#### 坑 35：`mode & mask == mask` 沒加括號

- **出處**：s1-09 作業 1-1 第 4 階段草稿（2026-11-12 對話）
- **我的寫法**：`if (mode & special_mask[j / 3] == special_mask[j / 3])`
- **為什麼不好**：`==` 比 `&` 優先（[第 9 課第三節〈優先順序：`&` 比 `==` 低〉](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#優先順序-比--低)），變成 `mode & (mask == mask)`＝`mode & 1`，測的是「其他人有沒有 `x`」。本機實測 `mode = 0100755`、`mask = 04000`（setuid 沒開）時判定「setuid 有開」；gcc 有兩個警告：`-Wparentheses`（`suggest parentheses around comparison in operand of '&'`）與 `-Wtautological-compare`（`self-comparison always evaluates to true`）。
- **改法**：測一個位元有沒有開，`if (mode & mask)` 就夠了，不必再 `== mask`；比對多位元的欄位才寫 `(mode & S_IFMT) == S_IFREG`，括號一定加。

## 七、改程式時的坑：改了定義、沒改呼叫端

`tohex` 第 4 階段改了十一次，有三次是**照品味評論改完，反而把規格改壞**。這一類不是寫法的品味，是改程式的習慣。

#### 坑 40：用 `memcpy` 拷前幾個 byte 當轉型

- **出處**：[s1-09 作業 2-1](../small-project/s1-09-bitops/README.md#2-1-寫好-bitsc規格筆記第二節第三節)
- **我的寫法**：`long value = strtol(...)` 檢查完範圍後，`memcpy(&u, &value, sizeof u);` 把 `long` 的前 4 個 byte 拷進 `uint32_t u`。
- **為什麼不好**：`memcpy` 拷的是**記憶體裡的順序**，不是「低 32 位」。本機小端序，前 4 個 byte 剛好是低位，所以結果對；大端序的機器上前 4 個 byte 是高 32 位（全是 0），每個數都變 0（[第 2 課第三節〈位元組順序〉](./C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.md#三位元組順序endianness)；未實測）。正確性取決於一個程式碼裡看不到的假設。
- **改法**：範圍已經檢查過 0～`UINT_MAX`，直接 `unsigned int x = val;`——整數轉成無號型別是定義明確的（取模 2³²），跟位元組順序無關，也不必 `<string.h>`。`memcpy` 留給「要看同一段 byte 的另一種解讀」的場合（例如第 9 課第七節把 `float` 的位元拷進 `uint32_t`）。

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 1 版（2026-11-23）：`memcpy(np, &l, sizeof(*np))`，同一個寫法；第 2 版改成 `*np = l;`。

#### 坑 24：改了參數順序，呼叫端沒跟著改

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 8、9 次驗證（2026-11-10）。
- **發生了什麼**：
  - `parse_decimal` 改成 `(min, max)`，三個呼叫端還傳 `(MAX, MIN)` → 所有整數都被判 out of range；修了 `short`、`int` 之後，`long` 那一行又漏了一次。
  - `print_bytes` 改成 `(addr, len)`，呼叫端還是 `print_bytes(r->size, &v)` → 把 1 當位址讀，segfault。
- **為什麼危險**：`min`、`max` 兩個參數型別一樣，傳反了**編譯器不會警告**，只有跑起來才知道；`print_bytes` 那次因為一邊是指標、一邊是整數，gcc 有警告。
- **改法**：改函式簽名時，先 `grep -n '函式名(' *.c` 列出所有呼叫處，一個一個對；改完跑一遍測試。這也是坑 17 要照慣例排參數的原因：照慣例，就比較不會傳反。

- **再犯**：s1-09 作業 2-1 第 4 階段第 3 版（2026-11-13）：參數 `v` 改名成 `arg`，只改了函式簽名和 `strtol` 那一行，第 17、18、37 行還是 `v`，`gcc` 報 `‘v’ undeclared`。改名用編輯器的「全部取代」或先 `grep -n v` 找出所有用到的地方。
#### 坑 25：改完沒先編譯、看警告

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 次（7 個警告）、第 8 次（8 個警告）驗證。
- **改法**：交之前用題目指定的 `gcc -Wall -Wextra` 編一次，**有警告就先別跑**。

- **再犯**：s1-09 作業 1-1 第 4 階段重寫版（2026-11-12）：規格驗證 5 輪，其中 3 輪的讀出界 `-O2` 都有 `-Warray-bounds` 警告、ASan 也一跑就抓到，`ret = …` 的錯照題目第 3 條指令跑一次就看得到——改完先自己用 `-O2` 編、用 ASan 跑、跑題目的指令再交。

- **再犯**：s1-09 作業 2-1 第 4 階段第 3 版（2026-11-13）：交出來的版本編譯失敗（`error: ‘v’ undeclared`），改完沒有先用 `gcc -Wall -Wextra bits.c -o bits` 編一次。

- **再犯**：s1-09 作業 1-1 第 4 階段第 3 版（2026-11-13）：把 `types[]` 的字元存進 `char *t`，`-Wall -Wextra` 報 3 個 `-Wint-conversion` 就交了；輸出剛好對，但 GCC 14 起這是錯誤、直接編不過。
- **再犯**：s1-09 作業 1-1 第 4 階段第 5 版（2026-11-13）：迴圈條件改成 `i < sizeof(group) / sizeof(group[0])`，`i` 還是 `int`，`-Wsign-compare` 一個警告就交了；`sizeof` 是 `size_t`，迴圈變數跟著用 `size_t`。

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 2 版（2026-11-23）：`putchar("\n")` 有 `-Wint-conversion` 警告就交了；字串常數的值是位址，印出 byte `0x8F`，有元素的 `json` 全錯。
- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 4 階段第 1 版（2026-11-23）：沒有先跑題目列的驗證指令就交，第 3 條 `./report json 12 255 1` 一跑就看得到第一行是 `[,`。
- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 4 階段第 4 版（2026-11-23）：`for (; i; i >> 1)` 的 `-Wunused-value`（`statement with no effect`）就交了——右移的結果沒存回 `i`，非 0 的數無窮迴圈；同一版 `if (!get_num(...))` 把「0＝成功」讀反，`-O2` 還有 `'n' may be used uninitialized`。

#### 坑 26：重構時舊的程式碼沒刪乾淨

- **出處**：[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 次驗證。
- **發生了什麼**：照坑 7 把錯誤訊息集中印之後，`parse_float` 裡還留著一個舊的 `fprintf`，超出範圍時同一個錯誤印兩次；同一次還把印 byte 的第二個迴圈寫成 `int i = p`（拿指標當起點），`value:` 後面全空。
- **改法**：重構完逐個函式看一遍，對每一件事問「現在誰負責」，答案只能有一個。

---

## 八、不過度設計與風格

- **再犯**：s1-09 作業 2-1 第 4 階段（2026-11-13）：`memcpy` 改成直接指定以後，只為它而 `#include` 的 `<string.h>` 還留著；`<stdint.h>` 也只剩 `uint32_t` 在用，換成 `unsigned int` 後一起刪。
#### 坑 27：宣告了用不到的東西

- **出處**：[作業 3-1](../small-project/s1-08-wc-cat/README.md#3-1-寫好之後執行下面每一行貼上完整輸出並跟-lc_allc-wc-的同一行比對數字與欄的順序筆記第七節wc-的全部選項選項怎麼從-argv-拆出來是你自己的設計用到第二節的-argvij)（宣告了沒用到的 `struct string_array`）、[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 階段第 3 輪（範圍改成直接傳給 `parse_decimal` 之後，表格裡的 `max`／`min` 欄變成沒人讀的死欄位）。
- **改法**：用不到就刪。死欄位比沒有更糟：讀的人會以為它有用，去找誰在讀它。

#### 坑 28：名字看不出用途

- **出處**：[作業 3-1](../small-project/s1-08-wc-cat/README.md#3-1-寫好之後執行下面每一行貼上完整輸出並跟-lc_allc-wc-的同一行比對數字與欄的順序筆記第七節wc-的全部選項選項怎麼從-argv-拆出來是你自己的設計用到第二節的-argvij)（`lwc`、`lwb`）、[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 4 輪（`re`、`temp_ret`、`union u temp`、`origin_value`、`c_type`）。
- **改法**：名字說「它是什麼」：`show`（要不要印）、`n`（數到多少）、`out`、`err`、`v`、`arg`、`name`。`temp` 什麼都沒說。

- **再犯**：s1-09 作業 2-1（2026-11-13）：參數叫 `v`、位置叫 `l`（看起來像數字 `1`），改成 `arg`、`p`。

- **再犯**：s1-09 作業 1-1 第 4 階段第 4 版（2026-11-13）：`struct special_c { long set_n; … }`——`set_n` 的 `n`、`_c` 字尾都沒說是什麼；改成 `groups[]`、欄位 `special`、`with_x`、`without_x`。

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（2026-11-23）：`check_format` 做的是「找」，叫 `find_format`。

#### 坑 29：排版

- **出處**：[作業 1-1](../small-project/s1-08-wc-cat/README.md#1-1-寫好-mycatc執行下面每一行貼上完整輸出含-exit再貼上同樣的指令把-mycat-換成-cat-的輸出逐行比對有沒有不一樣的地方錯誤訊息開頭的-mycatcat-不同是正常的最後一行用-cmp-確認-byte-完全一樣貼上結果筆記第七節cat依序把每個檔案的-byte-原樣寫到-stdout)（註解掉的除錯碼、`{` 位置）、[作業 4-1](../small-project/s1-08-wc-cat/README.md#4-1-寫好之後執行下面每一行貼上完整輸出含-exit再用最後兩行的-python-指令印出-floatdouble-的-9-和-01跟你的-memory-行逐-byte-比對規格strtol-等的用法見上方說明) 第 1 輪（tab 與空格混用、函式的 `{` 有的在同一行有的在下一行、6 行超過 80 欄、單一敘述的 `for` 加大括號）；第 5 輪還有 `printf(…,r->name` 逗號後少空白。
- **改法**：排版交給 `clang-format`（準則速查第四節）；舊程式碼交給版本控制，不要註解掉留著。

- **再犯**：s1-09 作業 2-1 第 4 階段（2026-11-13）：改成 `*p++` 之後，舊的 `// int l = 39;` 留著沒刪。
- **再犯**：s1-09 作業 1-1 第 4 階段第 7 版（2026-11-13）：`types[]` 的初始化一行放 4 個，展開 tab 後 99 欄。
- **再犯（輕微，未要求改）**：s1-09 作業 1-1 第 4 階段第 8 版（2026-11-13，判定符合 good taste 的那一版）：`types[]` 拆行後，同一行第一個元素後面用 tab、第二個後面用空白對齊。

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（2026-11-23）：第 91～93 行用空白縮排，其他行用 tab；宣告放在 `printf` 後面。
- **再犯（輕微，未要求改）**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 4 階段第 5 版（2026-11-23，判定符合 good taste 的那一版）：`main` 的宣告寫在第一個 `if` 後面、單一敘述的 `for` 加了大括號。

#### 坑 41：借一個不相干的常數轉型，得到想要的位元樣式

- **出處**：[s1-09 作業 2-1](../small-project/s1-09-bitops/README.md#2-1-寫好-bitsc規格筆記第二節第三節) 第 4 階段
- **我的寫法**：要一個「只有第 31 位是 1」的遮罩，寫成 `uint32_t mask = (uint32_t)INT_MIN;`。
- **為什麼不好**：`INT_MIN` 的意思是「`int` 能表示的最小值」，跟「第 31 位」沒有直接關係；讀的人要自己想到「`INT_MIN` 的位元是 `1000…0`，有號轉無號位元不變，所以是 `0x80000000`」才看得懂。結果是對的（有號轉無號是定義明確的取模），但意圖藏在三步推理後面。
- **改法**：直接寫出要的東西：`1u << 31`（「1 放在第 31 位」）或 `0x80000000u`。程式要說「我要什麼」，不是「我知道哪個常數剛好長這樣」。

#### 坑 42：用了 C 函式庫的內部名字

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩) 第 4 階段第 4 版
- **我的寫法**：`{ __S_ISUID, 's', 'S' }`、`mode & (__S_IEXEC >> 3 * i)`，同一個函式裡又用公開的 `S_IRUSR`、`S_IWUSR`。
- **為什麼不好**：C 標準把兩個底線開頭（或底線＋大寫字母開頭）的名字保留給編譯器與 C 函式庫。`__S_ISUID` 是 glibc 在 `bits/stat.h` 的內部名字，`sys/stat.h` 第 160 行 `#define S_ISUID __S_ISUID` 才是給使用者的；換一個 C 函式庫（例如 musl）不保證有。公開、內部混用也讓讀的人以為兩者意思不同。
- **改法**：只用公開名字：`S_ISUID`、`S_ISGID`、`S_ISVTX`、`S_IXUSR`。在標頭檔裡看到 `__` 開頭的名字，往上找包它的那個公開名字。

#### 坑 44：用 `unsigned long` 代替 `size_t`

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩) 第 4 階段第 7 版
- **我的寫法**：為了消掉 `int i < sizeof(group) / sizeof(group[0])` 的 `-Wsign-compare`，改成 `for (unsigned long i = 0; …)`。
- **為什麼不好**：`sizeof` 的型別是 `size_t`；它在 x86-64 Linux 剛好是 `unsigned long`，在 32 位元平台是 `unsigned int`。寫 `unsigned long` 是把「這台機器上剛好一樣」寫死，而且型別名字沒說出「這是大小／索引」。
- **改法**：`for (size_t i = 0; …)`；印的時候用 `%zu`。

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（2026-11-23）：`get_ones` 和找格式的迴圈都寫 `unsigned long`。

#### 坑 34：只在本檔用、不會改的查表陣列寫成一般全域變數

- **出處**：[s1-09 作業 1-1](../small-project/s1-09-bitops/README.md#1-1-寫好-fmodec規格筆記第三節取出一段欄位先位移再遮罩)
- **我的寫法**：`char symbols[3] = { 'x', 'w', 'r' };`
- **改法**：`static const char symbols[] = "xwr";`——`static` 讓它只在這個檔案看得到（不會跟別的檔案的同名符號衝突，見[第 6 課第五節〈檔案層級的 `static`：讓名字變成 `LOCAL`〉](./多檔案的C程式-標頭檔、static與extern、連結錯誤與make.md#檔案層級的-static讓名字變成-local)），`const` 讓不小心改到它變成編譯錯誤。

- **再犯**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2)（2026-11-23）：`output_formats` 與所有函式都只在本檔用，沒有 `static`；表寫成 `[3]`，寫 `[]` 讓初始化列表決定長度。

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

#### 2026-11-12：「類型用迴圈比較，有比 `if`／`else` 好嗎？」（坑 30）

- **背景**：s1-09 作業 1-1 的品味意見第 1 點，我說「這是一張值 → 字元的表，寫成表加迴圈」。
- **結論**：**不一定比較好**，我原本講得太絕對。三種寫法的差別：
  - 使用者原本的 `if`／`else if`：壞的不是 `if` 本身，是比對右移過的 `010`（跟規格對不上）、`lslformat[0] = …` 重複 8 次。
  - `switch (mode & 0170000)`，每個 `case` 直接 `return`：常數跟規格一樣、一行一個對應，沒有迴圈也沒有 `struct`；gcc 還能檢查重複的 `case`。這題用它**跟用表一樣好**，甚至更直接（本機 `gcc -Wall -Wextra -O2` 零警告，9 個值實測正確）。
  - 表＋迴圈：資料跟程式碼分開。對照關係**要在不止一個地方用**（例如還要印類型名稱、要反查）、或項目會越來越多時，表才明顯比較好。迴圈的成本不是問題：只有 7 項。
- **判定**：坑 30 的改法改成「`switch` 或表，兩種都可以」；作業 1-1 批改的第 1 點同步修正。

#### 2026-11-12：「有沒有直接判斷類型的方法，不用迴圈與 `if`／`else`？」（坑 30 續）

- **結論**：有。類型欄位只有 4 位元（第 12～15 位），取出來是 0～15，**直接當陣列索引**，一次讀表就拿到字元，不比較、不分支。本機 `gcc -O2` 編出來只有 `shrl $12`、`andl $15`、`movzbl` 三條指令。兩種寫法（`gcc -Wall -Wextra -O2` 零警告，10 個值實測正確，含沒列出的 `0`、`13`、`15` 印 `?`）：

  ```c
  /* 寫法一：16 個字元的字串，第 n 個字元就是類型值 n 的字母 */
  return "?pc?d?b?-?l?s???"[(mode >> 12) & 017];

  /* 寫法二：指定初始化，索引直接用規格上的常數算出來 */
  static const char type_letters[16] = {
  	[0010000 >> 12] = 'p', [0020000 >> 12] = 'c', [0040000 >> 12] = 'd',
  	[0060000 >> 12] = 'b', [0100000 >> 12] = '-', [0120000 >> 12] = 'l',
  	[0140000 >> 12] = 's',
  };
  	char c = type_letters[(mode >> 12) & 017];
  	return c ? c : '?';		/* 沒列出的格子是 0 */
  ```

- **取捨**：寫法一最短，但讀的人要數「第 8 個字元是 `-`」，抄錯一格沒有任何警告；寫法二把「哪個值對哪個字元」寫在索引上，跟規格對得起來，代價是多一個「沒列出的是 0」的判斷。這招成立的前提是**索引的範圍小而且固定**（4 位元＝16 格）；值域很大或很稀疏（例如錯誤碼對訊息）就不適合，回到 `switch` 或表＋迴圈。
- **判定**：作業 1-1 用 `switch`、表＋迴圈、索引表三種都可以；我推薦寫法二（快、而且跟規格對得起來）。

#### 2026-11-12：「陣列當地圖會有空的元素，以風格來說會不會不太好？」（坑 30 續）

- **結論**：空格本身不是壞風格，用值當索引、中間有洞的表是 C 很常見的寫法；這張表只有 16 byte，浪費可以忽略。要顧的是**洞要有明確的意思**：
  - 指定初始化沒列出的格子保證是 0，所以寫法二用 `return c ? c : '?';` 把 0 翻成 `?`。這是一個小特例，可以接受。
  - 想連這個特例都消掉，可以用 GCC 的範圍初始化先把 16 格都設成 `'?'`、再覆蓋 7 格：`[0 ... 15] = '?', [0010000 >> 12] = 'p', …`（本機實測印出 `?pc?d?b?-?l?s???`）。但 `-Wextra` 會對每個覆蓋報 `-Woverride-init`（本機 7 個警告），`-pedantic` 也會說 ISO C 不允許。kernel 是刻意這樣用的：`scripts/Makefile.warn` 全域加了 `-Wno-override-init`，`include/sound/initval.h` 有 `{ [0 ... (SNDRV_CARDS-1)] = -1 }` 這種寫法。**作業規定 `-Wall -Wextra` 零警告，所以作業不要用範圍初始化。**
- **什麼時候洞才是問題**：值域大而稀疏（大部分格子都空，浪費記憶體、也看不出哪些有用）；或 0 本身是合法的值（分不出「沒列出」和「值就是 0」，要另外存旗標或改用 `switch`）。
- **（使用者追問「第三點不確定意思」後補的例子，本機實測）**：
  - 稀疏：HTTP 狀態碼對說明文字，`static const char *const reason[600]` 只填 200、301、404、500、503 五格，`sizeof reason` 是 4800 byte，600 格只用 5 格——這時用 `switch` 或「狀態碼＋文字」的小表加迴圈比較好。
  - 0 是合法值：每種類型的排序優先順序，目錄是 0、一般檔案 1、符號連結 2；查不存在的類型 13 也得到 `priority=0`，跟目錄分不出來。解法：表的值改用不可能出現的值當「沒有」（例如 −1，但要逐格填），或另存一個「有沒有列出」的旗標，或改用 `switch` 的 `default`。字元表沒有這個問題，是因為 `'\0'` 不是任何類型的字母。

#### 2026-11-12：「`j == 0` 特判……放進表格的欄位，這個的意思？」（坑 32）

- **背景**：s1-09 作業 1-1 品味意見第 3 點。
- **說明**：三組的處理步驟完全一樣（看特殊位元 → 看那一組有沒有 `x` → 換字母），只有「換成哪兩個字母」不同；原本用 `if (j == 0)` 把其他人那組的 `t`／`T` 寫成程式碼的分支。把每一組的兩個字母放進一個以 `j` 為索引的小表，迴圈裡就只剩一條規則：

  ```c
  /* j = 0：其他人＋sticky、1：群組＋setgid、2：擁有者＋setuid */
  static const struct {
  	char with_x, without_x;
  } special[3] = { { 't', 'T' }, { 's', 'S' }, { 's', 'S' } };

  		for (int j = 0; j < 3; j++) {
  			if ((mode >> j) & 1)
  				lslformat[9 - 3 * j] = lslformat[9 - 3 * j] == 'x' ?
  							 special[j].with_x :
  							 special[j].without_x;
  		}
  ```

  只改這一段（其他照使用者第 3 輪的程式），8 組驗證指令跟原版逐 byte 相同、`-O2` 零警告。參考解答的 `groups[]` 是同一個想法再往前一步：把位移量 6／3／0 和特殊位元 `04000`／`02000`／`01000` 也放進同一列，`9 - 3 * j` 這種推算也跟著消失。
- **追問「`groups[]` 是要迴圈判斷嗎？」**：要用迴圈，但不是「找」：類型表的迴圈是**搜尋**（逐列比對，找到就 `return`，每次只用到一列）；`groups[]` 的迴圈是**依序處理**（三列每一列都用，各產生 3 個字元，按擁有者 → 群組 → 其他人的順序接起來，正好是輸出的順序）。迴圈裡的 `if` 是特殊位元的規則本身（開了換字母），三組都一樣，不是特判某一組。本機逐圈印出 `104755`、`41777`、`101644` 的 `shift`、`rwx`、`special`、`x` 與產生的三個字元，確認三列依序得到 `rws r-x r-x`、`rwx rwx rwt`、`rw- r-- r-T`。

#### 2026-11-12：「你好像比較偏好迴圈勝過 `if`／`else`，這是 Linus 風格嗎？」

- **結論**：偏好的不是迴圈，是「**每個分支做的事一樣、只差幾個值時，把值放進資料**」——這才是 Linus 的兩條：[消除特殊情況](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#1-消除特殊情況)、[資料結構優先](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#3-資料結構優先)。迴圈只是查表的副產品；Linus 的經典例子（`**indirect` 刪鏈結串列節點）根本沒有多一個迴圈，是換了指標的型別讓特例消失。
- **判斷法**：
  - 各分支**只差資料**（字母、位移量、遮罩）→ 放進表（或 `switch` 每個 `case` 一行回傳值）；例：`fmode` 的三組權限、類型字母。
  - 各分支**做的事不一樣**（不同的流程、不同的函式呼叫、錯誤處理）→ `if`／`switch` 才對，硬塞進表反而要放函式指標、更難讀；kernel 裡 `if` 和 `switch` 到處都是。
  - 只有兩三個分支、也不會再長 → `if` 就好，不必為了「沒有 `if`」而做一張表（[不過度設計](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#4-不過度設計)）。
- **自我修正**：坑 30（類型）我一開始講成「一定要表」，太絕對，已改成 `switch`／表／索引表都可以；坑 32（三組權限）用表的理由不變：三組步驟完全一樣，只差資料。

#### 2026-11-12：「先寫 `x` 再回頭覆蓋……用 `*p++` 往後寫，解釋一下」（坑 33）

- **原本的寫法有三件事要對齊**：第一個迴圈用 `lslformat[9 - j]` 寫 9 個權限字元；第二個迴圈再用 `lslformat[9 - 3 * j]` 推回每組第 3 個字元的位置、讀出剛寫的 `x` 或 `-`、覆蓋成 `s`／`S`／`t`／`T`；`'\0'` 又在第三個地方用固定索引寫。三處的索引各自用算式或數字，任何一處算錯，輸出常常「看起來還是對的」（第 1、2 輪就是 `'\0'` 那處錯）。
- **`*p++ = c` 的意思**：後置 `++` 比 `*` 優先（第 9 課優先順序表第 1、2 級），所以是 `*(p++) = c`；後置 `++` 的值是**加之前**的 `p`，效果等於「`*p = c;` 然後 `p = p + 1;`」。本機逐格印出：寫 `'-'` 進 `out[0]`、`p` 走到 `out[1]`……寫第 10 個字元進 `out[9]`、`p` 停在 `out[10]`，接著 `*p = '\0'` 正好寫進 `out[10]`。
- **為什麼比較好**：照輸出的順序，每一格只寫一次，第 3 個字元在寫的當下就決定好（不必先寫 `x` 再回頭讀出來改）；沒有任何索引算式，`'\0'` 的位置就是「寫完最後一個字元之後 `p` 停的地方」，不可能寫錯格。仍然要顧的只有一件事：陣列至少 10＋1＝11 格（在參數或宣告旁寫註解）。

#### 2026-11-12：「用 `ftypes[16]`（索引寫 `[010] = '-'`…），其他的情況怎麼弄？」（坑 30 續）

- **沒列出的 9 格**（索引 0、3、5、7、11、13、15 等）：指定初始化保證是 0。三種做法（本機 `gcc -Wall -Wextra -O2` 零警告，16 個類型值逐一實測，兩種做法結果相同）：
  1. 查到 0 就換成 `'?'`：`char c = ftypes[(mode >> 12) & 017]; return c ? c : '?';`——推薦；`'\0'` 不是任何類型的字母，不會跟合法值混淆。
  2. GCC 範圍初始化 `[0 ... 15] = '?'` 再覆蓋：`-Wextra` 會報 `-Woverride-init`，作業不能用。
  3. 16 格全部照順序寫出來（`'?', 'p', 'c', '?', 'd', …`）：沒有洞、也沒有判斷，但要靠數位置才知道哪格是哪個類型，抄錯沒有警告。
- **索引要 `& 017`**：保證落在 0～15；`fmode` 已經檢查過 `mode ≤ 0177777`，右移 12 位最多 `017`，加上遮罩是讓這個函式自己就安全，不靠呼叫端。
- **品味（索引寫成 `010`）**：違反[簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短)——規格寫的是 `0100000`，讀的人要自己心算「右移 12 位是 `010`」才對得上；寫成 `[0100000 >> 12] = '-'`，常數就跟規格一模一樣，編譯器幫你算。另外貼上的版本 `}` 後面少了 `;`。

#### 2026-11-12：「`lslformat[10] = '\0';` 也算特殊情況嗎？能消除嗎？」（坑 33 續）

- **不算特殊情況**：特殊情況是「只為某個邊界值存在、一般情況不需要的分支」；`'\0'` 是 C 字串定義的一部分，每個字串都要，不是邊界。第 1、2 輪的問題不是「有這一步」，是它的**位置另外用數字寫死**（`[10]`），跟填字的位置沒有連在一起——那違反的是[錯誤處理與正確性](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#5-錯誤處理與正確性)。
- **怎麼不必另外寫**（本機 ASan＋UBSan 跑過，沒有錯誤）：
  1. `*p++` 依序寫完接 `*p = '\0'`：還是一步，但位置由 `p` 決定，不必算（推薦，`mode_string` 要回傳字串時用）。
  2. 宣告時 `char s[11] = "";`：11 格全部是 0，只寫前 10 格，`'\0'` 本來就在；代價是每次清 11 byte（可忽略）。
  3. 根本不當字串用：只要印，就用 `printf("%.10s", s)`、`printf("%.*s", (int)sizeof s, s)` 或 `fwrite(s, 1, sizeof s, stdout)`——`man 3 printf`：「If a precision is given, no null byte need be present」。陣列就是 10 個字元的資料，不需要第 11 格。

#### 2026-11-12：「特殊位元很難避免 `if`／`else`」（坑 32 續）

- **結論**：同意這個判斷本身避不掉，而且**不需要避**。第 3 個字元由「特殊位元開沒開」「`x` 開沒開」兩件事決定，共 4 種結果，這是規則本身，不是特殊情況。good taste 要消掉的是**只為某一組存在**的 `if (j == 0)`，不是所有 `if`；參考解答 `if (mode & groups[i].special) … else …` 三組都走同一條，是好的寫法。
- **真的想連分支都不要**：兩個位元合成 0～3 當索引，每組放一個 4 個字元的字串：`"-xSs"`（擁有者、群組）、`"-xTt"`（其他人），`*p++ = groups[i].third[sp << 1 | (rwx & 01)];`，其中 `sp = !!(mode & groups[i].special)`。本機 8 組模式（`0755`～`07000`）跟 `stat -c '%A'` 逐一對照全部一致，`-O2` 零警告。
- **取捨**：查表版沒有分支、更短，但讀的人要先知道「索引 = 特殊位元×2 ＋ x」才看得懂 `"-xSs"`；`if`／`else` 版把規則直接寫出來。兩種都沒有違反 good taste，作業用哪一種都可以；我傾向 `if`／`else` 版（[簡單、直接、短](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md#2-簡單直接短)：一眼看得出規則）。

#### 2026-11-13：「如果不用 2-2 的 `x & -x`，能不用 `first_one` 就抓到 `lowest` 嗎？」（坑 39）

可以，而且有兩種，差在迴圈的方向：

```c
/* 寫法 A：j 從 0 往上，第一個遇到的 1 就是最低的 */
unsigned int lowest = 0;
for (int j = 0; j < 32; j++)
	if (lowest == 0 && ((x >> j) & 1u))
		lowest = 1u << j;

/* 寫法 B：j 從 31 往下（輸出的順序），每遇到 1 就覆蓋，最後留下的就是最低的 */
unsigned int lowest = 0;
for (int j = 31; j >= 0; j--)
	if ((x >> j) & 1u)
		lowest = 1u << j;
```

- 寫法 A：`lowest` 自己的 0 就是「還沒找到」，`first_one` 的工作由它兼任。0 不會跟任何答案衝突，因為「最低的 1 代表的值」不可能是 0（`x` 是 0 時答案本來就是 0，跟初值一樣）。
- 寫法 B：連「找到了沒」都不用問。從高位往低位走，每個 1 都覆蓋一次，迴圈結束時留下的就是最後一個、也就是最低的那個。而且迴圈方向跟印 32 位的方向一樣（高位在左），可以跟填字串放在同一個迴圈。
- 本機實測（`gcc -Wall -Wextra -fsanitize=undefined`，A、B、`x & -x` 三種對照）：`0`→0、`1`→1、`12`→4、`64`→64、`255`→1、`2147483648`→2147483648、`4294967295`→1，三種完全相同，UBSan 沒有報錯。
- 結論：坑 39 的重點不是「一定要用 `x & -x`」，而是**不要用另一個變數記一件資料本身已經表示得出來的事**。`x & -x` 是更進一步把狀態整個拿掉；寫法 B 則是換迴圈方向讓特例消失（坑 37 說的「迴圈的單位／方向選對，條件就不見了」）。

#### 2026-11-13：「第一題（`fmode`）用 `#define` 定義一些 mask 好嗎？」（坑 30 續）

好，給數字取名字是對的方向；但這題**不必自己定義**，`<sys/stat.h>` 已經有一整組標準名字（[第 9 課第十節第 2 章](./位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.md#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)逐行看過），本機實測的值：

```text
S_IFMT=0170000 S_IFREG=0100000 S_IFDIR=0040000 S_IFLNK=0120000
S_IFCHR=0020000 S_IFBLK=0060000 S_IFIFO=0010000 S_IFSOCK=0140000
S_ISUID=4000 S_ISGID=2000 S_ISVTX=1000
S_IRWXU=0700 S_IRUSR=0400 S_IWUSR=0200 S_IXUSR=0100
```

- **自己 `#define` 一份同樣的值**：違反[不過度設計](./Linus的good-taste與kernel-coding-style-寫C程式碼的準則速查.md)的「不重新發明」——讀的人要確認你的 `MY_SETUID` 跟系統的 `S_ISUID` 是不是同一個數；名字不一樣時還會懷疑意思不一樣。kernel 也是用 `include/uapi/linux/stat.h` 裡的這組名字。
- **用標準名字放進表裡**：`{ S_IFREG, '-' }`、`{ 6, S_ISUID, 's', 'S' }`——表的每一列直接對上規格，`04000` 這種要心算的數字消失，也不用另外寫註解說「這是 setuid」。
- **名字解決不了的事**：取了名字，`types[(mode >> 12)]` 這種「右移後當索引」的寫法還是要心算（坑 30）；名字是讓**常數**好讀，資料怎麼放（一組一列的表、照輸出順序跑）還是要另外改（坑 33、37、38）。
- **什麼時候才自己 `#define`**：系統沒有現成名字、而且同一個數字出現兩次以上（或單獨出現時看不出意思）才定義；kernel 的習慣是用 `#define` 加 `BIT(n)`／`GENMASK(h, l)`（第 9 課第三節〈kernel 的 `BIT()` 與 `GENMASK()`〉），名字全大寫。只用一次、旁邊的表格欄位已經說明它是什麼的，不必為了「沒有魔術數字」硬取名。


#### 2026-11-13：「第 4 點（`struct special_c { long set_n; … }`）我可以怎麼改？」（坑 28 續）

要改的是三件事，**資料的形狀（一組一列）不用動**：

1. **名字**：名字說「它是什麼」。這張表的每一列是「一組權限（擁有者／群組／其他人）的特殊位元，和它開的時候第 3 個字元用的兩個字母」——陣列叫 `groups`（或 `perm_groups`），型別叫 `struct group`；欄位 `special`（特殊位元）、`with_x`／`without_x`（有沒有 `x` 時印的字母）。`set_n` 的 `n`、`special_c` 的 `_c` 讀的人猜不出意思；`withx` 加個底線讀起來不會黏在一起。
2. **型別**：欄位裝的是位元遮罩（`04000`），用 `unsigned int`（或 `<sys/stat.h>` 的 `mode_t`）。有號的 `long` 會讓人以為可能是負數、可能很大；第 9 課第五節也講過，位元運算用無號的才不會踩到有號數的坑。跟 `long mode` 做 `&` 時，`unsigned int` 會先轉成 `long`（64 位元的 `long` 裝得下所有 `unsigned int`），值不變、也沒有警告。
3. **初始化**：`[0] = { … }, [1] = { … }, [2] = { … }` 照順序寫，指定的索引沒有提供任何資訊，拿掉；陣列大小 `[3]` 也可以省略，讓編譯器照列數算。指定初始化（`[S_IFREG >> 12] = '-'`）是給「索引有意義、中間有洞」的表用的，像 `types[]` 那樣。

兩種寫法都可以（本機 `gcc -Wall -Wextra -O2` 零警告，4 組驗證指令跟參考解答逐 byte 相同）：

```c
/* 寫法 A：有名字的 struct，型別可以在別處再用（例如當函式參數） */
struct group {
	unsigned int special;	/* 這一組的特殊位元 */
	char with_x;		/* 特殊位元開、有 x */
	char without_x;		/* 特殊位元開、沒有 x */
};

static const struct group groups[] = {
	{ S_ISUID, 's', 'S' },	/* 擁有者 */
	{ S_ISGID, 's', 'S' },	/* 群組 */
	{ S_ISVTX, 't', 'T' },	/* 其他人 */
};

/* 寫法 B：匿名 struct，型別只給這一張表用 */
static const struct {
	unsigned int special;
	char with_x, without_x;
} groups[] = {
	{ S_ISUID, 's', 'S' },
	{ S_ISGID, 's', 'S' },
	{ S_ISVTX, 't', 'T' },
};
```

- 選哪個：型別只有這張表用 → B 比較短（不必替一個只用一次的型別取名字）；要傳給函式或宣告別的變數 → A。這題兩種都行。
- 用到的地方跟著改：`specials[i].set_n` → `groups[i].special`、`.withx` → `.with_x`、`.withoutx` → `.without_x`；改完先編譯（坑 24、25）。


#### 2026-11-13：「寫法 B 為什麼不寫 `[3]`？」（坑 28 續）

- **結論**：「有幾列」這件事，表本身的列數已經說了；再寫一次 `[3]` 就有兩個地方記同一個數字，兩邊對不上時，**少寫列編譯器不會說話**。不寫大小，讓編譯器照列數算，就只有一個地方。
- **本機實測**（`gcc -Wall -Wextra`）：`groups[3]` 只寫兩列 → **零警告**，第 3 列被默默補成 0（`special=0000 with_x=0 without_x=0`），執行時其他人那組的特殊位元永遠測不到，`t`／`T` 不會出現；寫四列 → `warning: excess elements in array initializer`，多的那列被丟掉。不寫大小、用 `sizeof(groups) / sizeof(groups[0])`（kernel 的 `ARRAY_SIZE()`）算出 3。
  ```c
  #include <stdio.h>

  static const struct {
  	unsigned int special;
  	char with_x, without_x;
  } groups[3] = {
  	{ 04000, 's', 'S' },
  	{ 02000, 's', 'S' },
  };

  int main(void)
  {
  	for (int i = 0; i < 3; i++)
  		printf("%d: special=%04o with_x=%d without_x=%d\n", i,
  		       groups[i].special, groups[i].with_x, groups[i].without_x);
  	return 0;
  }
  ```
- **持平地說**：權限固定三組，這張表不會長大，寫 `[3]` 不算違反 good taste；省略是比較好的習慣，不是必改。真正要一致的是**迴圈**：表不寫大小，迴圈就寫 `i < sizeof(groups) / sizeof(groups[0])`（參考解答的寫法），不要表一個數、迴圈又寫死另一個 `3`。
- **什麼時候要寫大小**：大小本身有意義、而且列數可能比它少的時候，例如 `types[16]`——索引是 0～15 的類型值，要靠 `[16]` 保證每個 `(mode & S_IFMT) >> 12` 都落在陣列裡，沒列出的格子是 0；或字串緩衝區 `char out[11]`。


#### 2026-11-13：「`have_x` 為什麼要用 `int`？」（s1-09 1-1 第 7 版第 2 點）

- **結論（修正我的意見）**：第 7 版第 2 點說「它只是真假值，用 `int`」不精確。`have_x` 存的是 `mode & (S_IXUSR >> 3 * i)`，值是 0 或 `0100`／`010`／`01`，只拿來當真假值用；重點是型別要說出「這是真假值」，而 `int` 不是最好的答案：
  1. **`long` 不算錯**：`mode` 是 `long`，`&` 的結果也是 `long`，存進 `long` 不會掉任何位元。
  2. **`int` 在這裡安全，是因為位元剛好在第 6 位以內**：遮罩的位元如果在第 32 位以上，存進 `int` 會被截成 0，真變假（下面實測）。參考解答的 `int x = rwx & 01;` 安全，是因為先 `& 07` 再 `& 01`，值只會是 0 或 1。
  3. **`bool`（`<stdbool.h>`）最清楚**：轉成 `bool` 時任何非 0 都變 1，跟位元在第幾位無關，型別也直接說明「這是真假值」；kernel 也大量用 `bool`。不想引入 `bool`，就用第 9 課第三節教過的 `!!`：`int have_x = !!(mode & …);`，值保證是 0 或 1。
- **本機實測**（`gcc -Wall -Wextra`）：
  ```c
  #include <stdbool.h>
  #include <stdio.h>

  int main(void)
  {
  	long mode = 0100;		/* 擁有者有 x：第 6 位 */
  	long big = 1L << 32;		/* 假設某個旗標在第 32 位 */

  	int x_int = mode & 0100;
  	bool x_bool = mode & 0100;
  	int big_int = big & (1L << 32);
  	bool big_bool = big & (1L << 32);
  	int big_notnot = !!(big & (1L << 32));

  	printf("x_int=%d x_bool=%d\n", x_int, x_bool);
  	printf("big_int=%d big_bool=%d big_notnot=%d\n", big_int, big_bool, big_notnot);
  	return 0;
  }
  ```
  ```text
  x_int=64 x_bool=1
  big_int=0 big_bool=1 big_notnot=1
  ```
  `big_int` 那行編譯時有 `-Woverflow` 警告，是因為值在編譯時就算得出來；值要到執行時才知道的話，同樣的截斷**不會有警告**。
- **所以第 2 點的要求**：只剩「宣告移到迴圈第一行」；型別用 `bool` 最好，保留 `long` 也可以，不要為了「真假值」改成 `int` 卻沒加 `!!`。

---

#### 2026-11-23：「放在 `main` 這件事我記得你以前跟我說不要」（坑 45、坑 13）

- **起因**：[s1-10 作業 4-1](../small-project/s1-10-struct-fnptr/README.md#4-1-寫好-reportc規格筆記第七節操作表裝滿函式指標的-struct數-1-的個數見第-9-課作業-2) 第 3 階段第 1 點寫「迴圈只寫一次，放在 `main`」，改法片段也把解析、印錯誤、`of->item()` 全寫在 `main` 的迴圈裡。
- **結論：使用者對**。[坑 13](#坑-13整個程式塞在-main) 的規則是「處理一個項目」抽成函式、`main` 只剩迴圈；片段裡迴圈本體做了四件事，就是坑 13 的形狀。
- **但第 1 點的主張不變**：要改的是「迴圈抄進表裡的每一格」，重點是迴圈**在表的外面、只寫一次**，放在 `main` 還是另一個函式是次要的。兩條規則不衝突：坑 45 管「迴圈放在操作表裡面還是外面」，坑 13 管「迴圈本體放在 `main` 裡還是抽出去」。
- **修正後的形狀**：抽出 `static int report_one(const struct output_format *of, const char *arg, const char **sep)`。它解析一個參數，失敗就印訊息、回傳 1；成功就呼叫 `of->item()`、把 `*sep` 換成 `","`。`main` 剩下參數檢查、`find_format`、`of->begin()`、`for (…) ret |= report_one(of, argv[i], &sep);`、`of->end()`。實測零警告，24 條指令跟參考解答逐 byte 相同。參考解答原本也把迴圈本體寫在 `main`，同一天改成抽出 `report_one()` 的形狀（重新驗證 24 條不變）。

> 新增坑或討論時：坑放進所屬的節、編號往後接，總表加一列；同一個坑再犯，在原條目補一行「再犯：出處」。
