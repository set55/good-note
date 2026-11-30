# lwn-w02：LWN 導讀第 2 週的範例程式

> 對應筆記：[LWN導讀-02-How-programs-get-run-ELF-binaries](../../lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.md)
> 這是平行軌道 D（社群閱讀）的範例資料夾，沒有作業與 `quiz.md`；讀完的問題在對話裡回答。

## 筆記的範例程式

| 檔案 | 用途 | 筆記的位置 |
|---|---|---|
| [`examples/stack/stackdump.c`](./examples/stack/stackdump.c) | 從 `argv` 往高位址走，印出新程式一開始堆疊上的 `argc`、`argv`、`envp`、輔助向量 | 第三節第 4、5 段（🔬 ①②④） |
| [`examples/down/down.c`](./examples/down/down.c) | 印出字串、`argv` 指標陣列、`argc`、`main` 與 `callee` 的區域變數的位址：堆疊往下長、`argv` 往上讀 | 第九節第 1 章 |

## 生字

讀[導讀](../../lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.md)第三節的英文關鍵句、〈句型拆解〉和第十節〈commit message 精讀〉時，不認得的英文字寫在下面（一行一個，可以附上在哪一則看到）。寫完跟 Claude 說，單字本沒有的字會排進[英文單字排程](../../learning/英文單字排程.md)〈新字佇列〉技術類的最前面。這不是測驗，不批改。

#### 生字：不認得的英文字，一行一個

```
```
