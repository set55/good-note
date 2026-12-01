# lwn-w01：LWN 導讀第 1 週的範例程式

> 對應筆記：[LWN導讀-01-How-programs-get-run](../../lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md)
> 這是平行軌道 D（社群閱讀）的範例資料夾，沒有作業與 `quiz.md`；讀完的問題在對話裡回答。

## 筆記的範例程式

| 檔案 | 用途 | 筆記的位置 |
|---|---|---|
| [`examples/do_execve/do_execve.c`](./examples/do_execve/do_execve.c) | 呼叫端：固定傳 `zero one two` 與兩個環境變數去 `execve` 指定的檔案 | 第三節第 2 段（🔬 動手） |
| [`examples/do_execve/show_info.c`](./examples/do_execve/show_info.c) | 被執行端：印出收到的 `argv` 與環境變數 | 第三節第 2 段（🔬 動手） |
| [`examples/do_execve/show_info.sh`](./examples/do_execve/show_info.sh) | 同樣的事寫成 shell 腳本 | 第三節第 2 段（🔬 動手） |
| [`examples/do_execve/mkwrappers.sh`](./examples/do_execve/mkwrappers.sh) | 建立 `wrapper`、`wrapper_args`、`wrapper2`～`wrapper6` | 第三節第 2 段（🔬 動手） |
