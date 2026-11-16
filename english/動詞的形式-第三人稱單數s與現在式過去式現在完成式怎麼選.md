# 動詞的形式：第三人稱單數 `-s`，現在式、過去式、現在完成式怎麼選

> 課程：[技術英文](../learning/課程目錄.md#技術英文)｜第 1 課
> 日期：2026-11-15
> 情境：[分級測驗](../small-project/en-00-placement/README.md)裡錯得最規律的是動詞的形式：B-1 第 1 題（第三人稱單數 `-s`）、第 4 題（`since Monday` 要用現在完成進行式）、E-1 中翻英第 1 句 `this function return null`、第 2 句 `i spend two days to find this bug`。對應[英文學習路線第四節](../learning/英文學習路線.md#四課程規劃)第 1 課。
> 對應檔案：練習在 [`small-project/en-01-verb-forms/`](../small-project/en-01-verb-forms/)（會進 git）。例句都是自己寫的 kernel 社群情境，不是引用 LKML 或文件的原文。
> 適用範圍：A2 → B1。`spend` 後面接什麼（`spent two days finding`）是第 4 課、被動語態（`was reported`）是第 3 課，本課只帶過。

**一句話結論：英文的動詞每次都要回答兩個問題——主詞是誰（第三人稱單數就加 `-s`），以及這件事跟「現在」是什麼關係（一般的事實用現在式、在一個已經結束的過去時間做的用過去式、做完了但重點在現在或從過去延續到現在用現在完成式）。中文的動詞不會變形，所以這兩件事要刻意檢查。**

---

## 目錄

- [一、本課在做什麼：分級測驗錯的四個地方](#一本課在做什麼分級測驗錯的四個地方)
- [二、動詞的五種形式](#二動詞的五種形式)
- [三、第三人稱單數 `-s`：主詞決定動詞](#三第三人稱單數--s主詞決定動詞)
- [四、時態：這件事跟「現在」是什麼關係](#四時態這件事跟現在是什麼關係)
- [五、在 kernel 社群裡怎麼用：commit message 與回信](#五在-kernel-社群裡怎麼用commit-message-與回信)
- [六、回頭看分級測驗的四句](#六回頭看分級測驗的四句)
- [七、動手作業](#七動手作業)
- [自我測驗](#自我測驗)

---

## 一、本課在做什麼：分級測驗錯的四個地方

| 出處 | 你寫的 | 錯在哪 | 本課哪一節 |
|---|---|---|---|
| B-1 第 1 題 | She **go** to work by bus every day. | 主詞 `she` 是第三人稱單數，現在式要加 `-s`：**goes** | [第三節](#三第三人稱單數--s主詞決定動詞) |
| B-1 第 4 題 | I **fixed** this bug since Monday, and I still haven't found the cause. | 從週一一直做到現在、還沒做完，要用現在完成進行式：**have been fixing** | [第四節](#四時態這件事跟現在是什麼關係) |
| E-1 第 1 句 | this function **return** null … | 主詞 `this function` 是第三人稱單數：**returns** | [第三節](#三第三人稱單數--s主詞決定動詞) |
| E-1 第 2 句 | i **spend** two days to find this bug | 兩天已經花完了，是過去的事：**spent** | [第四節](#四時態這件事跟現在是什麼關係) |

這四個錯有同一個根源：**中文的動詞不會變形**。「他修 bug」「我修 bug」「我昨天修了 bug」「我從週一一直在修 bug」，「修」這個字都一樣，時間和人稱靠別的字（昨天、了、一直在）表達。英文把這些資訊**塞進動詞本身**，所以寫英文時，每個動詞都要問兩個問題：

1. **主詞是誰？** → 決定要不要加 `-s`（[第三節](#三第三人稱單數--s主詞決定動詞)）。
2. **這件事跟現在是什麼關係？** → 決定用哪個時態（[第四節](#四時態這件事跟現在是什麼關係)）。

---

## 二、動詞的五種形式

英文的動詞最多只有五種樣子，所有時態都是用這五種拼出來的：

| 形式 | `fix`（規則） | `write`（不規則） | 用在哪 |
|---|---|---|---|
| 原形（base form） | fix | write | 主詞是 I／you／we／they 的現在式；`do`／`does`／`did`、`will`、`can`、`must` 後面；祈使句（commit message 的標題） |
| 第三人稱單數（`-s` form） | fix**es** | write**s** | 主詞是 he／she／it／單數名詞的現在式 |
| 過去式（past tense） | fix**ed** | **wrote** | 過去式 |
| 過去分詞（past participle） | fix**ed** | **written** | `have`／`has` 後面（完成式）；被動語態（第 3 課） |
| 現在分詞（`-ing` form） | fix**ing** | writ**ing** | `be` 後面（進行式）；`have been` 後面（完成進行式） |

逐列看：

- **原形**：字典查到的就是它。`I fix bugs.`、`Please fix this.`、`It does not fix the bug.`（`does` 後面回到原形，[第三節](#否定句與疑問句-s-跑到-does-身上)會講）。
- **第三人稱單數**：只在「現在式＋主詞是第三人稱單數」這一個情況用。`The patch fixes a race.`
- **過去式**和**過去分詞**：規則動詞兩個都是 `-ed`，長得一樣；不規則動詞可能不一樣（`wrote` 和 `written`），所以要分開記。`I wrote the patch.`（過去式）、`I have written the patch.`（過去分詞）。
- **現在分詞**：`I am writing the patch.`、`I have been writing the patch since noon.`

### 規則動詞的拼法

**加 `-s`**（第三人稱單數）：

| 規則 | 例子 |
|---|---|
| 一般直接加 `-s` | return → returns、call → calls、check → checks |
| 字尾是 s、sh、ch、x、z、o → 加 `-es` | fix → fixes、push → pushes、catch → catches、pass → passes、do → does、go → goes |
| 子音＋y → 去 y 加 `-ies` | apply → applies、copy → copies、retry → retries |
| 母音＋y → 直接加 `-s` | play → plays、delay → delays |
| 兩個不規則 | have → **has**、be → **is** |

**加 `-ed`**（過去式、過去分詞）：

| 規則 | 例子 |
|---|---|
| 一般直接加 `-ed` | return → returned、fix → fixed |
| 字尾是 e → 只加 `-d` | use → used、free → freed、merge → merged |
| 子音＋y → 去 y 加 `-ied` | apply → applied、copy → copied |
| 重音在最後、短母音＋一個子音結尾 → 子音重複再加 `-ed` | stop → stopped、drop → dropped、submit → submitted、commit → committed |

### 不規則動詞：kernel 社群常見的 26 個

不規則動詞的過去式、過去分詞要背。英文的不規則動詞大約有 200 個，**這裡只列 kernel 社群最常用的 26 個**；其他的查字典，字典的詞條會寫出三種形式（例如 `write, wrote, written`）。

| 原形 | 過去式 | 過去分詞 | 社群裡常見的用法 |
|---|---|---|---|
| be | was／were | been | `It was broken in v6.12.` |
| have | had | had | `We had the same problem.` |
| do | did | done | `I did not see this warning.` |
| go | went | gone | `The warning went away after the fix.` |
| get | got | got／gotten | `I got a crash on boot.` |
| make | made | made | `This change made the bug easier to hit.` |
| take | took | taken | `The test took two hours.` |
| give | gave | given | `Thanks for the feedback you gave on v1.` |
| write | wrote | written | `I wrote a reproducer.` |
| read | read | read | 拼法一樣，發音不同：過去式、過去分詞唸 /rɛd/ |
| run | ran | run | `I ran the test suite again.` |
| find | found | found | `I found the root cause.` |
| build | built | built | `I have built it with clang.` |
| break | broke | broken | `This commit broke the build.` |
| send | sent | sent | `I sent v2 last week.` |
| see | saw | seen | `Have you seen this before?` |
| choose | chose | chosen | `We chose a simpler approach.` |
| begin | began | begun | `The merge window began on Sunday.` |
| keep | kept | kept | `I kept the old name for now.` |
| spend | spent | spent | `I spent two days on this bug.` |
| lead | led | led | `This led to a NULL pointer dereference.` |
| mean | meant | meant | `I meant the other function.` |
| put | put | put | 三種形式一樣 |
| set | set | set | 三種形式一樣：`The flag was set twice.` |
| split | split | split | 三種形式一樣：`I split the patch into two.` |
| hit | hit | hit | 三種形式一樣：`syzbot hit this warning again.` |

---

## 三、第三人稱單數 `-s`：主詞決定動詞

**規則只有一條：現在式，而且主詞是第三人稱單數，動詞就加 `-s`。** 其他情況（過去式、`will` 後面、主詞是 I／you／we／they 或複數）都不加。

### 什麼是「第三人稱單數」

「第一人稱」是說話的人（I、we），「第二人稱」是聽的人（you），其他都是「第三人稱」。「單數」是一個。

| 主詞 | 是不是第三人稱單數 | 例句 |
|---|---|---|
| I、you、we、they | 不是 | `I check the return value.`、`They check the return value.` |
| he、she、it | 是 | `It checks the return value.` |
| 一個人：`Greg`、`the maintainer` | 是 | `The maintainer applies patches on Fridays.` |
| 一個東西：`this function`、`the driver`、`the kernel`、`a patch` | 是 | `This function returns NULL on failure.` |
| 不可數名詞：`memory`、`code`、`information` | 是（當單數） | `This code looks wrong.` |
| 複數名詞：`these functions`、`the patches`、`callers` | 不是 | `Callers check the return value.` |
| 兩個東西用 `and` 連起來：`foo() and bar()` | 不是（是複數） | `foo() and bar() share a lock.` |

逐列看：

- **I、you、we、they**：不加。`We need a better name.`（不是 needs）
- **he、she、it**：加。分級測驗 B-1 第 1 題 `She goes to work…` 就是這一列。
- **一個人的名字或職稱**：等於 he／she。`Greg maintains the stable trees.`
- **一個東西**：等於 it。這是寫技術英文最常碰到的一列——函式、驅動程式、patch、kernel 都是 it，所以 E-1 第 1 句的 `this function return` 要改成 **returns**。
- **不可數名詞**：沒有複數，文法上當單數用，所以加 `-s`。`Memory gets freed twice.`（可數與不可數是第 2 課的主題）
- **複數名詞**：等於 they，不加。`The patches fix two races.`
- **`A and B`**：兩個東西合起來是複數，不加。

### 否定句與疑問句：`-s` 跑到 `does` 身上

現在式的否定句和疑問句要借 `do`／`does`。主詞是第三人稱單數時用 `does`，而 **`-s` 已經加在 `does` 上了**（do → does），後面的動詞就回到原形：

| | 肯定 | 否定 | 疑問 |
|---|---|---|---|
| I／you／we／they | They **check** it. | They **do not check** it. | **Do** they **check** it? |
| 第三人稱單數 | It **checks** it. | It **does not check** it. | **Does** it **check** it? |

- 第二列的 `-s` 只出現一次：在 `checks` 或在 `does`，不會兩個都有。
- 所以 `It doesn't checks` ✗、`Does it checks?` ✗——`-s` 加了兩次。
- 同樣的道理也適用 `did`（過去式的否定、疑問）：`It did not check`，不是 `did not checked`；以及 `will`、`can`、`must` 這些助動詞：`It will return`、`It must check`，後面一律原形。

### 常見錯誤對照

| 錯的 | 對的 | 原因 |
|---|---|---|
| This function **return** NULL. | This function **returns** NULL. | 主詞是一個函式（it），現在式加 `-s` |
| The driver **don't** check the result. | The driver **doesn't** check the result. | 第三人稱單數的否定用 `does` |
| It **doesn't returns** an error. | It **doesn't return** an error. | `-s` 已經在 `does` 上，動詞回原形 |
| The patches **fixes** two races. | The patches **fix** two races. | 主詞是複數（they），不加 |
| It will **returns** -ENOMEM. | It will **return** -ENOMEM. | `will` 後面一律原形 |

---

## 四、時態：這件事跟「現在」是什麼關係

本課只講技術英文最常用的四個時態。英文還有未來式、過去完成式等，之後遇到再講；這四個已經涵蓋寫 commit message、回信、讀 LWN 時九成的動詞。

### 現在式：一般的事實、程式的行為

**用在「一直都是這樣」的事**：程式的行為、規則、習慣。描述一個函式「做什麼」，永遠用現在式。

- `kmalloc() returns NULL when it cannot allocate memory.`（函式的行為：每次呼叫都是這樣）
- `The scheduler picks the next task to run.`（系統的行為）
- `The stable team backports fixes to older kernels.`（習慣、慣例）
- `Currently, the driver ignores this error.`（目前程式碼的樣子——commit message 描述問題時很常見）

### 過去式：在一個已經結束的過去時間做的事

**用在「過去某個時間點發生、已經結束」的事**，而且那個時間點通常講得出來：昨天、上週、v6.12 的時候、我測試的時候。

- `The bug appeared in v6.12.`（v6.12 那個時間點）
- `I sent v2 last Friday.`（上週五）
- `I spent two days on this bug.`（那兩天已經過去了）
- `When I tested it on arm64, the warning went away.`（我測試的那個時候）

### 現在完成式：做完了，重點在現在；或從過去延續到現在

**形式：`have`／`has` ＋過去分詞。** 主詞是第三人稱單數用 `has`（又是 `-s` 規則：have → has）。

它連接「過去」和「現在」，有三種用法：

1. **做完了，重點是現在的結果**，不講什麼時候做的：
   - `I have tested this patch on x86 and arm64.`（重點：這個 patch **現在**是測過的）
   - `The maintainer has already applied v3.`（重點：v3 **現在**已經在他的樹裡）
2. **經驗**：到現在為止有沒有過：
   - `Have you ever seen this warning?`
   - `I have never used this API.`
3. **狀態從過去延續到現在**，常配 `since`（從某個時間點起）、`for`（持續一段時間）：
   - `This bug has existed since v5.4.`（從 v5.4 到現在都存在）
   - `We have used this API for ten years.`

**過去式和現在完成式的差別**，用同一件事對照：

| 句子 | 意思 | 什麼時候說 |
|---|---|---|
| `I fixed this bug in v6.12.` | 在 v6.12 那個時候修的，講的是**過去那件事** | 回顧歷史：「這是 v6.12 修的」 |
| `I have fixed this bug.` | 修好了，講的是**現在的狀態**：bug 現在不在了 | 回報結果：「修好了，patch 在下面」 |

- 第一列有一個已經結束的時間（in v6.12），所以用過去式。
- 第二列沒有講時間，重點是「現在已經修好」，所以用現在完成式。

**最重要的一條規則：現在完成式不能跟「已經結束的過去時間」一起用。** `yesterday`、`last week`、`two days ago`、`in 2019`、`when I tested it` 都是已經結束的時間點，出現這些詞就用過去式：

- `I have sent v2 last Friday.` ✗ → `I sent v2 last Friday.` ✓
- `The maintainer has applied it yesterday.` ✗ → `The maintainer applied it yesterday.` ✓

### 現在完成進行式：從過去一直做到現在，還在做

**形式：`have`／`has been` ＋ `-ing`。** 強調一個**動作**從過去某個時間開始、一直持續到現在，而且**還沒結束**（或剛剛才停）。

- `I have been debugging this crash since Monday.`（週一開始，到現在還在 debug）
- `syzbot has been hitting this warning for two weeks.`（兩週來一直打到）

分級測驗 B-1 第 4 題：`I have been fixing this bug since Monday, and I still haven't found the cause.`——後半句「到現在還沒找到原因」說明修 bug 這件事**還在進行**，所以用完成進行式。

**完成式和完成進行式的差別**：

| 句子 | 重點 |
|---|---|
| `I have fixed the bug.` | 結果：修好了 |
| `I have been fixing the bug since Monday.` | 過程：從週一一直在修，還沒修完 |

**狀態動詞不用進行式**：`exist`、`know`、`be`、`belong`、`depend` 這類描述「狀態」而不是「動作」的動詞，本來就沒有「進行中」的意思，所以延續到現在時用現在完成式就好：`This bug has existed since v5.4.`（不說 has been existing）、`I have known about this issue for a while.`

### 時間詞對照表

句子裡的時間詞，常常直接告訴你該用哪個時態：

| 時態 | 常見的時間詞 | 例句 |
|---|---|---|
| 現在式 | always、usually、every time、on failure、currently | `It returns -EINVAL every time the size is zero.` |
| 過去式 | yesterday、last week／Friday、two days ago、in 2019、in v6.12、when I tested it | `I sent v2 two days ago.` |
| 現在完成式 | already、yet、just、ever、never、so far、recently、since …、for … | `I have already rebased it.`、`No one has complained so far.` |
| 現在完成進行式 | since …、for …（配一個還在進行的動作） | `I have been running the stress test for six hours.` |

逐列看：

- **現在式**：`every time the size is zero` 說的是「每次都會這樣」，是程式的行為。
- **過去式**：`two days ago` 是一個已經結束的時間點。
- **現在完成式**：`already` 表示「到現在已經」，重點在現在的狀態；`so far` 是「到目前為止」，一路算到現在。
- **現在完成進行式**：`for six hours` 加上「跑壓力測試」這個還在進行的動作。`since`、`for` 同時出現在後兩列——動作還在進行就用完成進行式，結果已經完成或是狀態動詞就用完成式。

### 怎麼選：三個問題

圖一：選時態的流程

```mermaid
flowchart TD
    Q1{"是一般的事實、習慣、<br/>程式的行為嗎？"}
    Q1 -- 是 --> P["現在式<br/>returns、picks"]
    Q1 -- 不是 --> Q2{"講了一個已經結束的過去時間嗎？<br/>yesterday、last week、in v6.12"}
    Q2 -- 是 --> PAST["過去式<br/>fixed、sent、spent"]
    Q2 -- 沒有 --> Q3{"是一個從過去一直做到現在、<br/>還沒做完的動作嗎？"}
    Q3 -- 是 --> PPC["現在完成進行式<br/>have been fixing"]
    Q3 -- 不是 --> PP["現在完成式<br/>have fixed、has existed"]
```

看這張圖的重點：先問「是不是一般的事實」，再問「有沒有已經結束的過去時間」，最後才分完成式和完成進行式。決定好時態之後，再回到[第三節](#三第三人稱單數--s主詞決定動詞)檢查主詞要不要加 `-s`（`has`、`does`、`returns`）。

---

## 五、在 kernel 社群裡怎麼用：commit message 與回信

**commit message 的標題用原形（祈使句）**，像在下命令：`Fix a use-after-free in foo_release()`，不寫 `Fixed`、`Fixes`。這是社群的慣例，第 5 課會詳細講。

**commit message 的內文**三種時態分工很清楚：

```text
usb: gadget: foo: fix double free on probe failure

Currently, foo_probe() frees the request twice when the clock fails
to enable: once in its error path and once in the devm cleanup.

The devm cleanup was added when the driver moved to devm_*() helpers,
but the manual free in the error path was never removed.

This has caused crashes on boards without the optional clock.
```

（這段是為了教學自己寫的範例，不是真的 commit。）

- 第一段描述**程式碼現在的行為** → 現在式：`frees`、`fails`（主詞 `foo_probe()`、`the clock` 都是第三人稱單數，所以加 `-s`）。
- 第二段講**過去發生的事**（什麼時候、怎麼弄壞的）→ 過去式：`was added`、`moved`、`was never removed`（`was added` 這種「被加上」是被動語態，第 3 課講）。
- 第三段講**到現在造成的後果** → 現在完成式：`has caused`。

**回信、review 的常見句子**：

- `I have tested this on my board.`／`I've tested this on my board.`（`I've` ＝ `I have` 的縮寫，回信很常見）
- `This has already been fixed in v2.`（已經在 v2 修好了；`been fixed` 是完成式加被動）
- `Applied, thanks.`——maintainer 收下 patch 時的固定說法，其實是 `I have applied it, thanks.` 的省略，`applied` 是過去分詞。
- `Reported-by:`、`Tested-by:`、`Reviewed-by:` 這些 tag 用的也是過去分詞（「被……回報」），第 3 課被動語態會講。

---

## 六、回頭看分級測驗的四句

**B-1 第 1 題**：`She goes to work by bus every day.`
主詞 `she` 是第三人稱單數；`every day` 表示習慣 → 現在式；兩個加起來就是 `goes`（go 字尾是 o，加 `-es`）。

**B-1 第 4 題**：`I have been fixing this bug since Monday, and I still haven't found the cause.`
`since Monday` 從過去延續到現在；後半句說還沒找到原因，所以「修」這個動作還在進行 → 現在完成進行式。`fixed` 是過去式，表示已經修完、而且跟現在無關，跟 `since Monday` 和後半句都矛盾。

**E-1 第 1 句**：`This function returns NULL when it runs out of memory, so callers must check the return value.`
描述函式的行為 → 現在式；主詞 `this function` 是 it → `returns`；`it runs out` 也是第三人稱單數；`callers must check`：`must` 後面原形，而且 `callers` 是複數。

**E-1 第 2 句**：`I spent two days on this bug.`
兩天已經花完 → 過去式 `spent`（spend 是不規則動詞）。原句的 `spend … to find` 還有另一個問題：`spend 時間` 後面要接 `-ing`（`spent two days finding this bug`），那是第 4 課〈動詞後面接什麼〉的內容。

---

## 七、動手作業

作業在 [`small-project/en-01-verb-forms/README.md`](../small-project/en-01-verb-forms/README.md)：一封回信裡的動詞填空（每格寫出形式和理由）、五個句子改錯、三句中翻英，最後用三、四句英文描述你在第 8 課 `wc` 作業裡修過的一個 bug。

---

## 自我測驗

> 參考答案寫在每題下面，HTML 版預設收起；作答時先不要打開，寫完再對答案。作答寫在 [`small-project/en-01-verb-forms/quiz.md`](../small-project/en-01-verb-forms/quiz.md)。

1. 同學寫了 `This function return NULL when it runs out of memory.` (1) 要怎麼改？為什麼要這樣改？(2) 他想改成否定句「這個函式不會回傳 NULL」，寫成 `This function doesn't returns NULL.`，錯在哪？為什麼？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **1-1**【[第三節〈什麼是「第三人稱單數」〉](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#什麼是第三人稱單數)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 改成 `returns`。
   > 2. 主詞 `this function` 是第三人稱單數（等於 it），而且描述的是函式一般的行為、用現在式，所以動詞加 `-s`。
   >
   > **詳細說明**：`it runs out` 的 `runs` 也是同一條規則。描述一個函式「做什麼」永遠用現在式（第四節〈現在式〉）。
   >
   > **1-2**【[第三節〈否定句與疑問句：`-s` 跑到 `does` 身上〉](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#否定句與疑問句-s-跑到-does-身上)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 要寫 `doesn't return`。
   > 2. `-s` 已經加在 `does` 上（do → does），助動詞後面的動詞用原形，`-s` 不能加兩次。
   >
   > **詳細說明**：同樣的道理：`Does it return …?`、`It did not return …`、`It will return …`、`It must return …`，助動詞後面一律原形。

2. 比較兩句：`I fixed this bug in v6.12.` 和 `I have fixed this bug.` (1) 兩句的意思差在哪？(2) 為什麼 `I have fixed this bug yesterday.` 是錯的？要怎麼改？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **2-1**【[第四節〈現在完成式〉的「過去式和現在完成式的差別」](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#現在完成式做完了重點在現在或從過去延續到現在)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 過去式講的是過去那件事：在 v6.12 那個已經結束的時間點修的。
   > 2. 現在完成式講的是現在的狀態：沒講什麼時候，重點是 bug 現在已經修好了。
   >
   > **詳細說明**：回顧歷史用過去式（「這是 v6.12 修的」）；回報結果用現在完成式（「修好了，patch 在下面」）。
   >
   > **2-2**【[第四節〈現在完成式〉的「最重要的一條規則」](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#現在完成式做完了重點在現在或從過去延續到現在)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `yesterday` 是一個已經結束的過去時間，現在完成式不能跟已經結束的過去時間一起用。
   > 2. 改成過去式：`I fixed this bug yesterday.`
   >
   > **詳細說明**：`last week`、`two days ago`、`in 2019`、`when I tested it` 都一樣。反過來，`already`、`yet`、`so far`、`since …` 這些「一路算到現在」的詞才配現在完成式。

3. 情境題：你從週一開始追一個 crash，到今天還沒找到原因，maintainer 問你進度。(1)「我從週一就一直在 debug 這個 crash」要用哪個時態？寫出句子，並說明為什麼不能寫成 `I debugged this crash since Monday.`。(2) 隔天終於修好了，你要回「我已經修好了，patch 在下面」，「修好了」要用哪個時態？為什麼不用 `have been fixing`？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **3-1**【[第四節〈現在完成進行式〉](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#現在完成進行式從過去一直做到現在還在做)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 現在完成進行式：`I have been debugging this crash since Monday.`
   > 2. debug 這個動作從週一開始、持續到現在、還沒做完；過去式 `debugged` 表示在過去做完、跟現在無關，跟 `since Monday`（延續到現在）矛盾。
   >
   > **詳細說明**：`since` 一出現，就表示一路算到現在，要用完成式或完成進行式；動作還在進行就用完成進行式。這就是分級測驗 B-1 第 4 題。
   >
   > **3-2**【[第四節〈現在完成進行式〉的「完成式和完成進行式的差別」](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#現在完成進行式從過去一直做到現在還在做)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 現在完成式：`I have fixed it.`（或 `I've fixed it.`）
   > 2. 重點是結果（修好了、現在 bug 不在了）；完成進行式強調過程、表示還在修，跟「已經修好」矛盾。
   >
   > **詳細說明**：整句可以寫 `I have fixed it. The patch is below.` 沒有講時間、重點在現在的狀態，所以不用過去式。

4. (1) 把「這個 bug 從 v5.4 就存在了」翻成英文，用的是哪個時態？為什麼？(2) 分級測驗你寫了 `i spend two days to find this bug`，只看 `spend` 這個字，它要改成什麼形式？為什麼？

   > **參考答案**（核心關鍵＋詳細說明）
   >
   > **4-1**【[第四節〈現在完成式〉的第 3 種用法、〈現在完成進行式〉的「狀態動詞不用進行式」](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#現在完成式做完了重點在現在或從過去延續到現在)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. `This bug has existed since v5.4.`（`has been there since v5.4` 也可以）：現在完成式。
   > 2. 狀態從過去（v5.4）延續到現在，配 `since`；主詞是第三人稱單數，所以用 `has`。
   >
   > **詳細說明**：`exist` 是狀態動詞，不寫 `has been existing`。寫成過去式 `existed in v5.4` 意思會變成「在 v5.4 的時候存在」，沒有說它現在還在。
   >
   > **4-2**【[第四節〈過去式〉](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#過去式在一個已經結束的過去時間做的事)、[第二節〈不規則動詞〉](../html/english/動詞的形式-第三人稱單數s與現在式過去式現在完成式怎麼選.html#不規則動詞kernel-社群常見的-26-個)】
   >
   > **核心關鍵**（答到這幾點就算對）：
   >
   > 1. 改成過去式 `spent`。
   > 2. 兩天已經花完了，是過去的事；`spend` 是不規則動詞，過去式是 `spent`（不是 spended）。
   >
   > **詳細說明**：`spend 時間` 後面要接 `-ing`（`I spent two days finding this bug.`），那是第 4 課的內容，這題不考。
