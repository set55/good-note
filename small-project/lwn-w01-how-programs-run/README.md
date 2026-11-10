# lwn-w01：LWN 導讀第 1 週的範例程式

> 對應筆記：[LWN導讀-01-How-programs-get-run](../../lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md)
> 這是平行軌道 D（社群閱讀）的範例資料夾，沒有作業與 `quiz.md`；讀完的問題在對話裡回答。

## 筆記的範例程式

| 檔案 | 用途 | 筆記的位置 |
|---|---|---|
| [`examples/shebang/show_args.c`](./examples/shebang/show_args.c) | 把收到的 `argv` 每一格印出來，當作 `#!` 的直譯器 | 第四節 |
| [`examples/shebang/mkscripts.sh`](./examples/shebang/mkscripts.sh) | 建立 `opt.sh`（`#!` 帶選項）與 `s0`～`s6`（一層包一層的腳本） | 第四節 |
