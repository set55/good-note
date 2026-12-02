# s1-08：寫自己的 `wc` 與 `cat`——命令列參數、讀到 `EOF`、`errno` 錯誤處理

> 對應課程：第 ① 站第 8 課（本站專案）
> 課程筆記：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)
> 自我測驗：寫在同資料夾的 [quiz.md](./quiz.md)

## 說明

這一課是第 ① 站的畢業專案：**自己從零寫**兩支命令列工具，`mycat` 和 `mywc`，行為要跟 GNU `cat`、`wc` 一致（範圍見每題的規格）。

- 每一題一個資料夾（`hw1/`～`hw4/`），程式檔自己建。題目給的測試指令照下，**輸出要貼進作答框**。
- 編譯一律用 `gcc -Wall -Wextra`，**有警告就要處理**，不能忽略。`-Wextra` 是在 `-Wall` 之外再多開一批警告（例如有號和無號混在一起比較、函式參數沒用到），寫命令列工具時很容易踩到。
- 測試用的檔案都用題目裡的 `printf` 指令建（`.txt`、`.bin` 不會進 git，白名單只收原始碼與 `.md`）。
- 筆記裡的範例（`args.c`、`getbytes.c`、`openfail.c`、`countch.c`）可以參考，但它們都只處理**一個**檔案或只讀 `stdin`；作業要處理多個檔案、`-`、總計、錯誤後繼續，要自己設計。
- **只能用筆記教過的函式**（`fopen`、`fclose`、`getc`、`putc`、`printf`、`fprintf`、`perror`、`strerror`、`ferror`、`isspace`、`isprint`、`strcmp`），不要用 `fread`／`read` 之類一次讀一塊的寫法——這一課要練的是一個 byte 一個 byte 處理。`strcmp`（`<string.h>`）比較兩個字串，相等回傳 0，例如 `strcmp(argv[i], "-") == 0` 判斷參數是不是 `-`。第 4 題另外可以用 `strtol`／`strtof`／`strtod`（題目裡有說明），而且它處理的是命令列參數、不讀檔案。

每題「解釋原因」的地方都標了答案的來源：
- 【筆記第 X 節】：本課教過，回筆記那一節找。
- 【新觀念，先猜】：還沒教過，寫下你的猜測就好，猜錯不算錯。

**「先預測」的題目，一定要先把預測寫進作答框，再執行。** 預測錯了沒關係，把錯在哪裡寫下來，這才是練習的重點。

**實驗要跑到最後一步、貼上證據**：「沒有錯誤訊息」不代表結果對，每一題都要貼上執行的輸出與 `exit=` 的值。

**怎麼作答**：每個小題下面有作答框，直接寫在裡面（把 `YYYY-MM-DD` 換成作答日期）。程式碼本身寫在 `hw1/` 等資料夾的 `.c` 檔裡，作答框貼**測試的輸出**與**解釋**。批改與參考答案寫在作答框正下方，不重答。

---

## 筆記的範例程式

課程筆記裡每個實驗的原始碼都放在 [`examples/`](./examples/)，一個實驗一個子資料夾，可以直接跟著筆記重做。**它們是範例，不是作業**；作業寫在 `hw1/`～`hw4/`，檔名跟範例不重複。

| 資料夾 | 檔案 | 筆記裡的位置 | 示範什麼 |
|---|---|---|---|
| [`examples/args/`](./examples/args/) | [`args.c`](./examples/args/args.c) | [第二節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#二命令列參數argc-與-argv) | 印出 `argc` 與每一格 `argv`；引號、萬用字元、`-`、空字串 |
| [`examples/eof/`](./examples/eof/) | [`getbytes.c`](./examples/eof/getbytes.c)、[`charbug.c`](./examples/eof/charbug.c) | [第三節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#三讀到-eofgetc-為什麼回傳-int) | 用 `int` 接 `getchar()` 數 byte；用 `char` 接時遇到 `0xff` 提早停、`-funsigned-char` 時停不下來 |
| [`examples/errno/`](./examples/errno/) | [`openfail.c`](./examples/errno/openfail.c)、[`stale.c`](./examples/errno/stale.c)、[`errlist.c`](./examples/errno/errlist.c) | [第四節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#四開檔與錯誤fopenerrnoperrorstrerror) | 四種開檔結果與 `perror`；成功的呼叫不清 `errno`；印出全部 131 個錯誤碼 |
| [`examples/countch/`](./examples/countch/) | [`countch.c`](./examples/countch/countch.c) | [第六節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#六接起來countch-與用-strace-看它做了哪些系統呼叫) | 一個檔案、一個字元的計數工具；`ferror`；用 `strace` 看 `openat`／`read`／`write` |
| [`examples/savemsg/`](./examples/savemsg/) | [`savemsg.c`](./examples/savemsg/savemsg.c) | [自我測驗](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#自我測驗)第 7 題（[第十節第 1 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)延伸） | `fopen(…, "w")` 底下是 `openat(…, O_WRONLY\|O_CREAT\|O_TRUNC, 0666)`；寫不進 `/etc/passwd` 時 `EACCES` 經 `errno` 由 `perror` 寫到 fd 2 |
| [`examples/syscall/`](./examples/syscall/) | [`rawio.c`](./examples/syscall/rawio.c)、[`io.py`](./examples/syscall/io.py)、[`io.go`](./examples/syscall/io.go)、[`io.rs`](./examples/syscall/io.rs) | [第十節第 3 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#3-系統呼叫是-kernel-的介面c-的包裝函式syscall-指令其他語言也一樣) | C 的 `open()` 底下是 `openat`、`syscall(SYS_write, …)` 跟 `write()` 一樣；Python／Go／Rust 讀檔寫檔是同一組系統呼叫（Go 不用 libc）（11-04 追問） |
| [`examples/od/`](./examples/od/) | [`hexesc.c`](./examples/od/hexesc.c) | [第十節第 2 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#2-od把檔案的每個-byte-印出來)〈`printf` 怎麼造出指定的 byte〉 | C 字串的 `\x` 吃掉所有十六進位數字（`"\x421"` 只剩 `0x21`、警告 `out of range`），shell 的 `printf` 只吃 2 位；拆成 `"\x42" "1"`（11-04 追問） |
| [`examples/gdb-args/`](./examples/gdb-args/) | [`argstdin.c`](./examples/gdb-args/argstdin.c) | [gdb完整命令參考第九節第 3 章](../../html/c/gdb完整命令參考.html#3-gdb-prog-檔案-中斷點不停第二個字被當成-core-檔) | `gdb ./prog one.txt` 把 `one.txt` 當 core 檔、程式 `argc == 1` 停在 `read(fd=0)`；改用 `--args` 或 `run one.txt`（11-06 追問） |
| [`examples/ctype/`](./examples/ctype/) | [`spaces.c`](./examples/ctype/spaces.c)、[`classes.c`](./examples/ctype/classes.c) | [第七節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#七wc-與-cat-的精確行為作業的規格)〈`wc` 數的三個數字〉 | `isspace` 認定的 6 個空白 byte；0～255 分成空白、可印、其他三類 |
| [`examples/lines/`](./examples/lines/) | [`lines.c`](./examples/lines/lines.c) | [第十節第 4 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#4-數行的規則最後一行沒有換行時要多判斷什麼) | 三種數行規則對照：數 `\n`（`wc`）、「第一個 byte＋每個 `\n`」（會多算）、數行的開頭（`grep -c ''`）（作業 2-2 補教） |
| [`examples/readin/`](./examples/readin/) | [`readin.c`](./examples/readin/readin.c) | 不在筆記裡：[實用 C 函式〈一、讀標準輸入（stdin）〉](../../html/c/實用C函式-常用的函式依用途放在同一頁.html#一讀標準輸入stdin) | 同一份 stdin 用 `getchar`、`fgets`、`getline`、`scanf`、`fread`、`read`、`ungetc` 讀，看每次拿到多少；`read` 的短讀、`fgets` 遇到 `'\0'` 數錯 |
| [`examples/blockio/`](./examples/blockio/) | [`blockio.c`](./examples/blockio/blockio.c)、[`bufio.c`](./examples/blockio/bufio.c) | 不在筆記裡：[實用 C 函式〈三、一次讀寫一塊：`fread`／`fwrite`〉](../../html/c/實用C函式-常用的函式依用途放在同一頁.html#三一次讀寫一塊freadfwrite) | `fread`／`fwrite` 回傳元素個數；最後不滿一個元素讀進來但不算；寫錯方向 `EBADF`；`struct` 連 padding 寫出去；`fwrite` 進緩衝區，`fflush`／滿 4096／`fclose` 才 `write` |

---

## 批改結果

> 第 1 題 2026-11-05 批改；2-1～2-4 於 2026-11-06、3-1、3-2 於 2026-11-07 批改；4-1 於 2026-11-08、4-2～4-5 於 2026-11-09 批改。程式碼另依 Linus 的「good taste」給品味意見（寫在 1-1 批改裡），品味不影響對錯判定。

| 題目 | 結果 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|
| 1-1 | 大致對 | 輸出內容、結束狀態、`cmp` 都對；但錯誤訊息把規格的佔位符 `<…>` 照字面印出（`mycat: <nofile.txt>: <No such…>`），逐行比對時沒抓到跟 `cat` 不同；`-` 那行漏貼 `mycat` 的輸出；程式對 `stdin` 也 `fclose`，違反規格第 5 點（`./mycat - -` 第二個 `-` 會 `Bad file descriptor`） | ✅ 過關（11-05） |
| 1-2 | 對 | 抓到 `>` 只導 `stdout`、錯誤走 `stderr` 所以留在終端機；改成印到 `stdout` 會混進 `all.txt` | — |
| 1-3 | 不完整 | 預測與結果（只有 `A`、`B`）對；沒解釋**為什麼**停在 `0xff`（存進有號 `char` 變 −1 ＝ `EOF`）；還誤以為「應該要有警告」（`-Wall -Wextra` 都抓不到）；沒貼 `od -c` 與 `exit=` | ✅ 過關（11-06） |
| 1-4 | 錯 | 只貼了終端機那次；接管線時實際是錯誤訊息跑到最前面（你的預測其實對了）。原因寫反：`2>&1` 不會讓 `stderr` 變成有緩衝，是 `stdout` 接管線變**全緩衝**、留到程式結束才寫，`stderr` 不緩衝馬上寫 | ✅ 過關（11-06） |
| 2-1 | 大致對 | 6 個檔案與兩次 `total` 的數字、錯誤處理、`-` 都對；但**沒寫比對結論**（`adir` 那組 `wc` 多印 `0 0 0 adir`、`mywc` 不印，是規格第 5 點刻意的）；沒參數時用 `""` 當記號，行尾多印一個空白（`cat -A` 看得到），`./mywc ""` 也被誤當 stdin | ✅ 過關（11-06） |
| 2-2 | 對 | 抓到行數＝`\n` 的個數、不看有沒有字；最後一問（新觀念，先猜）的規則會在最後一行有換行時多算 1（`one.txt` 變 2），已補教：要「不是空檔且最後一個 byte 不是 `\n`」才加 1 | — |
| 2-3 | 不完整 | 第一組結論對但沒逐 byte 寫 `in_word`／`word_count`；第二組走的是 `wc` 的規則不是自己的程式——`mywc.c` 第 27 行讓不可印 byte 切字，`a\x01b \x02\n` 實際印 2（違反規格第 2 點，要修）；不能傳 `char` 只寫了範圍，缺「≥ 0x80 變負數、`isspace` 只收 0～255／`EOF`，負數是未定義行為」 | ✅ 過關（11-06） |
| 2-4 | 對 | 結果與「`mywc` 同 `LC_ALL=C wc`、因為沒呼叫 `setlocale` 是 C 語系」都對；預測全猜 2 不計分（C 語系下 `c2`、`a0` 是不切字的「其他」byte，跟 2-3 同一件事） | — |
| 3-1 | 不完整 | 數字與欄的順序都對；但只選部分欄時檔名前多一個空白、只有一個檔案也印 `total`（用 `argc` 而不是檔名數）、只有選項時沒讀 `stdin`、不認得的選項沒報錯（根因：選項和檔名沒分開解析）。驗證由 Claude 執行 | ✅ 過關（11-07） |
| 3-2 | 大致對 | `-l` 被當選項與原因、`./-l`、`--` 的意思都對；缺第二種寫法 `./mywc < -l`（讓 shell 開檔、讀 `stdin`，第七節教過）。「為什麼需要 `--`」是先猜，補教寫在筆記第十節第 5 章 | ✅ 過關（11-07） |
| 4-1 | 對 | 11 行指令的輸出、錯誤訊息、結束狀態全部符合規格，`float`／`double` 的 `memory` 跟 Python 逐 byte 相同（評分版本：`hw4/tohex.c.bak`）。正式批改前在對話裡做了 6 輪規格驗證（第 2 階段）才全部符合；good taste 待改（第 4 階段） | — |
| 4-2 | 對 | 抓到小端序低位 byte 放低位址、`value` 才是 300 的十六進位、−1 二補數全 1、三者只差長度（式子中間 `2*(n-2)` 應為 `2^(n-2)+…`，不影響） | — |
| 4-3 | 對 | 預測、結果、原因都對：`strtol` 成功時不會把 `errno` 清成 0，`5` 看到上一個值的 `ERANGE` | — |
| 4-4 | 大致對 | 不是一個 byte、印出來是負數都對；但把 zsh `print` 自己加的換行 `0a` 當成 `\0`，沒明確寫出 `é` 是 2 個 byte `c3 a9`（`\0` 不會出現在 `od` 的輸出） | ✅ 過關（11-09） |
| 4-5 | 不完整 | 先猜部分不計；實驗後的原因幾乎都沒答到：缺「`strtol` 跳過開頭空白」「`'7 '` 的 `*end` 不是 `'\0'`」「`strtol` 認得 `+` 號」「`010` 是 10，因為 `base` 10 不當八進位」；`float` 的猜測沒作答 | ✅ 過關（11-09） |

---

## 1. `mycat`：依序原樣輸出

在 `hw1/` 寫 `mycat.c`，編譯：`gcc -Wall -Wextra mycat.c -o mycat`。

**規格**（跟筆記[第七節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#七wc-與-cat-的精確行為作業的規格)〈`cat`：依序把每個檔案的 byte 原樣寫到 `stdout`〉一致）：

1. 依序處理每個參數；每個檔案的每個 byte **原樣**寫到 `stdout`，不加、不改。
2. 沒有參數時讀 `stdin`；參數是 `-` 時讀 `stdin`（`-` 可以出現在任何位置）。
3. 打不開或讀的時候出錯的檔案：印 `mycat: <檔名>: <錯誤說明>` 到 **`stderr`**（錯誤說明就是 `strerror(errno)` 的字串），**繼續處理下一個**。
4. 全部成功回傳 0；有任何一個失敗回傳 1。
5. 打開的檔案都要 `fclose`（`stdin` 不用關）。

建測試檔：

```sh
cd hw1
printf 'hello world\n' > one.txt
printf 'no newline at end' > nonl.txt
printf 'AB\xffCD\n' > ff.bin
mkdir -p adir
```

### 1-1. 寫好 `mycat.c`，執行下面每一行，貼上**完整輸出**（含 `exit=`）。再貼上同樣的指令把 `./mycat` 換成 `cat` 的輸出，逐行比對有沒有不一樣的地方（錯誤訊息開頭的 `mycat`／`cat` 不同是正常的）。最後一行用 `cmp` 確認 byte 完全一樣，貼上結果。【筆記第七節〈`cat`：依序把每個檔案的 byte 原樣寫到 `stdout`〉】

```sh
./mycat one.txt nonl.txt one.txt; echo "exit=$?"
./mycat one.txt nofile.txt one.txt; echo "exit=$?"
printf 'from stdin\n' | ./mycat one.txt - one.txt; echo "exit=$?"
printf 'only stdin\n' | ./mycat; echo "exit=$?"
./mycat adir; echo "exit=$?"
./mycat ff.bin | od -c
for f in one.txt nonl.txt ff.bin; do ./mycat "$f" | cmp - "$f" && echo "$f 一樣"; done
```

**第 1 次（2026-11-05）**
```
./mycat one.txt nonl.txt one.txt; echo "exit=$?"
hello world
no newline at endhello world
exit=0

cat one.txt nonl.txt one.txt; echo "exit=$?"
hello world
no newline at endhello world
exit=0

./mycat one.txt nofile.txt one.txt; echo "exit=$?"
hello world
mycat: <nofile.txt>: <No such file or directory>
hello world
exit=1

cat one.txt nofile.txt one.txt; echo "exit=$?"
hello world
cat: nofile.txt: No such file or directory
hello world
exit=1

printf 'from stdin\n' | cat one.txt - one.txt; echo "exit=$?"
hello world
from stdin
hello world
exit=0

printf 'only stdin\n' | ./mycat; echo "exit=$?"
only stdin
exit=0

printf 'only stdin\n' | cat; echo "exit=$?"
only stdin
exit=0

./mycat adir; echo "exit=$?"
mycat: <adir>: <Is a directory>
exit=1

cat adir; echo "exit=$?"
cat: adir: Is a directory
exit=1

./mycat ff.bin | od -c
0000000   A   B 377   C   D  \n
0000006

cat ff.bin | od -c
0000000   A   B 377   C   D  \n
0000006

for f in one.txt nonl.txt ff.bin; do ./mycat "$f" | cmp - "$f" && echo "$f 一樣"; done
one.txt 一樣
nonl.txt 一樣
ff.bin 一樣


for f in one.txt nonl.txt ff.bin; do cat "$f" | cmp - "$f" && echo "$f 一樣"; done
one.txt 一樣
nonl.txt 一樣
ff.bin 一樣
```

> **批改（2026-11-05）：大致對。** 你的 `mycat.c` 我在 scratchpad 照抄編譯（`gcc -Wall -Wextra`，沒有警告）重跑過，貼上的輸出都對得上。
>
> - 對的地方：檔案內容原樣輸出（`nonl.txt` 接著 `hello world`）、壞檔案印錯誤後繼續、目錄印 `Is a directory`、結束狀態 0／1、`ff.bin` 的 `377` 有印出來、三個 `cmp` 都一樣。
> - **錯誤訊息的格式跟 `cat` 不一樣**：規格的 `mycat: <檔名>: <錯誤說明>` 裡，`<…>` 是「這裡填檔名」的佔位符，不是要印的字元。你印出 `mycat: <nofile.txt>: <No such file or directory>`，`cat` 是 `cat: nofile.txt: No such file or directory`，題目要你逐行比對，這個差別就擺在兩行之間，卻沒抓到。（佔位符的寫法題目沒說清楚，這點我有責任；但比對是這題的要求。）
> - **漏貼一行**：`printf 'from stdin\n' | ./mycat one.txt - one.txt` 只貼了 `cat` 的結果，沒貼 `mycat` 的。我替你跑了，輸出是對的：`hello world`／`from stdin`／`hello world`／`exit=0`。
> - **違反規格第 5 點（「`stdin` 不用關」）**：參數是 `-` 時 `fp = stdin`，迴圈最後照樣 `fclose(fp)`，把 `stdin` 關掉了。題目的測試只用一次 `-`，所以沒露出來；`-` 出現兩次就壞了：
>
> ```text
> $ printf 'abc\n' | ./mycat - -; echo "exit=$?"
> mycat: <->: <Bad file descriptor>
> abc
> exit=1
> $ printf 'abc\n' | cat - -; echo "exit=$?"
> abc
> exit=0
> ```
>
>   第一個 `-` 讀完 `abc` 後把 `stdin` 關了，第二個 `-` 對已關的 `stdin` 讀，`read` 失敗、`errno` 是 `EBADF`（Bad file descriptor）。錯誤訊息排在 `abc` 前面，是 1-4 講的緩衝。（GNU `cat` 遇到第二個 `-` 時 `stdin` 已經讀到結尾，所以什麼都不印。）
>
> **參考答案**【[筆記第七節〈`cat`：依序把每個檔案的 byte 原樣寫到 `stdout`〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#cat依序把每個檔案的-byte-原樣寫到-stdout)】
>
> 核心關鍵：
> 1. 每一行指令的 `mycat` 輸出（含 `exit=`）都貼出來，而且跟 `cat` 除了開頭的程式名之外**逐字相同**，包括錯誤訊息的格式 `mycat: nofile.txt: No such file or directory`。
> 2. 三個檔案的 `cmp` 都沒有差異（印出「一樣」），證明 byte 完全相同，包括 `0xff`。
> 3. 程式符合規格全部 5 點，包括 `-` 讀 `stdin` 時不 `fclose`。
>
> 詳細說明：比對要拿兩邊的同一行一個字一個字看，看「大概一樣」就會漏掉 `<`、`>` 這種差別。`cmp` 沒輸出、只印「一樣」，代表兩邊 byte 完全相同；有差時它會印 `differ: byte N, line M`。
>
> **品味（good taste）**：照 Linus 的標準，這份程式最大的問題是**同一件事寫了兩次，而且兩份不一樣**。
>
> 1. **「沒有參數」被寫成特殊情況**（第 47～53 行）：它其實就是「只有一個參數 `-`」。你另外抄了一份讀 `stdin` 的迴圈，抄過去的那份**沒有 `ferror` 檢查**。這就是特殊情況的代價：兩份程式碼會慢慢長得不一樣，bug 只修到其中一份。改成 `if (argc == 1) return cat_one("-");`，走同一條路。
> 2. **錯誤處理也寫了兩次**（第 25～28 行與第 38～41 行，一字不差）。開檔失敗和讀檔失敗的差別只在「`errno` 從哪來」，印訊息、設回傳值是同一件事。先把 `errno` 記進一個 `err`，最後只印一次。
> 3. **先 `fopen` 再判斷是不是 `-`**（第 18～22 行）：順序反了。參數是 `-` 時你還是去開一個叫 `-` 的檔案；萬一真的有這個檔案，開出來的 `FILE *` 被 `fp = stdin` 蓋掉，永遠不會關（資源洩漏），而且 `fp` 已經變成 `stdin`，後面的 `fclose` 關到的是 `stdin`，也就是上面那個 bug。先決定 `fp` 是什麼，再開：`fp = strcmp(name, "-") == 0 ? stdin : fopen(name, "r");`，一行就不會出錯。
> 4. **`errno = saved;` 是沒作用的一行**（第 26、39 行）：筆記的 `openfail.c` 需要它，是因為存起來之後中間呼叫了 `printf`（可能改掉 `errno`），呼叫 `perror` 之前要放回去，`perror` 是讀 `errno` 的。你的程式直接把 `saved` 傳給 `strerror`，中間什麼都沒呼叫，把 `errno` 設回它本來的值等於什麼都沒做。不知道為什麼要寫的一行就不要抄。
> 5. **整個程式塞在 `main` 裡**：處理一個檔案是一個完整的動作，抽成函式 `cat_one()`，`main` 只剩迴圈，一眼看得出「每個參數做一次、有失敗就回 1」。
> 6. **小地方**：註解掉的除錯碼（第 7～11 行）交作業前刪掉，版本控制會記得它們；`c` 宣告在 `main` 的最外層，其實只有讀檔時用到，可以縮到用它的地方；kernel coding style 是 tab 縮排，`if`／`while` 的 `{` 放在同一行（只有函式的 `{` 另起一行），單行的 `while` 本體不加大括號。
>
> 改寫後（`gcc -Wall -Wextra` 沒有警告，上面 7 行測試的結果跟 `cat` 一樣，`- -` 也對了）：
>
> ```c
> #include <errno.h>
> #include <stdio.h>
> #include <string.h>
>
> /* 把一個檔案（"-" 是 stdin）原樣寫到 stdout；成功回傳 0，失敗印錯誤、回傳 1 */
> static int cat_one(const char *name)
> {
> 	FILE *fp = strcmp(name, "-") == 0 ? stdin : fopen(name, "r");
> 	int c, err = 0;
>
> 	if (!fp) {
> 		err = errno;
> 	} else {
> 		while ((c = getc(fp)) != EOF)
> 			putc(c, stdout);
> 		if (ferror(fp))
> 			err = errno;
> 		if (fp != stdin)
> 			fclose(fp);
> 	}
>
> 	if (err) {
> 		fprintf(stderr, "mycat: %s: %s\n", name, strerror(err));
> 		return 1;
> 	}
> 	return 0;
> }
>
> int main(int argc, char *argv[])
> {
> 	int ret = 0;
>
> 	if (argc == 1)
> 		return cat_one("-");
>
> 	for (int i = 1; i < argc; i++)
> 		ret |= cat_one(argv[i]);
> 	return ret;
> }
> ```
>
> - `err` 在 `fclose` **之前**就記下來：`fclose` 也可能改 `errno`。
> - `ret |= cat_one(...)`：只要有一次回傳 1，`ret` 就一直是 1，不必寫 `if`。
> - 留給你想（不算這題的分）：`./mycat one.txt > /dev/full` 寫不進去（`/dev/full` 是永遠「磁碟已滿」的裝置），你的程式和上面的改寫都回傳 0；`cat` 會印 `cat: write error: No space left on device`、回傳 1。規格沒要求檢查寫入，但真正的工具要檢查：結束前 `fflush(stdout)`，失敗或 `ferror(stdout)` 就報錯。

**自我練習**（不批改）

```
./mycat one.txt nonl.txt one.txt; echo "exit=$?"
hello world
no newline at endhello world
exit=0

cat one.txt nonl.txt one.txt; echo "exit=$?"
hello world
no newline at endhello world
exit=0

./mycat one.txt nofile.txt one.txt; echo "exit=$?"
hello world
mycat: <nofile.txt>: <No such file or directory>
hello world
exit=1

cat one.txt nofile.txt one.txt; echo "exit=$?"
hello world
cat: nofile.txt: No such file or directory
hello world
exit=1

printf 'from stdin\n' | ./mycat one.txt - one.txt
hello world
from stdin
hello world
exit: 0

printf 'from stdin\n' | cat one.txt - one.txt; echo "exit=$?"
hello world
from stdin
hello world
exit=0

printf 'only stdin\n' | ./mycat; echo "exit=$?"
only stdin
exit=0

printf 'only stdin\n' | cat; echo "exit=$?"
only stdin
exit=0

./mycat adir; echo "exit=$?"
mycat: <adir>: <Is a directory>
exit=1

cat adir; echo "exit=$?"
cat: adir: Is a directory
exit=1

./mycat ff.bin | od -c
0000000   A   B 377   C   D  \n
0000006

cat ff.bin | od -c
0000000   A   B 377   C   D  \n
0000006

for f in one.txt nonl.txt ff.bin; do ./mycat "$f" | cmp - "$f" && echo "$f 一樣"; done
one.txt 一樣
nonl.txt 一樣
ff.bin 一樣


for f in one.txt nonl.txt ff.bin; do cat "$f" | cmp - "$f" && echo "$f 一樣"; done
one.txt 一樣
nonl.txt 一樣
ff.bin 一樣
```

### 1-2. 執行 `./mycat one.txt nofile.txt > out.txt; echo "exit=$?"`，貼上終端機上看到的內容，再貼上 `cat out.txt`。錯誤訊息出現在哪裡、沒出現在哪裡？為什麼？如果規格第 3 點改成「錯誤訊息印到 `stdout`」，使用者打 `./mycat *.txt > all.txt` 會遇到什麼麻煩？【筆記第五節〈結果寫 `stdout`，錯誤寫 `stderr`〉】

**第 1 次（2026-11-05）**
```
mycat: <nofile.txt>: <No such file or directory>
exit=1

hello world

因爲我的代碼明確的寫出
fprintf(stderr, "mycat: <%s>: <%s>\n", argv[i], strerror(saved));
錯誤信息出現在stderr, > 是stdout 所以沒有出現在stdout,所以沒有進入out.txt


那這樣錯誤信息也會跟着進all.txt, 無法區分哪裏有錯誤
```

> **批改（2026-11-05）：對。** 現象、原因、後果都講到了。只差一點不扣分：輸出的格式照 1-1，應該是 `mycat: nofile.txt: No such file or directory`，沒有 `<>`。
>
> **參考答案**【[筆記第五節〈結果寫 `stdout`，錯誤寫 `stderr`〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結果寫-stdout錯誤寫-stderr)】
>
> 核心關鍵：
> 1. 錯誤訊息出現在終端機，沒有進 `out.txt`；`out.txt` 只有 `hello world`。
> 2. 原因：`> out.txt` 只把 fd 1（`stdout`）導到檔案；錯誤是 `fprintf(stderr, …)` 寫到 fd 2，fd 2 沒被導，還是終端機。
> 3. 改成印到 `stdout` 時，錯誤訊息會混進 `all.txt`，變成資料的一部分。
>
> 詳細說明：混進去之後，下一個讀 `all.txt` 的程式（或人）會把「`mycat: nofile.txt: No such file or directory`」當成某個檔案的內容；另一個麻煩是使用者在終端機上**看不到**出錯，以為全部成功。分開寫，報告乾淨，錯誤也照樣看得到。想把錯誤另存，用 `2> err.txt`。

### 1-3. 先預測：把你程式裡接 `getc` 回傳值的變數**暫時改成 `char`**，重新編譯，執行 `./mycat ff.bin | od -c; echo "exit=$?"`。輸出會有幾個 byte、是哪幾個？寫下預測後再執行，貼上結果與編譯有沒有警告。為什麼？做完改回 `int`。【筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉】

**第 1 次（2026-11-05）**
```
預測: 2個byte, A,B

改成char後沒有警告
AB%
應該要有警告,畢竟是int轉char有號
```

> **批改（2026-11-05）：不完整。** 預測（2 個 byte：`A`、`B`）對，結果也對；但題目問的「為什麼」沒有回答，關於警告的判斷也錯了。
>
> - **沒有解釋為什麼停在 `0xff`**：這是這題的重點，見下方核心關鍵 3。
> - **「應該要有警告」是錯的**：`-Wall -Wextra` 都不管 `int` 存進 `char` 這種縮小轉換，筆記第三節實測過「兩個都沒有警告：`-Wall` 抓不到這個錯」。要多加 `-Wconversion` 才抓得到。我用改成 `char` 的版本實測：
>
> ```text
> $ gcc -Wall -Wextra -Wconversion charbug.c -o cb2
> charbug.c:14:29: warning: conversion from ‘int’ to ‘char’ may change value [-Wconversion]
>    14 |                 while ((c = getc(fp)) != EOF)
> ```
>
>   `-Wconversion` 不在 `-Wall`／`-Wextra` 裡，是因為它在一般程式碼裡會噴出大量「其實沒問題」的警告。所以這個 bug 主要還是要靠「`getc` 的回傳值一律用 `int` 接」這個習慣防。
> - **沒有照題目的指令跑**：題目是 `./mycat ff.bin | od -c; echo "exit=$?"`，你貼的 `AB%` 是直接印到終端機的結果（`%` 是 zsh 提示「最後沒有換行」的記號，不是程式印的）。照題目跑是：
>
> ```text
> 0000000   A   B
> 0000002
> exit=0
> ```
>
>   `exit=0`：程式以為檔案讀完了，`ferror` 是假，不會報錯。這個 bug 很難發現，就是因為它**安靜地少輸出**。
>
> **參考答案**【[筆記第三節〈錯誤示範：用 `char` 接 `getchar()`〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤示範用-char-接-getchar)】
>
> 核心關鍵：
> 1. 輸出只有 2 個 byte：`A`、`B`（`od` 顯示 `0000002`），`exit=0`。
> 2. 沒有警告：`-Wall -Wextra` 抓不到這個錯。
> 3. 為什麼：`getc` 讀到 `0xff` 回傳 255，存進 x86-64 上**有號**的 `char` 只留 8 位元 `11111111`，讀成 −1；跟 `EOF`（−1）比較時相等，迴圈以為讀完了，提早結束。
>
> 詳細說明：`int` 接時，255 是 `0x000000ff`、`EOF` 是 `0xffffffff`，兩者分得開；存進 `char` 後兩者都是 `11111111`，再也分不出來。在 `char` 是無號的平台（例如 ARM 上的 Linux，或 `-funsigned-char`），反過來 `EOF` 存進去變 255，永遠不等於 `EOF`，變成無窮迴圈。

**自我練習**（不批改）

```
預測: 2個byte, A,B

gcc -Wall -Wextra -Wconversion  mycat.c -o mycat                                                            ok | took 2m 32s | base py | at 01:01:02
mycat.c: In function ‘call_one’:
mycat.c:17:21: warning: conversion from ‘int’ to ‘char’ may change value [-Wconversion]
   17 |         while ((c = fgetc(fp)) != EOF)
      |                     ^~~
./mycat ff.bin                                                                                                ok | base py | at 01:02:12
AB

編譯要加上-Wconversion纔會有警告, 

之所以只有兩個byte打印出來,是因爲第三個是0xff, 是-1,之所以是-1是因爲他的C類型被改成了char 0xff在char就是-1,也就是EOF 自然會終止
```

### 1-4. 先預測：`./mycat one.txt nofile.txt one.txt 2>&1 | cat` 印出的三行，順序會跟在終端機直接執行 `./mycat one.txt nofile.txt one.txt` 一樣嗎？寫下預測後兩個都執行，貼上結果。為什麼一樣（或不一樣）？【筆記第五節〈輸出順序為什麼會變〉】

**第 1 次（2026-11-05）**
```
第一個是nofile的錯誤
第二個是 one.txt
第三個是 one.txt

hello world
mycat: <nofile.txt>: <No such file or directory>
hello world

我的預測錯了,因爲現在stderr轉到stdout, 都是到緩存裏了,而且hello world\n 標準輸出是行緩存,hello world就先輩打出去了
```

> **批改（2026-11-05）：錯。** 你的**預測其實是對的**，接管線時錯誤訊息確實排在最前面；錯的是後面的實驗和解釋。
>
> - **只貼了一次的結果**：貼的 `hello world`／錯誤／`hello world` 是在終端機直接執行的那次。題目要兩個都貼，你可能把直接執行的結果當成管線的結果了，才會以為預測錯了。我用你的程式跑管線那一行：
>
> ```text
> $ ./mycat one.txt nofile.txt one.txt 2>&1 | cat
> mycat: <nofile.txt>: <No such file or directory>
> hello world
> hello world
> ```
>
> - **解釋錯了兩處**：
>   - 「`stderr` 轉到 `stdout`，都到緩存裡了」：`2>&1` 是 **shell 在 fd 層**做的事，讓 fd 2 指向 fd 1 指的那個管線；程式裡 `stderr` 這個 `FILE` 的緩衝方式沒有改變，還是**不緩衝**，`fprintf(stderr, …)` 一呼叫就寫出去。
>   - 「標準輸出是行緩存」：只有接**終端機**時才是行緩衝。這裡 `stdout` 接的是管線（`| cat`），是**全緩衝**：兩個 `hello world` 都留在緩衝區，等到 `return`（或緩衝區滿）才一次寫出去，所以排在錯誤訊息後面。
>
> **參考答案**【[筆記第五節〈輸出順序為什麼會變：`stdout` 有緩衝、`stderr` 沒有〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#輸出順序為什麼會變stdout-有緩衝stderr-沒有)】
>
> 核心關鍵：
> 1. 不一樣：直接執行是 `hello world`／錯誤／`hello world`；接管線時錯誤訊息跑到最前面，接著兩行 `hello world`。
> 2. 接管線時 `stdout` 是**全緩衝**，兩行 `hello world` 留在緩衝區，程式結束時才寫出去。
> 3. `stderr` **不緩衝**，錯誤訊息當場就寫出去；`2>&1` 只是讓兩者寫到同一個管線，不會改變誰有緩衝。
> 4. 直接執行時 `stdout` 接終端機，是**行緩衝**，每個 `\n` 就寫，所以順序跟程式執行的順序一樣。
>
> 詳細說明：兩種情況下，各自資料流的內容都一樣，變的只有交錯的順序。所以比對輸出時 `stdout`、`stderr` 要分開比（例如 `2>err.txt`），不要靠它們的相對順序。想讓順序固定，可以每次寫錯誤前 `fflush(stdout)`；GNU `cat` 根本不用 stdio 的緩衝，直接 `write`，所以順序永遠照程式執行的順序。

**自我練習**（不批改）

```
預測: 不會一樣

./mycat one.txt nofile.txt one.txt 2>&1 | cat                                                                 ok | base py | at 01:02:46
mycat: nofile.txt: No such file or directory
hello world
hello world


 ~/w/Proj/g/good-note/s/s1-08-wc-cat/hw1 | on main >25 !14 ?4  ./mycat one.txt nofile.txt one.txt                                                                                    1|0 ok | base py | at 01:06:53
hello world
mycat: nofile.txt: No such file or directory
hello world

第一個指令是把stderr 輸入 stdout 再用管線 輸入給 cat
stderr是立刻打印 而stdout 如果輸出是管線的話,是全緩存,所以stderr先, 等到mycat執行完畢纔會刷掉所有stdout的緩存,最後纔給到cat打印

第二個是直接皆終端機,皆終端機是stdout行緩存, 那只要有\n就會從緩存刷出去,所以正常檔案的順序印了
```

---

## 2. `mywc`：數行、字、byte

在 `hw2/` 寫 `mywc.c`，編譯：`gcc -Wall -Wextra mywc.c -o mywc`。

**規格**（跟筆記[第七節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#七wc-與-cat-的精確行為作業的規格)〈`wc` 數的三個數字〉〈多個檔案、標準輸入、錯誤〉一致；數字要跟 **`LC_ALL=C wc`** 完全相同）：

1. 每個檔案印一行：`printf("%7ld %7ld %7ld %s\n", 行數, 字數, byte 數, 檔名)`。
2. **行數**＝ `\n` 的個數；**字數**＝照筆記第七節〈第三種 byte：不是空白、也不可印〉的規則：被空白（`isspace`）隔開、裡面至少有一個可印字元（`isprint`）的一段算一個字，其他 byte 不算字也不切字；**byte 數**＝總共幾個 byte。
3. 沒有參數時讀 `stdin`，**不印檔名**（`printf("%7ld %7ld %7ld\n", ...)`）；參數是 `-` 時讀 `stdin`，檔名印 `-`。
4. 兩個以上的參數時，最後多印一行總計，檔名欄印 `total`；總計不含失敗的檔案。
5. 打不開或讀的時候出錯的檔案：印 `mywc: <檔名>: <錯誤說明>` 到 `stderr`，**不印**那個檔案的數字，繼續處理下一個；有任何失敗就回傳 1，否則 0。

建測試檔：

```sh
cd hw2
printf 'hello world\n' > one.txt
printf 'no newline at end' > nonl.txt
printf '  lots   of\t\tspace  \n\n\nend\n' > spaces.txt
: > empty.txt
printf 'a\r\nb c\t\n' > crlf.txt
printf '\xe4\xb8\xad\xe6\x96\x87 \xff\xfe\n' > high.bin
mkdir -p adir
```

### 2-1. 寫好 `mywc.c`，執行下面每一行，貼上**完整輸出**（含 `exit=`），再貼上把 `./mywc` 換成 `LC_ALL=C wc` 的輸出，逐行比對三個數字（欄寬不同是正常的）。有不一樣的，找出原因、修好再貼最後一次的結果。【筆記第七節〈`wc` 數的三個數字〉〈多個檔案、標準輸入、錯誤〉】

```sh
for f in one.txt nonl.txt spaces.txt empty.txt crlf.txt high.bin; do ./mywc "$f"; done
./mywc one.txt nonl.txt spaces.txt; echo "exit=$?"
./mywc one.txt nofile.txt nonl.txt; echo "exit=$?"
printf 'a b\nc\n' | ./mywc; echo "exit=$?"
printf 'a b\nc\n' | ./mywc - one.txt; echo "exit=$?"
./mywc adir one.txt; echo "exit=$?"
```

**第 1 次（2026-11-06）**
```
 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !1 ?1  for f in one.txt nonl.txt spaces.txt empty.txt crlf.txt high.bin; do ./mywc "$f"; done                          ok | base py | at 14:37:42
      1       2      12 one.txt
      0       4      17 nonl.txt
      4       4      27 spaces.txt
      0       0       0 empty.txt
      2       3       8 crlf.txt
      1       0      10 high.bin

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !1 ?1  for f in one.txt nonl.txt spaces.txt empty.txt crlf.txt high.bin; do LC_ALL=C wc "$f"; done                     ok | base py | at 14:37:49
 1  2 12 one.txt
 0  4 17 nonl.txt
 4  4 27 spaces.txt
0 0 0 empty.txt
2 3 8 crlf.txt
 1  0 10 high.bin

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !1 ?1  ./mywc one.txt nonl.txt spaces.txt; echo "exit=$?"                                                              ok | base py | at 14:37:52

      1       2      12 one.txt
      0       4      17 nonl.txt
      4       4      27 spaces.txt
      5      10      56 total
exit=0

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !1 ?1 LC_ALL=C wc one.txt nonl.txt spaces.txt; echo "exit=$?"                                                                  ok | base py | at 14:38:23
 1  2 12 one.txt
 0  4 17 nonl.txt
 4  4 27 spaces.txt
 5 10 56 total
exit=0

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !1 ?1  ./mywc one.txt nofile.txt nonl.txt; echo "exit=$?"                                                              ok | base py | at 14:38:30
      1       2      12 one.txt
mywc: nofile.txt: No such file or directory
      0       4      17 nonl.txt
      1       6      29 total
exit=1

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !1 ?1  LC_ALL=C wc one.txt nofile.txt nonl.txt; echo "exit=$?"                                                         ok | base py | at 14:38:57
 1  2 12 one.txt
wc: nofile.txt: No such file or directory
 0  4 17 nonl.txt
 1  6 29 total
exit=1

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  printf 'a b\nc\n' | ./mywc; echo "exit=$?"                                                                      ok | base py | at 14:52:50
      2       3       6
exit=0

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  printf 'a b\nc\n' | LC_ALL=C wc; echo "exit=$?"                                                                 ok | base py | at 14:52:53
      2       3       6
exit=0

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  printf 'a b\nc\n' | ./mywc - one.txt; echo "exit=$?"                                                            ok | base py | at 14:52:59
      2       3       6 -
      1       2      12 one.txt
      3       5      18 total
exit=0

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  printf 'a b\nc\n' | LC_ALL=C wc - one.txt; echo "exit=$?"                                                       ok | base py | at 14:53:35
      2       3       6 -
      1       2      12 one.txt
      3       5      18 total
exit=0

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  ./mywc adir one.txt; echo "exit=$?"                                                                            INT | base py | at 14:54:22
mywc: adir: Is a directory
      1       2      12 one.txt
      1       2      12 total
exit=1

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  LC_ALL=C wc adir one.txt; echo "exit=$?"                                                                        ok | base py | at 14:54:34
wc: adir: Is a directory
      0       0       0 adir
      1       2      12 one.txt
      1       2      12 total
exit=1
```

> **批改（2026-11-06）：大致對。** 我把你現在的 `mywc.c`（14:52 的版本）複製到 scratchpad 編譯（`gcc -Wall -Wextra`，沒有警告），照題目 6 行重跑，結果跟你貼的一樣。前三行是你 14:37 用舊執行檔跑的，用新版重跑數字一樣。
>
> - 對的地方：6 個檔案的三個數字、兩次 `total` 都跟 `LC_ALL=C wc` 相同（`high.bin` 的字數 0、`crlf.txt` 的 3 都對，`int c` 接 `fgetc` 也改對了）。`nofile.txt` 印錯誤、繼續、不計入總計、`exit=1`。`-` 印檔名 `-`。目錄印 `Is a directory`。上一則問的 `total_words` 垃圾值，第 53 行已經修好。
> - **漏了比對**：題目要你逐行比對、有不一樣的找出原因。6 組輸出裡唯一真的不一樣的是最後一組：`wc adir one.txt` 多印了一行 `0 0 0 adir`，你的 `mywc` 沒印。這個差別**是規格第 5 點要求的**（失敗的檔案不印數字），不是 bug。但作答框裡你一個字都沒寫，貼了兩邊的輸出卻沒指出它們不同、也沒說為什麼可以不同。
> - **沒參數時多印一個空白**（違反規格第 3 點）：你用 `""` 當「讀 stdin、不印檔名」的記號，再交給同一個 `"%7ld %7ld %7ld %s\n"`，所以 `%s` 前面那個空白還在。肉眼看不出來，接 `cat -A`（行尾印 `$`）就看得到：
>
> ```text
> $ printf 'a b\nc\n' | ./mywc | cat -A
>       2       3       6 $
> $ printf 'a b\nc\n' | LC_ALL=C wc | cat -A
>       2       3       6$
> ```
>
>   同一個記號還有第二個副作用：使用者真的打 `./mywc ""` 時，你的程式會去讀 `stdin`。`wc` 會報錯：
>
> ```text
> $ printf 'x\n' | ./mywc ""; echo "exit=$?"
>       1       1       2 
> exit=0
> $ printf 'x\n' | LC_ALL=C wc ""; echo "exit=$?"
> wc: invalid zero-length file name
> exit=1
> ```
>
>   規格第 5 點要求打不開的檔案要印錯誤，`fopen("")` 會失敗（`ENOENT`），所以應該印 `mywc: : No such file or directory`、回傳 1。
>
> **參考答案**【[筆記第七節〈`wc` 數的三個數字〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#七wc-與-cat-的精確行為作業的規格)〈多個檔案、標準輸入、錯誤〉】
>
> 核心關鍵：
> 1. 6 個檔案各自的行數、字數、byte 數，以及兩次 `total`，都跟 `LC_ALL=C wc` 相同。
> 2. 錯誤處理：壞檔案的訊息寫到 `stderr`、繼續處理下一個、不計入 `total`、有失敗就 `exit=1`（`nofile.txt` 與 `adir` 兩組）。
> 3. 標準輸入：沒參數時輸出**格式**跟 `wc` 完全一樣（三個數字，沒有檔名，也沒有多出來的空白）；參數 `-` 時印檔名 `-`。
> 4. 比對結果寫出來：唯一的差別是 `adir` 那組，`wc` 多印 `0 0 0 adir`，`mywc` 不印；原因是規格第 5 點規定失敗的檔案不印數字，所以這個差別是刻意的。
>
> 詳細說明：欄寬不同（`wc` 的欄寬依最大的數字調整，`mywc` 固定 `%7ld`）是題目說的正常差別，不必列。「完全一樣」要連看不見的字元都一樣，懷疑有空白、`\r` 時用 `cat -A` 或 `od -c` 看。錯誤訊息排在最前面（我在 scratchpad 跑時就是這樣），是因為輸出接管線時 `stdout` 全緩衝、`stderr` 不緩衝，見 1-4。
>
> **品味（good taste）**：你的程式能跑、數字也對，但特殊情況比需要的多了兩個，資料的放法也讓函式做了太多事。
>
> 1. **用 `""` 當記號，是把兩種意思塞進同一個變數**（第 8、57 行）。`filename` 本來是「要開的檔名、也是要印的名字」，你讓 `""` 多了第三個意思「讀 stdin、但不要印名字」。多出的意思沒有在每個用到 `filename` 的地方處理，所以 `printf` 多印空白、`./mywc ""` 被誤當 stdin，兩個 bug 都是從這裡來的。C 裡「沒有名字」的慣用表示法是 `NULL`：它不可能是使用者打的參數，印的時候判斷一次就好。
> 2. **`argc == 2` 是不必要的特殊情況**（第 60～63 行）。它跟迴圈跑一圈做的事一模一樣，唯一的差別是「不印 `total`」。真正的規則是「超過一個檔案才印總計」，直接寫成迴圈後面的 `if (argc > 2)`，就不用多一條路。這跟 1-1 品味第 1 點是同一個問題（`mycat` 的「沒有參數」另外抄了一份迴圈）。
> 3. **讀到一半出錯時，部分的數字還是會算進 `total`**（違反規格第 4 點，但題目的測試測不到）。`wc_count` 透過指標直接改呼叫者的 `lines`／`words`／`bytes`，`ferror` 時雖然不印，`main` 照樣加進總計。`adir` 剛好一個 byte 都沒讀到，所以看不出來；讀到第 100 個 byte 才出 I/O 錯誤的檔案就會把 100 加進去。改成先數進函式自己的區域變數，**成功了才**加進總計，就不會漏。
> 4. **三個一組的數字沒有自己的型別**。`lines`／`words`／`bytes`、`total_*`、`wc_count` 的三個指標，其實都是「一組計數」，用 `struct counts` 裝起來：`= { 0 }` 一次全部清 0（上一則講的初始化 bug 就不可能發生），加總和印出也都只寫一次。
> 5. **小地方**：第 52、53 行改對了，但 kernel coding style 是一行只宣告一個變數（`coding-style.rst` 第 8 節）；第 8 行三元運算子裡塞兩個 `strcmp`，太長；`fprintf(stdout, …)` 就是 `printf(…)`。縮排與大括號的位置同 1-1 品味第 6 點。
>
> 改寫後（`gcc -Wall -Wextra -O2` 沒有警告；題目的 6 行測試數字都跟 `LC_ALL=C wc` 一樣，沒參數時行尾沒有空白，`./mywc ""` 印 `mywc: : No such file or directory`、`exit=1`）：
>
> ```c
> #include <stdio.h>
> #include <errno.h>
> #include <string.h>
> #include <ctype.h>
>
> struct counts {
> 	long lines;
> 	long words;
> 	long bytes;
> };
>
> static void count(FILE *fp, struct counts *c)
> {
> 	int ch;
> 	int in_word = 0;
>
> 	while ((ch = getc(fp)) != EOF) {
> 		c->bytes++;
> 		if (ch == '\n')
> 			c->lines++;
> 		if (isspace(ch) || !isprint(ch)) {
> 			in_word = 0;
> 		} else if (!in_word) {
> 			in_word = 1;
> 			c->words++;
> 		}
> 	}
> }
>
> static void print_counts(const struct counts *c, const char *name)
> {
> 	if (name)
> 		printf("%7ld %7ld %7ld %s\n", c->lines, c->words, c->bytes, name);
> 	else
> 		printf("%7ld %7ld %7ld\n", c->lines, c->words, c->bytes);
> }
>
> /* name == NULL：沒有參數，讀 stdin、不印檔名 */
> static int wc_file(const char *name, struct counts *total)
> {
> 	struct counts c = { 0 };
> 	FILE *fp = stdin;
> 	int err = 0;
>
> 	if (name && strcmp(name, "-") != 0) {
> 		fp = fopen(name, "r");
> 		if (!fp) {
> 			err = errno;
> 			goto out;
> 		}
> 	}
>
> 	count(fp, &c);
> 	if (ferror(fp)) {
> 		err = errno;
> 	} else {
> 		print_counts(&c, name);
> 		total->lines += c.lines;
> 		total->words += c.words;
> 		total->bytes += c.bytes;
> 	}
> 	if (fp != stdin)
> 		fclose(fp);
> out:
> 	if (err) {
> 		fprintf(stderr, "mywc: %s: %s\n", name ? name : "standard input",
> 			strerror(err));
> 		return 1;
> 	}
> 	return 0;
> }
>
> int main(int argc, char *argv[])
> {
> 	struct counts total = { 0 };
> 	int ret = 0;
>
> 	if (argc == 1)
> 		return wc_file(NULL, &total);
>
> 	for (int i = 1; i < argc; i++)
> 		ret |= wc_file(argv[i], &total);
> 	if (argc > 2)
> 		print_counts(&total, "total");
> 	return ret;
> }
> ```
>
> （2026-11-06 更正：這份改寫原本在錯誤訊息直接印 `name`，沒參數又讀 stdin 失敗時（`./mywc < adir`）會把 `NULL` 傳給 `%s`，印出 `mywc: (null): …`——跟批改裡指出你的問題一樣，已改成 `name ? name : "standard input"`。）
>
> 重點看三處：`NULL` 取代 `""`，所以「不印名字」只在 `print_counts` 判斷一次；`total` 只在成功時才加；`argc == 2` 不見了，換成 `if (argc > 2)`。`goto out` 是 kernel 處理錯誤的慣用寫法：開檔失敗直接跳到最後統一印錯誤，不用再多包一層 `else`。
>
> **自我練習要做的**：不用整份改成上面的寫法。只要在自我練習框寫出核心關鍵 4 的比對結論（哪裡不同、為什麼可以不同），再把沒參數時的多餘空白修掉（貼 `printf 'a b\nc\n' | ./mywc | cat -A` 的結果），就算過關。

**自我練習**（不批改）

```
~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  ./mywc adir one.txt; echo "exit=$?"                                                                            INT | base py | at 14:54:22
mywc: adir: Is a directory
      1       2      12 one.txt
      1       2      12 total
exit=1

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !3 ?1  LC_ALL=C wc adir one.txt; echo "exit=$?"                                                                        ok | base py | at 14:54:34
wc: adir: Is a directory
      0       0       0 adir
      1       2      12 one.txt
      1       2      12 total
exit=1

這個比對不同,題目的規格已經明說打不開或讀錯的檔案,只印錯誤,不印數字



 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !5 ?1  printf 'a b\nc\n' | ./mywc | cat -A                                                                             ok | base py | at 15:24:47
      2       3       6$

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >1 !5 ?1  printf 'a b\nc\n' | LC_ALL wc | cat -A                                                                          ok | base py | at 15:24:59
zsh: command not found: LC_ALL

 ~/w/Proj/g/good-note/s/s1-08-wc-cat/hw2 | on main >1 !5 ?1  printf 'a b\nc\n' | LC_ALL=C wc | cat -A                                                                            0|127|0 ok | base py | at 15:25:26
      2       3       6$
```

### 2-2. `nonl.txt` 明明有一行字，`mywc` 和 `wc` 的行數都是 0；`spaces.txt` 只有兩行有字，行數卻是 4。這兩個數字為什麼是對的？如果你想讓 `nonl.txt` 算成 1 行，要多判斷什麼情況（用文字說明就好，不用改程式）？【筆記第七節〈`wc` 數的三個數字〉；最後一問是新觀念，先猜】

**第 1 次（2026-11-06）**
```
1. 因爲行數是數\n的數目,nonl.txt沒有\n所以是0, spaces.txt 有4個\n 所以是4

2. 只要讀到第一個byte 行數就+1, 其他還是一個\n +1
```

> **批改**（2026-11-06）：**對**。前兩問（為什麼 0、為什麼 4）答到了：行數就是 `\n` 的個數，跟「那一行有沒有字」無關。最後一問是【新觀念，先猜】，猜錯不算錯，但你的規則**會多算**，下面補教。
>
> **補教：「讀到第一個 byte 就 +1，其他照樣數 `\n`」為什麼不對**——最後一行**有**換行時會多算 1 行。用三種規則對同一批檔案實際數一次（`lines.c`，完整原始碼與說明寫進筆記[第十節第 4 章〈數行的規則：最後一行沒有換行時要多判斷什麼〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#4-數行的規則最後一行沒有換行時要多判斷什麼)，檔案：[`examples/lines/lines.c`](./examples/lines/lines.c)）：
>
> ```text
> one.txt     wc=1  guess=2  starts=1
> nonl.txt    wc=0  guess=1  starts=1
> spaces.txt  wc=4  guess=5  starts=4
> empty.txt   wc=0  guess=0  starts=0
> ab.txt      wc=1  guess=2  starts=2
> ```
>
> - `guess` 是你的規則：`nonl.txt` 對了（1），但 `one.txt`（`hello world\n`）變成 2、`spaces.txt` 變成 5——第一行被「第一個 byte」算一次，它結尾的 `\n` 又算一次。
> - 問題出在你在**行的開頭**加 1，又在**行的結尾**加 1，兩個記號混用。只能選一種：要嘛數結尾（`\n`，`wc` 的做法），要嘛數開頭（`starts`）。
>
> **參考答案**
>
> 核心關鍵：
> 1. `wc` 的行數就是 `\n` 的個數，不看那一行有沒有字。
> 2. `nonl.txt` 一個 `\n` 都沒有 → 0；`spaces.txt` 有 4 個 `\n`（`space  ` 那行的結尾、兩個空行、`end` 那行的結尾）→ 4，空行也有自己的 `\n`，所以也算。
> 3. （新觀念）想把沒換行的最後一行也算進去：**檔案不是空的，而且最後一個 byte 不是 `\n`**，才額外加 1。
>
> 詳細說明：
> - 第 3 點的兩個條件缺一不可：不檢查「不是空的」，`empty.txt` 會變 1 行；不檢查「最後一個 byte」，有換行的檔案會多 1（就是你的規則的錯）。寫法是迴圈裡記住上一個 byte（`prev`），讀完後 `if (prev != '\n' && 讀過任何 byte) lines++`。
> - 等價的另一種想法是數**行的開頭**：一個 byte 前面是 `\n`（或它是檔案第一個 byte），它就開始新的一行——`ab.txt`（`a\nb`）數到 2。`grep -c ''` 與 `awk 'END{print NR}'` 就是這樣算的，`nonl.txt` 都得 1。
> - 為什麼 `wc` 不這樣算：POSIX 把「行」定義成**以 `\n` 結尾**的一串字元，沒有 `\n` 的結尾是「不完整的行」（incomplete line），所以 `wc -l` 只數 `\n`。這也是 `git diff` 會印 `\ No newline at end of file`、編輯器預設在檔尾補換行的原因。
> - 出處：筆記[第七節〈`wc` 數的三個數字〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#wc-數的三個數字)；第 3 點見[第十節第 4 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#4-數行的規則最後一行沒有換行時要多判斷什麼)。

### 2-3. 說明你的程式怎麼數字數：用 `printf ' a  bc\t\nd\n'` 這 10 個 byte，逐個 byte 寫出你的程式裡跟數字有關的變數怎麼變（例如「現在在不在一個字裡面」的變數、字數），最後字數為什麼是 3。再用 `printf 'a\x01b \x02\n'` 這 6 個 byte 同樣逐個走一遍，字數為什麼是 1？`high.bin` 裡有 `0xff`、`0xfe` 和中文的 byte，你傳給 `isspace`／`isprint` 的值是什麼型別、範圍是多少？為什麼不能直接傳 `char`？【筆記第七節〈`wc` 數的三個數字〉〈第三種 byte〉、第三節】

**第 1 次（2026-11-06）**
```
a一個, 然後空白 然後bc 一個 然後\t\n 然後d一個, \n 共3個字

a一個然後\x01 不算space 不算print, 直接b  空格 然後\x02 一樣不算, 然後\n, 所以字數是1

是int類型, 0~255, 因爲signed char的範圍是-128 ~ 127
```

> **批改**（2026-11-06）：**不完整**。三部分分開看：
>
> 1. **第一組（字數 3）：結論對，但沒有照題目「逐個 byte 寫出變數怎麼變」**。你只寫了「`a` 一個、`bc` 一個、`d` 一個」，沒寫你程式裡的 `in_word`、`word_count` 在每個 byte 怎麼變，看不出你知道「為什麼 `b` 會加 1、`c` 不會」。
> 2. **第二組（字數 1）：錯，你走的不是你的程式**。你寫「`\x01` 不算 space 不算 print，直接 `b`」，這是 `wc` 的規則（筆記〈第三種 byte〉：不算字、**也不切字**）；但你的 `mywc.c` 第 27 行是 `if (isspace(c) || !isprint(c)) in_word = 0;`——`\x01` 不可印，所以 `in_word` 被設成 0，`b` 又開始一個新字。實際跑：
>
>    ```text
>    $ printf 'a\x01b \x02\n' | ./mywc
>          1       2       6
>    $ printf 'a\x01b \x02\n' | LC_ALL=C wc
>          1       1       6
>    $ printf 'a\xffb\n' | ./mywc
>          1       2       4
>    $ printf 'a\xffb\n' | LC_ALL=C wc
>          1       1       4
>    ```
>
>    你的程式違反規格第 2 點「其他 byte **不算字也不切字**」。2-1 的六個測試檔剛好沒有「可印字元中間夾一個不可印 byte」的情況（`high.bin` 的不可印 byte 都在空白兩邊），所以當時沒抓到——這正是這題要你逐個 byte 走一遍的用意：照**程式**走，不是照**規則**走。
> 3. **型別與範圍：對；為什麼不能傳 `char`：不完整**。只寫了「`signed char` 是 −128～127」，沒寫出後果：0x80 以上的 byte（中文、`0xff`、`0xfe`）存進 `char` 會變成**負數**，而 `isspace`／`isprint` 的參數**只能是 0～255 或 `EOF`，傳其他負數是未定義行為**；`0xff` 更會變成 −1，跟 `EOF` 分不出來。
>
> **品味（good taste）**：問題出在把三類 byte 硬塞進兩個分支——「空白」和「不可印」被併成同一個 `if`，但兩者該做的事不同（一個切字、一個什麼都不做）。照筆記的「每類 byte 做一件事」寫，三類各自的行為就直接寫在程式碼上，不用另外解釋：
>
> ```c
> 		if (isspace(c)) {
> 			in_word = 0;		/* 空白：切字 */
> 		} else if (isprint(c) && !in_word) {
> 			in_word = 1;		/* 可印：開始一個新字 */
> 			word_count++;
> 		}
> 		/* 其他 byte：什麼都不改 */
> ```
>
> 只改這一處，實測跟 `LC_ALL=C wc` 全部一樣（`a\x01b \x02\n` → 1、`a\xffb\n` → 1、`a\x01 b\n` → 2、`\x01\x02 a\n` → 1；2-1 的六個檔案數字不變）。
>
> **自我練習要做的**（2026-11-06 跟使用者議定：第一組結論已對，不必再填逐 byte 表格）：
> 1. 修好 `hw2/mywc.c` 第 27 行，貼 `printf 'a\x01b \x02\n' | ./mywc` 的結果（字數要是 1）。
> 2. 一兩句話說明修改前為什麼是 2、修改後為什麼是 1（只講 `\x01`、`\x02` 對 `in_word` 做了什麼）。
> 3. 補上傳 `char` 的後果：≥ 0x80 變負數，`isspace`／`isprint` 只收 0～255 或 `EOF`，負數是未定義行為。
>
> **參考答案**【筆記[第七節〈`wc` 數的三個數字〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#wc-數的三個數字)〈第三種 byte：不是空白、也不可印〉、[第三節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#三讀到-eofgetc-為什麼回傳-int)】
>
> 核心關鍵：
> 1. 第一組逐 byte：空白類（空格、`\t`、`\n`）把 `in_word` 設 0；可印字元在 `in_word == 0` 時字數 +1、`in_word` 設 1，在字裡面時不變。`a`、`b`、`d` 各開始一個字 → 3。
> 2. 第二組逐 byte：`a` 開始字（1）；`\x01` 是「其他」類，**不改 `in_word`**，所以 `b` 還在同一個字裡；空格切字；`\x02` 不可印，**不開始新字**；`\n` 切字 → 1。（程式必須真的這樣寫，你的程式在 `\x01` 切字，會得到 2。）
> 3. 傳的是 `getc` 回傳的 `int`，範圍 0～255（`EOF` 時迴圈已經結束，不會傳進去）。
> 4. `char` 在 x86-64 是有號的，0x80 以上的 byte 會變負數；`isspace`／`isprint` 只接受 0～255 或 `EOF`，傳負數是未定義行為（`0xff` 還會變成 −1＝`EOF`）。要傳 `char` 得先轉 `(unsigned char)`。
>
> 詳細說明：
> - 第一組 10 個 byte 走一遍（初值 `in_word = 0`、`word_count = 0`）：
>
>   | byte | 類別 | `in_word` | `word_count` |
>   |---|---|---|---|
>   | 空格 | 空白 | 0 | 0 |
>   | `a` | 可印 | 1 | **1** |
>   | 空格 | 空白 | 0 | 1 |
>   | 空格 | 空白 | 0 | 1 |
>   | `b` | 可印 | 1 | **2** |
>   | `c` | 可印 | 1（已在字裡，不加） | 2 |
>   | `\t` | 空白 | 0 | 2 |
>   | `\n` | 空白 | 0 | 2 |
>   | `d` | 可印 | 1 | **3** |
>   | `\n` | 空白 | 0 | 3 |
>
> - 第二組 6 個 byte（照修正後的程式）：
>
>   | byte | 類別 | `in_word` | `word_count` |
>   |---|---|---|---|
>   | `a` | 可印 | 1 | **1** |
>   | `\x01` | 其他 | 1（不變） | 1 |
>   | `b` | 可印 | 1（還在同一個字） | 1 |
>   | 空格 | 空白 | 0 | 1 |
>   | `\x02` | 其他 | 0（不變，不開始字） | 1 |
>   | `\n` | 空白 | 0 | 1 |
>
> - 「`in_word` 只在可印字元時設 1」也解釋了為什麼 `high.bin` 是 0 個字：8 個 ≥ 0x80 的 byte 全是「其他」類，`in_word` 從頭到尾沒變成 1。
> - 第 4 點的「為什麼」跟第三節用 `char` 接 `getchar()` 是同一件事：同一個 byte 0xff，當 `unsigned char` 看是 255，當有號 `char` 看是 −1。第三節是「跟 `EOF` 撞在一起、提早停」，這裡是「超出 `<ctype.h>` 允許的範圍」。

**自我練習**（不批改）

```
1.修好了
2. 因爲不可印我把它當成空白, 所以\x01又重新開始計數, 修改後只有遇到空白才變不是字, 而且必須可以印而且重新in_word=1
3. 是int類型, 0~255 , 因爲signed char的範圍是-128 ~ 127, 負數的話,isprint, isspace是未定義行爲
```

### 2-4. 先預測：`printf 'a\xc2\xa0b\n'` 這 5 個 byte 分別給 `./mywc`、`wc`、`LC_ALL=C wc`，字數各是多少？寫下預測後執行，貼上三個結果。你的 `mywc` 跟哪一個一樣？為什麼？【筆記第七節〈語系（locale）的例外〉】

**第 1 次（2026-11-06）**
```
mywc: 2
wc: 2
LC_ALL=C wc = 2


 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >2 !13 ?3  printf 'a\xc2\xa0b\n' | ./mywc                                                                                 ok | base py | at 22:17:49
      1       1       5

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >2 !13 ?3  printf 'a\xc2\xa0b\n' | wc                                                                                     ok | base py | at 22:19:24
      1       2       5

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw2 | on main >2 !13 ?3  printf 'a\xc2\xa0b\n' | LC_ALL=C wc                                                                            ok | base py | at 22:19:30
      1       1       5

mywc與 LC_ALL=C wc一樣,因爲mywc默認就是C locale, 因爲他沒設定setlocale 那就是C
```

> **批改**（2026-11-06）：**對**。三個結果貼對了（`mywc` 1、`wc` 2、`LC_ALL=C wc` 1），也答出 `mywc` 跟 `LC_ALL=C wc` 一樣、原因是程式沒呼叫 `setlocale`，所以是 C 語系。
>
> 預測三個都是 2 錯了，預測不計分，但值得回頭看錯在哪：C 語系下 `c2`、`a0` 都是 ≥ 0x80 的「其他」類 byte，**不切字**——這跟你剛在 2-3 修好的那一行是同一件事（`a\x01b` 是 1 個字）。所以只要知道 C 語系是逐 byte 判斷，就能推出 `mywc` 和 `LC_ALL=C wc` 是 1；會變 2 的只有「把 `c2 a0` 合成一個字元」的 UTF-8 語系。
>
> **參考答案**【筆記[第七節〈`wc` 數的三個數字〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#wc-數的三個數字)〈語系（locale）的例外〉】
>
> 核心關鍵：
> 1. 結果：`./mywc` 1、`wc` 2（本機 `LANG=en_US.UTF-8`）、`LC_ALL=C wc` 1。
> 2. `mywc` 跟 `LC_ALL=C wc` 一樣。
> 3. 因為 C 程式沒呼叫 `setlocale` 時固定是 C 語系，`isspace` 逐 byte 判斷，`c2`、`a0` 都不是空白。
>
> 詳細說明：
> - `wc` 一開始會呼叫 `setlocale(LC_ALL, "")`，照環境變數（`LANG`／`LC_ALL`）切到 UTF-8 語系，把 `c2 a0` 合成 U+00A0「不換行空格」，算空白 → 切成 `a`、`b` 兩個字。
> - `LC_ALL=C` 蓋過 `LANG`，`wc` 回到 C 語系逐 byte 判斷：`c2`、`a0` 是「其他」類，不算字也不切字 → `a…b` 一個字。
> - `mywc` 根本沒讀環境變數，不管 `LANG` 設什麼都是 C 語系，所以規格要求跟 `LC_ALL=C wc` 比。

---

## 3. 替 `mywc` 加上 `-l`、`-w`、`-c`

把 `hw2/mywc.c` 複製到 `hw3/mywc.c` 再改，編譯：`gcc -Wall -Wextra mywc.c -o mywc`。

**規格**（加在第 2 題的規格上；跟筆記[第七節](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#七wc-與-cat-的精確行為作業的規格)〈`wc` 的全部選項〉一致）：

1. 選項可以寫在任何位置（跟 GNU `wc` 預設一樣）：從 `argv[1]` 開始，開頭是 `-`、而且不只一個字元的參數是選項，其他的（包括單獨的 `-`）都是檔名。`./mywc one.txt -l` 的 `-l` 也是選項。
   （2026-11-07 更正：原本寫「遇到第一個不是選項的參數就開始是檔名」，那是 POSIX 的行為，GNU `wc` 要設 `POSIXLY_CORRECT=1` 才會這樣，跟本題「和 `wc` 比對」矛盾，使用者指出後改成 GNU 的行為。）
2. 認得 `-l`、`-w`、`-c`，可以分開寫（`-l -w`）也可以合起來（`-lw`、`-wcl`）。
3. 有給選項時只印選了的欄，**順序固定是行、字、byte**，跟選項寫的順序無關；沒給任何選項時三欄都印。每欄都用 `%7ld`，欄與欄之間一個空格，最後是檔名（讀 `stdin` 沒有檔名時不印）。
4. 不認得的選項（例如 `-x`）：印 `mywc: invalid option -- 'x'` 到 `stderr`，**什麼檔案都不處理**，回傳 1（跟 GNU `wc` 一樣）。

### 3-1. 寫好之後執行下面每一行，貼上完整輸出，並跟 `LC_ALL=C wc` 的同一行比對數字與欄的順序。【筆記第七節〈`wc` 的全部選項〉；選項怎麼從 `argv` 拆出來是你自己的設計，用到第二節的 `argv[i][j]`】

```sh
cp ../hw2/*.txt .
./mywc -l one.txt spaces.txt; echo "exit=$?"
./mywc -w -l one.txt; echo "exit=$?"
./mywc -cl one.txt; echo "exit=$?"
./mywc -wcl spaces.txt; echo "exit=$?"
printf 'a b\nc\n' | ./mywc -c; echo "exit=$?"
printf 'a b\nc\n' | ./mywc -w -; echo "exit=$?"
./mywc -x one.txt; echo "exit=$?"
./mywc -l nofile.txt one.txt; echo "exit=$?"
```

**第 1 次（2026-11-07）**
```
程式碼在hw3/mywc.c
```

> **批改（2026-11-07）：不完整。** 驗證由 Claude 執行（使用者 11-07 指定：寫程式的題目，題目列出驗證方法，實際驗證由 Claude 跑）：把 `hw3/mywc.c`（13:35 的版本）複製到 scratchpad，`gcc -Wall -Wextra mywc.c -o mywc` 編譯**沒有警告**，照題目逐行執行，再跟 `LC_ALL=C wc` 同一行比對。實際輸出：
>
> ```text
> $ ./mywc -l one.txt spaces.txt; echo "exit=$?"
>       1  one.txt
>       4  spaces.txt
>       5  total
> exit=0
> $ ./mywc -w -l one.txt; echo "exit=$?"
>       1       2  one.txt
>       1       2  total
> exit=0
> $ ./mywc -cl one.txt; echo "exit=$?"
>       1      12 one.txt
>       1      12 total
> exit=0
> $ ./mywc -wcl spaces.txt; echo "exit=$?"
>       4       4      27 spaces.txt
>       4       4      27 total
> exit=0
> $ printf 'a b\nc\n' | ./mywc -c; echo "exit=$?"
> exit=0
> $ printf 'a b\nc\n' | ./mywc -w -; echo "exit=$?"
>       3  -
>       3  total
> exit=0
> $ ./mywc -x one.txt; echo "exit=$?"
>       1       2      12 one.txt
>       1       2      12 total
> exit=0
> $ ./mywc -l nofile.txt one.txt; echo "exit=$?"
> mywc: nofile.txt: No such file or directory
>       1  one.txt
>       1  total
> exit=1
> ```
>
> `LC_ALL=C wc` 同樣 8 行的結果（欄寬不同是正常的，規格要求 `%7ld`）：第 2～4 行**沒有** `total`；第 5 行印 `6`；第 6 行印 `3 -`、沒有 `total`；第 7 行印 `wc: invalid option -- 'x'`、`exit=1`、不處理 `one.txt`。
>
> 對的部分：選了的欄**數字都對**，順序固定是行、字、byte（`-wcl`、`-cl` 都對）；`-l` 開頭的錯誤處理、`total` 的加總、`exit=1` 都對；`-` 當成 `stdin` 對。不對的四處：
>
> 1. **只選一部分欄時，檔名前多一個空白**（第 1、2、6 行是 `      1  one.txt`）：`print_wc` 在印「下一欄」之前就先印了空白，那一欄沒被選也照印。`-cl` 剛好對，是因為空白被 `w` 那欄吃掉、`c` 那欄前面又沒補。
> 2. **只有一個檔案也印 `total`**（第 2、3、4、6 行）：條件寫 `argc > 2`，但選項也算在 `argc` 裡；要算的是**檔名**有幾個。
> 3. **只有選項、沒有檔名時沒讀 `stdin`**（第 5 行什麼都沒印）：`argc == 1` 才讀 `stdin`，`./mywc -c` 的 `argc` 是 2，迴圈又把 `-c` 跳過，結果一個檔案都沒處理。
> 4. **不認得的選項沒有處理**（第 7 行）：`check_option` 只挑 `l`／`w`／`c`，其他字母安靜略過，違反規格第 4 點。另外規格第 1 點「遇到第一個檔名之後就都是檔名」也沒做到：`check_option` 和 `main` 都掃**全部**參數，`./mywc one.txt -l` 會把 `-l` 當選項。（2026-11-07 更正：這句收回。規格第 1 點原本的寫法跟 GNU `wc` 不一致，已改成「選項可以寫在任何位置」，作答的行為是對的；這句本來就不在核心關鍵裡，判定不受影響。）
>
> **參考答案**【[筆記第七節〈`wc` 的全部選項〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#七wc-與-cat-的精確行為作業的規格)；選項的拆法是自己的設計】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 選了的欄照**行、字、byte** 的固定順序印，數字跟 `LC_ALL=C wc` 一樣；欄與欄之間剛好一個空白，最後一欄後面接一個空白和檔名。
> 2. 只有選項、沒有檔名時讀 `stdin`（第 5 行印 `6`）。
> 3. **檔名**超過一個才印 `total`（第 2、3、4、6 行都只有一行）。
> 4. 不認得的選項：印 `mywc: invalid option -- 'x'` 到 `stderr`、**什麼檔案都不處理**、回傳 1。
>
> **詳細說明**：四處其實是同一個根因——**選項和檔名沒有分開**。先把選項從頭解析完、記下「第一個檔名在哪」（`first`），後面三件事就都變成一行：沒有檔名 ＝ `first == argc`、檔名個數 ＝ `argc - first`、不認得的選項在解析時當場回傳錯誤。
>
> **品味（good taste）**：
>
> - **特殊情況太多**：`print_wc` 裡的 `all_print` 是「沒選任何選項」的特殊情況，`main` 的 `argc == 1` 是「沒有檔名」的特殊情況，`argc > 2` 又用錯了量。把「沒給選項 ＝ 三欄全選」在**解析完選項時**設好，`print_wc` 就只剩一種情況；分隔符用「第一欄前面印空字串、之後印空白」的寫法，不必追蹤 `print_empty`：
>
>   ```c
>   static void print_wc(const char *name, const long n[3], const int show[3])
>   {
>   	const char *sep = "";
>
>   	for (int i = 0; i < 3; i++) {
>   		if (!show[i])
>   			continue;
>   		printf("%s%7ld", sep, n[i]);
>   		sep = " ";
>   	}
>   	if (name)
>   		printf(" %s", name);
>   	putchar('\n');
>   }
>   ```
>
> - **資料結構優先**：選項只出現在開頭，解析函式就只掃開頭，順便回傳第一個檔名的位置；用 `strchr("lwc", c)` 查字母，字母在字串裡的位置就是 `show[]` 的索引，不用三個 `if`：
>
>   ```c
>   /* 解析開頭的選項，回傳第一個檔名的位置；有不認得的選項就回傳 -1 */
>   static int parse_options(int argc, char *argv[], int show[3])
>   {
>   	static const char opts[] = "lwc";
>   	int i;
>
>   	for (i = 1; i < argc && argv[i][0] == '-' && argv[i][1] != '\0'; i++) {
>   		for (const char *p = argv[i] + 1; *p; p++) {
>   			const char *pos = strchr(opts, *p);
>
>   			if (!pos) {
>   				fprintf(stderr, "mywc: invalid option -- '%c'\n", *p);
>   				return -1;
>   			}
>   			show[pos - opts] = 1;
>   		}
>   	}
>   	if (!show[0] && !show[1] && !show[2])
>   		show[0] = show[1] = show[2] = 1;
>   	return i;
>   }
>   ```
>
>   `main` 就變成：`first < 0` 回傳 1；`first == argc` 讀 `stdin`；從 `first` 跑到 `argc - 1`；`argc - first > 1` 才印 `total`。
> - **用不到的東西刪掉**：`struct string_array` 宣告了沒用到。
> - **命名**：`lwc`、`lwb` 要回頭看才知道是什麼，叫 `show`（要不要印）和 `n`／`count`（數到多少）比較清楚。
>
> 上面兩個函式套進你的檔案（`wc_count` 不用動，只把參數 `lwc` 改名）實測過：8 行輸出全部符合規格，`./mywc one.txt -l` 也照規格把 `-l` 當成檔名（`mywc: -l: No such file or directory`）。（2026-11-07 更正：規格第 1 點已改成跟 GNU `wc` 一樣，選項可以寫在任何位置，所以上面「只解析開頭」的 `parse_options` 不再符合規格；照新規格的寫法見下方〈完整參考程式〉。）
>
> **完整參考程式（2026-11-07 補，使用者要求：Claude 從頭照 good taste 寫一份，不參考作答）**
>
> 設計的出發點是**每條規則只寫在一個地方**：
> - 「這個參數是不是選項」→ `is_option()`；
> - 「哪個字母對應哪一欄」→ 字串 `opt_letters` 跟 `enum` 用同一個順序；
> - 「沒給選項 ＝ 三欄全選」→ 只在 `parse_options()` 結尾設一次；
> - 「欄與欄之間的空白」→ `sep`；「檔名前的空白」→ 跟檔名一起印。
>
> 函式各做一件事：`count()` 只數、不開檔也不印；`wc_one()` 負責一個輸入的開檔、錯誤、印出與加總；`main()` 讀起來就是規格本身。
> 錯誤統一 `goto fail`。`errno` 在 `fclose` 之前先存起來，因為 `fclose` 可能改掉它。
>
> ```c
> #include <ctype.h>
> #include <errno.h>
> #include <stdio.h>
> #include <string.h>
>
> /* 三個計數的位置；順序就是輸出的順序，也是 opt_letters 的順序 */
> enum { LINES, WORDS, BYTES, NCOUNTS };
>
> static const char opt_letters[] = "lwc";
>
> /* "-" 單獨一個是檔名（代表 stdin），"-" 開頭而且還有字才是選項 */
> static int is_option(const char *arg)
> {
> 	return arg[0] == '-' && arg[1] != '\0';
> }
>
> /*
>  * 解析選項，把要印的欄記在 show[]，回傳檔名個數。
>  * 遇到不認得的選項就印錯誤、回傳 -1。沒選任何欄時三欄都印。
>  */
> static int parse_options(int argc, char *argv[], int show[NCOUNTS])
> {
> 	int nfiles = 0;
>
> 	for (int i = 1; i < argc; i++) {
> 		if (!is_option(argv[i])) {
> 			nfiles++;
> 			continue;
> 		}
> 		for (const char *p = argv[i] + 1; *p; p++) {
> 			const char *pos = strchr(opt_letters, *p);
>
> 			if (!pos) {
> 				fprintf(stderr, "mywc: invalid option -- '%c'\n", *p);
> 				return -1;
> 			}
> 			show[pos - opt_letters] = 1;
> 		}
> 	}
>
> 	if (!show[LINES] && !show[WORDS] && !show[BYTES])
> 		show[LINES] = show[WORDS] = show[BYTES] = 1;
> 	return nfiles;
> }
>
> /* 數 fp 的行、字、byte，加進 n[]；讀取出錯回傳 errno，否則回傳 0 */
> static int count(FILE *fp, long n[NCOUNTS])
> {
> 	int in_word = 0;
> 	int c;
>
> 	while ((c = getc(fp)) != EOF) {
> 		n[BYTES]++;
> 		if (c == '\n')
> 			n[LINES]++;
> 		if (isspace(c)) {
> 			in_word = 0;
> 		} else if (isprint(c) && !in_word) {
> 			in_word = 1;
> 			n[WORDS]++;
> 		}
> 	}
> 	return ferror(fp) ? errno : 0;
> }
>
> /* 照 show[] 印選了的欄；name 是 NULL 時不印檔名 */
> static void print_counts(const long n[NCOUNTS], const int show[NCOUNTS],
> 			 const char *name)
> {
> 	const char *sep = "";
>
> 	for (int i = 0; i < NCOUNTS; i++) {
> 		if (!show[i])
> 			continue;
> 		printf("%s%7ld", sep, n[i]);
> 		sep = " ";
> 	}
> 	if (name)
> 		printf(" %s", name);
> 	putchar('\n');
> }
>
> /*
>  * 處理一個輸入：name 是 NULL 表示讀 stdin、不印檔名；"-" 也讀 stdin，但印出 "-"。
>  * 成功就印一行、加進 total[]，回傳 0；失敗印錯誤、回傳 1。
>  */
> static int wc_one(const char *name, const int show[NCOUNTS], long total[NCOUNTS])
> {
> 	long n[NCOUNTS] = { 0 };
> 	FILE *fp = stdin;
> 	int err;
>
> 	if (name && strcmp(name, "-") != 0) {
> 		fp = fopen(name, "r");
> 		if (!fp) {
> 			err = errno;
> 			goto fail;
> 		}
> 	}
>
> 	err = count(fp, n);
> 	if (fp != stdin)
> 		fclose(fp);
> 	if (err)
> 		goto fail;
>
> 	print_counts(n, show, name);
> 	for (int i = 0; i < NCOUNTS; i++)
> 		total[i] += n[i];
> 	return 0;
>
> fail:
> 	fprintf(stderr, "mywc: %s: %s\n", name ? name : "standard input",
> 		strerror(err));
> 	return 1;
> }
>
> int main(int argc, char *argv[])
> {
> 	int show[NCOUNTS] = { 0 };
> 	long total[NCOUNTS] = { 0 };
> 	int nfiles = parse_options(argc, argv, show);
> 	int ret = 0;
>
> 	if (nfiles < 0)
> 		return 1;
> 	if (nfiles == 0)
> 		return wc_one(NULL, show, total);
>
> 	for (int i = 1; i < argc; i++)
> 		if (!is_option(argv[i]))
> 			ret |= wc_one(argv[i], show, total);
> 	if (nfiles > 1)
> 		print_counts(total, show, "total");
> 	return ret;
> }
> ```
>
> 驗證：`gcc -Wall -Wextra -std=c11 -pedantic mywc.c -o mywc` 沒有警告。題目 8 行全部符合規格。62 個情況逐 byte 比對 `LC_ALL=C wc`（12 種選項寫法，分別搭配 `stdin`、`-`、一個檔、兩個檔，再加上錯誤、目錄、沒有權限、`-x` 的各種變形），只有 `adir` 不同，那是第 2 題規格第 5 點刻意的。
>
> 檔名後面的選項照規格第 1 點（跟 GNU `wc` 預設一樣），也當成選項（`./mywc one.txt -l` 只印行數）。如果想試 POSIX 的「遇到第一個檔名就停」（GNU 工具設 `POSIXLY_CORRECT=1` 時的行為）：`parse_options()` 裡的 `nfiles++; continue;` 改成 `break`，回傳 `argc - i`；`main()` 改成從那個位置開始全部當檔名，不再呼叫 `is_option()`。
>
>
> **自我練習要做的**：直接改 `hw3/mywc.c`（不必寫在框裡），改好跟我說，我照題目 8 行再跑一次，四個核心關鍵都對就過關。寫法不必跟上面一樣。

### 3-2. 先猜再實驗：有一個檔案的名字就叫 `-l`（建法：`printf 'x\n' > ./-l`）。`./mywc -l` 會把它當檔名還是選項？為什麼？要怎麼讓 `mywc` 數這個檔案（想兩種寫法，不改程式）？GNU `wc` 另外支援 `wc -- -l`，`--` 是什麼意思、為什麼需要它？貼上 `./mywc -l < /dev/null`、`./mywc ./-l`、`wc -- -l` 的輸出。做完 `rm ./-l`。【`./-l` 的寫法可以用筆記第二節〈誰把 `*.txt` 換成檔名〉推（程式只看到字串）；`--` 是新觀念，先猜】

**第 1 次（2026-11-07）**
```
選項
因爲我在寫的時候只要是-開頭(除了只有-以外,全都當成選項)

用 ./-l 

-- 指定後面的選項是檔案

./mywc -l < /dev/null                                                                                         ok | base py | at 17:19:32
      0

./mywc ./-l                                                                                                   ok | base py | at 17:21:18
      1       1      10 ./-l

wc -- -l                                                                                                      ok | base py | at 17:21:46
 1  1 10 -l
```

> **批改**（2026-11-07）：**大致對**。驗證由 Claude 自己執行，不採用作答貼的輸出：把 `hw3/mywc.c` 複製到 scratchpad，用 `gcc -Wall -Wextra` 編譯，照題目用 `printf 'x\n' > ./-l` 建檔（2 byte），結果：
>
> ```text
> $ ./mywc -l < /dev/null; echo "exit=$?"
>       0
> exit=0
> $ ./mywc ./-l; echo "exit=$?"
>       1       1       2 ./-l
> exit=0
> $ LC_ALL=C wc -- -l; echo "exit=$?"
> 1 1 2 -l
> exit=0
> ```
>
> 作答貼的 `1 1 10` 跟上面不同，是因為 `hw3/-l` 的內容是 `aaaaaaaaa\n`（10 byte，用 `od -c` 查過），不是題目的 `x\n`。作答的輸出跟那個檔一致，不扣分。`hw3/-l` 還沒照題目 `rm ./-l`。
>
> 答對的部分：`-l` 被當成選項，原因是程式把 `-` 開頭、不只一個字元的參數都當選項；`./-l` 這種寫法對；`--` 的意思「後面的都當檔名」也猜對了。
> **缺的核心關鍵**：題目要兩種寫法，作答只寫了一種，使用者在對話中說明是不知道第二種。第二種是 `./mywc < -l`：讓 shell 開檔，程式從 `stdin` 讀。這在筆記第七節〈`wc` 的全部選項〉的 `< one.txt` 教過，所以算漏掉核心關鍵，不是沒教過的東西。
> 「為什麼需要 `--`」是新觀念、先猜，沒寫不扣分，補教寫在筆記第十節第 5 章。
>
> **參考答案**【[筆記第二節〈誰把 `*.txt` 換成檔名〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#誰把-txt-換成檔名shell在-execve-之前)、[第七節〈`wc` 的全部選項〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#wc-的全部選項)；`--` 見補教 [第十節第 5 章](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#5-檔名以---開頭-l--l-與選項結束記號---)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `./mywc -l` 把 `-l` 當成**選項**：程式只拿到字串，`-` 開頭而且不只一個字元就當選項，分不出它其實是檔名。所以它讀 `stdin`，`< /dev/null` 時印 `0`。
> 2. 兩種寫法：
>    - 換一個不以 `-` 開頭、但指到同一個檔的寫法，例如 `./-l` 或 `"$PWD/-l"`；
>    - 讓 shell 開檔：`./mywc < -l`。`-l` 不會出現在 `argv` 裡，程式讀的是 `stdin`，所以不印檔名。
> 3. `--` 代表「選項到此結束」，後面的參數就算 `-` 開頭也當成檔名。需要它，是因為參數常常不是自己打的：`*` 或變數展開後可能出現 `-` 開頭的檔名（`wc *` 會變成 `wc -l a.txt`）。
> 4. 三行輸出正確，數字跟自己建的檔一致。
>
> **詳細說明**：
>
> - `./mywc < -l` 實測印 `      1       1       2`，沒有檔名欄。`./mywc "$PWD/-l"` 印完整路徑。
> - 我們的 `mywc` 沒有處理 `--`，實測 `./mywc -- -l` 印 `mywc: invalid option -- '-'`、`exit=1`。GNU 工具的 `--` 是 `getopt` 處理的（`man 3 getopt`：「The special argument "--" forces an end of option-scanning」）。
> - 為什麼需要 `--` 的完整實驗在補教那一章：`wc *` 會安靜地只印 `a.txt` 的行數；`f=-l; wc "$f"` 會去讀 `stdin`；`rm *` 碰到叫 `-rf` 的檔案很危險。腳本處理檔名時的慣例是寫 `cmd -- "$f"` 或 `./*`。

**自我練習**（不批改）

```
選項
因爲我在寫的時候只要是-開頭(除了只有-以外,全都當成選項)

用 ./-l 
用 ./mywc < -l

-- 代表選項到此結束 後面的選項是檔案,會需要他是因爲參數不一定是自己打得,有可能變數展開 或者 * 都會需要 -- 說明這是檔案

./mywc -l < /dev/null                                                                                         ok | base py | at 17:19:32
      0

./mywc ./-l                                                                                                   ok | base py | at 17:21:18
      1       1      10 ./-l

wc -- -l                                                                                                      ok | base py | at 17:21:46
 1  1 10 -l
```

---

## 4. `tohex`：把數值在記憶體裡的 byte 印成十六進位（2026-11-02 使用者要求追加）

在 `hw4/` 寫 `tohex.c`，編譯：`gcc -Wall -Wextra tohex.c -o tohex`。

這支工具把命令列給的數值，照指定的 C 型別存進一個變數，再把**那個變數在記憶體裡的每一個 byte** 印出來——就是你在 [第 2 課第二節](../../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#二指標就是位址) 用 `(unsigned char *)&x` 一個 byte 一個 byte 看 `int` 的做法，做成一支能處理六種型別、會檢查輸入的命令列工具。`float`、`double` 的 byte 為什麼長那樣（IEEE 754）還沒教，這題**不需要**懂它，只要把 byte 原樣印出來；對答案用 11-02 學的 `python3 -c "import struct; …"`。

**用法**：`./tohex <型別> <值>...`——第一個參數是型別，後面可以接一個以上的值，全部當成同一種型別。

**規格**：

1. **型別**只認 `char`、`short`、`int`、`long`、`float`、`double` 六個（用 `strcmp` 比）。少於兩個參數（沒給型別或沒給任何值），或型別不認得：印 `usage: tohex char|short|int|long|float|double VALUE...` 到 `stderr`，**什麼都不處理**，回傳 1（跟第 3 題不認得的選項一樣）。
2. **每個值**依序處理，成功的印三行到 `stdout`：
   ```text
   <型別> <使用者打的原字串> (<sizeof 的值> bytes)
     memory: <從低位址到高位址，每個 byte 兩位小寫十六進位，用一個空格隔開>
     value:  0x<從高位址到低位址，每個 byte 兩位，連在一起>
   ```
   例如 `./tohex short 258` 印（258 ＝ `0x0102`）：
   ```text
   short 258 (2 bytes)
     memory: 02 01
     value:  0x0102
   ```
3. **兩行十六進位都要從 byte 印出來**：把值存進該型別的變數 `x` 之後，用 `unsigned char *` 指向 `&x`，一個 byte 一個 byte 讀。`memory` 從第 0 個往後印，`value` 從最後一個往前印。**不可以**對 `x` 本身用 `%x`／`%lx`（`float`、`double` 也沒辦法這樣印）。把「印 `n` 個 byte」寫成**一個函式**，六種型別共用（參數怎麼設計自己想，提示：第 2 課的 `(unsigned char *)&x` 與 `sizeof`）。
4. **怎麼把字串轉成數值**：
   - `char`：參數必須**剛好是一個 byte**（例如 `A`），就存那個 byte；空字串或超過一個 byte 都是錯（判斷方式：用第 8 課第二節的 `argv[i][j]`，不要用 `strlen`）。
   - `short`、`int`、`long`：用 `strtol`（見下方說明）以十進位轉成 `long`；`short`、`int` 再檢查有沒有超出該型別的範圍（`<limits.h>` 的 `SHRT_MIN`／`SHRT_MAX`、`INT_MIN`／`INT_MAX`），沒超出才存進 `short`／`int` 變數。
   - `float` 用 `strtof`，`double` 用 `strtod`。
5. **錯誤**（印到 `stderr`，**繼續處理下一個值**，最後回傳 1；全部成功回傳 0）：
   - 不是合法的數字（一個數字都沒轉到，或數字後面還有別的字元）：`tohex: '<原字串>': not a valid <型別>`
   - 超出範圍：`tohex: '<原字串>': out of range for <型別>`
   - `char` 不是剛好一個 byte：`tohex: '<原字串>': char needs exactly one byte`

**本題可以用的新函式**（`<stdlib.h>`，課程還沒教，這裡先說明；完整說明見 `man 3 strtol`、`man 3 strtod`）：

| 函式 | 做什麼 |
|---|---|
| `long strtol(const char *s, char **end, int base)` | 把字串 `s` 開頭的整數轉成 `long`，`base` 是進位（這題固定給 `10`） |
| `float strtof(const char *s, char **end)` | 轉成 `float` |
| `double strtod(const char *s, char **end)` | 轉成 `double` |

三個函式的共同規則：

- **開頭的空白會先跳過**，接著盡量讀出一個數字，**讀到不能再讀的地方就停**，把停下來的位置存進 `*end`（所以要傳一個 `char *` 變數的位址進去）。例如 `s` 是 `"12abc"`，回傳 12，`end` 指向 `'a'`。
- **一個數字都沒讀到**時回傳 0，`end` 等於 `s`。所以「`end == s`」代表沒有數字，「`*end != '\0'`」代表數字後面還有東西。
- **超出範圍**時把 `errno` 設成 `ERANGE`（`<errno.h>`）並回傳一個極端值；**成功時不會把 `errno` 清成 0**。
- `strtod`／`strtof` 也認得 `1e3`（科學記號）、`inf`、`nan` 這種寫法。

**也可以用** `<limits.h>`、`<errno.h>`；其他沒列的函式（`atoi`、`sscanf`、`memcpy`、`strlen`…）不要用。

### 4-1. 寫好之後執行下面每一行，貼上**完整輸出**（含 `exit=`）。再用最後兩行的 Python 指令印出 `float`／`double` 的 9 和 0.1，跟你的 `memory` 行逐 byte 比對。【規格；`strtol` 等的用法見上方說明】

```sh
cd hw4
./tohex int 300 -1; echo "exit=$?"
./tohex short -1 32767 32768; echo "exit=$?"
./tohex long -1 9223372036854775808; echo "exit=$?"
./tohex int 12abc '' 2147483648 7; echo "exit=$?"
./tohex char A é ''; echo "exit=$?"
./tohex float 9 0.1 1e39; echo "exit=$?"
./tohex double 9 0.1 1e309; echo "exit=$?"
./tohex byte 1; echo "exit=$?"
./tohex int; echo "exit=$?"
python3 -c "import struct; print(struct.pack('<f', 9.0).hex(' '), '|', struct.pack('<f', 0.1).hex(' '))"
python3 -c "import struct; print(struct.pack('<d', 9.0).hex(' '), '|', struct.pack('<d', 0.1).hex(' '))"
```

（`struct.pack('<f', 數字)` 照 C 的 `float`、小端序轉成 byte，`'<d'` 是 `double`；`.hex(' ')` 印成用空格隔開的十六進位，跟 `memory` 行同一個順序。）

**第 1 次（2026-11-08）**
```
程式碼在 hw4/tohex.c（評分的版本另存 hw4/tohex.c.bak；2026-11-08 Claude 代填：寫程式的題目由 Claude 驗證，不必貼輸出）
```

> **批改（2026-11-08）：對。** 驗證由 Claude 執行：把 `hw4/tohex.c`（第 7 版，與現在的 `tohex.c.bak` 逐 byte 相同）複製到 scratchpad，`gcc -Wall -Wextra tohex.c -o tohex` 編譯**沒有警告**，照題目逐行執行。為了讓錯誤訊息照處理順序出現（跟在終端機上一樣），執行時加了 `stdbuf -oL`（`stdout` 改成行緩衝；接管線時 `stdout` 是全緩衝，錯誤訊息會跑到最前面，第 8 課第五節）。實際輸出：
>
> ```text
> $ ./tohex int 300 -1; echo "exit=$?"
> int 300 (4 bytes)
>   memory: 2c 01 00 00
>   value:  0x0000012c
> int -1 (4 bytes)
>   memory: ff ff ff ff
>   value:  0xffffffff
> exit=0
> $ ./tohex short -1 32767 32768; echo "exit=$?"
> short -1 (2 bytes)
>   memory: ff ff
>   value:  0xffff
> short 32767 (2 bytes)
>   memory: ff 7f
>   value:  0x7fff
> tohex: '32768': out of range for short
> exit=1
> $ ./tohex long -1 9223372036854775808; echo "exit=$?"
> long -1 (8 bytes)
>   memory: ff ff ff ff ff ff ff ff
>   value:  0xffffffffffffffff
> tohex: '9223372036854775808': out of range for long
> exit=1
> $ ./tohex int 12abc '' 2147483648 7; echo "exit=$?"
> tohex: '12abc': not a valid int
> tohex: '': not a valid int
> tohex: '2147483648': out of range for int
> int 7 (4 bytes)
>   memory: 07 00 00 00
>   value:  0x00000007
> exit=1
> $ ./tohex char A é ''; echo "exit=$?"
> char A (1 bytes)
>   memory: 41
>   value:  0x41
> tohex: 'é': char needs exactly one byte
> tohex: '': char needs exactly one byte
> exit=1
> $ ./tohex float 9 0.1 1e39; echo "exit=$?"
> float 9 (4 bytes)
>   memory: 00 00 10 41
>   value:  0x41100000
> float 0.1 (4 bytes)
>   memory: cd cc cc 3d
>   value:  0x3dcccccd
> tohex: '1e39': out of range for float
> exit=1
> $ ./tohex double 9 0.1 1e309; echo "exit=$?"
> double 9 (8 bytes)
>   memory: 00 00 00 00 00 00 22 40
>   value:  0x4022000000000000
> double 0.1 (8 bytes)
>   memory: 9a 99 99 99 99 99 b9 3f
>   value:  0x3fb999999999999a
> tohex: '1e309': out of range for double
> exit=1
> $ ./tohex byte 1; echo "exit=$?"
> usage: tohex char|short|int|long|float|double VALUE...
> exit=1
> $ ./tohex int; echo "exit=$?"
> usage: tohex char|short|int|long|float|double VALUE...
> exit=1
> $ python3 -c "import struct; print(struct.pack('<f', 9.0).hex(' '), '|', struct.pack('<f', 0.1).hex(' '))"
> 00 00 10 41 | cd cc cc 3d
> $ python3 -c "import struct; print(struct.pack('<d', 9.0).hex(' '), '|', struct.pack('<d', 0.1).hex(' '))"
> 00 00 00 00 00 00 22 40 | 9a 99 99 99 99 99 b9 3f
> ```
>
> 逐項對照規格：三行格式、`memory` 從低位址、`value` 從高位址、`sizeof` 的值都對；三種錯誤訊息一字不差，印錯之後繼續處理下一個值，有錯回傳 1；型別不認得、參數不夠都印 usage、回傳 1。最後兩行 Python 印出的 `float`／`double` 的 9 和 0.1，跟 `memory` 行逐 byte 相同。
>
> 正式批改前的第 2 階段（使用者 11-08 指定的流程：先驗證規格、找 bug，再評 good taste）在對話裡跑了 6 輪。最後一輪用 53 條指令（題目的 11 條＋自己設計的邊界情況：型別上下限與超出一點點、空字串、多餘字元、連續空字串、`ERANGE` 之後的下一個值等）× `-O0`／`-O2`／ASan＋UBSan，跟參考解答逐 byte 比對（含 `exit=`，`stdout`／`stderr` 分開比），全部一致。中間試出、已修好的錯：`strcmp` 判斷寫反、把字元的值當位址、`value:` 少一個空格、每行缺 `\n`、印 byte 的索引沒跟著 `i`、整數／浮點數沒有錯誤檢查、`double` 用 `strtof`、`char ""` 讀 `argv[i][1]` 越界、`int_val` 在區塊結束後還被讀（`-O2` 印出 0）、`errno` 沒在呼叫**前**設 0（有一版放在呼叫後面，把 `ERANGE` 清掉）。
>
> **參考答案**【規格；`strtol` 等的用法見上方說明】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 9 行 `./tohex` 的輸出（三行格式、byte 順序、`sizeof`）、錯誤訊息與 `exit=` 全部符合規格，跟上面的實際輸出一樣。
> 2. `float`／`double` 的 9 和 0.1，`memory` 行跟 Python `struct.pack` 印出的 byte 逐個相同。
>
> **詳細說明**：`memory` 是記憶體裡從低位址往高位址的樣子（小端序，低位 byte 在前），`value` 倒過來印，才是平常寫數字的順序（4-2 會問為什麼）。`float 9` 的 byte 裡沒有 `09`，是因為浮點數不是用二進位整數存的（4-5 會問）。
>
> **品味（good taste）**（不影響判定；使用者 11-08 會照評論自己重寫，改完由 Claude 重跑規格驗證再評，直到符合 good taste）：
>
> 1. **型別判斷分散，資料結構沒先想好**：`get_type` 把六種型別壓成四類，丟掉「到底是哪一種」，`allint_to_hex` 只好再 `strcmp(argv[1], …)` 四次找回來。先想一種型別要知道哪些事（名字、大小、怎麼解析），做成一張表、只判斷一次。
> 2. **四個 `*_to_hex` 幾乎一樣**：迴圈、兩種錯誤訊息、`ret`、呼叫印出函式各寫四次；`float_to_hex` 與 `double_to_hex` 只差 `strtof`／`strtod` 和大小。真正因型別而不同的只有「字串怎麼變成數值」，寫一個迴圈加每種型別一個小的解析函式（回傳成功或哪一種錯）就好。
> 3. **`p` 先指 `long` 再改指 `int`／`short`**：用 `if` 補特殊情況。讓解析函式直接把值寫進該型別的變數（例如放在 `union` 裡），`&v` 就是那個變數的位址。
> 4. **印 byte 的函式介面**：永遠回傳 0 → 應為 `void`；參數 `unsigned char *` 讓 5 個呼叫處都要轉型 → 改成 `const void *`，函式裡轉一次；名字 `stdout_print` 沒說印什麼 → `print_bytes`；`*(p + i)` → `p[i]`，`value` 用倒數的索引（`for (i = n; i-- > 0; )`）就不用算 `byte_length - 1 - i`。
> 5. **大小寫死 8／4／2**：假設了 `long` 是 8 byte，C 標準沒保證（64 位元 Windows 是 4）；用 `sizeof(val)`。
> 6. 小地方：`ret |= 1` → `ret = 1`；`get_type` 回傳 `-1` 是魔術數字；`main` 沒有資源要釋放，兩個 `goto args_fail` 用一個 `if` 就夠；只讀的 `char *` 參數加 `const`。
> 7. 風格（kernel coding style）：tab 與空格混用（第 58～156 行整段是空格）；函式的 `{` 有的在同一行、有的在下一行（kernel 放下一行）；第 83、88、118、123、143、148 行超過 80 欄；單一敘述的 `for` 不加大括號。
>
> 第 1～3 點是同一件事：**先把「型別」做成一張表，程式就會變成一個迴圈加六個小解析函式**，第 4～7 點有一部分會跟著消失。

### 4-2. 用 4-1 的輸出回答：`int 300` 的 `memory` 和 `value` 兩行，為什麼 byte 的順序剛好相反？哪一行才是 `300` 寫成十六進位的樣子？`short -1`、`int -1`、`long -1` 的 byte 為什麼全是 `ff`，三者差在哪？【第 2 課[第三節〈位元組順序（endianness）〉](../../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#三位元組順序endianness)、[第五節〈有號整數：二補數〉](../../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#五有號整數二補數)】

**第 1 次（2026-11-09）**
```
1. 因爲我們是小端序,低位填低位址, 所以在memory裏面是反過來的, value是要從高位讀, 所以要反過來讀

第二行

三者的差別就是長度, ,因爲他們的最高位* -1就是他們的二補數, -1 * 2^(n-1) + 2*(n-2).... = -1
```

> **批改（2026-11-09）：對。** 四個問句都答到：小端序是低位 byte 放低位址、`memory` 從低位址印所以看起來反過來；`value` 那一行才是 300 的十六進位（你寫「第二行」，照題目「`memory` 和 `value` 兩行」的順序就是 `value`，跟你第 1 句「`value` 是要從高位讀」一致，以後直接寫行名比較不會混淆）；-1 用二補數表示是每個位元都是 1；三者只差長度。
> 小地方：你的式子 `-1 * 2^(n-1) + 2*(n-2)....` 中間應該是 `2^(n-2) + … + 2^0`，意思是最高位權重 −2ⁿ⁻¹、其他位都是 1 加起來 2ⁿ⁻¹ − 1，總和 −1。
>
> **參考答案**【第 2 課[第三節〈位元組順序（endianness）〉](../../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#三位元組順序endianness)、[第五節〈有號整數：二補數〉](../../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#五有號整數二補數)】
>
> **核心關鍵**：
>
> 1. x86-64 是小端序：最低位的 byte 放在最低的位址；`memory` 從低位址往高位址印，`value` 從高位址往低位址印，所以順序剛好相反。
> 2. `value` 那一行（`0x0000012c`）才是 300 寫成十六進位的樣子。
> 3. 二補數裡 −1 是**所有位元都是 1**，不管幾個 byte，所以每個 byte 都是 `ff`。
> 4. 三者只差長度：`short` 2 個 `ff`、`int` 4 個、`long` 8 個（`sizeof` 不同）。
>
> **詳細說明**：300 ＝ `0x0000012c`，最低位的 byte 是 `2c`，放在第 0 個位址，所以 `memory` 是 `2c 01 00 00`。為什麼 −1 是全 1：n 位元二補數的最高位權重是 −2ⁿ⁻¹，其他位是 2ⁿ⁻²…2⁰；全部是 1 時總和 ＝ −2ⁿ⁻¹ + (2ⁿ⁻¹ − 1) ＝ −1。也可以從「−1 + 1 ＝ 0」想：全 1 加 1 會一路進位、溢出最高位，剩下全 0。

### 4-3. 先預測：把你程式裡「呼叫 `strtol` 之前把 `errno` 設成 0」那一行**暫時刪掉**（如果你沒寫這行，就是現在的樣子），執行 `./tohex long 99999999999999999999 5; echo "exit=$?"`。`5` 會被當成什麼？寫下預測再執行，貼上結果並解釋，做完改回來。【筆記[第四節〈實驗：成功的呼叫不會把 `errno` 清成 0〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗成功的呼叫不會把-errno-清成-0)，加上方 `strtol` 的說明】

**第 1 次（2026-11-09）**
```
5會失敗

tohex: '99999999999999999999': out of range for long
tohex: '5': out of range for long
exit=1

因爲第一個999.......會outrange, 但是errno沒有清除,下次又會回到這個錯誤
```

> **批改（2026-11-09）：對。** 預測（`5` 失敗）、結果、原因都對。Claude 把你現在的 `tohex.c` 刪掉 `errno = 0;` 那行重跑，輸出跟你貼的一樣：
>
> ```text
> $ ./tohex long 99999999999999999999 5; echo "exit=$?"
> tohex: '99999999999999999999': out of range for long
> tohex: '5': out of range for long
> exit=1
> ```
>
> 你寫的「`errno` 沒有清除」要說清楚是**誰**沒清：是 `strtol` 轉 `5` 成功時不會把 `errno` 改回 0（核心關鍵 2），不是程式其他地方忘了清。
>
> **參考答案**【筆記[第四節〈實驗：成功的呼叫不會把 `errno` 清成 0〉](../../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗成功的呼叫不會把-errno-清成-0)，加上方 `strtol` 的說明】
>
> **核心關鍵**：
>
> 1. `5` 會被當成**超出範圍**（印 `out of range for long`），結束狀態 1。
> 2. 第一個值超出範圍時 `strtol` 把 `errno` 設成 `ERANGE`；轉 `5` 成功時 `strtol` **不會**把 `errno` 清成 0，程式檢查 `errno == ERANGE` 看到的是上一個值留下的舊值。
>
> **詳細說明**：`errno` 只在函式**失敗**時才保證被設定，成功時的值沒有意義（可能是舊的）。所以要判斷 `strtol` 有沒有超出範圍，唯一可靠的方法是**呼叫前**自己設 `errno = 0`，呼叫後再看。放在呼叫**後**面會把剛設好的 `ERANGE` 清掉（4-1 第 6 版的錯）。

### 4-4. `./tohex char é` 為什麼是錯誤、不是印出一個 byte？`é` 實際上是幾個 byte、哪幾個（用 `printf 'é' | od -An -tx1` 查）？如果規格改成「`char` 只看參數的第一個 byte」，印出來的 `char` 用 `%d` 印會是正數還是負數？【[字元筆記第四節〈中文字：一個 byte 裝不下，UTF-8 用 3 個 byte〉](../../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html#四中文字一個-byte-裝不下utf-8-用-3-個-byte)與〈跟第 2 課的連結：`char` 有號，讀到中文會變負數〉】

**第 1 次（2026-11-09）**
```
因爲他不是一個byte組成的
print 'é' | od -Ax -tx1                                                                                      1 err | base py | at 17:26:33
000000 c3 a9 0a
000003
可以看到打印出3個byte,但最後一個應該是\0
會是負數
```

> **批改（2026-11-09）：大致對。** 「不是一個 byte」與「會是負數」都對；但 byte 的部分讀錯了：你用的是 zsh 的 `print`（題目是 `printf`），`print` 會在最後**自己加一個換行**，`0a` 就是那個換行（ASCII 10、`'\n'`），不是 `\0`。`é` 本身是 **2 個 byte：`c3 a9`**。`\0` 只存在 C 程式記憶體裡的字串結尾，不會被寫進管線，`od` 永遠看不到它。Claude 實際跑：
>
> ```text
> $ printf 'é' | od -An -tx1
>  c3 a9
> $ print 'é' | od -An -tx1        # zsh
>  c3 a9 0a
> ```
>
> 第三問用 `char c = "\xc3\xa9"[0]; printf("%d\n", c);` 實際印出 `-61`（gcc 13.3、x86-64）。
>
> **參考答案**【[字元筆記第四節〈中文字：一個 byte 裝不下，UTF-8 用 3 個 byte〉](../../html/c/字元是什麼-char就是1byte的整數與ASCII和UTF-8.html#四中文字一個-byte-裝不下utf-8-用-3-個-byte)與〈跟第 2 課的連結：`char` 有號，讀到中文會變負數〉】
>
> **核心關鍵**：
>
> 1. `é` 在 UTF-8 是 **2 個 byte**（`c3 a9`），`argv[i][1]` 不是 `'\0'`，不符合「剛好一個 byte」，所以是錯誤。
> 2. `od` 看到的 byte 只有 `c3 a9`；用 `print`／`echo` 會多一個換行 `0a`，字串結尾的 `\0` 不會出現在輸出裡。
> 3. 只看第一個 byte `0xc3`：x86-64 的 `char` 有號，`0xc3` ≥ `0x80`，用 `%d` 印是**負數**（−61）。
>
> **詳細說明**：UTF-8 裡 ASCII（`0x00`～`0x7f`）一個 byte，`é`（U+00E9）兩個 byte，中文字三個 byte；多 byte 字元的每個 byte 都 ≥ `0x80`，所以存進有號 `char` 都會變負數（`0xc3` ＝ 195，195 − 256 ＝ −61）。這也是規格要求「剛好一個 byte」的原因：只拿第一個 byte 會得到一個不完整的字元。

**自我練習**（不批改）

```
因爲他不是一個byte組成的
print 'é' | od -Ax -tx1                                                                                      1 err | base py | at 17:26:33
000000 c3 a9 0a
000003
可以看到打印出3個byte,但最後一個應該是\n
會是負數
```

### 4-5. 先猜再實驗：執行 `./tohex int ' 7' '7 ' +7 010; echo "exit=$?"`，哪幾個成功、哪幾個失敗？各為什麼？`010` 變成多少？為什麼？再執行 `./tohex int 9; ./tohex float 9; ./tohex double 9`，三個都是「9」，byte 卻完全不像——不只是長度不同，`float 9` 的 byte 裡根本沒有 `09`。你猜 `float`／`double` 是怎麼存數字的？【前兩問用上方 `strtol` 的說明推；最後一問是新觀念，先猜（浮點數的表示法 IEEE 754 之後補課）】

**第 1 次（2026-11-09）**
```
' 7' '7 ' 成功
+7失敗
010成功

 ./tohex int ' 7' '7 ' +7 010; echo "exit=$?"                                                                    ok | base py | at 17:27:19
int  7 (4 bytes)
  memory: 07 00 00 00
  value:  0x00000007
tohex: '7 ': not a valid int
int +7 (4 bytes)
  memory: 07 00 00 00
  value:  0x00000007
int 010 (4 bytes)
  memory: 0a 00 00 00
  value:  0x0000000a
exit=1

應該都是因爲指針是從低位址開始讀, 一開始位址就是空'7 '可能就被判斷有問題了
+,數字應該都沒問題

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw4 | on main >8 !9 ?5  ./tohex int 9                                                                                                   ok | base py | at 17:30:56
int 9 (4 bytes)
  memory: 09 00 00 00
  value:  0x00000009

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw4 | on main >8 !9 ?5  ./tohex float 9                                                                                                 ok | base py | at 17:33:32
float 9 (4 bytes)
  memory: 00 00 10 41
  value:  0x41100000

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw4 | on main >8 !9 ?5  ./tohex double 9                                                                                                ok | base py | at 17:33:38
double 9 (8 bytes)
  memory: 00 00 00 00 00 00 22 40
  value:  0x4022000000000000
```

> **批改（2026-11-09）：不完整。** 先猜的部分（預測、`float` 怎麼存）猜錯或沒猜都不算錯；但實驗後的「各為什麼」答案都在題目上方 `strtol` 的說明裡，這部分沒有答到：
> - 你的預測是「`'7 '` 成功、`+7` 失敗」，實際剛好相反（輸出是你自己貼的）；實驗後沒有回頭解釋為什麼相反。
> - 「指針是從低位址開始讀」跟這題無關；`' 7'` 成功是因為 **`strtol` 先跳過開頭的空白**，`'7 '` 失敗是因為讀完 `7` 停在空格，**`*end` 是 `' '` 不是 `'\0'`**（數字後面還有東西）。
> - `+7`：只寫「數字應該都沒問題」，沒說 `strtol` 認得正負號。
> - `010`：沒寫變成多少（輸出 `0a` ＝ **10**）也沒寫為什麼（`base` 給 10，前導 0 只是 0，不會當八進位）。
> - 最後一問（新觀念，先猜）沒有作答。
>
> Claude 用參考解答實際跑（`stderr` 不經緩衝，所以錯誤先出現；你在終端機上看到的順序是照處理順序）：
>
> ```text
> $ ./tohex int ' 7' '7 ' +7 010; echo "exit=$?"
> tohex: '7 ': not a valid int
> int  7 (4 bytes)
>   memory: 07 00 00 00
>   value:  0x00000007
> int +7 (4 bytes)
>   memory: 07 00 00 00
>   value:  0x00000007
> int 010 (4 bytes)
>   memory: 0a 00 00 00
>   value:  0x0000000a
> exit=1
> ```
>
> **參考答案**【前兩問：上方 `strtol` 的說明；最後一問：新觀念，補教如下】
>
> **核心關鍵**：
>
> 1. `' 7'` 成功：`strtol` 會先跳過開頭的空白。
> 2. `'7 '` 失敗：讀完 `7` 停在空格，`*end != '\0'`（數字後面還有東西），印 `not a valid int`；有一個失敗，所以 `exit=1`。
> 3. `+7` 成功：`strtol` 認得開頭的 `+`／`-` 號。
> 4. `010` 變成 **10**：`base` 固定給 10，前導的 0 就是 0，不會當成八進位（`base` 給 0 時才會照 C 的規則把 `010` 當八進位 8）。
> 5. （先猜，不計對錯）`float`／`double` 不是把整數直接存成二進位，而是存成「二進位的科學記號」：符號、指數、有效數字分開放。
>
> **補教（第 5 點，IEEE 754 之後會正式上一課）**：`float` 的 32 個位元分三段：1 個符號位、8 個指數位、23 個有效數字位。9 ＝ `1001`₂ ＝ `1.001`₂ × 2³，所以：符號 0；指數存 3 + 127 ＝ 130 ＝ `10000010`；有效數字存小數點後的 `001`，後面補 0。接起來 `0 10000010 00100000000000000000000` ＝ `0x41100000`，就是 `value` 那一行。`double` 一樣，只是指數 11 位（存 3 + 1023 ＝ 1026 ＝ `0x402`）、有效數字 52 位，所以是 `0x4022000000000000`。整數 9 的 byte 裡有 `09`，是因為整數直接存二進位；浮點數的 `09` 被拆成「指數 3」和「有效數字 `001`」，所以看不到。

**自我練習**（不批改）

```
 ./tohex int ' 7' '7 ' +7 010; echo "exit=$?"                                                                    ok | base py | at 17:27:19
int  7 (4 bytes)
  memory: 07 00 00 00
  value:  0x00000007    strtol 會跳過開頭的空白,然後從7開始, 因此是對的
tohex: '7 ': not a valid int end是 " " 不是\0, 因此錯誤
int +7 (4 bytes)
  memory: 07 00 00 00
  value:  0x00000007 strtol認得+
int 010 (4 bytes)
  memory: 0a 00 00 00
  value:  0x0000000a base是10 不會當成8進位, 所以還是10, 0被忽略
exit=1




~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw4 | on main >8 !9 ?5  ./tohex int 9                                                                                                   ok | base py | at 17:30:56
int 9 (4 bytes)
  memory: 09 00 00 00
  value:  0x00000009

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw4 | on main >8 !9 ?5  ./tohex float 9                                                                                                 ok | base py | at 17:33:32
float 9 (4 bytes)
  memory: 00 00 10 41
  value:  0x41100000

 ~/w/Proj/g/good-note/small-project/s1-08-wc-cat/hw4 | on main >8 !9 ?5  ./tohex double 9                                                                                                ok | base py | at 17:33:38
double 9 (8 bytes)
  memory: 00 00 00 00 00 00 22 40
  value:  0x4022000000000000

除了9 以外 float跟double需要指數平方
```
