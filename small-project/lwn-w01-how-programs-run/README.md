# lwn-w01：LWN 導讀第 1 週的範例程式

> 對應筆記：[LWN導讀-01-How-programs-get-run](../../lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md)
> 這是平行軌道 D（社群閱讀）的範例資料夾，沒有作業與 `quiz.md`；讀完的問題在對話裡回答。

## 筆記的範例程式

| 檔案 | 用途 | 筆記的位置 |
|---|---|---|
| [`examples/shebang/show_args.c`](./examples/shebang/show_args.c) | 把收到的 `argv` 每一格印出來，當作 `#!` 的直譯器 | 第四節 |
| [`examples/shebang/mkscripts.sh`](./examples/shebang/mkscripts.sh) | 建立 `opt.sh`（`#!` 帶選項）與 `s0`～`s6`（一層包一層的腳本） | 第四節 |
| [`examples/do_execve/do_execve.c`](./examples/do_execve/do_execve.c) | 呼叫端：固定傳 `zero one two` 與兩個環境變數去 `execve` 指定的檔案 | 第三節第 2 段（🔬 動手） |
| [`examples/do_execve/show_info.c`](./examples/do_execve/show_info.c) | 被執行端：印出收到的 `argv` 與環境變數 | 第三節第 2 段（🔬 動手） |
| [`examples/do_execve/show_info.sh`](./examples/do_execve/show_info.sh) | 同樣的事寫成 shell 腳本 | 第三節第 2 段（🔬 動手） |
| [`examples/do_execve/mkwrappers.sh`](./examples/do_execve/mkwrappers.sh) | 建立 `wrapper`、`wrapper_args`、`wrapper2`～`wrapper6` | 第三節第 2 段（🔬 動手） |

## 生字

讀[導讀](../../lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md)第三節的英文關鍵句、〈句型拆解〉和第十節〈commit message 精讀〉時，不認得的英文字寫在下面（一行一個，可以附上在哪一則看到）。寫完跟 Claude 說，單字本沒有的字會排進[英文單字排程](../../learning/英文單字排程.md)〈新字佇列〉技術類的最前面。這不是測驗，不批改。

#### 生字：不認得的英文字，一行一個

```
```
