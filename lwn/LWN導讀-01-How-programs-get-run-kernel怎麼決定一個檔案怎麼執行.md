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

> 這篇是**逐段對照的導讀**：照原文的順序，每一段原文先引一句英文關鍵句，再用中文把整段完整重述（不是全文翻譯：原文有版權）；讀完[第三節](#三分段導讀)就不必再開原網頁。導讀的問題（[第八節](#八讀完要能回答的問題)）在對話裡回答，不排間隔複習。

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
- [十、commit message 精讀](#十commit-message-精讀)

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

原文分七段（第一段沒有標題）。下面照原文順序逐段對照：原文每一段是一則（¶1、¶2……），先引那段的一句英文關鍵句，再用中文把整段完整講一遍。原文的圖重畫在對應的那一則，下面附原圖連結；kernel 檔案連到原文根據的版本（v3.18）。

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

### 第 1 段：（開頭，沒有標題）作者為什麼寫這篇

**¶1**

> *"This is the first in pair of articles that describe how the kernel runs programs"*

這是兩篇一組的文章的第一篇，講 kernel 怎麼執行程式，起點是使用者空間呼叫 [`execve()`](https://man7.org/linux/man-pages/man2/execve.2.html)。作者剛實作了一個新的系統呼叫 [`execveat()`](https://man7.org/linux/man-pages/man2/execveat.2.html)：它是 `*at()` 那一族的寫法，用「一個已經打開的檔案描述符＋一個路徑」指定要執行的檔案（跟 `openat()` 一樣）。有了它，[`fexecve()`](https://man7.org/linux/man-pages/man3/fexecve.3.html)（直接執行一個 fd 指向的檔案）就不必再靠 `/proc` 檔案系統來實作；這對 [Capsicum](https://lwn.net/Articles/604015/) 這類沙箱很重要，因為沙箱裡的程式通常碰不到 `/proc`。這一篇講「各種格式共用的執行機制」，下一篇（第 2 週）講 ELF。

**¶2**

> *"I explored the existing execve() implementation, and so these articles present the details of that functionality."*

做 `execveat()` 的過程中，作者把現有的 `execve()` 實作整個讀過一遍，這兩篇就是把讀到的細節寫下來。

### 第 2 段：The view from user space——從使用者空間看

**¶1**

> *"Before diving into the kernel, we'll start by exploring the behavior of program execution from user space"*

進 kernel 之前，先從使用者空間看「執行一支程式」的行為（作者也推薦 [The Linux Programming Interface](https://man7.org/tlpi/index.html) 第 27 章講同一件事）。到 Linux 3.18 為止，**啟動新程式的系統呼叫只有 `execve()` 一個**，原型是：

```c
int execve(const char *filename, char *const argv[], char *const envp[]);
```

**¶2**

> *"The filename argument specifies the program to be executed"*

`filename` 是要執行的程式；`argv` 和 `envp` 是兩個以 NULL 結尾的字串陣列，分別是參數和環境變數。作者寫了兩支小程式來觀察：一支「呼叫端」程式 `do_execve`，固定拿參數 `"zero"`、`"one"`、`"two"` 和環境變數 `ENVVAR1=1`、`ENVVAR2=2` 去 `execve` 命令列指定的檔案；另一支「被執行端」`show_info`，把自己收到的 `argv` 和 [`environ`](https://man7.org/linux/man-pages/man7/environ.7.html) 全部印出來。（兩支程式在原文的附錄頁；本機自己寫的版本就在這段下面的〈🔬 動手：準備〉，¶3～¶8 每段後面各接一個實驗 A～F。）

**🔬 動手：準備（照原文的 `do_execve`、`show_info`）**

（2026-11-30 使用者要求「完全照作者的方式」、邊讀邊做：作者用 `do_execve` 去 `execve` 每一個檔案，中間沒有 shell。程式是自己寫的版本，做的事跟原文附錄一樣；下面 ¶3～¶8 每段後面接一個「🔬 動手」，讀完那段就跑那一個。）範例在 [`small-project/lwn-w01-how-programs-run/examples/do_execve/`](../small-project/lwn-w01-how-programs-run/examples/do_execve/)。

`do_execve.c`（檔案：[`do_execve.c`](../small-project/lwn-w01-how-programs-run/examples/do_execve/do_execve.c)）是「呼叫端」：不管要執行誰，都固定傳參數 `"zero"`、`"one"`、`"two"` 和環境變數 `ENVVAR1=1`、`ENVVAR2=2`：

```c
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	char *const args[] = { "zero", "one", "two", NULL };
	char *const env[] = { "ENVVAR1=1", "ENVVAR2=2", NULL };

	if (argc != 2) {
		fprintf(stderr, "usage: %s <program>\n", argv[0]);
		return 2;
	}
	execve(argv[1], args, env);
	perror("execve");	/* execve 只有失敗才會回來 */
	return 1;
}
```

`show_info.c`（檔案：[`show_info.c`](../small-project/lwn-w01-how-programs-run/examples/do_execve/show_info.c)）是「被執行端」：印出收到的每一格 `argv` 和全部環境變數（[`environ`](https://man7.org/linux/man-pages/man7/environ.7.html)）：

```c
#include <stdio.h>

extern char **environ;

int main(int argc, char *argv[])
{
	for (int i = 0; i < argc; i++)
		printf("argv[%d] = \"%s\"\n", i, argv[i]);
	for (char **e = environ; *e; e++)
		printf("env: %s\n", *e);
	return 0;
}
```

`show_info.sh`（檔案：[`show_info.sh`](../small-project/lwn-w01-how-programs-run/examples/do_execve/show_info.sh)）是做同樣事情的 shell 腳本：

```sh
#!/bin/sh
echo "\$0 = $0"
echo "\$1 = $1"
echo "\$2 = $2"
env | sed 's/^/env: /'
```

`mkwrappers.sh`（檔案：[`mkwrappers.sh`](../small-project/lwn-w01-how-programs-run/examples/do_execve/mkwrappers.sh)）建立 `wrapper` 系列的腳本：

```sh
#!/bin/sh
# 建立 LWN 導讀第 1 週照原文重做的腳本（在這個資料夾裡執行：sh mkwrappers.sh）
# wrapper：第一行只有直譯器 show_info，看 kernel 怎麼改 argv
printf '#!./show_info\n' > wrapper
# wrapper_args：直譯器後面帶三個選項
printf '#!./show_info -a -b -c\n' > wrapper_args
# wrapper2～wrapper6：一層包一層，wrapperN 的直譯器是 wrapper(N-1)
printf '#!./wrapper\n' > wrapper2
for i in 3 4 5 6; do
	printf '#!./wrapper%d\n' $((i - 1)) > wrapper$i
done
chmod +x show_info.sh wrapper wrapper_args wrapper2 wrapper3 wrapper4 wrapper5 wrapper6
```

準備（`#!./show_info` 是相對路徑，以下都在這個資料夾裡執行）：

```sh
gcc -Wall -Wextra do_execve.c -o do_execve   # 呼叫端
gcc -Wall -Wextra show_info.c -o show_info   # 被執行端
sh mkwrappers.sh                             # 建立 wrapper、wrapper_args、wrapper2～wrapper6
```

**¶3**

> *"Notice, though, that the argv[0] for the invoked binary is just the value specified by the caller of execve()"*

用 `do_execve` 去執行 `show_info`（一支編譯好的執行檔）：參數和環境變數原封不動傳過去，`show_info` 印出 `argv[0]` 是 `zero`、`argv[1]` 是 `one`、`argv[2]` 是 `two`，環境變數只有那兩個。要注意的是 **`argv[0]` 就是呼叫端填的值**（這裡是 `"zero"`）：`execve()` 既不要求、也不檢查它是不是程式的名字，「`argv[0]` 是程式名」只是慣例。

**🔬 動手 A：執行一般執行檔：`argv[0]` 就是呼叫端填的 `zero`**

```sh
./do_execve ./show_info; echo "exit=$?"
```

```text
argv[0] = "zero"
argv[1] = "one"
argv[2] = "two"
env: ENVVAR1=1
env: ENVVAR2=2
exit=0
```

- 第 1 行：`argv[0]` 是 `zero`，不是 `./show_info`。`execve` 的第一個參數（要執行哪個檔案）和 `argv[0]` 是兩回事，`argv[0]` 是什麼全由呼叫端決定。
- 環境變數只有呼叫端給的兩個：`execve` 用第三個參數**整個換掉**環境，不會繼承原本 shell 的。

**¶4**

> *"Things change slightly when the program being invoked is a script rather than a binary program."*

被執行的換成腳本，情況就有點不一樣。作者寫了一個做同樣事情的 shell 腳本 `show_info.sh`，同樣用 `do_execve` 去執行它：這次印出 `$0` 是 `./show_info.sh`、`$1` 是 `one`、`$2` 是 `two`，環境變數除了那兩個，還多了一個 `PWD=…`（作者的目前目錄）。

**🔬 動手 B：執行腳本：`$0` 變成腳本路徑，環境多了東西**

```sh
./do_execve ./show_info.sh; echo "exit=$?"
```

```text
$0 = ./show_info.sh
$1 = one
$2 = two
env: PWD=/home/set/projects/agents/good-note/small-project/lwn-w01-how-programs-run/examples/do_execve
env: ENVVAR2=2
env: ENVVAR1=1
env: SHLVL=1
env: _=/usr/bin/env
exit=0
```

- 第 1 行：`$0` 是 `./show_info.sh`，呼叫端填的 `zero` 不見了，這是 kernel 改的（下面的 C 會證明）。
- 第 4～8 行：環境多了 `PWD`（原文也只多這個），本機還多了 `SHLVL` 和 `_`。這三個都是**直譯器自己加的**，不是 kernel：本機的 `/bin/sh` 是連到 `bash` 的符號連結（`ls -l /bin/sh` 印 `/bin/sh -> bash`），bash 啟動時會設 `PWD` 和 `SHLVL`（第幾層 shell），執行命令前把 `_` 設成那個命令的路徑（這裡是 `/usr/bin/env`）。原文的 `/bin/sh` 只加了 `PWD`，跟本機的 shell 不同。

**¶5**

> *"First, the environment has gained an extra PWD value, indicating the current directory."*

跟上一個實驗比有兩個差別：一是環境多了 `PWD`（目前目錄）；二是 `$0`（相當於 `argv[0]`）變成腳本的檔名，不是呼叫端填的 `"zero"`。這兩個差別來源不同：`PWD` 是直譯器 `/bin/sh` 自己加的，**參數的改變卻是 kernel 做的**。為了證明是 kernel，作者寫了一個腳本 `wrapper`，內容只有一行 `#!./show_info`（拿 `show_info` 這支執行檔當直譯器），再用 `do_execve` 去執行 `wrapper`。這次中間沒有 shell，`show_info` 印出來的是：

| | 值 |
|---|---|
| `argv[0]` | `./show_info`（`#!` 行寫的直譯器） |
| `argv[1]` | `./wrapper`（腳本的路徑） |
| `argv[2]`、`argv[3]` | `one`、`two`（呼叫端原本的參數） |
| 環境變數 | 只有 `ENVVAR1=1`、`ENVVAR2=2`（沒有 `PWD`：沒有 shell 經手） |

**🔬 動手 C：不經過 shell 的腳本：`wrapper`**

```sh
./do_execve ./wrapper; echo "exit=$?"    # wrapper 的第一行是 #!./show_info
```

```text
argv[0] = "./show_info"
argv[1] = "./wrapper"
argv[2] = "one"
argv[3] = "two"
env: ENVVAR1=1
env: ENVVAR2=2
exit=0
```

- 直譯器是 `show_info` 本身，中間沒有 shell，所以環境乾乾淨淨只有那兩個（沒有 `PWD`）：B 多出來的環境變數確實是 shell 加的。
- 但參數還是被改了：`zero` 被拿掉，換成兩格——直譯器 `./show_info`（第 1 行）和腳本路徑 `./wrapper`（第 2 行），原本的 `one`、`two` 往後推。沒有 shell 參與，這只可能是 kernel 做的。

**¶6**

> *"More specifically, the kernel has removed the first ("zero") argument and replaced it with two arguments"*

更精確地說：kernel 拿掉了第一個參數（`"zero"`），換成兩個參數——直譯器的名字（從腳本第一行讀來的）和腳本的檔名。如果第一行在直譯器後面還有選項（作者舉的例子是 `awk -f` 這種用法），會**再多一個參數**，裡面是**全部選項合成的一個字串**。作者的 `wrapper_args` 第一行是 `#!./show_info -a -b -c`，執行後 `argv[0]` 是 `./show_info`、`argv[1]` 是 **`-a -b -c`（一個字串，不是三個）**、`argv[2]` 是 `./wrapper_args`，後面才是 `one`、`two`。

**🔬 動手 D：`#!` 行帶選項：`wrapper_args`**

```sh
./do_execve ./wrapper_args; echo "exit=$?"    # 第一行是 #!./show_info -a -b -c
```

```text
argv[0] = "./show_info"
argv[1] = "-a -b -c"
argv[2] = "./wrapper_args"
argv[3] = "one"
argv[4] = "two"
env: ENVVAR1=1
env: ENVVAR2=2
exit=0
```

- 第 2 行：三個選項變成**一格** `"-a -b -c"`，kernel 不幫你拆。
- 跟 C 比，只是在直譯器和腳本路徑中間多插一格。

**¶7**

> *"each such alteration effectively pushes the wrapper script name in at argv[1]"*

腳本的直譯器可以又是一個腳本，一層包一層，每包一層就把那一層腳本的名字擠進 `argv[1]`，其他的往後推。作者用一張表排出 `./wrapper2`～`./wrapper5`（`wrapperN` 的直譯器是 `wrapper(N-1)`，最裡面的 `wrapper` 直譯器是 `show_info`）各自收到的參數。重畫成表（每一欄是一次執行，往下讀是 `argv[0]`、`argv[1]`……）：

| | 執行 `./wrapper` | 執行 `./wrapper2` | 執行 `./wrapper3` |
|---|---|---|---|
| `argv[0]` | `./show_info` | `./show_info` | `./show_info` |
| `argv[1]` | `./wrapper` | `./wrapper` | `./wrapper` |
| `argv[2]` | `one` | `./wrapper2` | `./wrapper2` |
| `argv[3]` | `two` | `one` | `./wrapper3` |
| `argv[4]` | | `two` | `one` |
| `argv[5]` | | | `two` |

原圖：[How programs get run〈The view from user space〉](https://lwn.net/Articles/630727/)（原圖是文字畫的格子，畫到 `./wrapper5`；作者是從「每一層把 `argv[0]` 換掉」的方向畫：`zero` → `./wrapper4` → `./wrapper3` → … → `./show_info`）。

**🔬 動手 E：一層包一層：`wrapper2`、`wrapper5`**

```sh
./do_execve ./wrapper2; echo "exit=$?"    # wrapper2 的直譯器是 wrapper
```

```text
argv[0] = "./show_info"
argv[1] = "./wrapper"
argv[2] = "./wrapper2"
argv[3] = "one"
argv[4] = "two"
env: ENVVAR1=1
env: ENVVAR2=2
exit=0
```

```sh
./do_execve ./wrapper5; echo "exit=$?"    # 5 層：wrapper5 → wrapper4 → … → wrapper → show_info
```

```text
argv[0] = "./show_info"
argv[1] = "./wrapper"
argv[2] = "./wrapper2"
argv[3] = "./wrapper3"
argv[4] = "./wrapper4"
argv[5] = "./wrapper5"
argv[6] = "one"
argv[7] = "two"
env: ENVVAR1=1
env: ENVVAR2=2
exit=0
```

- 每多一層，那一層的腳本名就擠進 `argv[1]`，其他往後推；跟上面 ¶7 那張表一模一樣（`wrapper3`、`wrapper4` 照推）。

**¶8**

> *"once there are too many levels of wrappers, the process fails with ELOOP"*

但層數有上限：包太多層，執行就失敗，錯誤是 `ELOOP`。作者的 `./wrapper6` 執行失敗，印出 `Too many levels of symbolic links`——這是 `ELOOP` 的 `strerror` 文字，本來是給「符號連結繞圈」用的，這裡借來表示「直譯器包太多層」。

**🔬 動手 F：包太多層：`wrapper6` 失敗**

```sh
./do_execve ./wrapper6; echo "exit=$?"
```

```text
execve: Too many levels of symbolic links
exit=1
```

- `execve` 回傳失敗，`errno` 是 `ELOOP`，`perror` 印出它的 `strerror` 文字；`show_info` 一行都沒印，`exit=1` 是 `do_execve` 自己 `return 1`。
- 5 層可以、6 層不行，跟原文一樣。

### 第 3 段：Into the kernel: struct linux_binprm——進到 kernel

**¶1**

> *"build a new struct linux_binprm instance that describes the current program invocation operation"*

進到 kernel 這一邊（系統呼叫怎麼從使用者空間進來，作者連到[之前的一篇文章](https://lwn.net/Articles/604515/)），起點是 [`fs/exec.c`](https://github.com/torvalds/linux/blob/v3.18/fs/exec.c) 的 `do_execve_common()`。它的主要工作是建立一個新的 `struct linux_binprm`（定義在 [`include/linux/binfmts.h`](https://github.com/torvalds/linux/blob/v3.18/include/linux/binfmts.h)；binprm ＝ binary program），描述「這一次執行」。接下來逐個介紹它的欄位。

**¶2**

> *"this allows the kernel to read the file contents and decide how to handle the file."*

- `file`：指向要執行的檔案打開後的 `struct file`。有了它，kernel 才能讀檔案的內容，決定怎麼處理這個檔案。

**¶3**

> *"we'll see later why there are two distinct fields here."*

- `filename` 和 `interp`：一開始**兩個都設成同一個名字**（要執行的檔名）。為什麼要兩個欄位，第 6 段會講（答案：腳本）。

**¶4**

> *"In particular, the new program's virtual memory ends at the highest possible address for the architecture"*

- `bprm_mm_init()` 配置並設定新程式的記憶體結構：一個 `struct mm_struct`（整個行程的記憶體描述）和一個 `struct vm_area_struct`（一段位址區間，這裡先給堆疊用）。新程式的虛擬記憶體結束在**這個架構最高的可用位址**，堆疊從那裡往下長。

**¶5**

> *"The value of p will be updated (downward) as more information is added to the new program's stack."*

- `p`：一開始指著新程式記憶體空間的最頂端（留一格給最後的 NULL 結尾標記）。之後每往新堆疊放一樣東西，`p` 就往下移。

**¶6**

> *"so that this information can be propagated to the new program later in the invocation process."*

- `argc`、`envc`：參數和環境變數各有幾個。先記在這裡，後面才能交給新程式。

**¶7**

> *"The Linux Security Module (LSM) may subsequently use this information to deny the program execution operation."*

- `unsafe`：一個位元遮罩，記錄「這次執行可能不安全」的理由，例如這個行程正被 [`ptrace()`](https://man7.org/linux/man-pages/man2/ptrace.2.html) 追蹤，或設了 [`PR_SET_NO_NEW_PRIVS`](https://lwn.net/Articles/475678/)（保證之後不會再拿到更高權限）。LSM（Linux Security Module，Linux 安全模組）之後可以根據它拒絕這次執行。

**¶8**

> *"These are generally inherited from the process that called execve()"*

- `cred`：另外配置的 `struct cred`，新程式的身分（credentials：UID、GID、能力）。通常照抄呼叫 `execve()` 的那個行程；但程式檔設了 setuid 或 setgid 位元時，身分會改變。setuid／setgid 也會關掉一些「相容舊系統」的 [personality](https://man7.org/linux/man-pages/man2/personality.2.html) 功能（它們可能被拿來繞過安全機制），要清掉哪幾個位元先記在 `per_clear`，之後才清。

**¶9**

> *"other LSM implementations chain this behavior into their own implementations of the hook"*

- `security`：給 LSM 放自己資料的地方。kernel 透過 `security_bprm_set_creds()`（LSM 的 `bprm_set_creds` 掛勾）通知 LSM 這次執行。預設的實作只做一件事：依照程式檔的「檔案能力」（file capabilities）調整新程式的 [Linux capabilities](https://man7.org/linux/man-pages/man7/capabilities.7.html)；Smack、SELinux 這些 LSM 在自己的掛勾裡先做預設那件事，再加上自己的處理。

**¶10**

> *"This data will be used later to detect the binary format so it can be processed appropriately."*

- `buf`：存放檔案的**前 128 byte**（大小定義在 [`include/uapi/linux/binfmts.h`](https://github.com/torvalds/linux/blob/v3.18/include/uapi/linux/binfmts.h) 的 `BINPRM_BUF_SIZE`；現在是 256），之後拿來判斷這是哪一種格式。

**¶11**

> *"this function can be called again later to update those fields if a different file"*

上面跟「檔案本身」有關的欄位（例如 `buf`、身分）是在裡面一層的 `prepare_binprm()` 設定的。之所以拆出來，是因為之後如果改成執行**另一個檔案**（例如腳本的直譯器），要再呼叫一次 `prepare_binprm()` 更新這些欄位。

**¶12**

> *"First, the program filename is pushed to the stack"*

`linux_binprm` 準備好後，用 `copy_strings()`、`copy_strings_kernel()` 把字串複製到新程式堆疊的最上面，順序是：**先放程式的檔名**（它的位置記在 `exec` 欄位），**再放環境變數字串，最後放參數字串**。重畫原文的圖（上面是高位址）：

```text
        ┌──────────────────────────────┐ ← 記憶體上限（這個架構最高的位址）
        │ NULL 指標（結尾標記）          │
        ├──────────────────────────────┤
        │ program_filename 字串         │ ← bprm->exec 記著它的位置
        ├──────────────────────────────┤
        │ envp[envc-1] 字串             │
        │ …                             │
        │ envp[0] 字串                  │
        ├──────────────────────────────┤
        │ argv[argc-1] 字串             │
        │ …                             │
        │ argv[0] 字串                  │ ← bprm->p 現在指著這裡（往下還會再放東西）
        └──────────────────────────────┘
```

原圖：[How programs get run〈Into the kernel: struct linux_binprm〉](https://lwn.net/Articles/630727/)。這時放的只是**字串本身**；指向它們的指標陣列（`argv[]`、`envp[]`）要等第 2 週 ELF 處理器的 `create_elf_tables()` 才排。

### 第 4 段：Binary format handler iteration: struct linux_binfmt——輪流問每個格式處理器

**¶1**

> *"the real business of program execution is performed in exec_binprm()"*

真正的工作在 `exec_binprm()`，最主要的是它呼叫的 `search_binary_handler()`：它走過一串 `struct linux_binfmt`（同樣定義在 [`include/linux/binfmts.h`](https://github.com/torvalds/linux/blob/v3.18/include/linux/binfmts.h)），每一個代表一種執行檔格式的處理器。處理器可能放在可載入的模組裡，所以每用一個之前先 `try_module_get()`，保證用到一半它的模組不會被卸載。

**¶2**

> *"it does whatever is needed to prepare the program for execution and returns success"*

每個處理器的 `load_binary()` 函式（函式指標）拿到這個 `linux_binprm`。如果它認得這種格式，就做完準備執行所需的一切，回傳成功（≥ 0）；不認得就回傳負的錯誤碼，迴圈接著問下一個處理器。

**¶3**

> *"However, recursion depth is limited to prevent infinite recursion, giving the ELOOP error behavior seen earlier."*

腳本要靠直譯器才能跑，所以處理器（例如 `#!` 的處理器）可以**遞迴**地再呼叫 `search_binary_handler()`，而且沿用同一個 `linux_binprm`。遞迴深度有上限，避免無限遞迴——第 2 段 ¶8 的 `ELOOP` 就是這個上限造成的。

**¶4**

> *"allowing the LSM to make a decision on whether to allow the operation"*

開始輪流問之前，先觸發 LSM 的 `bprm_check_security` 掛勾，讓 LSM 根據 `linux_binprm.security` 裡的狀態決定准不准這次執行。

**¶5**

> *"to allow for a more dynamic way of associating binary format handlers with formats"*

如果每個處理器都不認得，而檔案開頭四個 byte 看起來像二進位檔，kernel 會試著載入一個名叫 `binfmt-XXXX` 的模組，`XXXX` 是第 3、4 個 byte 的十六進位值——這是 Linux 1.3.57（1996 年）加的老機制，讓「格式 → 處理器」的對應可以動態一點。後來有了更有彈性的 `binfmt_misc`（第 7 段）。（這個老機制現在已經拿掉，見[第五節](#五2015-年到現在改了什麼)。）

### 第 5 段：Binary formats——有哪些格式

**¶1**

> *"gives us quite a collection of possible formats"*

在原始碼裡找 `register_binfmt()` 和 `insert_binfmt()`（把處理器加進那一串的函式）的呼叫，可以找出不少格式，它們的設定選項在 [`fs/Kconfig.binfmt`](https://github.com/torvalds/linux/blob/v3.18/fs/Kconfig.binfmt)（原文寫成 `Kconfig.binfmts`，多了一個 s）：

**¶2～¶9**（每一項一則）

> *"Support for interpreted scripts, starting with a #! line."*

| 檔案（v3.18） | 處理什麼 |
|---|---|
| [`fs/binfmt_script.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_script.c) | 開頭是 `#!` 的直譯式腳本 |
| [`fs/binfmt_misc.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_misc.c) | 依**執行期設定**認得的各種格式 |
| [`fs/binfmt_elf.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_elf.c) | ELF 執行檔（第 2 週的主角） |
| [`fs/binfmt_aout.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_aout.c) | 傳統的 a.out 執行檔 |
| [`fs/binfmt_flat.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_flat.c) | [flat 格式](https://elinux.org/UClinux_Shared_Library#Shared_FLAT)（沒有 MMU 的 uClinux 用） |
| [`fs/binfmt_em86.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_em86.c) | 在 Alpha 機器上跑 Intel 的 ELF 執行檔 |
| [`fs/binfmt_elf_fdpic.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_elf_fdpic.c) | [ELF FDPIC](https://elinux.org/UClinux_Shared_Library#FDPIC_ELF)（沒有 MMU 的系統用的 ELF 變體） |
| [`fs/binfmt_som.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_som.c) | SOM 格式（HP-UX 在 PA-RISC 上的格式） |

**¶10**

> *"(plus a couple of other architecture-specific formats)."*

另外還有幾個只屬於某個架構的格式。

**¶11**

> *"the next article will examine the ELF binary format"*

這一篇接下來只看腳本和 `binfmt_misc` 兩個；大多數執行最後都落到 ELF，那留給下一篇。

### 第 6 段：Script invocation: binfmt_script.c——`#!` 是怎麼處理的

**¶1**

> *"Files that start with the character sequence #! (and have the execute bit set) are treated as scripts"*

開頭是 `#!`（而且有執行權限）的檔案當作腳本，由 [`fs/binfmt_script.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_script.c) 處理。它先看前兩個 byte 是不是 `#!`，是的話就切開第一行：**直譯器名字**是 `#!` 後面到第一個空白為止；**參數**是那行剩下的部分，去掉前後的空白（整段當成一個字串，所以第 2 段 ¶6 的 `-a -b -c` 是一個參數）。

**¶2**

> *"back when the struct linux_binprm object was created, only the first 128 bytes of the program were retrieved."*

要注意：建立 `linux_binprm` 時只讀了檔案的前 128 byte（`buf`），所以 `#!` 那一行比這更長的部分會被**截掉**。

**¶3**

> *"the code then removes argv[0] from the top of the new program's stack"*

解析完，程式碼把新堆疊最上方（位址最低的那一端，因為參數最後放）的 `argv[0]` 拿掉，換成下面三樣東西推進去，`argc` 跟著調整：

**¶4～¶6**（三則各是一項）

> *"the name of the interpreter program"*

1. 程式的名字（腳本的路徑）——先推；
2. （如果有）收集到的直譯器參數——再推；
3. 直譯器程式的名字——最後推。

因為堆疊往下長、最後推的在最低位址，所以讀出來的順序正好反過來：直譯器名、參數、腳本路徑。

**¶7**

> *"Taken together, this explains the user space behavior we observed at the beginning of the article"*

這幾步合起來，就解釋了第 2 段看到的使用者空間行為。重畫原文的圖（上面是高位址）：

```text
        ┌──────────────────────────────┐ ← 記憶體上限
        │ NULL 指標                     │
        │ program_filename 字串         │
        │ envp[envc-1] … envp[0] 字串   │
        │ argv[argc-1] … argv[1] 字串   │ ← 原本的 argv[0]（"zero"）已經拿掉
        ├──────────────────────────────┤
        │ program_filename（腳本路徑）   │ ← 新的 argv[2]
        │ (interpreter_args)            │ ← 新的 argv[1]，有參數才有
        │ interpreter_filename          │ ← 新的 argv[0]
        └──────────────────────────────┘
```

原圖：[How programs get run〈Script invocation: binfmt_script.c〉](https://lwn.net/Articles/630727/)。

**¶8**

> *"This explains why the linux_binprm structure refers to two strings"*

接著它把 `linux_binprm` 改成指向直譯器：`interp` 改成直譯器的檔名，`filename` **保留**原本被執行的名字；`file` 換成打開直譯器得到的檔案，再把直譯器的前 128 byte 讀進 `buf`。這就是 `linux_binprm` 需要兩個名字的原因（第 3 段 ¶3 的伏筆）。

**¶9**

> *"If the interpreter is itself a script, then the interp value will be changed once again"*

最後它遞迴呼叫 `search_binary_handler()`，用直譯器重新問一輪。如果直譯器本身又是腳本，`interp` 會再被改一次，而 `filename` 始終不變。

### 第 7 段：Miscellaneous interpreter detection: binfmt_misc.c——用設定檔加新格式

**¶1**

> *"only searching on a couple of bytes is very limited"*

第 4 段 ¶5 那個「看兩個 byte 載入模組」的機制很有限：比一比 [`file`](https://man7.org/linux/man-pages/man1/file.1.html) 指令認格式用的[一大堆特徵](https://github.com/file/file/tree/master/magic/Magdir)就知道；而且每加一種格式都要寫一個 kernel 模組，門檻很高。

**¶2**

> *"allows a more flexible and dynamic method of dealing with new formats"*

`binfmt_misc`（「雜項二進位格式處理器」）提供更有彈性、可以動態調整的做法：系統管理者在**執行期**設定，設定介面是掛在 `/proc/sys/fs/binfmt_misc` 的一個特殊檔案系統。要設定兩件事：

**¶3**

> *"How to recognize a supported format, based on filename extension or a magic value at a particular offset."*

- 怎麼認出這種格式：看**副檔名**，或看檔案開頭**某個位置的特定 byte**（魔術數字；位置必須在前 128 byte 內，因為只讀了那麼多）。

**¶4**

> *"The interpreter program to invoke, which will get the program filename passed to it as argv[1]"*

- 要執行哪一支直譯器：它收到的 `argv[1]` 就是被執行的程式檔名。

**🔬 動手：本機的 `binfmt_misc`，Ubuntu 讓 `.pyc` 可以直接執行**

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

**¶5**

> *"automatically invoke the JVM executable on them"*

典型的用法是 Java：用開頭的 `0xCAFEBABE` 認出 `.class` 檔、用副檔名認出 `.jar` 檔，自動交給 JVM 執行。因為 `binfmt_misc` 沒辦法設定額外的參數，實際上要再包一層腳本。所以一條完整的鏈會是：`binfmt_misc` 處理器 → `#!` 腳本處理器 → ELF 處理器（執行 JVM 那支 ELF 執行檔）——而 ELF 處理器大概又會再去啟動 `ld.so`（那是第 2 週的故事）。

**¶6**

> *"is similar to the handler for script programs described above"*

kernel 裡的實作（[`fs/binfmt_misc.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_misc.c)）跟上面的 `#!` 處理器很像，差別是：它先要在設定裡找有沒有符合的項目；而且像「拿掉 `argv[0]`」這類步驟變成**可以設定要不要做**。

**¶7**

> *"This recursion has to end at some point"*

`#!` 和 `binfmt_misc` 兩個處理器最後都遞迴去執行直譯器，這個遞迴總要停下來。在現代的 Linux 上，幾乎都停在 ELF 執行檔——下一篇（第 2 週）的主題。

### 句型拆解

從上面的關鍵句挑 3 句結構最難的，拆開來讀。讀法：先找**主幹**（主詞＋動詞），其他部分都是掛在主幹上的修飾。

**① 第 2 段 ¶3**

> *"Notice, though, that the argv[0] for the invoked binary is just the value specified by the caller of execve()"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | **Notice**, | **主幹**：祈使句，主詞（you）省略 | 注意 |
| 2 | though, | 插入語，夾在兩個逗號之間，「不過」 | 不過， |
| 3 | that the argv[0] for the invoked binary | `notice` 的受詞是一個 `that` 子句；子句的主詞是 `the argv[0]`，`for the invoked binary` 修飾它 | 被執行的那支程式的 `argv[0]` |
| 4 | is just the value | 子句的動詞＋補語 | 只是那個值 |
| 5 | specified by the caller of execve() | 過去分詞片語，修飾 `the value`（＝ which is specified by …） | 由 `execve()` 的呼叫者指定的 |

- 中文要倒過來排：「不過要注意，被執行程式的 `argv[0]`，只是 `execve()` 的呼叫者指定的那個值。」英文的修飾語放在名詞**後面**（`the value specified by …`），中文放在**前面**（「呼叫者指定的值」）。
- **帶走的句型**：`Notice that X is just Y.`（注意 X 只是 Y）；`the N specified by …`（由……指定的 N）在文件裡到處都是。

**② 第 2 段 ¶6**

> *"More specifically, the kernel has removed the first ("zero") argument and replaced it with two arguments"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | More specifically, | 句首的副詞片語：「更精確地說」，承接上一句 | 更精確地說， |
| 2 | **the kernel has removed** | **主幹**：主詞＋現在完成式（`has` ＋ 過去分詞） | kernel 拿掉了 |
| 3 | the first ("zero") argument | `removed` 的受詞；括號是插入的說明（第一個參數就是 `"zero"`） | 第一個參數（`"zero"`） |
| 4 | and replaced it | 第二個動詞，**跟第 2 塊共用 `has`**（＝ and has replaced it），`it` 指第一個參數 | 並把它換成 |
| 5 | with two arguments | `replace A with B`（把 A 換成 B）的 B | 兩個參數 |

- 兩個動詞共用一個 `has`，第二個動詞前面就不再寫 `has`：讀到 `and replaced` 要知道它也是現在完成式。
- **帶走的句型**：`replace A with B`（把 A 換成 B）。寫 commit message 很常用：*Replace the open-coded loop with list_for_each_entry().*

**③ 第 6 段 ¶1**

> *"Files that start with the character sequence #! (and have the execute bit set) are treated as scripts"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | **Files** | **主詞** | 檔案 |
| 2 | that start with the character sequence #! | 關係子句，修飾 `Files` | 開頭是 `#!` 這串字元的 |
| 3 | (and have the execute bit set) | 括號裡是關係子句的第二個動詞（＝ that … and that have …）；`have X set` ＝「X 被設了」 | （而且設了執行權限位元的） |
| 4 | **are treated** | **主幹的動詞**：被動式 | 被當成 |
| 5 | as scripts | `treat A as B`（把 A 當成 B）的 B | 腳本 |

- 主詞很長：從 `Files` 一直到右括號都是主詞，**動詞要等到 `are treated` 才出現**。讀長主詞的句子，先跳著找動詞（這裡是 `are`），主幹就出來了。
- **帶走的句型**：`X that … are treated as Y.`（……的 X 被當成 Y）；`have the bit set`（設了那個位元）。


## 四、在本機實際看一次

> 2026-11-30 起，照原文做的實驗（`do_execve` 的 A～F、`binfmt_misc`）都放進〈分段導讀〉第 2 段、第 7 段裡，標「🔬 動手」，讀一段做一段。這一節留著的是**從 bash 直接執行**的版本（①～③），[第九節第 1 章](#九課後討論)就是用它。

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

**④ 本機的 `binfmt_misc`**：已移到[第 7 段 ¶4 後面的〈🔬 動手：本機的 `binfmt_misc`〉](#第-7-段miscellaneous-interpreter-detection-binfmt_miscc用設定檔加新格式)，邊讀邊做。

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
   > **參考答案**【[第三節第 7 段〈Miscellaneous interpreter detection〉](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#三分段導讀)、[第三節第 7 段〈🔬 動手：本機的 `binfmt_misc`〉](../html/lwn/LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.html#第-7-段miscellaneous-interpreter-detection-binfmt_miscc用設定檔加新格式)】（2026-11-11 對話中作答，判定：大致對——缺 `binfmt_misc` 怎麼認出檔案、規則由誰註冊）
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

## 十、commit message 精讀

這週讀原文第 1 段 ¶1 提到的那一個系統呼叫——作者自己送進 kernel 的 `execveat()`。原文說他是做這個 patch 時把 `execve` 讀了一遍；這則 commit message 就是他說服維護者「為什麼需要它」的那份說明。

> commit：[`51f39a1f0cea1cacf8c787f652f26dfee9611874`](https://github.com/torvalds/linux/commit/51f39a1f0cea1cacf8c787f652f26dfee9611874)（作者 David Drysdale；Linux 3.19；13 個檔案 +145 −15，最多的是 [`fs/exec.c`](https://github.com/torvalds/linux/blob/51f39a1f0cea1cacf8c787f652f26dfee9611874/fs/exec.c) +100 −13）。
> （放在第十節，是因為這篇已經有第九節〈課後討論〉；規則是新的一節接在最後，不重排舊的編號。）

### 1. 完整的 commit message

```text
syscalls: implement execveat() system call

This patchset adds execveat(2) for x86, and is derived from Meredydd
Luff's patch from Sept 2012 (https://lkml.org/lkml/2012/9/11/528).

The primary aim of adding an execveat syscall is to allow an
implementation of fexecve(3) that does not rely on the /proc
filesystem, at least for executables (rather than scripts).  The
current glibc version of fexecve(3) is implemented via /proc, which
causes problems in sandboxed or otherwise restricted environments.

Given the desire for a /proc-free fexecve() implementation, HPA
suggested (https://lkml.org/lkml/2006/7/11/556) that an execveat(2)
syscall would be an appropriate generalization.

Also, having a new syscall means that it can take a flags argument
without back-compatibility concerns.  The current implementation just
defines the AT_EMPTY_PATH and AT_SYMLINK_NOFOLLOW flags, but other
flags could be added in future -- for example, flags for new namespaces
(as suggested at https://lkml.org/lkml/2006/7/11/474).

Related history:
 - https://lkml.org/lkml/2006/12/27/123 is an example of someone
   realizing that fexecve() is likely to fail in a chroot environment.
 - http://bugs.debian.org/cgi-bin/bugreport.cgi?bug=514043 covered
   documenting the /proc requirement of fexecve(3) in its manpage, to
   "prevent other people from wasting their time".
 - https://bugzilla.redhat.com/show_bug.cgi?id=241609 described a
   problem where a process that did setuid() could not fexecve()
   because it no longer had access to /proc/self/fd; this has since
   been fixed.

This patch (of 4):

Add a new execveat(2) system call.  execveat() is to execve() as
openat() is to open(): it takes a file descriptor that refers to a
directory, and resolves the filename relative to that.

In addition, if the filename is empty and AT_EMPTY_PATH is specified,
execveat() executes the file to which the file descriptor refers.  This
replicates the functionality of fexecve(), which is a system call in
other UNIXen, but in Linux glibc it depends on opening
"/proc/self/fd/<fd>" (and so relies on /proc being mounted).

The filename fed to the executed program as argv[0] (or the name of the
script fed to a script interpreter) will be of the form "/dev/fd/<fd>"
(for an empty filename) or "/dev/fd/<fd>/<filename>", effectively
reflecting how the executable was found.  This does however mean that
execution of a script in a /proc-less environment won't work; also,
script execution via an O_CLOEXEC file descriptor fails (as the file
will not be accessible after exec).

Based on patches by Meredydd Luff.

Signed-off-by: David Drysdale
Cc: Meredydd Luff
Cc: Shuah Khan
Cc: Eric W. Biederman
Cc: Andy Lutomirski
Cc: Alexander Viro
Cc: Thomas Gleixner
Cc: Ingo Molnar
Cc: H. Peter Anvin
Cc: Kees Cook
Cc: Arnd Bergmann
Cc: Rich Felker
Cc: Christoph Hellwig
Cc: Michael Kerrisk
Signed-off-by: Andrew Morton
Signed-off-by: Linus Torvalds
```

（GitHub 網頁把內文的換行壓平了，這裡照 kernel 慣例每行約 72 字重排、段落照內容分；文字一字不改。trailer 原本後面都有 email，這裡拿掉。）

### 2. 格式：這則比上週那則多了什麼

| 部分 | 這則的內容 | 說明 |
|---|---|---|
| **標題** | `syscalls: implement execveat() system call` | `子系統: ` ＋ 祈使句（`implement`，動詞原形） |
| **系列說明**（cover letter） | 從 `This patchset adds…` 到 `Related history` 的清單 | 一組 patch（這組有 4 個）的總說明：**為什麼**需要這個功能、以前誰提過、相關的 bug。Andrew Morton 收 patch 時把它併進第一個 patch 的 commit message 裡 |
| **這個 patch 的說明** | `This patch (of 4):` 之後 | 這一個 patch 做了什麼、行為細節、已知的限制 |
| **致謝** | `Based on patches by Meredydd Luff.` | 根據別人的舊 patch 改寫時要寫明 |
| **trailer** | 1 個作者的 Signed-off-by、13 個 Cc、2 個收的人的 Signed-off-by | 見下面 |

trailer 的路徑：作者 David Drysdale 簽名 → 副本寄給 13 個相關的人（系統呼叫、安全、man page 的維護者，例如 Michael Kerrisk 是 man page 維護者、Kees Cook 管安全加固）→ Andrew Morton 收進他的 `-mm` 樹並簽名 → Linus Torvalds 合進主線並簽名。**每經過一個人的手就多一個 Signed-off-by**，所以從 trailer 讀得出這個 patch 走了哪條路。

### 3. 逐句讀

**系列說明**

| 原文 | 中文 |
|---|---|
| This patchset adds execveat(2) for x86, and is derived from Meredydd Luff's patch from Sept 2012. | 這組 patch 替 x86 加上 `execveat(2)`，是從 Meredydd Luff 2012 年 9 月的 patch 改來的。 |
| The primary aim of adding an execveat syscall is to allow an implementation of fexecve(3) that does not rely on the /proc filesystem, at least for executables (rather than scripts). | 加 `execveat` 的主要目的，是讓 `fexecve(3)` 可以不靠 `/proc` 檔案系統來實作——至少對執行檔（不是腳本）是這樣。 |
| The current glibc version of fexecve(3) is implemented via /proc, which causes problems in sandboxed or otherwise restricted environments. | 目前 glibc 的 `fexecve(3)` 是透過 `/proc` 實作的，這在沙箱或其他受限制的環境裡會出問題。 |
| Given the desire for a /proc-free fexecve() implementation, HPA suggested that an execveat(2) syscall would be an appropriate generalization. | 既然大家想要一個不用 `/proc` 的 `fexecve()`，HPA（H. Peter Anvin）建議：做一個 `execveat(2)` 系統呼叫，會是恰當的一般化做法。 |
| Also, having a new syscall means that it can take a flags argument without back-compatibility concerns. | 另外，開一個新的系統呼叫，就能加一個旗標參數，不必擔心向下相容。 |
| The current implementation just defines the AT_EMPTY_PATH and AT_SYMLINK_NOFOLLOW flags, but other flags could be added in future. | 目前只定義了 `AT_EMPTY_PATH` 和 `AT_SYMLINK_NOFOLLOW` 兩個旗標，但以後可以再加別的（例如跟新的命名空間有關的）。 |
| Related history: … | 相關的歷史：有人發現 `fexecve()` 在 chroot 環境裡大概會失敗；Debian 有個 bug 要求在 man page 寫明它需要 `/proc`，「免得別人白費時間」；Red Hat 有個 bug 是做過 `setuid()` 的行程因為碰不到 `/proc/self/fd` 而不能 `fexecve()`（這個已經修好了）。 |

**這個 patch 的說明**

| 原文 | 中文 |
|---|---|
| Add a new execveat(2) system call. | 新增 `execveat(2)` 系統呼叫。（祈使句，跟標題同一個語氣） |
| execveat() is to execve() as openat() is to open(): it takes a file descriptor that refers to a directory, and resolves the filename relative to that. | `execveat()` 之於 `execve()`，就像 `openat()` 之於 `open()`：它拿一個指向目錄的檔案描述符，檔名從那個目錄算起。 |
| In addition, if the filename is empty and AT_EMPTY_PATH is specified, execveat() executes the file to which the file descriptor refers. | 另外，檔名是空字串而且指定了 `AT_EMPTY_PATH` 時，`execveat()` 執行的就是那個 fd 本身指向的檔案。 |
| This replicates the functionality of fexecve(), which is a system call in other UNIXen, but in Linux glibc it depends on opening "/proc/self/fd/<fd>". | 這就是 `fexecve()` 的功能；它在別的 Unix 上是系統呼叫，但在 Linux 的 glibc 裡要靠打開 `/proc/self/fd/<fd>`（所以需要掛載 `/proc`）。 |
| The filename fed to the executed program as argv[0] … will be of the form "/dev/fd/<fd>" … or "/dev/fd/<fd>/<filename>", effectively reflecting how the executable was found. | 交給被執行程式當 `argv[0]` 的檔名（或交給直譯器的腳本名），會是 `/dev/fd/<fd>`（檔名空的時候）或 `/dev/fd/<fd>/<檔名>` 這種形式，等於反映出「這個執行檔是怎麼找到的」。 |
| This does however mean that execution of a script in a /proc-less environment won't work; also, script execution via an O_CLOEXEC file descriptor fails. | 不過這也表示：在沒有 `/proc` 的環境裡執行腳本會失敗；透過設了 `O_CLOEXEC` 的 fd 執行腳本也會失敗（exec 之後那個 fd 已經關了，直譯器打不開腳本）。 |

- 最後一句接回第 1 週：腳本要靠直譯器**再打開一次**腳本檔（第 6 段 ¶3 的 `argv` 改寫，腳本路徑就是 `/dev/fd/<fd>`），而 `/dev/fd` 是連到 `/proc/self/fd` 的。這就是 `execveat` 說「至少對執行檔」的原因。
- `X is to Y as A is to B`（X 之於 Y，就像 A 之於 B）：英文說明新介面最常用的類比句型。
- `This does however mean that …`：`does` 是強調，「不過這**確實**表示……」——commit message 講限制時常用。

### 4. 對照程式碼

[`fs/exec.c`](https://github.com/torvalds/linux/blob/51f39a1f0cea1cacf8c787f652f26dfee9611874/fs/exec.c) 新增的系統呼叫入口（縮排照 kernel 風格重排；GPL）：

```c
SYSCALL_DEFINE5(execveat,
		int, fd, const char __user *, filename,
		const char __user *const __user *, argv,
		const char __user *const __user *, envp,
		int, flags)
{
	int lookup_flags = (flags & AT_EMPTY_PATH) ? LOOKUP_EMPTY : 0;

	return do_execveat(fd,
			   getname_flags(filename, lookup_flags, NULL),
			   argv, envp, flags);
}
```

- `SYSCALL_DEFINE5` 定義一個 5 個參數的系統呼叫；比 `execve` 多了最前面的 `fd` 和最後面的 `flags`。
- 只做一件事：有 `AT_EMPTY_PATH` 就允許空檔名（`LOOKUP_EMPTY`），然後交給共用的 `do_execveat()`——`execve` 也改成走同一條路，所以第 1 週講的 `linux_binprm`、輪流問格式處理器，兩個系統呼叫完全共用。

### 5. 生字

| 字 | 這裡的意思 |
|---|---|
| patchset | 一組 patch |
| derive (be derived from) | 從……衍生、改來 |
| aim | 目的 |
| rely on | 依賴 |
| sandboxed | 在沙箱裡的 |
| restricted | 受限制的 |
| generalization | 一般化（把特例推廣成通用的做法） |
| back-compatibility（backward compatibility） | 向下相容 |
| replicate | 複製、重現（功能） |
| effectively | 實際上、等於 |
| reflect | 反映 |

還有不認得的字，寫進 [`small-project/lwn-w01-how-programs-run/README.md`〈生字〉](../small-project/lwn-w01-how-programs-run/README.md#生字)。
