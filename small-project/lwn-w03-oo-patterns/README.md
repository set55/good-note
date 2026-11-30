# lwn-w03：LWN 導讀第 3 週的範例程式

> 對應筆記：[LWN導讀-03-Object-oriented-design-patterns-part-1](../../lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.md)
> 這是平行軌道 D（社群閱讀）的範例資料夾，沒有作業與 `quiz.md`；讀完的問題在對話裡回答。

## 筆記的範例程式

| 檔案 | 用途 | 筆記的位置 |
|---|---|---|
| [`examples/defaults/defaults.c`](./examples/defaults/defaults.c) | NULL 當預設（呼叫端檢查）vs `_DEFAULTS` 巨集明寫預設、後寫的欄位蓋掉前面的；`-Wextra` 的 `-Woverride-init` 警告 | 第三節第 3 段（🔬 ①） |
| [`examples/defaults/dispatch.c`](./examples/defaults/dispatch.c) | 只編譯成組合語言：呼叫端檢查 NULL 多出 `testq`／`je`，不檢查只剩 `jmp *(%rax)` | 第三節第 3 段（🔬 ②） |
| [`examples/embed/embed.c`](./examples/embed/embed.c) | 六個函式指標放在每個物件裡（56 byte）vs 一個操作表指標（16 byte），一百萬個物件差 40 MB | 第三節第 6 段（🔬 ③） |

## 生字

讀[導讀](../../lwn/LWN導讀-03-Object-oriented-design-patterns-in-the-kernel-part-1-kernel用C寫物件導向-操作表放哪裡與NULL函式指標.md)第三節的英文關鍵句、〈句型拆解〉和第九節〈commit message 精讀〉時，不認得的英文字寫在下面（一行一個，可以附上在哪一則看到）。寫完跟 Claude 說，單字本沒有的字會排進[英文單字排程](../../learning/英文單字排程.md)〈新字佇列〉技術類的最前面。這不是測驗，不批改。

#### 生字：不認得的英文字，一行一個

```
```
