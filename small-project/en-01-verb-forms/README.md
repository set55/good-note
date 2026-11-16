# en-01：動詞的形式

> 對應課程：技術英文第 1 課
> 課程筆記：[動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html](../../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html)
> 自我測驗：寫在同資料夾的 [quiz.md](./quiz.md)

## 說明

- 全部是寫英文的題目，不用寫程式。闔上筆記作答；卡住可以回筆記查，但要在作答框註明「查了筆記第 X 節」。
- 每題「理由」的地方都標了答案的來源：【筆記第 X 節】是本課教過的，回筆記那一節找。
- 第 4 題是自由寫作，排在最後。

**怎麼作答**：每個小題下面有作答框，直接寫在裡面（把 `YYYY-MM-DD` 換成作答日期）。批改與參考答案寫在作答框正下方，不重答；不是「對」的小題要在批改下方的自我練習框練到過關，才寫自我測驗。

---

## 1. 回信填空：每格寫出動詞的形式和理由

下面是一封回給 maintainer 的信（為了練習自己寫的情境）。括號裡是動詞原形，請寫出這個位置該用的形式，並用一句話說明理由（主詞要不要加 `-s`、為什麼是這個時態）。

```text
Hi Greg,

This patch (1. fix) a use-after-free in the foo USB driver.
The bug (2. appear) in v6.11, when a cleanup commit (3. change)
the release path. Since then, syzbot (4. report) the crash more
than 40 times.

I (5. test) the patch on two boards so far, and the crash
(6. not happen) any more. One full test run (7. take) about an
hour, so I (8. run) the long stress test since this morning.
```

### 1-1. (1. fix) 寫成什麼？為什麼？【筆記第三節、第四節〈現在式〉】

**第 1 次（2026-11-16）**
```
fixes 現在式 第三人稱
appeared 過去式
changed 過去式
has reported 過去直到現在
have tested 現在完成式
does not happen 現在式
taked 過去式
have ran
```

### 1-2. (2. appear) 寫成什麼？為什麼？【筆記第四節〈過去式〉、〈時間詞對照表〉】

**第 1 次（2026-11-16）**
```
appered 過去式appeared 過去式
```

### 1-3. (3. change) 寫成什麼？為什麼？【筆記第四節〈過去式〉】

**第 1 次（2026-11-16）**
```
changed 過去式
```

### 1-4. (4. report) 寫成什麼？為什麼？【筆記第四節〈現在完成式〉、〈時間詞對照表〉】

**第 1 次（2026-11-16）**
```
has reported 過去直到現在
```

### 1-5. (5. test) 寫成什麼？為什麼？【筆記第四節〈現在完成式〉、〈時間詞對照表〉】

**第 1 次（2026-11-16）**
```
have tested 現在完成式
```

### 1-6. (6. not happen) 寫成什麼？為什麼？【筆記第三節〈否定句與疑問句〉、第四節】

**第 1 次（2026-11-16）**
```
does not happen 現在式
```

### 1-7. (7. take) 寫成什麼？為什麼？【筆記第三節、第四節〈現在式〉】

**第 1 次（2026-11-16）**
```
taked 過去式
```

### 1-8. (8. run) 寫成什麼？為什麼？【筆記第四節〈現在完成進行式〉】

**第 1 次（2026-11-16）**
```
have ran 現在完成
```

---

## 2. 改錯：每句有一個動詞形式的錯

寫出改好的整句，並說明錯在哪、為什麼。

### 2-1. `The driver call kfree() twice on the error path.`【筆記第三節】

**第 1 次（2026-11-16）**
```
called 這是過去的事情用過去式
```

### 2-2. `Does the new helper takes the lock?`【筆記第三節〈否定句與疑問句〉】

**第 1 次（2026-11-16）**
```
did 過去發生的事
```

### 2-3. `I have posted the RFC on Monday.`【筆記第四節〈現在完成式〉的「最重要的一條規則」】

**第 1 次（2026-11-16）**
```
had posted , 因爲是過去完成
```

### 2-4. `This driver is broken since the 6.10 merge window.`【筆記第四節〈現在完成式〉、〈時間詞對照表〉】

**第 1 次（2026-11-16）**
```
has been broken ,因爲是從6.10到現在
```

### 2-5. `Last month, Linus has merged the new scheduler code.`【筆記第四節〈現在完成式〉的「最重要的一條規則」】

**第 1 次（2026-11-16）**
```
太久了,用過去式
merged
```

---

## 3. 中翻英

每句寫出英文，並說明主要動詞為什麼用這個形式。

### 3-1. 「`wc` 讀到目錄時，會印出錯誤訊息並回傳 1。」【筆記第三節、第四節〈現在式〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 3-2. 「我上週把這個 patch 寄給 maintainer 了。」【筆記第四節〈過去式〉、第二節〈不規則動詞〉】

**第 1 次（YYYY-MM-DD）**
```
```

### 3-3. 「我從上週開始一直在學 `struct` 的記憶體版面。」【筆記第四節〈現在完成進行式〉】

**第 1 次（YYYY-MM-DD）**
```
```

---

## 4. 小寫作：描述你修過的一個 bug

用 3～4 句英文，描述你在 Linux 課第 8 課 `wc`／`cat` 作業（或其他你寫過的程式）裡修過的一個 bug，**三種時態都要用到**：

- 這個 bug 是怎麼發生的、你怎麼發現的（過去式）；
- 你的程式**現在**遇到那個情況會怎麼做（現在式，注意主詞要不要加 `-s`）；
- 你到目前為止測過什麼（現在完成式）。

寫完在每句後面用括號標出你用的是哪個時態。【筆記第四節、第五節】

**第 1 次（YYYY-MM-DD）**
```
```
