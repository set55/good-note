# `objdump` 能不能代替 `ldd` 找出 ELF 的依賴庫？—— 讀需求單 vs 請載入器實際跑一次

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜第 ① 站第 1 課・延伸提問
> 日期：2026-09-23
> 情境：第 ① 站第 1 課的延伸提問。剛學完〈三個名字很像的檔案〉（`ld`／`ld-linux-x86-64.so.2`／`libc.so.6`）後，
> 問 `objdump` 能不能取代 `ldd`
> 適用範圍：實測本機 Ubuntu 24.04、x86-64、glibc 2.39、GNU binutils 2.42（`objdump`）；所有輸出都是本機實際執行結果
> 對應檔案：跨架構實驗用的 `busybox`、`libc.so` 從 OpenWrt 路由器（24.10.2，aarch64）複製到 scratchpad，不入 git
> 相關：[hello.c怎麼變成能跑的程式](./hello.c怎麼變成能跑的程式-編譯的四個階段.md) 第十節、
> [ELF的interpreter是什麼](./ELF的interpreter是什麼-動態載入器與井字號驚嘆號.md)、
> [readelf完整選項參考](./readelf完整選項參考.md)

**一句話結論：只能取代一半。`objdump -p` 讀的是執行檔裡 `ld` 寫下的「需求單」（`NEEDED`），只有**直接**依賴、
只有名字、不知道檔案在哪、也不知道找不找得到；`ldd` 則是**請動態載入器實際模擬載入一次**，
得到完整的依賴樹（含間接依賴）、實際路徑、找不到的會標 `not found`。
反過來，`objdump`／`readelf` 不執行任何東西，所以檢查來路不明或別的架構的檔案時，只有它們能用；
其中 `readelf -d` 更可靠——路由器上那種剝掉區段標頭的檔案，`objdump -p` 會看不到 `NEEDED`。**

---

## 一、先看差多少：`curl` 的例子

```
$ objdump -p /usr/bin/curl | grep NEEDED
  NEEDED               libcurl.so.4
  NEEDED               libz.so.1
  NEEDED               libc.so.6

$ ldd /usr/bin/curl | wc -l
33
$ ldd /usr/bin/curl
	linux-vdso.so.1 (0x00007737cc745000)
	libcurl.so.4 => /lib/x86_64-linux-gnu/libcurl.so.4 (0x00007737cc619000)
	libz.so.1 => /lib/x86_64-linux-gnu/libz.so.1 (0x00007737cc5fd000)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x00007737cc200000)
	libnghttp2.so.14 => /lib/x86_64-linux-gnu/libnghttp2.so.14 (0x00007737cc5d2000)
	libssl.so.3 => /lib/x86_64-linux-gnu/libssl.so.3 (0x00007737cc460000)
	...（中間省略，共 33 行）
	/lib64/ld-linux-x86-64.so.2 (0x00007737cc747000)
	...
```

3 個 vs 33 行。差在哪裡：

| | `objdump -p`（或 `readelf -d`） | `ldd` |
|---|---|---|
| 列出什麼 | 只有**這個檔案自己**的 `NEEDED`（直接依賴） | 整棵依賴樹：直接依賴 **＋依賴的依賴**（間接依賴） |
| 名字 → 路徑 | 只有名字 `libcurl.so.4` | 解析成實際路徑 `/lib/x86_64-linux-gnu/libcurl.so.4` |
| 找不到的函式庫 | 看不出來，照樣列名字 | 標成 `not found` |
| 其他項目 | 沒有 | 還會列出 `linux-vdso.so.1`（核心直接塞進行程的虛擬函式庫，磁碟上沒有這個檔）與載入器本身 |
| 位址 | 沒有 | 括號裡是這次模擬載入的位址，每次都不一樣，沒有意義 |
| 會不會執行東西 | **不會**，只讀檔案 | **會**請動態載入器跑起來（見第三節） |

那 30 個多出來的是哪來的？例如 `libssl.so.3`：`curl` 自己沒有要它，是 `libcurl.so.4` 要的：

```
$ objdump -p /lib/x86_64-linux-gnu/libcurl.so.4 | grep NEEDED | wc -l
14
```

每個 `.so` 也有自己的需求單。`objdump` 只讀你給它的那一個檔案，**不會自己往下追**；
要用 `objdump` 得到完整清單，就得自己對每一個依賴再跑一次，還得自己知道每個名字對應到哪個路徑。

> 課後討論：[第七節第 1 章〈`linux-vdso.so.1` 是什麼：核心塞進每個行程的小函式庫〉](#1-linux-vdsoso1-是什麼核心塞進每個行程的小函式庫)

---

## 二、為什麼會差這麼多：兩者看的是不同時間點

套用〈三個名字很像的檔案〉那個比喻：

- **`objdump -p` 是在讀施工單。** `NEEDED libc.so.6` 這一行是 `ld` 在**連結時**寫進檔案的。施工單上只寫
  「要 libc.so.6」，沒寫倉庫在哪條街，也沒寫 libc 自己又要什麼。
- **`ldd` 是請工頭實際走一趟。** 誰去找檔案、決定路徑、再讀每個 `.so` 的需求單往下追？就是**執行時**的動態載入器
  `ld-linux-x86-64.so.2`。`ldd` 本身不會做這件事，它把工作交給載入器。

證據：`ldd` 根本不是一支編譯過的程式，而是 shell 腳本：

```
$ file /usr/bin/ldd
/usr/bin/ldd: Bourne-Again shell script, ASCII text executable

$ grep -n LD_TRACE /usr/bin/ldd
103:add_env="LD_TRACE_LOADED_OBJECTS=1 LD_WARN=$warn LD_BIND_NOW=$bind_now"
```

它做的事是：設一個環境變數 `LD_TRACE_LOADED_OBJECTS=1`，再啟動載入器處理你的程式。
載入器看到這個變數，就照常把依賴一個個找出來、載入，**但在跳進 `main` 之前停下來**，改成把清單印出來。
所以下面三個寫法的輸出一模一樣：

```
$ ldd /usr/bin/curl
$ LD_TRACE_LOADED_OBJECTS=1 /usr/bin/curl                 ← 直接設變數跑程式
$ /lib64/ld-linux-x86-64.so.2 --list /usr/bin/curl        ← 直接叫載入器
	linux-vdso.so.1 (0x...)
	libcurl.so.4 => /lib/x86_64-linux-gnu/libcurl.so.4 (0x...)
	...
```

這也解釋了表格裡每一個差異：路徑、`not found`、間接依賴，全都是**搜尋**的結果，
而搜尋是載入器在執行時才做的事；需求單上本來就沒有這些資訊。

---

## 三、`ldd` 會執行東西：這是它的代價

因為 `ldd` 要靠載入器跑起來，`man ldd` 的 Security 一節特別警告：

> in some circumstances (e.g., where the program specifies an ELF interpreter other than ld-linux.so),
> some versions of ldd may attempt to obtain the dependency information by attempting to directly execute the program

意思是：如果一個執行檔在 interpreter 欄位寫的**不是**正常的 `ld-linux`，而是攻擊者自己寫的程式，
那麼對它跑 `ldd`，就可能執行到攻擊者的程式碼。本機的 `ldd` 腳本會先用 `--verify` 檢查載入器
（`/usr/bin/ldd` 第 159 行），但 man page 的建議仍然是：**對不信任的檔案，不要用 `ldd`**，改用 `objdump -p` 或 `readelf -d`。
（這個攻擊本機未實測。）

---

**上面「攻擊者寫在 interpreter 欄位的程式會被執行」：本機的 `ldd` 到底會不會照 `INTERP` 啟動載入器？**

> 2026-10-24 提問：「ldd 之所以不安全，不就是因為他會看執行檔的 interpreter 路徑去啟動它嗎？」（上一段的說法）

**要看 `ldd` 的版本，本機（glibc 2.39）不會。** 上一段只引了 man page 的前半句，沒講清楚是哪些版本。`man ldd` 的 Security 一節接著寫：

> (Before glibc 2.27, the upstream ldd implementation did this for example, although most distributions provided a modified version that did not.)

也就是說，「直接執行程式」是**舊版 `ldd`** 的做法：它在設好 `LD_TRACE_LOADED_OBJECTS=1` 之後直接跑 `./程式`，`execve` 由核心照檔案的 `INTERP` 啟動載入器——`INTERP` 寫什麼就跑什麼，這才是那個攻擊。本機的 `ldd` 腳本不這樣做，它只用自己清單裡的**本機載入器**，把檔案當成參數交給它：

```sh
$ grep -n 'RTLDLIST=\|verify\|try_trace "\$RTLD"' /usr/bin/ldd
29:RTLDLIST="/lib/ld-linux.so.2 /lib64/ld-linux-x86-64.so.2 /libx32/ld-linux-x32.so.2"
159:	  verify_out=`${rtld} --verify "$file"`
176:      try_trace "$RTLD" "$file" || result=1
```

第 159 行先問清單裡的每個載入器「你處理得了這個檔案嗎」（`--verify`）；第 176 行再用**答應的那個載入器**去跑（`try_trace` 會加上 `LD_TRACE_LOADED_OBJECTS=1`），等於執行 `LD_TRACE_LOADED_OBJECTS=1 /lib64/ld-linux-x86-64.so.2 ./程式`。檔案裡的 `INTERP` 寫什麼，根本沒被拿來啟動。

**實驗：`INTERP` 指向不存在的檔案，`ldd` 照樣列得出來。** 用第 1 課的 `hello.c`（檔案：[`hello.c`](../small-project/s1-01-hello-compile/hello.c)）：

```c
#include <stdio.h>

#define GREETING "hello, world"

int main(void)
{
    printf("%s\n", GREETING);
    return 0;
}
```

連結時用 `-Wl,--dynamic-linker=…` 把 `INTERP` 改成不存在的路徑（跟 [interpreter 筆記第五節](./ELF的interpreter是什麼-動態載入器與井字號驚嘆號.md#五直譯器不存在時明明有檔案卻說找不到)同一個做法），再分別直接執行和用 `ldd`（2026-10-24 本機實測）：

```text
$ gcc hello.c -o hello_badinterp -Wl,--dynamic-linker=/lib64/nope.so.2
$ readelf -l hello_badinterp | grep interpreter
      [Requesting program interpreter: /lib64/nope.so.2]
$ ./hello_badinterp
(eval):1: no such file or directory: ./hello_badinterp      ← 核心照 INTERP 找 /lib64/nope.so.2，找不到（開頭是 shell 的名字，實測是在腳本裡跑的）
$ ldd ./hello_badinterp
	linux-vdso.so.1 (0x000079d93e1b7000)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x000079d93de00000)
	/lib64/nope.so.2 => /lib64/ld-linux-x86-64.so.2 (0x000079d93e1b9000)   ← 用的是本機的載入器
```

直接執行會失敗，因為核心真的照 `INTERP` 去找載入器；`ldd` 卻成功，最後一行 `/lib64/nope.so.2 => /lib64/ld-linux-x86-64.so.2` 寫明了：需求的是 `nope.so.2`，實際上場的是本機載入器。如果本機 `ldd` 是照 `INTERP` 啟動，這裡就會跟直接執行一樣失敗。

這也解釋了下面 ARM 的 `busybox` 為什麼印 `not a dynamic executable`：`ldd` 根本沒去找 ARM 的載入器 `ld-musl-aarch64.so.1`，而是拿本機清單裡的 x86-64 載入器去 `--verify`，全部說「處理不了」。

那為什麼還是說「不要對不信任的檔案用 `ldd`」？因為 `ldd` 的行為**隨版本與發行版而不同**（man page 的「some versions」），你不一定知道眼前這台機器的 `ldd` 是哪一種；而且就算是本機這種，它仍然是讓載入器真的去打開、映射檔案和它要的函式庫。只讀檔案的 `objdump -p`／`readelf -d` 不管哪個版本都不會執行任何東西。

*（追問補充結束，以下回到主線）*

---

另外還有兩種情況，`ldd` 根本不能用、只能靠 `objdump`／`readelf`：

- **別的架構的檔案**：本機的載入器沒辦法處理別的架構，`ldd` 給不出結果，而且**錯誤訊息會誤導人**。
  實測：從 OpenWrt 路由器（aarch64，musl）複製 `/bin/busybox` 回本機（2026-09-23）：

```
$ file busybox
busybox: ELF 64-bit LSB executable, ARM aarch64, ..., dynamically linked, interpreter /lib/ld-musl-aarch64.so.1, no section header

$ ldd ./busybox
	not a dynamic executable            ← 錯！file 明明說 dynamically linked，只是本機載入器處理不了 ARM
$ ./busybox
exec format error: ./busybox            ← 直接執行：核心拒絕（見 ELF 筆記的 ENOEXEC）

$ readelf -d busybox | grep NEEDED      ← 只讀檔案，照樣看得到
 0x0000000000000001 (NEEDED)             Shared library: [libgcc_s.so.1]
 0x0000000000000001 (NEEDED)             Shared library: [libc.so]
```

  注意這裡用的是 `readelf -d`，不是 `objdump -p`——原因見下一段。

- **靜態連結的檔案**：兩者都會告訴你「沒有依賴」，只是說法不同：

```
$ ldd hs                          （hs 是用 gcc -static 編出來的）
	not a dynamic executable
$ objdump -p hs | grep -c NEEDED
0
```

**陷阱：`objdump -p` 在「剝掉區段標頭」的檔案上看不到 `NEEDED`。** 同一支 `busybox`：

```
$ objdump -p busybox | grep NEEDED
（沒有輸出——只印出了 Program Header）

$ readelf -S busybox
There are no sections in this file.
```

OpenWrt 為了省空間，連區段標頭（section header）都剝掉了（`file` 顯示 `no section header`）。
`objdump -p` 是透過**區段標頭**找到 `.dynamic` 區段的，區段標頭沒了就找不到；
`readelf -d` 則是透過**程式標頭**的 `DYNAMIC` 那一項找到同一份資料，所以照樣讀得到。
這正是 [ELF 是什麼](./ELF是什麼-可執行與可連結格式的兩種視角.md) 講的兩種視角：區段是給連結器看的、可以丟；
程式標頭是給核心與載入器看的，**丟了程式就跑不起來，所以一定還在**。
**要檢查的檔案可能被剝過（嵌入式裝置、路由器韌體）時，用 `readelf -d`。**

---

## 四、找不到函式庫時，兩者各看到什麼

自己做一個函式庫，連結完再讓它找不到（兩個檔案當初沒有保存，這是重建版，2026-09-24 重新實測，輸出與下面一致）。

`foo.c`：函式庫的內容，只有一個函式。

```c
int foo(void)
{
    return 42;
}
```

`main.c`：呼叫 `foo()` 的程式。第 3 行是宣告，告訴編譯器 `foo` 在別處、回傳 `int`。

```c
#include <stdio.h>

int foo(void);

int main(void)
{
    printf("%d\n", foo());
    return 0;
}
```

`-shared` 是「做成共享函式庫（`.so`）」，`-fPIC` 是「產生不管被載入到哪個位址都能執行的程式碼」（共享函式庫每次載入的位址不同，所以需要）；
`-lfoo` 是「連結名叫 `libfoo.so` 的函式庫」（`-l` 後面的名字會自動補上 `lib` 前綴與 `.so` 副檔名）。
這幾個 gcc 選項的完整說明見 `man gcc`（Link Options、Code Gen Options）。


```
$ gcc -shared -fPIC foo.c -o libfoo.so      # 做一個共享函式庫
$ gcc main.c -L. -lfoo -o app               # 連結時用 -L. 告訴 ld 去目前目錄找
$ LD_LIBRARY_PATH=. ./app                   # 執行時也告訴載入器去目前目錄找
42

$ objdump -p app | grep NEEDED              # 需求單：看不出有問題
  NEEDED               libfoo.so
  NEEDED               libc.so.6

$ ldd ./app                                 # 請載入器實際找：找不到
	linux-vdso.so.1 (0x00007c775b07b000)
	libfoo.so => not found
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x00007c775ae00000)
	/lib64/ld-linux-x86-64.so.2 (0x00007c775b07d000)

$ ./app                                     # 實際執行：跟 ldd 說的一樣
./app: error while loading shared libraries: libfoo.so: cannot open shared object file: No such file or directory
```

這個實驗再一次把兩個時間點分開：

- 連結時 `ld` 找得到 `libfoo.so`（因為有 `-L.`），所以連結成功，需求單上寫了 `libfoo.so`。
- 執行時載入器**不知道** `-L.` 這回事，那個選項只給 `ld` 看，沒有寫進執行檔。載入器只去它自己的預設路徑找，所以找不到。
- 錯誤訊息開頭的 `error while loading shared libraries` 就是載入器發出的，跟 `ldd` 的 `not found` 是同一件事。

**所以要回答「這支程式在這台機器上能不能跑」，要用 `ldd`；`objdump` 答不了這個問題。**

---

## 五、怎麼選

| 你想知道的 | 用什麼 |
|---|---|
| 這支程式在**這台機器**上跑不跑得起來、缺哪個 `.so` | `ldd`（要找 `not found`） |
| 這支程式**自己**宣告要哪些函式庫 | `objdump -p \| grep NEEDED` 或 `readelf -d \| grep NEEDED` |
| 檔案來路不明，不想冒執行的風險 | `readelf -d`（或 `objdump -p`） |
| 別的架構的檔案、路由器／嵌入式韌體裡的檔案 | `readelf -d`（區段標頭常被剝掉，`objdump -p` 可能看不到） |
| 需要的 glibc 符號版本（例如 `GLIBC_2.34`） | `objdump -p` 的 `Version References` 段、`readelf -V`（見第 1 課筆記第九節） |

`readelf -d` 跟 `objdump -p` 讀的是同一份資料（動態區段），但找到它的路徑不同：`objdump -p` 靠區段標頭，
`readelf -d` 靠程式標頭。一般檔案兩者結果一樣；**區段標頭被剝掉的檔案只有 `readelf -d` 讀得到**（第三節實測）。
`readelf` 的全部選項見 [readelf完整選項參考](./readelf完整選項參考.md)。

---

## 六、本篇用到的工具選項

### `ldd`：全部選項（`ldd --help` 實測，共 6 個，全列）

```
ldd [選項]... 檔案...
```

| 選項 | 作用 |
|---|---|
| `--help` | 印出說明後結束 |
| `--version` | 印出版本（本機 `ldd (Ubuntu GLIBC 2.39-0ubuntu8.9) 2.39`，版本就是 glibc 的版本） |
| `-d`, `--data-relocs` | 額外做資料的重定位，並回報缺少的符號（只對執行檔有效） |
| `-r`, `--function-relocs` | 資料與函式的重定位都做，回報缺少的符號與函式 |
| `-u`, `--unused` | 列出「寫在需求單上卻沒用到」的直接依賴（`ldd -u /usr/bin/curl` 沒有輸出，代表每個都有用到） |
| `-v`, `--verbose` | 印出全部資訊，包括每個函式庫需要的符號版本 |

相關的環境變數：`LD_TRACE_LOADED_OBJECTS=1`（`ldd` 背後用的機制，見第二節）；
`LD_DEBUG` 的全部選項見 [第 1 課筆記第十節](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#十三個名字很像的檔案ldld-linux-x86-64so2libcso6)。

### `objdump`：「顯示什麼」這一組全部列出

```
objdump <選項> <檔案>...
```

`objdump --help` 把選項分成兩組：
- **第一組「至少要給一個」**：決定**顯示什麼**，每一個都是一種功能。下表**全部列出（31 項）**。
- **第二組「選用」**：調整顯示的方式（例如 `-M intel` 改用 Intel 語法、`-C` 還原 C++ 名稱、`--no-show-raw-insn` 不印機器碼），
  約 40 行，有些是同一個選項的不同值，這裡**不列**，完整清單見 `objdump --help` 或 `man objdump`。

| 選項 | 顯示什麼 |
|---|---|
| `-a`, `--archive-headers` | 靜態函式庫（`.a` 封存檔）裡每個成員的檔頭 |
| `-f`, `--file-headers` | 整個檔案的檔頭摘要（架構、類型、進入點） |
| `-p`, `--private-headers` | **該格式特有的檔頭內容**：對 ELF 是程式標頭、`.dynamic`（`NEEDED` 在這裡）、版本需求。本篇的主角 |
| `-P`, `--private=OPT,...` | 該格式特有的其他內容（依格式而定，ELF 很少用） |
| `-h`, `--[section-]headers` | 區段標頭（每個 section 的名字、大小、位址） |
| `-x`, `--all-headers` | 全部檔頭，等於 `-a -f -h -p -r -t` 合在一起 |
| `-d`, `--disassemble` | 反組譯可執行的區段（第 1 課用過） |
| `-D`, `--disassemble-all` | 反組譯**所有**區段，連資料也當成指令解讀 |
| `--disassemble=<sym>` | 只反組譯某個符號（例如 `--disassemble=main`） |
| `-S`, `--source` | 反組譯時穿插原始碼（要用 `-g` 編譯） |
| `--source-comment[=<txt>]` | 同 `-S`，但原始碼那幾行前面加上註解前綴 |
| `-s`, `--full-contents` | 以十六進位傾印區段的完整內容 |
| `-Z`, `--decompress` | 顯示前先把壓縮過的區段解壓縮 |
| `-g`, `--debugging` | 除錯資訊 |
| `-e`, `--debugging-tags` | 除錯資訊，用 ctags 格式輸出 |
| `-G`, `--stabs` | 舊式的 STABS 除錯資訊（原始格式） |
| `-W`, `--dwarf[=...]` | DWARF（現代的除錯資訊格式）各區段的內容，可用字母或名稱只挑一種 |
| `-Wk`, `--dwarf=links` | 指向「獨立除錯資訊檔」的區段 |
| `-WK`, `--dwarf=follow-links` | 追進獨立的除錯資訊檔（預設） |
| `-WN`, `--dwarf=no-follow-links` | 不追進獨立的除錯資訊檔 |
| `-L`, `--process-links` | 顯示獨立除錯資訊檔裡的非除錯區段（隱含 `-WK`） |
| `--ctf[=SECTION]` | CTF（Compact Type Format，精簡型別格式）型別資訊 |
| `--sframe[=SECTION]` | SFrame（簡單堆疊框格式）資訊 |
| `-t`, `--syms` | 符號表（類似 `nm`） |
| `-T`, `--dynamic-syms` | 動態符號表（類似 `nm -D`；[第 1 課第九節](./hello.c怎麼變成能跑的程式-編譯的四個階段.md#自我測驗第-5-題延伸找不到版本符號是怎麼回事)〈自我測驗第 5 題延伸〉用來看 `GLIBC_2.34`） |
| `-r`, `--reloc` | 重定位項目（第 1 課看 `R_X86_64_PLT32 puts-0x4` 用的） |
| `-R`, `--dynamic-reloc` | 動態重定位項目（留給執行時載入器處理的那些） |
| `@<file>` | 從檔案讀選項 |
| `-v`, `--version` | 印出版本 |
| `-i`, `--info` | 列出支援的檔案格式與架構 |
| `-H`, `--help` | 印出說明 |

**文法可以問工具**：`objdump --help`、`ldd --help`、`man objdump`、`man ldd`、`man ld.so`（`LD_TRACE_LOADED_OBJECTS` 等環境變數寫在這裡）。

## 七、課後討論

課後提問的延伸內容，一個主題一章；正文被問到的地方放了連結回到這裡。

- [第 1 章](#1-linux-vdsoso1-是什麼核心塞進每個行程的小函式庫)：`linux-vdso.so.1` 是什麼：核心塞進每個行程的小函式庫

### 1. `linux-vdso.so.1` 是什麼：核心塞進每個行程的小函式庫

> 2026-11-03 課後提問：「linux-vdso.so,你知道是什麼嗎?」
> 正文出處：[第一節〈先看差多少：`curl` 的例子〉](#一先看差多少curl-的例子)比較表的「其他項目」那列——正文只用一句「核心直接塞進行程的虛擬函式庫，磁碟上沒有這個檔」帶過。
> 範圍：vDSO 屬於「使用者程式怎麼進核心」（系統呼叫的成本），正式內容在第 ⑤ 站；這裡只講到看懂 `ldd` 那一行為止。本章不出測驗題（使用者指定）。

**一句話：vDSO（virtual Dynamic Shared Object，虛擬動態共享物件）是核心在每個行程啟動時直接映射進來的一小段程式碼和資料，讓「讀時間」這類呼叫不必真的進核心。**

#### 它在哪裡：有位址、沒有檔案

`ldd` 列出它時只有位址、沒有 `=> 路徑`，因為它不是從磁碟載入的：

```text
$ ldd /bin/true
	linux-vdso.so.1 (0x000070c8ce5a4000)                      ← 只有位址，沒有檔案路徑
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x000070c8ce200000)
	/lib64/ld-linux-x86-64.so.2 (0x000070c8ce5a6000)
```

在行程的記憶體配置表裡看得到它（這裡看的是 `grep` 自己這個行程）。檔名欄是方括號、inode 是 0，表示背後沒有檔案：

```text
$ grep -E 'vdso|vvar' /proc/self/maps
7ce041fbb000-7ce041fbf000 r--p 00000000 00:00 0      [vvar]
7ce041fbf000-7ce041fc1000 r--p 00000000 00:00 0      [vvar_vclock]
7ce041fc1000-7ce041fc3000 r-xp 00000000 00:00 0      [vdso]
```

- `[vdso]`（`r-x`，可執行）：程式碼，就是那個「`.so`」。
- `[vvar]`、`[vvar_vclock]`（唯讀）：核心持續更新的資料，例如目前時間。本機核心是 `7.0.0-42-generic`，較舊的核心只有 `[vvar]` 一塊。

#### 為什麼要有它：省掉系統呼叫

有些系統呼叫只是「向核心讀一個值」，最典型的是讀現在幾點。真的進一次核心要切換特權模式、存回暫存器，成本不小。vDSO 的做法是：

1. 核心把時間相關的資料放在 `[vvar]` 那幾頁，讓每個行程都能**讀**；
2. 再給一段程式碼（`[vdso]`），在**使用者空間**直接讀那幾頁、算出結果，完全不進核心。

glibc 的 `clock_gettime()`、`gettimeofday()`、`time()` 會優先呼叫 vDSO 裡的版本。

它提供哪些函式，可以看核心套件附帶的同一份檔案 `/lib/modules/$(uname -r)/vdso/vdso64.so`（給除錯用的副本；行程執行時不會從這裡載入）：

```text
$ readelf -d /lib/modules/$(uname -r)/vdso/vdso64.so | grep SONAME
 0x000000000000000e (SONAME)             Library soname: [linux-vdso.so.1]     ← 正是 ldd 看到的名字
$ readelf -W --dyn-syms /lib/modules/$(uname -r)/vdso/vdso64.so | grep FUNC | awk '{print $8}'
clock_gettime@@LINUX_2.6
__vdso_gettimeofday@@LINUX_2.6
clock_getres@@LINUX_2.6
__vdso_clock_getres@@LINUX_2.6
gettimeofday@@LINUX_2.6
__vdso_time@@LINUX_2.6
__vdso_sgx_enter_enclave@@LINUX_2.6
__vdso_getrandom@@LINUX_2.6
time@@LINUX_2.6
__vdso_clock_gettime@@LINUX_2.6
__vdso_getcpu@@LINUX_2.6
getcpu@@LINUX_2.6
getrandom@@LINUX_2.6
```

全都是「讀時間、讀 CPU 編號、拿亂數」這類不必進核心就能完成的事（`readelf` 的選項見 [readelf完整選項參考](./readelf完整選項參考.md)）。

#### 實驗一：`strace` 看不到走 vDSO 的呼叫

`vdso_trace.c`（檔案：[`vdso_trace.c`](../small-project/s1-01-hello-compile/examples/vdso/vdso_trace.c)）：前 3 次走 glibc 的 `clock_gettime`（會經過 vDSO），後 3 次用 `syscall()` 強制發出真正的系統呼叫。

```c
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>

int main(void)
{
    struct timespec ts;
    for (int i = 0; i < 3; i++)
        clock_gettime(CLOCK_MONOTONIC, &ts);       /* 經 vDSO */
    for (int i = 0; i < 3; i++)
        syscall(SYS_clock_gettime, CLOCK_MONOTONIC, &ts); /* 強制真的系統呼叫 */
    printf("%ld.%09ld\n", (long)ts.tv_sec, ts.tv_nsec);
    return 0;
}
```

```text
$ gcc -Wall -O0 vdso_trace.c -o vdso_trace && strace -e trace=clock_gettime ./vdso_trace
clock_gettime(CLOCK_MONOTONIC, {tv_sec=17634, tv_nsec=69419419}) = 0
clock_gettime(CLOCK_MONOTONIC, {tv_sec=17634, tv_nsec=69560020}) = 0
clock_gettime(CLOCK_MONOTONIC, {tv_sec=17634, tv_nsec=69639203}) = 0
17634.069639203
+++ exited with 0 +++
```

程式呼叫了 6 次，`strace` 只看到 **3 次**——是 `syscall()` 強制的那 3 次。走 vDSO 的 3 次根本沒進核心，`strace` 攔不到（`strace` 攔的是進核心的那一刻）。

#### 實驗二：快多少

`vdso_bench.c`（檔案：[`vdso_bench.c`](../small-project/s1-01-hello-compile/examples/vdso/vdso_bench.c)）：兩種方式各做 100 萬次，算平均每次幾奈秒。

```c
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>

#define N 1000000

static double now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(void)
{
    struct timespec ts;
    double t0 = now();
    for (int i = 0; i < N; i++)
        clock_gettime(CLOCK_MONOTONIC, &ts);
    double t1 = now();
    for (int i = 0; i < N; i++)
        syscall(SYS_clock_gettime, CLOCK_MONOTONIC, &ts);
    double t2 = now();
    printf("vDSO   : %.1f ns/次\n", (t1 - t0) / N * 1e9);
    printf("syscall: %.1f ns/次\n", (t2 - t1) / N * 1e9);
    return 0;
}
```

```text
$ gcc -Wall -O0 vdso_bench.c -o vdso_bench && ./vdso_bench
vDSO   : 61.6 ns/次
syscall: 140.2 ns/次
```

本機跑三次：vDSO 53～76 ns，真的系統呼叫 140～210 ns，走 vDSO 大約快 2～4 倍（數字隨機器負載浮動，重點是比例）。

#### 回到正文：為什麼 `objdump -p` 看不到它

`curl` 的 `NEEDED` 裡沒有 `linux-vdso.so.1`：它不是連結時 `ld` 寫進需求單的，而是**核心在執行時**塞進每個行程的。`ldd` 請載入器實際走一次載入流程，所以看得到；`objdump` 只讀檔案，看不到。這也是正文第二節「兩者看的是不同時間點」的又一個例子。

---

## 自我測驗

> 參考答案寫在每題下面（2026-10-06 使用者指定）。作答時先遮住答案、自己想過再對照。

1. `objdump -p /usr/bin/curl` 只列出 3 個 `NEEDED`，`ldd` 卻列出 33 行。多出來的是哪幾類東西？為什麼 `objdump` 看不到？
   > **參考答案**【[第二節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#二為什麼會差這麼多兩者看的是不同時間點)】（2026-10-19 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   > 1. 多出來的三類：**間接依賴**（最大宗，例如 `libssl.so.3` 是 `libcurl.so.4` 要的，不是 `curl` 自己要的）、`linux-vdso.so.1`（核心提供的虛擬函式庫）、動態載入器本身。
   > 2. `objdump -p` 只讀連結時寫進 `curl` 的需求單（`NEEDED`），裡面**只有直接依賴**；`ldd` 是請載入器實際跑一次，才拿到完整清單。
   >
   > 詳細說明：`NEEDED` 放在 dynamic section，不在檔頭。另外兩類也不會出現在 `curl` 的需求單裡：vdso 是核心在執行時直接放進行程的，沒有對應的檔案；載入器的路徑寫在 `INTERP`，不在 `NEEDED`。
2. `ldd` 是怎麼得到依賴清單的？從這個機制解釋：為什麼對來路不明的執行檔用 `ldd` 有風險，`objdump -p` 卻沒有？
   > **參考答案**【[第三節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#三ldd-會執行東西這是它的代價)】（2026-10-11 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   > 1. `ldd` 讓動態載入器實際處理這支程式：載入器照常找、載入全部依賴（含間接依賴），在進 `main` 前停下來印清單。
   > 2. 風險：`ldd` 要讓載入器真的去處理這個檔案。有些版本的 `ldd`（上游 glibc 2.27 以前）直接執行程式，這時載入器由檔案的 `INTERP` 決定，攻擊者可以寫成自己的程式，跑 `ldd` 就執行了它；你不一定知道眼前的 `ldd` 是哪一種。（2026-10-24 修正：原本寫成所有 `ldd` 都照 `INTERP` 啟動；本機 glibc 2.39 的 `ldd` 只用自己清單裡的本機載入器，見第三節〈本機的 `ldd` 到底會不會照 `INTERP` 啟動載入器？〉）
   > 3. `objdump -p` 只讀檔案裡的 `NEEDED`，不啟動任何東西。
   >
   > 詳細說明：`grep -n LD_TRACE /usr/bin/ldd` 可以看到腳本裡的 `LD_TRACE_LOADED_OBJECTS=1`；直接設這個變數跑程式（`LD_TRACE_LOADED_OBJECTS=1 /usr/bin/curl`）會得到跟 `ldd` 一樣的清單。所以對來路不明的檔案要看依賴，用 `objdump -p` 或 `readelf -d`。
3. 一支程式連結時用了 `-L./lib -lfoo`，編譯成功；執行時卻出現 `error while loading shared libraries: libfoo.so`。
   用「連結時」與「執行時」分別是誰在找檔案，解釋為什麼連結找得到、執行卻找不到。這時對這支程式跑 `objdump -p` 與 `ldd`，各會顯示什麼？哪一個看得出 `libfoo.so` 找不到，為什麼？（2026-11-12 改題：原題只問「各會顯示什麼」，容易讀成列出兩者平常的輸出項目）
   > **參考答案**【[第四節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#四找不到函式庫時兩者各看到什麼)、[第二節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#二為什麼會差這麼多兩者看的是不同時間點)】（2026-10-11 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   > 1. 連結時是 **`ld`** 在找：照 `-L./lib` 找到 `libfoo.so`，在執行檔寫下 `NEEDED libfoo.so`，**只有名字、沒有路徑**。
   > 2. 執行時是**動態載入器**在找：它不知道當初的 `-L`，只找自己的預設路徑（加上 `LD_LIBRARY_PATH` 等），所以找不到。
   > 3. `objdump -p` 照樣列出 `NEEDED libfoo.so`（只讀需求單，看不出問題）；`ldd` 請載入器實際找一次，所以會**報出 `libfoo.so` 找不到**（實際印 `libfoo.so => not found`，字面不用背，講出「`ldd` 會顯示找不到」就算答到）。
   >
   > 詳細說明：執行時找函式庫的是 `ld-linux-x86-64.so.2`，搜尋順序是：執行檔裡的 `RUNPATH`、`LD_LIBRARY_PATH`、`/etc/ld.so.cache`、預設目錄（`/lib`、`/usr/lib`）。修法是在連結時加 `-Wl,-rpath,…` 把路徑寫進執行檔（這時才真的有路徑進 dynamic section，記成 `RUNPATH`），或執行時設 `LD_LIBRARY_PATH`。`error while loading shared libraries` 是載入器在真正執行時發出的；`ldd` 是請載入器「找一次、印結果」，找不到的就標 `not found`，兩者是同一件事的兩種呈現。
4. 情境題：同事傳來一支 ARM 開發板用的執行檔，問你「它需要哪些函式庫」。你在自己的 x86-64 電腦上該用哪個工具？
   用 `ldd` 會發生什麼事，為什麼？
   > **參考答案**【[第三節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#三ldd-會執行東西這是它的代價)、[第五節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#五怎麼選)】（2026-10-12 改寫成核心關鍵格式）
   >
   > 核心關鍵：
   >
   > 1. 用 **`readelf -d`**（或 `objdump -p`）看 `NEEDED`：只讀檔案、不執行，任何架構的 ELF 都讀得了。
   > 2. `ldd` 要靠**本機的 x86-64 載入器**實際載入，處理不了 ARM 的檔案，於是印出誤導人的 **`not a dynamic executable`**。
   >
   > 詳細說明：`ldd` 平常列出 vdso、間接依賴的那整套機制，都建立在「本機載入器能載入它」上面；架構不同，第一步就失敗。`objdump -p` 平常也行，但開發板上的檔案常被剝掉區段標頭，`readelf -d` 能透過程式標頭的 `DYNAMIC` 找到同一份資料，比較保險。直接執行則會看到核心的 `exec format error`。
5. （2026-10-24 追問新增）本機（glibc 2.39）的 `ldd` 會不會照執行檔的 `INTERP` 啟動載入器？把 `hello.c` 的 `INTERP` 改成不存在的路徑後，直接執行和用 `ldd` 各會怎樣、為什麼不一樣？既然本機 `ldd` 不照 `INTERP` 啟動，為什麼仍然不建議對不信任的檔案用 `ldd`？
   `hello.c`（檔案：[`hello.c`](../small-project/s1-01-hello-compile/hello.c)）：
   ```c
   #include <stdio.h>

   #define GREETING "hello, world"

   int main(void)
   {
       printf("%s\n", GREETING);
       return 0;
   }
   ```
   建檔與執行的指令（輸出不附，會洩漏答案）：
   ```sh
   gcc hello.c -o hello_badinterp -Wl,--dynamic-linker=/lib64/nope.so.2
   ./hello_badinterp
   ldd ./hello_badinterp
   ```
