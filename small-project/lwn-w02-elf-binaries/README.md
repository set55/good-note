# lwn-w02：LWN 導讀第 2 週的範例程式

> 對應筆記：[LWN導讀-02-How-programs-get-run-ELF-binaries](../../lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.md)
> 這是平行軌道 D（社群閱讀）的範例資料夾，沒有作業與 `quiz.md`；讀完的問題在對話裡回答。

## 筆記的範例程式

| 檔案 | 用途 | 筆記的位置 |
|---|---|---|
| [`examples/stack/stackdump.c`](./examples/stack/stackdump.c) | 從 `argv` 往高位址走，印出新程式一開始堆疊上的 `argc`、`argv`、`envp`、輔助向量 | 第三節第 4、5 段（🔬 ①②④） |
