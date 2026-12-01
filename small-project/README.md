# small-project 練習索引

這個目錄是[系統化課程](../html/learning/Linux與系統程式的系統化學習路線.html)的**練習區**：每一課的作業、
每一站的小專案都在這裡自己動手做。它不是筆記——觀念整理在 `c/`、`linux/` 等領域資料夾，
這裡放的是程式碼與實驗紀錄。目前進度見 [學習進度.md](../learning/學習進度.md)。

## 規則

- 每一課一個子資料夾：`s<站>-<兩位數課號>-<英文短名>/`（kernel 段用 `k<站>-...`）。
- 每個子資料夾有一份 `README.md`：作業題目、對應的課程筆記；每題題目下面是自己填的**作答框**，批改與參考答案寫在作答框正下方（題目 → 作答 → 批改＋參考答案；2026-10-08 起不重答）。
- 每個子資料夾有一份 `quiz.md`：本課與延伸筆記的**所有自我測驗**，題目已經放好，直接在空白區塊作答。
- 程式碼自己寫；卡住了就問，但先把錯誤訊息和自己的推測寫進該題的作答框。
- `.gitignore` 是白名單，只有原始碼和 `.md` 會進 git，編譯產物不會。
  想留下某個輸出（例如 `nm`、`strace` 的結果），貼進該題的作答框。

## 練習列表

| 練習 | 測驗 | 站／課 | 主題 | 對應筆記 | 狀態 |
|------|------|--------|------|----------|------|
| [s1-01-hello-compile](./s1-01-hello-compile/) | [quiz](./s1-01-hello-compile/quiz.md) | ① 第 1 課 | 編譯的四個階段、動態與靜態連結 | [hello.c怎麼變成能跑的程式](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html) | 已交、已批改（原因解說見筆記第九節） |
| [s1-02-data-repr](./s1-02-data-repr/) | [quiz](./s1-02-data-repr/quiz.md) | ① 第 2 課 | 型別大小、指標與位址、位元組順序、二補數、有號無號陷阱、有號溢位 UB | [C的資料在記憶體裡長怎樣](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html) | 已交、已批改（2026-09-27 作業完成） |
| [s1-03-arrays-pointers](./s1-03-arrays-pointers/) | [quiz](./s1-03-arrays-pointers/quiz.md) | ① 第 3 課 | 指標運算、陣列退化、自己寫 `strlen`、用 gdb 找 segfault、`size_t` 倒數迴圈與 ASan | [陣列、字串與指標運算](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html) | 已交、已批改（2026-10-04 作業與測驗完成） |
| [s1-04-asm-basics](./s1-04-asm-basics/) | [quiz](./s1-04-asm-basics/quiz.md) | ① 第 4 課 | 讀組合語言：`lea` 當乘法、不同型別的陣列存取與擴展、有號／無號的分支、陣列加總迴圈的 `-O0`／`-O2`、從組合語言反推 C | [x86-64組合語言入門](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html) | 已交、已批改（作業 2026-10-08 含重答；自我測驗 2026-10-08，不重答） |
| [s1-05-asm-calls](./s1-05-asm-calls/) | [quiz](./s1-05-asm-calls/quiz.md) | ① 第 5 課 | 讀函式呼叫：不同型別參數的暫存器、9 個參數與對齊、用 gdb 沿 `%rbp` 鏈找兩層返回位址、跨兩次 `call` 的 callee-saved、可變參數的 `%al` | [x86-64組合語言入門二](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html) | 作業與自我測驗都已交、已批改（2026-10-19） |
| [s1-06-multi-file](./s1-06-multi-file/) | [quiz](./s1-06-multi-file/quiz.md) | ① 第 6 課 | 把單檔程式拆成三個檔案、三個檔案共用全域變數、函式裡的 `static`、讀三種連結錯誤、自己寫 `Makefile`（`-MMD -MP`） | [多檔案的C程式](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html) | 作業 5 題已交、已批改（2026-10-21～22）；自我測驗 6 題（18 小題）已交、已批改（2026-10-22） |
| [s1-07-libraries](./s1-07-libraries/) | [quiz](./s1-07-libraries/quiz.md) | ① 第 7 課 | 做靜態函式庫看拉了哪些成員、兩個互相依賴的函式庫的順序、做 `.so`（`-fPIC`、GOT、`RUNPATH`、符號插入）、`.so` 依賴 `.so` 時 `RUNPATH` 只管直接依賴、靜態 vs 動態更新與 SONAME | [靜態與動態函式庫](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html) | 作業 5 題（15 小題）10-27、10-28 批改完；自我測驗 13 題 10-31 全部過關、進複習排程（10-2、10-3 延到第 ③ 站） |
| [s1-08-wc-cat](./s1-08-wc-cat/) | [quiz](./s1-08-wc-cat/quiz.md) | ① 第 8 課（本站專案） | 自己寫 `mycat`（多檔案、`-`、錯誤後繼續、結束狀態）、`mywc`（行／字／byte、總計、跟 `LC_ALL=C wc` 一致）、替 `mywc` 加 `-l`／`-w`／`-c` | [寫自己的wc與cat](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html) | 作業與測驗未交 |
| [s1-09-bitops](./s1-09-bitops/) | [quiz](./s1-09-bitops/quiz.md) | ① 第 9 課（C 補完） | 寫 `fmode`（八進位模式 → `ls -l` 的 10 個字元，含類型與 setuid／setgid／sticky）、`bits`（印 32 位元、數 1、判斷 2 的冪、最低的 1）；預測位移、整數提升、優先順序的輸出；手算 `float` 的位元再用第 8 課的 `tohex` 驗證 |
| [s1-10-struct-fnptr](./s1-10-struct-fnptr/) | [quiz](./s1-10-struct-fnptr/quiz.md) | ① 第 10 課（C 補完） | 手算封包 `struct` 的偏移與 padding、重排、`packed`；讀 `const` 與函式指標的宣告；從組合語言反推 `struct` 版面、預測 `union` 的輸出；用操作表（函式指標的 `const` 表）寫可換輸出格式（`text`／`csv`／`json`）的 `report` | [struct與函式指標](../html/c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.html) | 作業（11-23）、測驗（11-24）全部完成 |
| [s1-11-malloc-list](./s1-11-malloc-list/) | [quiz](./s1-11-malloc-list/quiz.md) | ① 第 11 課（C 補完） | 抓四段程式的記憶體錯誤（`realloc` 失敗洩漏、`malloc(n)` 少乘 `sizeof`、釋放後走串列、`sizeof(b)`）；算 `container_of` 的偏移與組合語言；寫錯一個字的 `**pp`；`goto` 標籤排錯順序；寫 `tasks`（兩條嵌入式串列、`container_of`、ASan 無報告） | [動態記憶體與鏈結串列](../html/c/動態記憶體與鏈結串列-malloc與free、記憶體錯誤與ASan、指標的指標、list_head與container_of、goto清理.html) | 作業與測驗未交 |
| [s1-12-preproc-safety](./s1-12-preproc-safety/) | [quiz](./s1-12-preproc-safety/quiz.md) | ① 第 12 課（C 補完） | 預測新巨集的展開（括號、參數算兩次）；`SWAP` 碰上 `if`／`else`；`#` 與 `##`；`typeof` 的 `max` 哪幾行型別警告；標頭檔裡的 `static` 與 `extern inline`；`#if` 層級與 `IS_MODULE`；`strncpy`／`snprintf`／`strlcpy` 的 byte；從組合語言算返回位址；`_Generic` 選哪一個、`static_assert` 擋哪一行；寫 `my_strscpy`（不擋進度的專案） | [前處理器與安全的C](../html/c/前處理器與安全的C-巨集陷阱、typeof、條件編譯、static-inline、字串函式與緩衝區溢位.html) | 作業未交 |
| [lwn-w01-how-programs-run](./lwn-w01-how-programs-run/) | — | 平行軌道 D 第 1 週 | LWN 導讀的範例：`#!` 帶選項、腳本包腳本的層數上限 | [LWN導讀-01](../lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md) | 範例，無作業 |
| [lwn-w02-elf-binaries](./lwn-w02-elf-binaries/) | — | 平行軌道 D 第 2 週 | LWN 導讀的範例：印出新程式一開始的堆疊（`argc`、`argv`、`envp`、auxv） | [LWN導讀-02](../lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.md) | 範例，無作業 |
| [lwn-w03-oo-patterns](./lwn-w03-oo-patterns/) | — | 平行軌道 D 第 3 週 | LWN 導讀的範例：`_DEFAULTS` 巨集與 NULL 預設、檢查 NULL 的組合語言、函式指標放在物件 vs 操作表的大小 | [LWN導讀-03](../lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.md) | 範例，無作業 |
| [en-00-placement](./en-00-placement/) | — | 技術英文 第 0 課 | 英文程度分級測驗：文法、字彙、閱讀（page cache 短文、mailing list 回信）、中翻英、commit message 與英文自我介紹、聽說自評 | — | 2026-11-13 作答、批改完：文法與寫作約 A2、字彙最弱、熟悉的技術閱讀約 B1（不排複習、不擋 Linux 進度） |
| [en-01-verb-forms](./en-01-verb-forms/) | — | 技術英文 第 1 課 | 動詞的形式：回信填空（8 格，形式＋理由）、改錯 5 句、中翻英 3 句、用三種時態描述自己修過的 bug；自我測驗 4 題 8 小題 | — | 2026-11-15 出題，待作答 |
| [en-vocab-screen](./en-vocab-screen/) | — | 技術英文 單字 | 篩字表：勾出不認得的字（生活 01：NGSL 第 501～700 名；技術 01：第 10 課術語＋kernel 社群高頻字），篩出的字排進單字佇列；不批改、不排複習 | [英文單字排程](../learning/英文單字排程.md) | 未作答 |
| [en-reading-check](./en-reading-check/) | — | 技術英文 每週閱讀檢測 | 每週一兩篇短文（技術、生活）：伺服器計時（開始讀／讀完了／交卷），量理解正確率、閱讀速度、生字比例，記進趨勢表；連兩週 ≥ 80% 升一級；不排複習 | [英文學習路線第六節](../learning/英文學習路線.md#六每週閱讀檢測2026-11-25-起) | 2026-11-30 第 1 週 |

---
> 新增練習時，記得把它加進上面的「練習列表」表格；批改完更新「狀態」。
