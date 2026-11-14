# en-00：英文程度分級測驗

> 對應課程：英文課（**還在規劃**，路線未定；這份測驗的結果用來決定英文課從哪裡開始、先練哪一塊）
> 建立日期：2026-11-13
> 不是課程測驗：**不排間隔複習、不擋 Linux 課的進度**；不對的題目也不用自我練習過關

## 說明

- **不查字典、不用翻譯軟體、不問 AI**。目的是量出你現在真實的程度，查了就量不準了。
- **不會就寫「不知道」或打 `?`**，不要亂猜。選擇題猜對會讓結果看起來比實際好，之後的課就會排得太難。
- 建議一次寫完，大約 45～60 分鐘。開始和結束時把時間寫在最後一題〈作答時間〉裡，寫得多慢也是有用的資料。
- 題目由淺到深排（大約從 CEFR A2 排到 C1），後面的題目覺得很難是正常的。
- 七個部分：A 背景自評、B 文法、C 字彙、D 閱讀、E 中翻英、F 寫作、G 聽力與口說自評。
  文字測驗量不到聽力和口說，所以 G 先用自評，之後再另外安排實測。
- 參考答案不放在這份檔案裡，你寫完 Claude 批改時才給。
- 文章和信件都是 Claude 自己寫的練習材料，不是從別處抄來的。

**怎麼作答**：每題下面有作答框，直接寫在裡面（HTML 上按「儲存」，或直接改 `.md`）。

---

## 批改結果

> 2026-11-13 批改。這份是分級測驗，**不排複習、不用自我練習過關**；程度判斷寫在檔案最後〈程度判斷〉一節。

| 題目 | 結果 | 錯在哪／缺什麼 |
|---|---|---|
| A 背景自評 | — | 沒考過檢定；看文件、影片要靠中文字幕或整段翻譯；覺得每一塊都弱 |
| B-1 文法 | 3／12 | 連 A2～B1 的第三人稱 `-s`、完成進行式、`had better` 都錯；對了比較級、被動、過去假設 |
| C-1 字彙 | 1／12 | 只認得 deprecate；mitigate 跟 migrate 混在一起 |
| D-1-1 | 對 | 資料在 page cache，第二次讀不碰磁碟 |
| D-1-2 | 對 | dirty＝寫過、還沒寫回磁碟 |
| D-1-3 | 對 | `write()` 只進 page cache，斷電會掉資料 |
| D-1-4 | 對 | `it`＝這個設計 |
| D-2-1 | 大致對 | 沒接受是對的；最直接的證據是 `NAK` |
| D-2-2 | 不完整 | 漏了「發行版會關掉開關，kernel 從此永遠要維護兩條路徑」 |
| D-2-3 | 錯 | 要做的是交 log、修正檢查本身並在 changelog 說明檢查為什麼錯；把 changelog 當成 reviewer 要讀的 |
| D-2-4 | 未作答 | knob、flip it、false positives、as it stands、NAK 都不認得 |
| D-2-5 | 不完整 | 「客氣」對，沒舉出緩和語氣的說法 |
| E-1 中翻英 | 意思到、文法錯多 | 動詞時態與 `-s`、冠詞、`spend + -ing`、`caused by`、大寫 |
| F-1 commit message | 不完整 | subject 沒有文法結構；body 沒寫為什麼 |
| F-2 自我介紹 | 不完整 | 45 字（要求 80～120）；沒提物理、教學，動機講不清楚 |
| G 聽說自評 | — | 純聽約 3 成、開字幕約 5 成；2 分鐘口說做不到；沒有英文工作經驗 |

---

## A. 背景自評（不計分）

#### A-1. 考過哪些英文檢定？大約哪一年、分數多少？（沒考過就寫「沒有」）

**第 1 次（2026-11-13）**

```
沒有
```

#### A-2. 平常什麼時候會用到英文？每週大約用多久？（例如：看技術文件、看 YouTube、工作寫信、開會）

**第 1 次（2026-11-13）**

```
看技術文件, youtube, 但是都要搭配中文字幕
```

#### A-3. 讀英文技術文章（例如 LWN、man page）的時候，大概每幾行要查一次字？會不會整段丟翻譯？

**第 1 次（2026-11-13）**

```
整段丟比較多
```

#### A-4. 你自己覺得最弱的是哪一塊（聽、說、讀、寫、單字、文法）？最想先加強哪一塊？

**第 1 次（2026-11-13）**

```
我感覺都蠻弱的
```

---

## B. 文法（選擇題，12 題）

每題選一個最適合填空的答案。作答框裡一行寫一題，例如 `1. b`；不確定的寫 `1. ?`。

1. She ___ to work by bus every day.
   (a) go　(b) goes　(c) going　(d) is go
2. This release has fewer regressions ___ the previous one.
   (a) than　(b) as　(c) then　(d) from
3. The patch ___ by the maintainer yesterday.
   (a) reviewed　(b) was reviewed　(c) has reviewed　(d) is reviewing
4. I ___ this bug since Monday, and I still haven't found the cause.
   (a) fix　(b) fixed　(c) have been fixing　(d) am fixing
5. This is the function ___ return value is never checked.
   (a) who　(b) which　(c) whose　(d) that
6. You'd better ___ the old API until all callers are converted.
   (a) to keep　(b) keeping　(c) keep　(d) kept
7. ___ the lock is held, the function must not sleep.
   (a) Despite　(b) While　(c) During　(d) Unless
8. Neither the driver nor the firmware ___ the error.
   (a) report　(b) reports　(c) reporting　(d) are reporting
9. This test is not worth ___.
   (a) to run　(b) run　(c) running　(d) ran
10. If I ___ about the race condition earlier, I would have added a lock.
    (a) knew　(b) had known　(c) have known　(d) would know
11. The reviewer suggested that he ___ the commit message before resending.
    (a) rewrites　(b) rewrite　(c) rewrote　(d) will rewrite
12. Hardly ___ the patch when a regression was reported.
    (a) they had merged　(b) had they merged　(c) they merged　(d) did they merged

#### B-1. 作答（一行一題）

**第 1 次（2026-11-13）**

```
a
a
b
b
b
a
c
a
a
b
a
a
```

> **批改**：12 題對 3 題（2、3、10）。錯的 9 題裡有 3 題是 A2～B1 的基本文法：第三人稱單數加 `-s`（1）、現在完成進行式（4）、`had better` 後面接原形動詞（6）。這幾題錯了，代表文法的地基還沒打好，不是只有難題不會。
>
> | 題 | 你 | 答案 | 考的文法 | 程度 |
> |---|---|---|---|---|
> | 1 | a ✗ | **b** goes | 主詞是第三人稱單數（she），現在式動詞要加 `-s` | A2 |
> | 2 | a ✓ | **a** than | 比較級（fewer）配 `than` | A2 |
> | 3 | b ✓ | **b** was reviewed | 被動語態：patch 是「被」審，yesterday 所以用過去式 `was + p.p.` | B1 |
> | 4 | b ✗ | **c** have been fixing | `since Monday`＋到現在還在做 → 現在完成進行式；`fixed` 是過去式，表示已經做完了 | B1 |
> | 5 | b ✗ | **c** whose | 「這個函式**的**回傳值」→ 所有格關係代名詞 `whose`；`which` 後面不能直接接名詞 | B1 |
> | 6 | a ✗ | **c** keep | `had better` 後面接原形動詞，不加 `to` | B1 |
> | 7 | c ✗ | **b** While | 後面是完整的子句（the lock is held），要用連接詞 `While`；`During`／`Despite` 是介系詞，後面只能接名詞 | B2 |
> | 8 | a ✗ | **b** reports | `neither A nor B` 的動詞跟**靠近的** B（the firmware，單數）一致 | B2 |
> | 9 | a ✗ | **c** running | `be worth` 後面接動名詞 `-ing` | B2 |
> | 10 | b ✓ | **b** had known | 跟過去事實相反的假設：`If + had p.p., would have p.p.` | B2 |
> | 11 | a ✗ | **b** rewrite | `suggest that` 後面用原形動詞（假設語氣），不管主詞是誰都不加 `-s` | C1 |
> | 12 | a ✗ | **b** had they merged | `Hardly` 放句首要倒裝：`Hardly had + 主詞 + p.p. … when …` | C1 |

---

## C. 字彙（12 個字）

寫出每個字的**中文意思**（在技術文件裡最常見的意思就好）。完全不認得寫 `?`，有印象但不確定的寫你的猜測，並在後面加 `(猜)`。

1. regression　2. deprecate　3. rationale　4. caveat　5. mitigate　6. tentative
7. redundant　8. subsequent　9. ambiguous　10. backport　11. trivially　12. bikeshedding

#### C-1. 作答（一行一個，例如 `1. 回歸、……`）

**第 1 次（2026-11-13）**

```
1.?
2.廢棄
3. ?
4.?
5. 遷移
6.?
7.?
8.?
9.?
10.?
11?
12?
```

> **批改**：12 個認得 1 個（2. deprecate 對）；5. mitigate 寫成「遷移」是錯的，應該是你把它跟 migrate（遷移）搞混了。這 12 個都是 kernel mailing list、LWN、commit message 裡**很常出現**的字，字彙是目前最明顯的缺口。
>
> **參考答案**
> 1. regression：回歸錯誤，指原本正常、改了程式之後壞掉的功能。kernel 最在意這個，有一條鐵律叫 "no regressions"。
> 2. deprecate：標記為「不建議使用、之後會移除」（廢棄）✓
> 3. rationale：（做某個決定的）理由、根據。commit message 的 body 就是在寫 rationale。
> 4. caveat：但書、要注意的限制（「這招有效，但有個 caveat：……」）。
> 5. mitigate：減輕、緩解（例如 mitigate a vulnerability）。跟 migrate（遷移）長得很像，不要混。
> 6. tentative：暫定的、不確定的（a tentative fix 是先頂著用的修正）。
> 7. redundant：多餘的、重複的（redundant check 指不必要的檢查）。
> 8. subsequent：後續的、之後的（subsequent patches 指這個系列後面的 patch）。
> 9. ambiguous：有歧義的、模稜兩可的。
> 10. backport：把新版本的修正移植回舊版本（例如移植到 stable kernel）。
> 11. trivially：輕易地、簡單到不值一提地（trivially reproducible：很容易重現）。
> 12. bikeshedding：在無關緊要的小事上爭論不休（典故是大家都對腳踏車棚該漆什麼顏色有意見）。

---

## D. 閱讀

### D-1. 短文：page cache（約 B1～B2）

> When a program reads a file, the kernel does not always go to the disk. Recently used file data is kept in memory, in a structure called the page cache. If the requested data is already there, the read completes without any disk access, which is why reading the same large file twice is usually much faster the second time.
>
> Writes work in a similar way: by default, `write()` only copies the data into the page cache and marks those pages as dirty. The data is written to the disk later, either when the kernel decides to flush it or when the program explicitly calls `fsync()`. This design makes most I/O fast, but it also means that a successful `write()` is not a guarantee that the data has survived a power failure.

用中文回答。

#### D-1-1. 同一個大檔案讀第二次，為什麼通常比第一次快很多？

**第 1 次（2026-11-13）**

```
會存在memory page cache裏, 直接拿
```

> **批改**：**對**。資料已經在 page cache（記憶體）裡，第二次讀不用碰磁碟。
>
> **參考答案**：最近用過的檔案資料會留在記憶體的 page cache；第二次讀的時候資料已經在那裡，讀取不必存取磁碟就能完成。

#### D-1-2. 文中的 dirty 指的是什麼樣的 page？（從上下文推測）

**第 1 次（2026-11-13）**

```
寫過的page,準備存硬碟的內容
```

> **批改**：**對**。被寫過、還沒寫回磁碟的 page。
>
> **參考答案**：被 `write()` 改過、內容已經跟磁碟上的不一樣、還沒寫回磁碟的 page。

#### D-1-3. 「`write()` 成功回傳，就代表資料已經安全寫進磁碟」——照這篇文章，這句話對不對？為什麼？

**第 1 次（2026-11-13）**

```
不對,只代表寫到page, 所以強制關機可能造成還在memory data的損失
```

> **批改**：**對**。
>
> **參考答案**：不對。`write()` 預設只把資料複製進 page cache，之後 kernel 才寫回磁碟（或是程式呼叫 `fsync()`）；在那之前斷電，資料就會不見。

#### D-1-4. 最後一句的 `it also means` 裡，`it` 指的是什麼？

**第 1 次（2026-11-13）**

```
就是寫入先存到cache的這個設計
```

> **批改**：**對**。`it` 指的就是前一句的 This design。
>
> **參考答案**：指前面講的 this design：讀寫都先經過 page cache、寫入延後才寫回磁碟的這個設計。
>
> D-1 整篇都讀懂了，但要注意這篇講的剛好是你熟悉的主題，背景知識幫了很多忙。讀陌生主題時能讀懂多少，這篇還量不出來。

### D-2. mailing list 的回信（約 B2～C1）

> 情境：Alex 送了一個 patch 到 kernel 的 mailing list，以下是一位 reviewer 的回信。開頭 `>` 那一行是引用 Alex 原信的句子。

> On Tue, Nov 11, 2026 at 10:42, Alex wrote:
> \> This patch adds a new sysctl so that users can turn off the check.
>
> Thanks for the patch, but I'm not convinced this is the right approach. Adding a knob to disable a safety check is something we've historically been reluctant to do, since once it's there, distributions tend to flip it and we end up supporting both paths forever.
>
> If the check is triggering false positives on your hardware, I'd much rather fix the check itself. Could you share the log from the failing boot? Also, the changelog doesn't really explain why the check is wrong, only that it's annoying; that's the part reviewers will want to see.
>
> As it stands, NAK, but I'm happy to look at a v2 that addresses the root cause.

用中文回答。

#### D-2-1. reviewer 接受這個 patch 了嗎？從哪一句看出來？

**第 1 次（2026-11-13）**

```
沒接受 but I'm not convinced this is the right approach.
```

> **批改**：**大致對**。沒接受是對的，但最直接的證據是最後一句的 **NAK**（kernel 社群裡「我反對合併這個 patch」的正式表態）。`I'm not convinced this is the right approach` 只說他覺得做法不對，還不算正式拒絕。
>
> **參考答案**：沒接受。最後一句 `As it stands, NAK` 就是明確拒絕；開頭的 `I'm not convinced this is the right approach` 也表示他不認同這個做法。

#### D-2-2. reviewer 為什麼不想加一個「可以關掉檢查」的設定？

**第 1 次（2026-11-13）**

```
他希望檢查路徑只有一個,而不是兩個
```

> **批改**：**不完整**。「兩條路徑」有讀到一點，但漏了原因的主線：開關一旦加進去，發行版（distributions）就會把它關掉，kernel 從此得**永遠同時維護**有檢查、沒檢查兩種情況。重點是之後拿不掉、要一直維護，不是單純「希望只有一條路徑」。
>
> **參考答案**：因為開關一旦存在，發行版往往會把它切掉（flip it），結果 kernel 就得永遠同時支援兩條路徑；而且這是安全檢查，關掉它是在掩蓋問題。

#### D-2-3. 如果 Alex 要送 v2，reviewer 希望他做哪兩件事？

**第 1 次（2026-11-13）**

```
再加這個功能先從changelog 理解爲什麼他需要加這個功能,然後看是不是能在不加功能的情況,完成他的需求
```

> **批改**：**錯**。信裡要 Alex 做的是：
> 1. 提供開機失敗時的 log（`Could you share the log from the failing boot?`）；
> 2. 修正檢查本身，從根本解決誤判，而且 changelog 要說明**為什麼這個檢查是錯的**，而不只是說它很煩。
>
> 你寫的「先從 changelog 理解為什麼需要這個功能」把角色弄反了：changelog 是 Alex 要改寫的東西，不是 reviewer 要去讀的。
>
> **參考答案**：(1) 提供開機失敗的 log；(2) v2 改成修正檢查本身（解決根本原因，不加開關），並在 changelog 寫清楚這個檢查為什麼會誤判。

#### D-2-4. 下面幾個詞在這封信裡是什麼意思：`knob`、`flip it`、`false positives`、`As it stands`、`NAK`

**第 1 次（2026-11-13）**

```
不知道
```

> **批改**：**未作答**（5 個都寫不知道）。這幾個都是 kernel 社群的常用語，值得記下來。
>
> **參考答案**
> - `knob`：原意是旋鈕，這裡指**可以調整的設定開關**（這封信講的就是那個 sysctl）。
> - `flip it`：把開關切到另一邊，這裡是「把檢查關掉」。
> - `false positives`：誤報，指檢查說有問題、但其實沒問題。
> - `As it stands`：就目前的樣子來說（意思是如果改了，結論可能不同）。
> - `NAK`：Negative AcKnowledgement，「我反對合併這個 patch」，跟 `Acked-by` 是相反的表態。

#### D-2-5. 這封信的語氣是客氣還是不客氣？舉出信裡讓語氣變得比較緩和的一兩個說法。

**第 1 次（2026-11-13）**

```
蠻客氣的
```

> **批改**：**不完整**。判斷「客氣」是對的，但題目要你舉出讓語氣緩和的說法，這部分沒寫。
>
> **參考答案**：客氣。緩和語氣的說法有：`Thanks for the patch, but …`（先道謝再轉折）、`I'm not convinced`（不直接說「你錯了」）、`I'd much rather …`（用「我比較希望」代替命令）、`Could you share …?`（用問句提出要求）、`I'm happy to look at a v2`（結尾留一條路）。寫英文回信時這些句型可以直接拿來用。

---

## E. 中翻英（4 句，由淺到深）

把下面的中文翻成英文。不用逐字翻，意思對、讀起來自然就好。

1. 這個函式在記憶體不足時會回傳 NULL，呼叫的人一定要檢查。
2. 我花了兩天才找到這個 bug，原來是有號整數溢位造成的。
3. 如果我們現在不修，之後要改會困難得多。
4. 謝謝你的審查。你說得對，我會在下一版把這個改動拆成兩個 patch。

#### E-1. 作答（一行一句）

**第 1 次（2026-11-13）**

```
this function return null when memory is not enough, caller must check it.
i spend two days to find this bug, it is caused because signed integer overflow
if we don't fix now, it will be very hard to change in future.
thank your review, you are right, i will make this commit to two patch next version
```

> **批改**：4 句的**意思都傳達到了**，看得懂，但每句都有文法錯誤。錯的地方很集中：動詞的時態和第三人稱 `-s`、冠詞、介系詞，還有句首、`I` 沒有大寫。
>
> | 句 | 錯在哪 |
> |---|---|
> | 1 | `return` → `returns`（函式是第三人稱單數）；`null` 寫成 `NULL`；`when memory is not enough` 能懂，但道地的說法是 `when it runs out of memory` 或 `on allocation failure` |
> | 2 | `spend` → `spent`（已經花了，用過去式）；`spend … to find` → `spent … finding`（`spend 時間 + -ing`）；`caused because signed integer overflow` → `caused by a signed integer overflow`（`by` 後面接名詞） |
> | 3 | 少了 `it`：`don't fix it now`；`in future` → `in the future`（美式）；「困難得多」要用比較級 `much harder` |
> | 4 | `thank your review` → `Thank you for your review` 或 `Thanks for the review`；「拆成」是 `split … into`；`two patch` → `two patches`（複數）；`next version` 前面要加 `in the` |
>
> **參考答案**
> 1. This function returns NULL when it runs out of memory, so callers must check the return value.
> 2. It took me two days to find this bug. It turned out to be caused by a signed integer overflow.
> 3. If we don't fix it now, it will be much harder to change later.
> 4. Thanks for the review. You're right; I'll split this change into two patches in the next version.

---

## F. 寫作

#### F-1. 寫一則 commit message（subject 一行＋空一行＋body 兩三句）

> 題目：你改了第 8 課的 `mywc`：原本某個檔案讀取失敗時，程式會直接結束；現在改成印出錯誤訊息後繼續處理下一個檔案，全部處理完再以結束狀態 1 結束。用英文寫這次改動的 commit message，body 要說明**改了什麼、為什麼要這樣改**。

**第 1 次（2026-11-13）**

```
fix open file fail cause program end

when reading file fail, program will end. change it logic to handle next file if reading file fail. all files finish handle, the program return 1 .
```

> **批改**：意思大致看得出來，但文法錯誤多，也還不是 commit message 的寫法：
> - **subject**：`fix open file fail cause program end` 沒有文法結構，讀起來很吃力。subject 要用祈使句（動詞原形開頭），講清楚「做了什麼」；kernel 的習慣是前面加子系統前綴（這裡就是 `mywc:`）。
> - **body 的文法**：`when reading file fail` → `when reading a file fails`；`change it logic` → `change the logic`；`all files finish handle` 不是英文的句子結構。
> - **body 缺了「為什麼」**：題目要你寫為什麼這樣改，你只寫了改了什麼。理由是：跟 `cat`、`wc` 這些標準工具的行為一致，一個壞檔案不應該擋住其他檔案的處理。
>
> **參考答案**
>
> ```text
> mywc: continue to the next file when one fails to open
>
> Previously, mywc exited as soon as it failed to read a file, so the
> remaining files were never counted.
>
> Print an error message and move on to the next file instead, then
> exit with status 1 after all files have been processed. This matches
> the behaviour of the standard wc and lets one bad file not hide the
> results of the others.
> ```

#### F-2. 英文自我介紹（80～120 字）

> 題目：假設你在面試一家臺灣大公司的 Linux kernel／BSP 工程師職缺，面試官說 "Please briefly introduce yourself."。用英文寫出你會講的內容，要提到你的背景，以及為什麼想轉做 kernel。

**第 1 次（2026-11-13）**

```
Hi my name is Set Su. 
my origin job is backend engineer, i used golang , linux, docker, k8s, and js, python
but recently i want try challenge linux region, so i start learn c and how linux kernel work
```

> **批改**：大約 45 字，不到題目要求的 80～120 字。題目要的兩件事都沒寫完整：
> - **背景**只寫了後端工程師。你的物理碩士、4 年教學經驗都沒提，這兩點其實是你的賣點（數理底子、能把東西講清楚）。
> - **為什麼轉做 kernel**只寫了 `i want try challenge linux region`，面試官聽不出動機是什麼。
>
> 文法：`my origin job is` → `I worked as a backend engineer`／`I was previously a backend engineer`；`i used golang` 不好，可以改成 `I worked with Go`（語言名稱是 Go）；`i want try challenge linux region` 少了 `to`，`region` 也不是這個意思（要用 `field`／`area`）；`i start learn` → `I started learning`；`I` 永遠大寫。
>
> **參考答案**（範例，約 100 字；之後可以照你的真實經歷改成你自己的版本）
>
> ```text
> Hi, I'm Set Su. I have a master's degree in physics, and I taught for
> four years before moving into software. For the past seven years I've
> worked as a backend engineer, mainly with Go, MySQL, Redis and AWS,
> and most of our services ran on Linux.
>
> Over time I became more interested in what happens below the
> application: how the kernel schedules processes, manages memory and
> talks to hardware. So I've been studying C and Linux internals
> systematically, and I want to build a career in kernel and BSP
> development, where I can work closer to the system.
> ```

---

## G. 聽力與口說自評（不計分）

#### G-1. 看英文技術演講（例如研討會的 kernel 演講）不開字幕，大概聽得懂幾成？開英文字幕呢？

**第 1 次（2026-11-13）**

```
我覺得純聽大概只有3成,開字幕可能到5成
```

#### G-2. 現在要你用英文口頭講 2 分鐘，介紹你做過的一個專案，你覺得做得到嗎？卡在哪裡（想不到字、文法、發音、緊張）？

**第 1 次（2026-11-13）**

```
我覺得沒辦法 想不到字、文法、發音、緊張） 都有
```

#### G-3. 有沒有用英文開會、面試或跟外國人工作的經驗？

**第 1 次（2026-11-13）**

```
沒有
```

---

## 作答時間

#### 開始與結束時間、中間有沒有休息

**第 1 次（2026-11-13）**

```
20分鐘左右沒有休息
```

---

## 程度判斷（2026-11-13）

| 能力 | 大約程度（CEFR） | 根據 |
|---|---|---|
| 文法 | A2 | B 部分 A2～B1 的題目也錯了一半；E、F 的句子動詞形式、冠詞錯得很規律 |
| 字彙（技術社群用語） | 低於 A2 | C 部分 1／12，D-2-4 五個全不認得 |
| 閱讀：熟悉的技術主題 | B1 | D-1 全對，但是靠背景知識撐住的 |
| 閱讀：社群語氣、言外之意 | A2 | D-2 抓到結論，但讀不出細節、要求與語氣用詞 |
| 寫作 | A2 | 意思傳得到，句子結構常錯，寫不出完整的理由 |
| 聽力（自評） | A2 | 純聽 3 成 |
| 口說（自評） | A1～A2 | 2 分鐘講不出來 |

**一句話結論：讀「你懂的技術內容」已經有 B1 的底子；最弱的是字彙和基本文法，這兩塊是其他每一項的地基，英文課要從這兩塊開始。**
