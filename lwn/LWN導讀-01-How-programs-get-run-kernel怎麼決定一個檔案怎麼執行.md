# LWN 導讀第 1 週：How programs get run —— kernel 怎麼決定一個檔案要怎麼執行？

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜平行軌道 D（社群閱讀）・第 1 週
> 日期：2026-11-09
> 原文：David Drysdale，[How programs get run](https://lwn.net/Articles/630727/)，LWN.net，2015-01-28（免費公開）。
> 下週接著讀第二篇 [How programs get run: ELF binaries](https://lwn.net/Articles/631631/)（2015-02-04）
> 情境：平行軌道 D 每週由 Claude 依進度挑一篇 LWN 文章、寫導讀；使用者讀原文，讀完在對話裡講給 Claude 聽
> 適用範圍：原文以 Linux 3.18 為準；跟 2026-11 的主線原始碼不同的地方整理在[第五節](#五2015-年到現在改了什麼)。本機實驗是 Ubuntu 24.04、kernel `7.0.0-42-generic`
> 對應檔案：範例在 [`small-project/lwn-w01-how-programs-run/`](../small-project/lwn-w01-how-programs-run/README.md)，會進 git

**一句話結論：`execve()` 進到 kernel 之後，kernel 先把檔案開頭讀進一塊緩衝區，再拿去問每一個「格式處理器」（binfmt）認不認得；
`#!` 腳本的處理器只是把直譯器換上去、改寫 `argv`，然後**重新問一輪**，直到遇到真正的 ELF 執行檔為止。**

> 這篇是**導讀**，不是原文的翻譯：每一段在講什麼用我的話摘要，細節請讀原文。導讀的問題（[第八節](#八讀完要能回答的問題)）在對話裡回答，不排間隔複習。

---

## 目錄

- [一、為什麼選這篇](#一為什麼選這篇)
- [二、讀之前要知道的](#二讀之前要知道的)
- [三、分段導讀](#三分段導讀)
- [四、在本機實際看一次](#四在本機實際看一次)
- [五、2015 年到現在改了什麼](#五2015-年到現在改了什麼)
- [六、術語表](#六術語表)
- [七、社群觀察](#七社群觀察)
- [八、讀完要能回答的問題](#八讀完要能回答的問題)
- [九、課後討論](#九課後討論)

---

## 一、為什麼選這篇

- **接回已經學過的東西**：第 1 課[第六節〈執行：從 `execve` 到 `write`〉](../c/hello.c怎麼變成能跑的程式-編譯的四個階段.md#六執行從-execve-到-write)用 `strace` 看過 `execve` 是一切的起點；
  [ELF 的 interpreter 是什麼〈四、跟腳本的 `#!` 是同一個機制〉](../c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.md#四跟腳本的--是同一個機制)做過 `#!/bin/cat` 的實驗；
  第 8 課[〈誰把 `*.txt` 換成檔名〉](../c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.md#誰把-txt-換成檔名shell在-execve-之前)講過 `argv` 是 shell 組好、經 `execve` 交給程式的。
  這篇文章把這三件事在 **kernel 裡面**接起來。
- **預告後面的課**：第 ② 站第 3 課（`execve` 與程式載入）、②K-2（`execve` 在 kernel 裡的實作）會正式教這一段；先讀過，到時候就有地圖。
- **好讀**：這是外部作者投稿的教學文，一路跟著原始碼走，不需要先懂 kernel 的其他部分。

## 二、讀之前要知道的

文章預設讀者已經懂、但課程還沒正式教的東西：

| 文章裡出現的 | 白話說明 | 課程裡什麼時候正式教 |
|---|---|---|
| `execve()` | 「把目前這個行程換成另一支程式」的系統呼叫：行程還是同一個（PID 不變），裡面跑的程式換掉 | 第 ② 站第 3 課 |
| 行程、`fork` | 行程是「一支正在跑的程式」；shell 先 `fork` 複製自己，再在子行程裡 `execve` | 第 ② 站第 2 課 |
| `struct mm_struct`、`vm_area_struct` | kernel 用來記一個行程的記憶體配置（哪段位址放什麼）的結構 | 第 ③ 站、③K-1 |
| 堆疊（stack）往下長 | 第 5 課[第二節〈堆疊：`%rsp` 指著頂端，往低位址長〉](../c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#二堆疊rsp-指著頂端往低位址長)教過；這篇講的是新程式**一開始**的堆疊上放了什麼 | 已教 |
| LSM（Linux Security Module，Linux 安全模組） | SELinux、AppArmor 這類安全機制掛進 kernel 的介面：kernel 在關鍵步驟呼叫「掛勾」（hook），讓它們決定准不准 | 不在主線，文章裡跳過也不影響理解 |
| credentials（`struct cred`） | 行程的身分：UID、GID、能力（capability）。setuid 程式執行時身分會變，就是在這裡改的 | 第 ⑤ 站（權限） |
| 函式指標 | `linux_binfmt` 裡的 `load_binary` 是函式指標，每種格式填自己的函式 | 第 ① 站第 10 課 |
| `ELOOP` | 錯誤碼，`strerror` 是「Too many levels of symbolic links」——本來給符號連結繞圈用，這裡借來表示「腳本包太多層」 | 第 8 課教過 `errno` 的用法 |

## 三、分段導讀

原文分七段（第一段沒有標題）。

**總覽圖：第 1 週七段在 `execve` 裡的位置**（方框裡的【段 N】是下面的第幾段；第 1 段是作者寫作的緣由，第 5 段是格式清單，不是步驟，所以圖上沒有）

```mermaid
flowchart TD
    A["shell 先 fork，子行程呼叫<br/>execve 傳入 pathname、argv、envp<br/>【段 2】"] --> B
    subgraph K["kernel：同一次 execve 系統呼叫裡"]
        B["準備 struct linux_binprm<br/>打開檔案、把開頭讀進 buf<br/>【段 3】"] --> C["把檔名、環境變數、argv 字串<br/>複製到新堆疊的最上面<br/>【段 3】"]
        C --> D{"輪流問每個格式處理器<br/>誰認得 buf？<br/>【段 4】"}
        D -- "開頭是 ＃!" --> E["binfmt_script：解析直譯器路徑<br/>改寫堆疊上的 argv<br/>要執行的檔案換成直譯器、重讀 buf<br/>【段 6】"]
        D -- "符合 binfmt_misc 的規則" --> F["binfmt_misc：換成設定的直譯器<br/>改寫 argv、重讀 buf<br/>【段 7】"]
        E --> G{"改寫超過 5 次？"}
        F --> G
        G -- "否：再問一輪" --> D
        G -- "是" --> H["回傳 ELOOP"]
        D -- "ELF" --> I["load_elf_binary 接手<br/>（第 2 週）"]
        D -- "都不認得" --> J["回傳 ENOEXEC"]
    end
```

- 看三個地方：字串在**問格式處理器之前**就放好了；`#!` 和 `binfmt_misc` 都只是「換一個要執行的檔案、再問一輪」，最後幾乎都落到 ELF；整張圖都在**一次** `execve` 裡發生。
- 接下來 ELF 處理器做的事，見第 2 週[第三節的總覽圖](./LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.md#三分段導讀)。

**1.（開頭）作者為什麼寫這篇**
作者當時在實作一個新的系統呼叫 `execveat()`：跟 `execve()` 一樣，但用「已經開好的檔案描述符＋路徑」指定要執行的檔案（跟 `openat()` 那一族一樣）。
做這件事的過程中把 `execve` 的路徑整個讀了一遍，於是寫成這兩篇文章。

**2. The view from user space：從使用者空間看**
- 到 3.18 為止，啟動新程式只有 `execve()` 這一條路。
- `argv[0]` 是**呼叫者愛填什麼就填什麼**，kernel 不檢查它是不是程式的名字。
- 執行腳本時，程式收到的 `argv` 會被改寫：直譯器的名字擠到最前面、腳本的路徑排在後面；`#!` 行如果有選項，會多一格。
- 腳本可以拿另一個腳本當直譯器，一層包一層；包太多層會失敗，錯誤是 `ELOOP`。（[第四節](#四在本機實際看一次)實際跑給你看。）

**3. Into the kernel: struct linux_binprm：進到 kernel**
- kernel 為這次執行準備一個 `struct linux_binprm`（binprm ＝ binary program），把「要執行的檔案」的所有資訊放進去。逐個欄位介紹：打開的檔案、檔名、直譯器名（為什麼要兩個名字：因為腳本）、新的記憶體空間、`argc`／`envc`、安全相關的欄位、身分（credentials）。
- **最重要的一個欄位是 `buf`**：檔案開頭的一小段（當時 128 byte，現在 256 byte），拿來判斷這是什麼格式。
- 然後把檔名、環境變數、`argv` 字串**複製到新程式的堆疊頂端**。文章用一個文字圖畫出這時堆疊上有什麼。

**4. Binary format handler iteration：輪流問每個格式處理器**
- kernel 有一串 `struct linux_binfmt`，每個代表一種執行檔格式，裡面的 `load_binary` 是函式指標。
- `search_binary_handler()` 拿著 `linux_binprm` **一個一個問**：回傳負的「不認得」就換下一個，認得就由它接手載入。
- 處理器可以**遞迴**再問一輪（腳本就是這樣），有層數上限，超過就是 `ELOOP`。
- 當時還有個舊機制：都不認得、看起來又像二進位檔時，試著載入名叫 `binfmt-XXXX` 的模組（現在已經拿掉，見第五節）。

**5. Binary formats：有哪些格式**
列出當時所有的格式處理器：`#!` 腳本、`binfmt_misc`、ELF、a.out、flat、還有幾個很冷門的。設定在 `fs/Kconfig.binfmt`。

**6. Script invocation: binfmt_script.c：`#!` 是怎麼處理的**
- 開頭是 `#!` 的檔案由 `fs/binfmt_script.c` 處理：從 `buf` 裡解析出直譯器路徑和（可能有的）一個參數字串。
- 改寫堆疊上的參數：拿掉原本的 `argv[0]`，依序放進腳本路徑、`#!` 行的參數、直譯器名。
- 把「要執行的檔案」換成直譯器、重讀它的開頭到 `buf`，然後**回去重新問一輪**格式處理器。
- 只看 `buf` 那一段，所以 `#!` 行太長會被截斷。

**7. Miscellaneous interpreter detection: binfmt_misc.c：用設定檔加新格式**
- `binfmt_misc` 讓系統管理者**在執行期**告訴 kernel：「開頭是這幾個 byte（或副檔名是 X）的檔案，用這個直譯器跑」，設定介面是 `/proc/sys/fs/binfmt_misc/` 這個特殊檔案系統。
- 文章的例子是 Java 的 `.class`（開頭 `0xCAFEBABE`）；鏈可以是 misc → 腳本 → ELF。
- 第四節有本機現成的例子：Ubuntu 用它讓 `.pyc` 檔可以直接執行。

## 四、在本機實際看一次

範例在 [`small-project/lwn-w01-how-programs-run/examples/shebang/`](../small-project/lwn-w01-how-programs-run/README.md)。

`show_args.c`（檔案：[`show_args.c`](../small-project/lwn-w01-how-programs-run/examples/shebang/show_args.c)）把收到的 `argv` 一格一格印出來，拿它當 `#!` 的直譯器，就看得到 kernel 交給直譯器的參數：

```c
#include <stdio.h>

int main(int argc, char *argv[])
{
	for (int i = 0; i < argc; i++)
		printf("argv[%d] = \"%s\"\n", i, argv[i]);
	return 0;
}
```

`mkscripts.sh`（檔案：[`mkscripts.sh`](../small-project/lwn-w01-how-programs-run/examples/shebang/mkscripts.sh)）建立實驗用的腳本：

```sh
#!/bin/sh
# 建立 LWN 導讀第 1 週的實驗腳本（在這個資料夾裡執行：sh mkscripts.sh）
# opt.sh：#! 行的直譯器後面帶三個選項，看 kernel 怎麼把它們交給直譯器
printf '#!./show_args -a -b -c\n' > opt.sh
# s0～s6：一層包一層的腳本。s0 的直譯器是 show_args，s1 的直譯器是 s0，依此類推
printf '#!./show_args\n' > s0
for i in 1 2 3 4 5 6; do
	printf '#!./s%d\n' $((i - 1)) > s$i
done
chmod +x opt.sh s0 s1 s2 s3 s4 s5 s6
```

準備（`#!./show_args` 是相對路徑，相對於**執行時的目前目錄**，所以以下都在這個資料夾裡執行；用 bash 執行）：

```sh
gcc -Wall -Wextra show_args.c -o show_args   # 編出直譯器
sh mkscripts.sh                              # 建立 opt.sh 與 s0～s6
```

**① `#!` 行的選項不會被拆開：整串變成一格**

```sh
./opt.sh x y; echo "exit=$?"    # opt.sh 的第一行是 #!./show_args -a -b -c
```

```text
argv[0] = "./show_args"
argv[1] = "-a -b -c"
argv[2] = "./opt.sh"
argv[3] = "x"
argv[4] = "y"
exit=0
```

- 第 2 行：`-a -b -c` 是**一格**，不是三格。Linux 的 `binfmt_script` 把直譯器名後面的整段當成一個參數（原文的讀者留言有討論：其他作業系統拆法不一樣）。
- 順序就是第三節第 6 段講的：直譯器、`#!` 行的參數、腳本路徑，最後才是使用者打的 `x`、`y`。
- 原本的 `argv[0]`（`./opt.sh`）沒有留在第 0 格，換成直譯器名；腳本路徑是 kernel 另外放進去的。

> 課後討論：[第九節第 1 章〈`./opt.sh x y` 的 argv 是怎麼來的：`pathname` 和 `argv[0]` 是兩回事〉](#1-optsh-x-y-的-argv-是怎麼來的pathname-和-argv0-是兩回事)

**② 一層包一層：5 層可以**

```sh
cat s4; ./s4; echo "exit=$?"    # s4 的直譯器是 s3，s3 的是 s2……s0 的是 show_args
```

```text
#!./s3
argv[0] = "./show_args"
argv[1] = "./s0"
argv[2] = "./s1"
argv[3] = "./s2"
argv[4] = "./s3"
argv[5] = "./s4"
exit=0
```

- 第 1 行是 `cat s4` 印的 `#!` 行。
- 每經過一層腳本，那一層的路徑就被擠進 `argv`：最後跑起來的是 `show_args`，它看得到整條鏈。
- `s4` 到 `show_args` 中間經過 `s4`、`s3`、`s2`、`s1`、`s0` 五個腳本，也就是改寫了 5 次。

**③ 6 層就失敗：`ELOOP`**

```sh
./s5; echo "exit=$?"            # 比 s4 多包一層
```

```text
bash: ./s5: ./s4: bad interpreter: Too many levels of symbolic links
exit=126
```

- 錯誤訊息是 bash 印的：`execve` 失敗、`errno` 是 `ELOOP`，`strerror` 翻成「Too many levels of symbolic links」——明明沒有符號連結，因為 kernel 借用了這個錯誤碼。
- 上限寫在現在的 `fs/exec.c` 的 `exec_binprm()` 裡：註解說允許 5 層改寫，`depth > 5` 就回傳 `-ELOOP`。跟 ② 的 5 層對得上。
- `exit=126` 是 bash 的慣例：「找到了檔案但執行不了」。

**④ 本機的 `binfmt_misc`：Ubuntu 讓 `.pyc` 可以直接執行**

```sh
ls /proc/sys/fs/binfmt_misc                     # 列出已註冊的格式
```

```text
python3.12
register
status
```

```sh
cat /proc/sys/fs/binfmt_misc/python3.12         # 看這個格式的設定
```

```text
enabled
interpreter /usr/bin/python3.12
flags: 
offset 0
magic cb0d0d0a
```

```sh
head -c 4 /usr/lib/python3.12/__pycache__/os.cpython-312.pyc | od -An -tx1   # .pyc 檔開頭的 4 byte
```

```text
 cb 0d 0d 0a
```

- `register`、`status` 是控制用的特殊檔案；其餘每個檔案是一個已註冊的格式，這台機器只有 `python3.12`。
- 設定的意思：檔案從第 0 個 byte（`offset 0`）開始是 `cb 0d 0d 0a`（`magic`）的，就交給 `/usr/bin/python3.12` 執行。
- 最後一個指令證明 Python 3.12 編譯出來的 `.pyc` 開頭就是這 4 個 byte。所以一個有執行權限的 `.pyc` 可以直接 `./x.pyc` 執行——這跟原文 Java `.class` 的例子是同一個機制。

## 五、2015 年到現在改了什麼

原文的原始碼連結都指向 3.18 版。2026-11-09 對照主線（torvalds/linux 的 master）的原始碼：

| 原文（3.18） | 現在的主線 | 影響 |
|---|---|---|
| 入口是 `do_execve_common()` | 改名 `do_execveat_common()`：`execve` 和 `execveat` 都走它 | 讀原始碼時找新名字 |
| `buf` 是 128 byte | `BINPRM_BUF_SIZE` 是 **256** | `#!` 行可以比較長 |
| `#!` 行太長就靜靜截斷 | 直譯器**路徑**被截斷時回傳 `-ENOEXEC`（註解：不要執行被截斷的直譯器路徑）；只有參數被截斷是允許的 | 不會因為截斷而執行到錯的程式 |
| 都不認得時試著載入 `binfmt-XXXX` 模組 | 這段已經拿掉 | — |
| 有 a.out、em86、SOM 等格式 | `fs/Kconfig.binfmt` 只剩 ELF、ELF FDPIC、腳本、flat、misc | 老格式都移除了 |
| 層數上限在 `search_binary_handler()` 的遞迴 | 改成 `exec_binprm()` 裡的迴圈，`depth > 5` 回傳 `-ELOOP` | 行為一樣（第四節 ②③） |
| （第二篇）`flush_old_exec()` | 改名 `begin_new_exec()` | 下週讀第二篇時會用到 |

**教訓**：LWN 的舊文章觀念通常還對，但**函式名、常數、檔案路徑會變**。讀舊文章時，搭配現在的原始碼對照（之後 K0 編好 kernel，就直接在自己的原始碼樹裡 `grep`）。

## 六、術語表

| 英文 | 中文說明 |
|---|---|
| binfmt（binary format） | 執行檔格式；kernel 裡每種格式有一個處理器 |
| `struct linux_binprm` | 一次 `execve` 的「工作單」：要執行的檔案、參數、記憶體、身分都放在這裡 |
| `struct linux_binfmt` | 一個格式處理器：裡面最重要的是 `load_binary` 函式指標 |
| interpreter（直譯器） | `#!` 後面那支程式；ELF 的 `PT_INTERP`（`ld.so`）也叫 interpreter |
| shebang | `#!` 這兩個字元的俗稱 |
| LSM hook | 安全模組在 kernel 關鍵步驟插入的檢查點 |
| setuid | 執行時把行程身分換成檔案擁有者的機制（例如 `passwd`） |
| `ELOOP` | 「太多層」的錯誤碼，這裡指腳本包太多層 |
| contributed article | 外部作者投稿、LWN 編輯過的文章（相對於 LWN 編輯自己寫的） |

## 七、社群觀察

- **作者 David Drysdale**：文章開頭的 `execveat()` 是他當時正在提交的 patch，動機之一是讓 Capsicum 這類沙箱不必靠 `/proc` 也能做 `fexecve()`；這個系統呼叫後來在 **Linux 3.19** 合進主線（本機 `man 2 execveat` 的 HISTORY 一節寫「Linux 3.19」）。
  這是一個常見的路：**為了實作一個新功能讀懂了一段程式碼，順手寫成文章**；LWN 刊登外部投稿，這也是在社群累積能見度的一種方法。
- **讀者留言**（原文頁面底下）：
  - 一串討論 `#!` 行的參數在不同作業系統怎麼拆（Linux 整串當一格、有的系統會拆開），大家推薦 Sven Mascheck 整理的各系統差異頁面。第四節 ① 就是 Linux 的行為。
  - 2019 年有人回報文章裡的原始碼連結壞了——這正是第五節講的「舊文章的連結與名字會變」。
- **誰在維護這一塊**：kernel 原始碼根目錄的 `MAINTAINERS` 檔裡有 exec／binfmt 相關的一段，寫著誰負責收這些檔案的 patch。到 K1 學會 `get_maintainer.pl` 之後，對 `fs/exec.c` 跑一次就查得到（這份導讀沒有先查，留給你到時候自己查）。

## 八、讀完要能回答的問題

> 在對話裡回答，Claude 批改；不排間隔複習。

1. `execve()` 執行一個 `#!` 腳本時，kernel 為什麼要讀檔案開頭的一段到 `buf`？`binfmt_script` 認出 `#!` 之後做了哪三件事（改寫什麼、換掉什麼、然後呢）？
   > **參考答案**【[第三節第 4 段〈Binary format handler iteration〉、第 6 段〈Script invocation〉](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#三分段導讀)、[第九節第 1 章](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#1-optsh-x-y-的-argv-是怎麼來的pathname-和-argv0-是兩回事)】（2026-11-10～11 對話中作答，判定：對——「然後呢」那一點在對話裡補答正確）
   > 核心關鍵：
   > 1. `buf` 是檔案開頭的一段，kernel 拿它一個一個問格式處理器（`linux_binfmt`）認不認得，靠開頭的 byte（例如 `#!`、ELF 的魔數）決定由誰載入。
   > 2. 改寫 `argv`：丟掉原本的 `argv[0]`，往前插入腳本路徑、`#!` 行的參數、直譯器名。
   > 3. 把這次要執行的檔案換成直譯器。
   > 4. 重讀直譯器的開頭到 `buf`，**再問一輪**格式處理器（直譯器是 ELF 就由 ELF 處理器載入；又是腳本就再改寫一次）。
   >
   > 詳細說明：這一切都在**同一次** `execve` 系統呼叫裡發生，不是又呼叫一次 `execve`（`strace` 只看得到 `opt.sh` 那一次）。因為第 4 點會一直遞迴，kernel 設了上限：改寫超過 5 次就回傳 `ELOOP`（第四節 ②③ 的 `s4` 成功、`s5` 失敗）。
2. 用第四節 ① 的輸出說明：`#!./show_args -a -b -c` 的腳本執行時，直譯器收到的 `argv` 為什麼是那個順序？`-a -b -c` 為什麼是一格？
   > **參考答案**【[第三節第 6 段〈Script invocation〉](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#三分段導讀)、[第九節第 1 章](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#1-optsh-x-y-的-argv-是怎麼來的pathname-和-argv0-是兩回事)】（2026-11-10 對話中作答，判定：對）
   > 核心關鍵：
   > 1. 順序是 kernel 改寫出來的：丟掉原本的 `argv[0]`，往前依序插入腳本路徑、`#!` 行的參數、直譯器名，所以是「直譯器 → `-a -b -c` → `./opt.sh` → `x` `y`」。
   > 2. `binfmt_script` 只在直譯器名後面切一次，後面整段當成**一個**參數，所以 `-a -b -c` 是一格（shell 碰到空白就切，kernel 不會）。
   >
   > 詳細說明：shell 送出的是 `execve("./opt.sh", ["./opt.sh","x","y"])`，`-a -b -c` 寫在檔案裡、shell 沒讀；插進去的腳本路徑取自 `execve` 的第一個參數 `pathname`，不是原本的 `argv[0]`（第九節第 1 章對照 2 用 `exec -a FAKE` 證明）。其他作業系統對 `#!` 參數的拆法不同（第七節〈讀者留言〉）。
3. `binfmt_misc` 跟 `binfmt_script` 都是「找一支直譯器來執行這個檔案」，兩者差在哪裡（怎麼認出檔案、誰決定用哪支直譯器）？
   > **參考答案**【[第三節第 7 段〈Miscellaneous interpreter detection〉](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#三分段導讀)、[第四節 ④〈本機的 `binfmt_misc`〉](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#四在本機實際看一次)】（2026-11-11 對話中作答，判定：大致對——缺 `binfmt_misc` 怎麼認出檔案、規則由誰註冊）
   > 核心關鍵：
   > 1. `binfmt_script` 認的是開頭兩個 byte `#!`；直譯器寫在檔案自己的 `#!` 行，由**寫這個檔案的人**決定。
   > 2. `binfmt_misc` 拿 `buf` 去比對事先註冊的規則：從第幾個 byte（`offset`）起是哪幾個 byte（`magic`），或副檔名；檔案裡不必寫任何東西（`.pyc` 開頭是 `cb 0d 0d 0a`，沒有 `#!`）。
   > 3. `binfmt_misc` 的直譯器寫在**註冊的規則**裡，由系統管理者（root）在**執行期**寫進 `/proc/sys/fs/binfmt_misc/register` 決定，不是由檔案決定。
   >
   > 詳細說明：本機的 `python3.12` 規則來自 `python3.12-minimal` 套件裝的 `/usr/lib/binfmt.d/python3.12.conf`（一行 `:python3.12:M::\xcb\x0d\x0d\x0a::/usr/bin/python3.12:`），開機時 `systemd-binfmt.service` 讀它、寫進 `register`；`register` 的權限是 `--w-------`，只有 root 能寫。兩者都是 binfmt 處理器，都會把要執行的檔案換成直譯器、再問一輪。

## 九、課後討論

追問與延伸討論集中在這一節，正文被問到的地方放一行連結指過來。

- [第 1 章](#1-optsh-x-y-的-argv-是怎麼來的pathname-和-argv0-是兩回事)：`./opt.sh x y` 的 argv 是怎麼來的：`pathname` 和 `argv[0]` 是兩回事

### 1. `./opt.sh x y` 的 argv 是怎麼來的：`pathname` 和 `argv[0]` 是兩回事

> - 2026-11-10 提問：「我看不懂 how program get run 那個筆記裏 ./opt.sh那個例子爲什麼打印出來是這樣?」
> - 2026-11-10 提問：「我不理解對照2, FAKE 爲什麼會沒出現?執行的時候不是execve(FAKE, [FAKE, ./opt.sh, x, y]...?」
> - 2026-11-10 提問：「可能要先解釋exec -a 是什麼?」
>
> 正文出處：[第四節〈在本機實際看一次〉的 ①〈`#!` 行的選項不會被拆開：整串變成一格〉](#四在本機實際看一次)，以及[第三節第 6 段〈Script invocation〉](#三分段導讀)講的改寫順序。

**結論：拆參數、排參數的是 kernel，不是 shell。shell 只呼叫一次 `execve(pathname, argv)`；kernel 讀到 `#!` 後，丟掉原本的 `argv[0]`，往前依序插入「`pathname`」「`#!` 行的參數（整串一格）」「直譯器名」，再改去執行直譯器。腳本路徑取自 `pathname`，不是原本的 `argv[0]`——兩者平常相同，所以看不出來。**

以下實驗都用正文第四節的 `show_args.c`、`mkscripts.sh`（在 [`small-project/lwn-w01-how-programs-run/examples/shebang/`](../small-project/lwn-w01-how-programs-run/examples/shebang/) 裡，先照正文〈準備〉編出 `show_args`、跑 `sh mkscripts.sh`），在那個資料夾裡用 bash 執行。`opt.sh` 只有一行：

```sh
#!./show_args -a -b -c
```

#### 先認識工具：bash 的 `exec` 與 `exec -a`

`exec` 是 bash 的內建命令（builtin），`help exec` 的文法：

```text
exec [-cl] [-a name] [command [argument ...]] [redirection ...]
```

- `command [argument ...]`：要執行的程式與參數，跟平常打命令一樣。
- 選項（`help exec` 列出的**全部 3 個**）：
  - `-a name`：把 `name` 當成新程式的第 0 個參數（`argv[0]`）。
  - `-c`：用空的環境變數執行。
  - `-l`：在 `argv[0]` 前面加一個 `-`（登入 shell 就是靠開頭的 `-` 認出自己是登入 shell）。
- `[redirection ...]`：沒給 `command`、只給重導向時（例如 `exec > log.txt`），重導向直接套用在目前這個 shell 上。
- 執行不了 `command` 時，非互動的 shell 會直接結束（除非設了 `shopt -s execfail`）。

**① 不加 `exec`：shell 還在**

```sh
bash -c './show_args hi; echo "back in shell"'   # 平常的執行方式
```

```text
argv[0] = "./show_args"
argv[1] = "hi"
back in shell
```

- shell 先分出一個子行程，由子行程去 `execve`；shell 本身還在，所以 `show_args` 結束後第 3 行的 `back in shell` 印得出來。（「分出子行程」就是 `fork`，第 ② 站才教，這裡知道有這一步就好。）

**② 加 `exec`：shell 被換掉**

```sh
bash -c 'exec ./show_args hi; echo "back in shell"'   # 同一行，前面加 exec
```

```text
argv[0] = "./show_args"
argv[1] = "hi"
```

- 沒有 `back in shell`：`exec` 不分子行程，是 bash **自己**呼叫 `execve`，這個行程裡的程式從 bash 換成 `show_args`；`show_args` 結束，行程就結束了，沒有人去跑後面的 `echo`。這就是 `help exec` 寫的 "Replace the shell with the given command"。

**③ 加 `-a FAKE`：自己決定 `argv[0]`**

```sh
bash -c 'exec -a FAKE ./show_args hi'   # 執行的還是 show_args，只換 argv[0]
```

```text
argv[0] = "FAKE"
argv[1] = "hi"
```

- 平常 shell 把你打的命令名自動放進 `argv[0]`，你改不了；`exec -a` 是 bash 讓你自己填 `argv[0]` 的方法。正文[第三節第 2 段](#三分段導讀)說過：kernel 不檢查 `argv[0]`，呼叫者愛填什麼就填什麼。

**④ 外面加括號：只換掉子 shell**

```sh
bash -c '(exec -a FAKE ./show_args hi); echo "back in shell"'   # ( ) 開一個子 shell
```

```text
argv[0] = "FAKE"
argv[1] = "hi"
back in shell
```

- `( … )` 開一個子 shell，被 `exec` 換掉的是子 shell，外面的 shell 還在，所以第 3 行印得出來。在互動終端機實驗時要這樣寫，不然你的 shell 被換掉，`show_args` 跑完終端機就關了。

**⑤ 用 `strace` 看兩種寫法送出的 `execve`**

```sh
strace -f -e trace=execve bash -c './show_args hi; exec -a FAKE ./show_args hi'   # -f 連子行程一起追；只看 execve
```

```text
[pid 16536] execve("./show_args", ["./show_args", "hi"], 0x5a208f162b20 /* 89 vars */) = 0
execve("/tmp/claude-1000/-home-set-work-Projects-github-good-note/3a7662e2-acb7-4ecf-8b91-9b4fc9be975c/scratchpad/opt/show_args", ["FAKE", "hi"], 0x5a208f163cd0 /* 88 vars */) = 0
```

（只留下這兩行；`strace` 還會印出 bash 本身的 `execve`、`show_args` 的輸出和行程結束訊息。路徑是 Claude 跑實驗的暫存資料夾。）

- 第 1 行是 ① 的寫法：開頭有 `[pid 16536]`，是分出來的子行程呼叫的；`pathname` 和 `argv[0]` 都是 `./show_args`。
- 第 2 行是 `exec -a FAKE` 的寫法：沒有 `[pid …]`，是 bash 本身呼叫的。**第一個參數 `pathname` 仍是 `show_args` 的路徑，只有 `argv[0]` 變成 `FAKE`。**

`execve(pathname, argv, envp)` 的前兩個參數**各管各的**：

| 參數 | 是什麼 | kernel 怎麼用 |
|---|---|---|
| `pathname` | 要執行的**檔案** | 真的去打開它；不存在就回 `ENOENT` |
| `argv` | 交給新程式的**一串字串** | 不檢查內容，原樣（或照 `#!` 改寫後）放上新程式的堆疊 |

平常 shell 把兩者填成一樣的字（都是 `./opt.sh`），所以很容易誤以為是同一個東西；`exec -a` 讓它們不一樣（bash 這時把 `pathname` 填成完整路徑，是 bash 實作的細節，跟這裡的重點無關）。

#### `./opt.sh x y` 的四個步驟

**步驟一：shell 只呼叫一次 `execve`**

```sh
strace -f -e trace=execve bash -c './opt.sh x y'   # 看 bash 送出的 execve
```

```text
execve("/usr/bin/bash", ["bash", "-c", "./opt.sh x y"], 0x7ffd32b257e8 /* 89 vars */) = 0
execve("./opt.sh", ["./opt.sh", "x", "y"], 0x5ff0dd64fb00 /* 89 vars */) = 0
```

（只留下 `execve` 那兩行。）

- 第 1 行是 `strace` 啟動 bash 本身，不用管。
- 第 2 行：bash 用空白把 `./opt.sh x y` 切成三格，`argv` 是 `["./opt.sh", "x", "y"]`。`-a -b -c` 還沒出現，它寫在檔案**裡面**，bash 沒讀這個檔。
- 這裡只有 `opt.sh` 一次 `execve`，沒有 `show_args` 的：換成 `show_args` 是 kernel 在**同一次** `execve` 裡面做的，不是另一次系統呼叫。

**步驟二：kernel 讀檔案開頭，認出 `#!`**

kernel 把 `opt.sh` 開頭讀進 `linux_binprm` 的 `buf`，看到 `#!./show_args -a -b -c`，由 `binfmt_script` 處理。它只切**第一個空白**：

- 之前的 `./show_args` 是直譯器；
- 之後的**整段** `"-a -b -c"` 是**一個**參數。

**步驟三：改寫 `argv`**（倒著往前插，所以結果的順序是 直譯器 → `#!` 參數 → 腳本路徑 → 使用者的參數）

1. 丟掉原本的 `argv[0]`（`"./opt.sh"`）→ `["x", "y"]`
2. 往前插入**腳本路徑，取自 `pathname`** → `["./opt.sh", "x", "y"]`
3. 往前插入 `#!` 行的參數 → `["-a -b -c", "./opt.sh", "x", "y"]`
4. 往前插入直譯器名 → `["./show_args", "-a -b -c", "./opt.sh", "x", "y"]`

**步驟四：換成直譯器，再問一輪**

要執行的檔案換成 `./show_args`，重讀它的開頭、再問一輪格式處理器；這次是 ELF，正常載入。`show_args` 照順序印出收到的 `argv`，就是正文 ① 的輸出：

```text
argv[0] = "./show_args"
argv[1] = "-a -b -c"
argv[2] = "./opt.sh"
argv[3] = "x"
argv[4] = "y"
```

圖一：`./opt.sh x y` 從 shell 到 `show_args`（`argv` 的值對應上面步驟一的 `strace` 與步驟四的輸出）

```mermaid
sequenceDiagram
    autonumber
    participant B as bash
    participant K as kernel（execve）
    participant S as binfmt_script
    participant E as binfmt_elf
    participant P as show_args
    B->>K: execve("./opt.sh",<br/>["./opt.sh","x","y"])
    K->>K: 讀 opt.sh 開頭到 buf
    K->>S: 認得嗎？（開頭是 #!）
    S->>S: 切出直譯器 ./show_args<br/>與一個參數 "-a -b -c"
    S->>S: 丟掉 argv[0]，往前插入<br/>pathname、"-a -b -c"、./show_args
    S->>K: 改執行 ./show_args，再問一輪
    K->>E: 認得嗎？（開頭是 ELF）
    E->>P: 載入並開始執行
    P->>P: 印出 ["./show_args","-a -b -c",<br/>"./opt.sh","x","y"]
```

這張圖要看的是：從 bash 的角度只有第 1 步一次 `execve`；第 2～8 步全在 kernel 裡，`argv` 是在第 5 步被改寫的。

#### 對照 1：同一串交給 shell，就會拆成三格

```sh
./show_args -a -b -c ./opt.sh x y   # 把 kernel 組出來的那串，自己在 shell 打一次
```

```text
argv[0] = "./show_args"
argv[1] = "-a"
argv[2] = "-b"
argv[3] = "-c"
argv[4] = "./opt.sh"
argv[5] = "x"
argv[6] = "y"
```

- 第 2～4 行：`-a`、`-b`、`-c` 各一格。差別只在**誰切字串**：shell 碰到空白就切；kernel 的 `#!` 只切第一個空白，後面整段一格。

#### 對照 2：腳本路徑取自 `pathname`，不是原本的 `argv[0]`

```sh
bash -c '(exec -a FAKE ./opt.sh x y)'   # 把 argv[0] 故意填成 FAKE
```

```text
argv[0] = "./show_args"
argv[1] = "-a -b -c"
argv[2] = "/tmp/claude-1000/-home-set-work-Projects-github-good-note/3a7662e2-acb7-4ecf-8b91-9b4fc9be975c/scratchpad/opt/opt.sh"
argv[3] = "x"
argv[4] = "y"
```

這時 bash 送出的 `execve` 是：

```sh
strace -f -e trace=execve bash -c '(exec -a FAKE ./opt.sh x y)'   # 看 exec -a 送出什麼
```

```text
[pid 16350] execve("/tmp/claude-1000/-home-set-work-Projects-github-good-note/3a7662e2-acb7-4ecf-8b91-9b4fc9be975c/scratchpad/opt/opt.sh", ["FAKE", "x", "y"], 0x59aaabc11b10 /* 89 vars */) = 0
```

（只留下這一行。）

- 常見的誤會是以為送出的是 `execve(FAKE, [FAKE, ./opt.sh, x, y])`。實際上：`pathname` 還是 `opt.sh` 的路徑（`FAKE` 不是檔案，填進去 kernel 會找不到）；`-a FAKE` 是**取代**第 0 格，不是多插一格，所以 `argv` 是 `["FAKE", "x", "y"]`。
- 套上步驟三：第 1 步丟掉 `argv[0]`，`FAKE` 就在這裡消失；第 2 步插入的腳本路徑取自 `pathname`，所以第 3 行的 `argv[2]` 是完整路徑。
- 這就是正文 ① 那句「腳本路徑是 kernel 另外放進去的」的證據：平常 `pathname` 與 `argv[0]` 一樣，看不出腳本路徑是從哪一個來的；把 `argv[0]` 換成 `FAKE`，結果 `FAKE` 沒出現，出現的是 `pathname`。
