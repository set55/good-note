# lwn 筆記索引

這個目錄收錄 [LWN.net](https://lwn.net/) 文章的**導讀筆記**：系統化課程的平行軌道 D（社群閱讀），每週一由 Claude 依課程進度挑一篇、寫導讀，使用者讀原文後在對話裡講給 Claude 聽。
導讀照原文逐段對照（每段一句英文關鍵句＋中文完整重述，2026-11-27 起），不複製原文全文；每篇的問題在對話裡回答，不排間隔複習。

## 重讀排程（2026-11-27 使用者指定）

原文對使用者太難，第 1～3 週改成逐段對照之後，從 2026-11-30 那一週起**從第 1 週重讀**，一週一篇；重讀的這三週不挑新文章，12-21 那一週才接第 4 週的新文章。

| 週（週一） | 讀哪一篇 |
|---|---|
| 2026-11-30 | 第 1 週 How programs get run |
| 2026-12-07 | 第 2 週 How programs get run: ELF binaries |
| 2026-12-14 | 第 3 週 Object-oriented design patterns, part 1 |
| 2026-12-21 | 第 4 週：挑新文章 |

## 筆記列表

| 筆記 | 主題 | 關鍵字 |
|------|------|--------|
| [LWN導讀-01-How-programs-get-run.md](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md) | 第 1 週：`execve` 進 kernel 後先讀檔案開頭到 `buf`，輪流問每個 binfmt 處理器；`#!` 腳本只是換上直譯器、改寫 `argv` 再問一輪，最多 5 層（再多是 `ELOOP`）；`binfmt_misc` 用設定加新格式（本機 `.pyc`） | `execve` `linux_binprm` `binfmt_script` `binfmt_misc` `ELOOP` `#!` |
| [LWN導讀-02-How-programs-get-run-ELF-binaries.md](./LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.md) | 第 2 週：ELF 處理器只看 `PT_LOAD`（映射哪些段）、`PT_INTERP`（要哪支 `ld.so`）、`PT_GNU_STACK`；清掉舊程式、映射新程式、在堆疊排好 `argc`／`argv`／`envp`／auxv，把起跑位址設成進入點——動態連結時是 `ld.so` 的，它再從 `AT_ENTRY` 跳回程式 | `load_elf_binary` `PT_LOAD` `PT_INTERP` `auxv` `AT_ENTRY` `begin_new_exec` `starti` |
| [LWN導讀-03-Object-oriented-design-patterns-part-1.md](./LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.md) | 第 3 週：kernel 的「類別」是一張共用的 `const` 操作表；表裡只放函式指標（例外是 `owner`、名字、註冊串列）；NULL 幾乎都在表達「用預設」，作者主張用 `_DEFAULTS` 巨集明寫預設、呼叫端不檢查（熱路徑的例外用 `DCACHE_OP_*` 旗標）；mixin、單例、放在上一層（`struct page`）、直接放在物件裡各在什麼時候用 | `file_operations` `_DEFAULTS` `-Woverride-init` `DCACHE_OP_HASH` `mixin` `mid-layer mistake` |

---
> 新增導讀時，記得把它加進上面的「筆記列表」表格，並在[課程目錄](../learning/課程目錄.md)的〈平行軌道 D：LWN 導讀〉加一列。
