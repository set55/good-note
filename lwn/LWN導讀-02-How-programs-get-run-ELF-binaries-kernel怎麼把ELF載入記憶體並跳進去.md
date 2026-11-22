# LWN 導讀第 2 週：How programs get run: ELF binaries —— kernel 怎麼把一個 ELF 檔載入記憶體、跳到第一個指令？

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜平行軌道 D（社群閱讀）・第 2 週
> 日期：2026-11-16
> 原文：David Drysdale，[How programs get run: ELF binaries](https://lwn.net/Articles/631631/)，LWN.net，2015-02-04（免費公開）。上一篇是第 1 週的 [How programs get run](https://lwn.net/Articles/630727/)（[導讀](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md)）
> 情境：第 1 週導讀預告「下週接著讀第二篇」；這篇剛好也接上第 10 課的函式指標操作表（`struct linux_binfmt`）
> 適用範圍：原文以 Linux 3.18 為準；跟 2026-11-16 主線（7.4-rc3）不同的地方整理在[第五節](#五2015-年到現在改了什麼)。本機實驗是 Ubuntu 24.04、gcc 13.3
> 對應檔案：範例在 [`small-project/lwn-w02-elf-binaries/`](../small-project/lwn-w02-elf-binaries/README.md)，會進 git

**一句話結論：ELF 處理器只看程式標頭（program header）裡的三種：`PT_LOAD` 告訴 kernel 把檔案哪幾段映射到哪裡、`PT_INTERP` 告訴它還要載入哪支動態載入器、`PT_GNU_STACK` 決定堆疊能不能執行；
清掉舊程式、映射好新程式、在堆疊頂端排好 `argc`／`argv`／`envp`／輔助向量（auxv）之後，把「回到使用者空間時的 `%rip`」改成進入點——動態連結的程式，這個進入點是 `ld.so` 的，不是你的 `main`。**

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

- **第 1 週的下半場**：第 1 週停在「格式處理器輪流問，最後幾乎都會落到 ELF」。這篇就是 ELF 處理器 `load_elf_binary()` 接手之後做的事。
- **接回第 10 課**：`struct linux_binfmt` 就是第 10 課[第七節〈函式指標與操作表〉](../c/struct與函式指標-記憶體版面與對齊、union、enum、const與操作表.md#七函式指標與操作表)講的「操作表」：一個 `struct` 裡放函式指標，每種格式填自己的 `load_binary`。這篇看的是 ELF 填進去的那一個函式。
- **接回第 1 課與 ELF 筆記**：[ELF 是什麼](../c/ELF是什麼-可執行與可連結格式的兩種視角.md)講過「連結器看區段（section）、載入器看段（segment）」；
  [ELF 的 interpreter 是什麼](../c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.md)講過 `PT_INTERP` 指向 `ld.so`。這篇是「載入器」那一側在 kernel 裡的實際做法。
- **預告**：第 ② 站第 3 課（`execve` 與程式載入）、②K-2（`execve` 在 kernel 裡的實作）、第 ③ 站（虛擬記憶體）都會再碰到。

## 二、讀之前要知道的

| 文章裡出現的 | 白話說明 | 課程裡什麼時候正式教 |
|---|---|---|
| 程式標頭表（program header table） | ELF 檔裡給**載入器**看的表，每一列是一個「段」：從檔案哪裡、映射到哪個位址、多大、權限 | 已教：[ELF 是什麼](../c/ELF是什麼-可執行與可連結格式的兩種視角.md) |
| BSS（Block Started by Symbol） | 初值是 0 的全域變數。檔案裡不必存一堆 0，只記「要多大」，載入時給全 0 的頁 | 已教：第 1 課 `size` 的 `bss` 欄 |
| `mmap` / 映射 | 把檔案的某一段「對應」到行程的位址空間，用到時才真的讀進來 | 第 ③ 站 |
| 分頁（page） | 記憶體管理的單位，x86-64 一頁 4096 byte | 第 ③ 站 |
| ASLR（Address Space Layout Randomization，位址空間配置隨機化） | 每次執行，堆疊、函式庫、PIE 程式本身放的位址都不一樣，讓攻擊者猜不到 | 已提過：[ELF 是什麼](../c/ELF是什麼-可執行與可連結格式的兩種視角.md) |
| vDSO（virtual Dynamic Shared Object，虛擬動態共享物件） | kernel 自動映射進每個行程的一小塊程式碼，讓 `gettimeofday` 這類呼叫不必真的進 kernel | 第 ② 站 |
| `struct pt_regs` | 進 kernel 時存下來的使用者暫存器；離開 kernel 時照它恢復 | 第 ② 站、②K |
| `O_CLOEXEC`、訊號處置（signal disposition） | 「`exec` 時要不要關掉這個 fd」、「收到訊號要做什麼」 | 第 ② 站 |
| LSM hook | 第 1 週[第二節](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md#二讀之前要知道的)講過：安全模組的檢查點 | 不在主線 |

## 三、分段導讀

原文分七段（第一段沒有標題）。

**總覽圖：第 2 週各段在 `execve` 裡的位置**（方框裡的【段 N-M】是下面第 N 段的第 M 步；第 1 段是開場、第 6 段講 32 位元相容、第 7 段是結語，不是步驟，所以圖上沒有）

```mermaid
flowchart TD
    W1["第 1 週：字串已經放在新堆疊最上面<br/>格式處理器問到 ELF"] --> A
    subgraph K["kernel：load_elf_binary，還在同一次 execve 裡"]
        A["檢查 ELF 標頭<br/>讀進程式標頭表<br/>【段 3-1】"] --> B["掃程式標頭<br/>找 PT_INTERP、PT_GNU_STACK<br/>【段 2、3-2】"]
        B --> C{"有 PT_INTERP？"}
        C -- "有：動態連結" --> D["讀出直譯器路徑<br/>打開 ld.so、開頭讀進 buf<br/>【段 5】"]
        C -- "沒有：靜態連結" --> E
        D --> E["清掉舊程式：殺其他執行緒、<br/>釋放舊的記憶體映射……<br/>從這裡開始失敗也回不去舊程式<br/>【段 3-3】"]
        E --> F["設定新程式：comm、訊號處置、<br/>關掉 O_CLOEXEC 的 fd<br/>【段 3-4】"]
        F --> G["記憶體：堆疊隨機移位、映射每個 PT_LOAD、<br/>BSS 補全 0 的頁、映射 vDSO<br/>有直譯器時再映射 ld.so 的 PT_LOAD<br/>【段 3-5、段 5】"]
        G --> H["換身分：commit_creds<br/>【段 3-6】"]
        H --> I["create_elf_tables：在字串下面排好<br/>auxv、envp、argv、argc<br/>【段 3-7、段 4】"]
        I --> J["start_thread：pt_regs 的 rip 設成進入點<br/>動態：ld.so 的進入點　靜態：程式的 e_entry<br/>【段 3-8、段 5】"]
    end
    J --> R(["execve 返回，回到使用者模式"])
    subgraph U["使用者空間"]
        R --> S{"動態連結？"}
        S -- "是" --> T["ld.so 的 _start：mmap 載入 libc.so.6 等函式庫、<br/>解析符號，再從 auxv 的 AT_ENTRY 找到程式進入點<br/>【段 5】"]
        T --> P["程式自己的 _start → main"]
        S -- "否" --> P
    end
```

- 看三個地方：kernel 只映射**程式本身和 `ld.so`**，`libc` 是 `ld.so` 回到使用者空間後自己載入的；「清掉舊程式」是不能回頭的那一刻；整個 kernel 方框都在同一次 `execve` 裡，`execve`「返回」就到了新程式的第一個指令。
- 函式名照原文（3.18）；現在主線「清掉舊程式」和大半的「設定新程式」都併進 `begin_new_exec()`，見[第五節](#五2015-年到現在改了什麼)。接在這張圖前面的是第 1 週[第三節的總覽圖](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md#三分段導讀)。

**1.（開頭）接上一篇**
所有格式處理器最後幾乎都會走到 ELF：腳本換成直譯器、直譯器本身就是 ELF。

**2. The ELF format：ELF 格式**
- ELF 支援在 `fs/binfmt_elf.c`，比當時的 a.out 處理器大四倍多；`load_elf_binary()` 一個函式就超過 400 行。
- 執行檔一定有**程式標頭表**。kernel 只關心三種：
  - `PT_LOAD`：一段要映射進記憶體的範圍（程式碼、資料，加上 BSS 的大小）；
  - `PT_INTERP`：還需要哪一支執行時連結器（run-time linker）；
  - `PT_GNU_STACK`：只用到一個 bit，堆疊要不要可執行。

**3. Processing ELF binaries：處理 ELF**
照順序做這幾件事（原文給的是 3.18 的函式名，現在的名字見[第五節](#五2015-年到現在改了什麼)）：
1. 檢查 ELF 標頭；程式標頭表可能不在 `buf` 的前 128 byte 裡，所以另外讀進來。
2. 掃一遍程式標頭，找 `PT_INTERP` 和 `PT_GNU_STACK`。
3. **清掉舊程式**（`flush_old_exec()`）：殺掉其他執行緒（新程式從單一執行緒開始）、訊號處理資料不再共用、清掉 POSIX 計時器、更新 `/proc/<pid>/exe`、釋放舊的記憶體映射、清掉 personality 裡跟安全有關的旗標。
4. **設定新程式**（`setup_new_exec()`）：決定能不能 core dump／被 `ptrace`（setuid 程式預設不行）、把 `comm`（`ps` 看到的名字）設成檔名、訊號處置除了「忽略」以外都恢復預設、關掉標了 `O_CLOEXEC` 的 fd。
5. **記憶體**：堆疊頂端往下隨機移一段（ASLR）、把堆疊搬到新位置、每個 `PT_LOAD` 映射進來、替 BSS 準備全 0 的頁、映射 vDSO；為了很舊的程式，可能在位址 0 放一個空頁。
6. **身分**：通知 LSM、`commit_creds()` 把新身分裝上去（setuid 在這裡生效）。
7. `create_elf_tables()` 排好堆疊（下一段）。
8. **起跑**：進 kernel 時存在 `pt_regs` 的暫存器清成 0，`start_thread()` 把存下來的指令指標改成進入點、堆疊指標改成新堆疊頂端（`bprm->p`）。`execve` 一「返回」，就回到新程式的第一個指令。

**4. Populating the stack：把堆疊排好**
- 字串（`argv`、環境變數、檔名）在第 1 週已經放在最上面了。這裡往下再放：平台字串 `"x86_64"`、16 個隨機 byte（給使用者空間的亂數產生器當種子），然後是**輔助向量（auxiliary vector，auxv）**：一串 `(id, 值)` 配對，kernel 用它告訴使用者空間「程式標頭在哪、頁多大、進入點在哪、vDSO 在哪」。
- 再往下依序是 `envp` 指標陣列（`NULL` 結尾）、`argv` 指標陣列（`NULL` 結尾）、最底下是 `argc`。新程式開始時 `%rsp` 指著 `argc`。
- 原文畫了一張完整的堆疊圖，有兩個地方是隨機的空隙；程式不需要知道空隙多大，因為從 `argc` 往上一路照指標走就找得到。[第四節 ①](#四在本機實際看一次)用自己寫的程式在本機印出同一張圖。

**5. Dynamically linked programs：動態連結的程式**
- 有 `PT_INTERP` 時，ELF 處理器讀出直譯器路徑（例如 `/lib64/ld-linux-x86-64.so.2`），打開它、把它的開頭讀進 `buf`（直譯器也必須是 ELF）。
- 映射完程式自己的段之後，`load_elf_interp()` 再映射直譯器的 `PT_LOAD`。
- **起跑位址換成直譯器的進入點**。`ld.so` 載入共享函式庫、解析符號，做完才跳到程式自己的進入點——它從 auxv 的 `AT_ENTRY` 知道在哪。

**6. Compatibility with other architectures：32 位元程式**
`fs/compat_binfmt_elf.c` 幾乎沒有自己的程式碼：它 `#include "binfmt_elf.c"`，用前置處理器把型別、常數、幾個函式換成 32 位元的版本，同一份原始碼編兩次。這是第 1 課[第二節〈前處理：`#include` 只是複製貼上〉](../c/hello.c怎麼變成能跑的程式-編譯的四個階段.md#二前處理include-只是複製貼上)的一個很極端的用法：連 `.c` 檔都可以貼進來。

**7. Epilogue：結語**
kernel 只做到「段映射好、`ld.so` 跑起來」為止，剩下的交給使用者空間。

## 四、在本機實際看一次

範例在 [`small-project/lwn-w02-elf-binaries/examples/stack/`](../small-project/lwn-w02-elf-binaries/README.md)。

`stackdump.c`（檔案：[`stackdump.c`](../small-project/lwn-w02-elf-binaries/examples/stack/stackdump.c)）利用「`argv` 陣列的正下方就是 `argc`」，從 `argv` 往高位址一路走，把堆疊上的 `argc`、`argv`、`envp`、auxv 依序印出來（auxv 的常數在 `<elf.h>`；`27`～`30` 是比較新的編號，這台的 `<elf.h>` 還沒有名字，所以直接寫數字）：

```c
#include <stdio.h>
#include <string.h>
#include <elf.h>

/* 從 argv 往上（往高位址）走，把新程式一開始堆疊上的東西依序印出來 */

static const char *at_name(unsigned long type)
{
	switch (type) {
	case AT_NULL: return "AT_NULL";
	case AT_PHDR: return "AT_PHDR";
	case AT_PHENT: return "AT_PHENT";
	case AT_PHNUM: return "AT_PHNUM";
	case AT_PAGESZ: return "AT_PAGESZ";
	case AT_BASE: return "AT_BASE";
	case AT_FLAGS: return "AT_FLAGS";
	case AT_ENTRY: return "AT_ENTRY";
	case AT_UID: return "AT_UID";
	case AT_EUID: return "AT_EUID";
	case AT_GID: return "AT_GID";
	case AT_EGID: return "AT_EGID";
	case AT_PLATFORM: return "AT_PLATFORM";
	case AT_HWCAP: return "AT_HWCAP";
	case AT_CLKTCK: return "AT_CLKTCK";
	case AT_SECURE: return "AT_SECURE";
	case AT_RANDOM: return "AT_RANDOM";
	case AT_HWCAP2: return "AT_HWCAP2";
	case AT_EXECFN: return "AT_EXECFN";
	case AT_SYSINFO_EHDR: return "AT_SYSINFO_EHDR";
	case AT_MINSIGSTKSZ: return "AT_MINSIGSTKSZ";
	case 27: return "AT_RSEQ_FEATURE_SIZE";
	case 28: return "AT_RSEQ_ALIGN";
	case 29: return "AT_HWCAP3";
	case 30: return "AT_HWCAP4";
	default: return "?";
	}
}

int main(int argc, char *argv[], char *envp[])
{
	unsigned long *sp = (unsigned long *)argv - 1;	/* argc 就在 argv 陣列的正下方 */
	char **p;
	unsigned long *aux;

	printf("%p: argc = %lu\n", (void *)sp, *sp);
	for (p = argv; *p; p++)
		printf("%p: argv[%td] = %p \"%s\"\n", (void *)p, p - argv, (void *)*p, *p);
	printf("%p: argv[%td] = NULL\n", (void *)p, p - argv);
	for (p = envp; *p; p++)
		printf("%p: envp[%td] = %p \"%s\"\n", (void *)p, p - envp, (void *)*p, *p);
	printf("%p: envp[%td] = NULL\n", (void *)p, p - envp);

	for (aux = (unsigned long *)(p + 1); ; aux += 2) {
		printf("%p: %-20s (%2lu) = 0x%lx", (void *)aux, at_name(aux[0]), aux[0], aux[1]);
		if (aux[0] == AT_PLATFORM || aux[0] == AT_EXECFN)
			printf(" -> \"%s\"", (char *)aux[1]);
		if (aux[0] == AT_RANDOM)
			printf(" -> 16 個隨機 byte");
		putchar('\n');
		if (aux[0] == AT_NULL)
			break;
	}
	(void)argc;
	return 0;
}
```

準備（編一個動態連結版、一個靜態連結版）：

```sh
gcc -Wall -Wextra stackdump.c -o stackdump                  # 動態連結（預設是 PIE）
gcc -Wall -Wextra -static stackdump.c -o stackdump-static   # 靜態連結，沒有 PT_INTERP
```

**① 新程式一開始的堆疊：`argc` → `argv` → `envp` → auxv，由低往高**

```sh
env -i ENVVAR1=1 ENVVAR2=2 ./stackdump zero one two   # env -i 清空環境，只給兩個變數，跟原文的圖一樣
```

```text
0x7ffc2592ae60: argc = 4
0x7ffc2592ae68: argv[0] = 0x7ffc2592bfbf "./stackdump"
0x7ffc2592ae70: argv[1] = 0x7ffc2592bfcb "zero"
0x7ffc2592ae78: argv[2] = 0x7ffc2592bfd0 "one"
0x7ffc2592ae80: argv[3] = 0x7ffc2592bfd4 "two"
0x7ffc2592ae88: argv[4] = NULL
0x7ffc2592ae90: envp[0] = 0x7ffc2592bfd8 "ENVVAR1=1"
0x7ffc2592ae98: envp[1] = 0x7ffc2592bfe2 "ENVVAR2=2"
0x7ffc2592aea0: envp[2] = NULL
0x7ffc2592aea8: AT_SYSINFO_EHDR      (33) = 0x7d5ad148a000
0x7ffc2592aeb8: AT_MINSIGSTKSZ       (51) = 0xe30
0x7ffc2592aec8: AT_HWCAP             (16) = 0xbfebfbff
0x7ffc2592aed8: AT_PAGESZ            ( 6) = 0x1000
0x7ffc2592aee8: AT_CLKTCK            (17) = 0x64
0x7ffc2592aef8: AT_PHDR              ( 3) = 0x594b771b5040
0x7ffc2592af08: AT_PHENT             ( 4) = 0x38
0x7ffc2592af18: AT_PHNUM             ( 5) = 0xd
0x7ffc2592af28: AT_BASE              ( 7) = 0x7d5ad148c000
0x7ffc2592af38: AT_FLAGS             ( 8) = 0x0
0x7ffc2592af48: AT_ENTRY             ( 9) = 0x594b771b6080
0x7ffc2592af58: AT_UID               (11) = 0x3e8
0x7ffc2592af68: AT_EUID              (12) = 0x3e8
0x7ffc2592af78: AT_GID               (13) = 0x3e8
0x7ffc2592af88: AT_EGID              (14) = 0x3e8
0x7ffc2592af98: AT_SECURE            (23) = 0x0
0x7ffc2592afa8: AT_RANDOM            (25) = 0x7ffc2592b019 -> 16 個隨機 byte
0x7ffc2592afb8: AT_HWCAP2            (26) = 0x2
0x7ffc2592afc8: AT_EXECFN            (31) = 0x7ffc2592bfec -> "./stackdump"
0x7ffc2592afd8: AT_PLATFORM          (15) = 0x7ffc2592b029 -> "x86_64"
0x7ffc2592afe8: AT_RSEQ_FEATURE_SIZE (27) = 0x21
0x7ffc2592aff8: AT_RSEQ_ALIGN        (28) = 0x40
0x7ffc2592b008: AT_NULL              ( 0) = 0x0
```

- 第 1～9 行：每一格 8 byte、位址一路變大。`argc` 在最低的位址，往上是 `argv` 指標陣列（`NULL` 結尾）、`envp` 指標陣列（`NULL` 結尾）——就是原文那張圖的順序。這裡的 `argc` 是 4，因為 `argv[0]` 是 `./stackdump`（原文的例子把 `argv[0]` 設成 `zero`，所以它是 3）。
- 指標指去的字串都在 `0x7ffc2592bf..` 那一帶，比 auxv 還高——第 1 週講的「字串先複製到堆疊最頂端」。
- auxv 每一項 16 byte（`id` 8 byte＋值 8 byte），到 `AT_NULL` 結束。值用十六進位印：`AT_PAGESZ` `0x1000` 就是 4096、`AT_UID` `0x3e8` 就是 1000、`AT_PHENT` `0x38` 就是 56（一個 64 位元程式標頭的大小），跟原文的數字一樣。
- `AT_RANDOM`、`AT_PLATFORM` 指去的 `0x7ffc2592b019`、`0x7ffc2592b029` 在 auxv 上面一點點、字串區下面——原文說的「放不進 8 byte 的東西先推上去」。
- 跟原文（2015）比，多了 `AT_MINSIGSTKSZ`、`AT_HWCAP2`、`AT_RSEQ_FEATURE_SIZE`、`AT_RSEQ_ALIGN`，見[第五節](#五2015-年到現在改了什麼)。

圖一：把上面的輸出畫成堆疊（位址取自上面那次執行，高位址在上）：

```text
 高位址
 0x7ffc2592bfec  "./stackdump\0"  ◀── AT_EXECFN
 0x7ffc2592bfe2  "ENVVAR2=2\0"    ◀── envp[1]
 0x7ffc2592bfd8  "ENVVAR1=1\0"    ◀── envp[0]
 0x7ffc2592bfcb  "zero\0" "one\0" "two\0"  ◀── argv[1..3]
 0x7ffc2592bfbf  "./stackdump\0"  ◀── argv[0]
        ⋮        （隨機空隙）
 0x7ffc2592b029  "x86_64\0"       ◀── AT_PLATFORM
 0x7ffc2592b019  16 個隨機 byte    ◀── AT_RANDOM
        ⋮
 ┌──────────────────────────────┐
 │ 0x7ffc2592b008  AT_NULL, 0     │ ┐
 │        ⋮       （共 22 對）    │ │ 輔助向量 auxv
 │ 0x7ffc2592aea8  AT_SYSINFO_EHDR│ ┘
 ├──────────────────────────────┤
 │ 0x7ffc2592aea0  NULL           │ ┐
 │ 0x7ffc2592ae98  envp[1]        │ │ envp 指標陣列
 │ 0x7ffc2592ae90  envp[0]        │ ┘
 ├──────────────────────────────┤
 │ 0x7ffc2592ae88  NULL           │ ┐
 │ 0x7ffc2592ae68  argv[0..3]     │ │ argv 指標陣列
 ├──────────────────────────────┤ ┘
 │ 0x7ffc2592ae60  argc = 4       │ ◀── 新程式開始時 %rsp 指這裡
 └──────────────────────────────┘
 低位址
```

重點：「表」（`argc`、兩個指標陣列、auxv）在下面，「表指去的資料」（字串、隨機 byte）在上面；中間的空隙大小每次不同，但程式從 `%rsp` 往上照指標走就全部找得到。

> 課後討論：[第九節第 1 章〈堆疊往下長、程式往上讀：kernel 排初始堆疊跟組合語言的 `%rsp` 往下減不衝突〉](#1-堆疊往下長程式往上讀kernel-排初始堆疊跟組合語言的-rsp-往下減不衝突)

**② 靜態連結：沒有 `ld.so`，`AT_BASE` 是 0**

```sh
env -i ./stackdump-static | grep -E "argc|AT_PHDR |AT_BASE|AT_ENTRY"   # 只挑跟載入位址有關的幾行
```

```text
0x7fff35608ad0: argc = 1
0x7fff35608b40: AT_PHDR              ( 3) = 0x400040
0x7fff35608b70: AT_BASE              ( 7) = 0x0
0x7fff35608b90: AT_ENTRY             ( 9) = 0x401790
```

- `AT_BASE` 是直譯器（`ld.so`）被載入的位址；靜態連結沒有 `PT_INTERP`，所以是 0。① 的動態版是 `0x7d5ad148c000`。
- 靜態版不是 PIE，`AT_PHDR`、`AT_ENTRY` 就是 `readelf` 寫的固定位址（③ 的 `Entry point 0x401790`）；① 的動態版是 PIE，`AT_ENTRY` `0x594b771b6080` ＝ 隨機的載入基址 `0x594b771b5000` ＋ `readelf` 的 `0x1080`。

**③ kernel 看的程式標頭：`PT_LOAD`、`PT_INTERP`、`PT_GNU_STACK`**

```sh
readelf -lW stackdump   # -l 印程式標頭，-W 不截斷長行
```

```text

Elf file type is DYN (Position-Independent Executable file)
Entry point 0x1080
There are 13 program headers, starting at offset 64

Program Headers:
  Type           Offset   VirtAddr           PhysAddr           FileSiz  MemSiz   Flg Align
  PHDR           0x000040 0x0000000000000040 0x0000000000000040 0x0002d8 0x0002d8 R   0x8
  INTERP         0x000318 0x0000000000000318 0x0000000000000318 0x00001c 0x00001c R   0x1
      [Requesting program interpreter: /lib64/ld-linux-x86-64.so.2]
  LOAD           0x000000 0x0000000000000000 0x0000000000000000 0x000660 0x000660 R   0x1000
  LOAD           0x001000 0x0000000000001000 0x0000000000001000 0x0004f1 0x0004f1 R E 0x1000
  LOAD           0x002000 0x0000000000002000 0x0000000000002000 0x000390 0x000390 R   0x1000
  LOAD           0x002db0 0x0000000000003db0 0x0000000000003db0 0x000260 0x000268 RW  0x1000
  DYNAMIC        0x002dc0 0x0000000000003dc0 0x0000000000003dc0 0x0001f0 0x0001f0 RW  0x8
  NOTE           0x000338 0x0000000000000338 0x0000000000000338 0x000030 0x000030 R   0x8
  NOTE           0x000368 0x0000000000000368 0x0000000000000368 0x000044 0x000044 R   0x4
  GNU_PROPERTY   0x000338 0x0000000000000338 0x0000000000000338 0x000030 0x000030 R   0x8
  GNU_EH_FRAME   0x002280 0x0000000000002280 0x0000000000002280 0x00003c 0x00003c R   0x4
  GNU_STACK      0x000000 0x0000000000000000 0x0000000000000000 0x000000 0x000000 RW  0x10
  GNU_RELRO      0x002db0 0x0000000000003db0 0x0000000000003db0 0x000250 0x000250 R   0x1

 Section to Segment mapping:
  Segment Sections...
   00     
   01     .interp 
   02     .interp .note.gnu.property .note.gnu.build-id .note.ABI-tag .gnu.hash .dynsym .dynstr .gnu.version .gnu.version_r .rela.dyn .rela.plt 
   03     .init .plt .plt.got .plt.sec .text .fini 
   04     .rodata .eh_frame_hdr .eh_frame 
   05     .init_array .fini_array .dynamic .got .data .bss 
   06     .dynamic 
   07     .note.gnu.property 
   08     .note.gnu.build-id .note.ABI-tag 
   09     .note.gnu.property 
   10     .eh_frame_hdr 
   11     
   12     .init_array .fini_array .dynamic .got 
```

- 第 4 行 `There are 13 program headers` 對上 ① 的 `AT_PHNUM` `0xd`（13）；`starting at offset 64`（`0x40`）對上 `AT_PHDR` 的尾數 `…040`：kernel 把「程式標頭在記憶體的哪裡」經 auxv 告訴 `ld.so`。
- 4 個 `LOAD` 就是 kernel 要映射的 4 段，權限分別是 `R`、`R E`（程式碼）、`R`、`RW`（資料）。
- 最後一個 `LOAD` 的 `MemSiz` `0x268` 比 `FileSiz` `0x260` 多 8 byte：這 8 byte 就是 `.bss`（檔案裡沒有，載入時補 0）——原文說的「BSS 只存長度」。
- `INTERP` 那一列直接寫出要的直譯器；`GNU_STACK` 的旗標是 `RW`，沒有 `E`：堆疊不可執行。
- `GNU_PROPERTY` 是原文沒提到的第四種，現在的 kernel 也會看（第五節）。

**④ 第一個指令在 `ld.so` 裡，不在你的程式裡**

用 gdb 的 `starti`：執行到新程式的**第一個**使用者空間指令就停（這時 `main`、甚至 libc 都還沒開始）。輸出裡程式的路徑很長，用 `…/` 縮寫：

```sh
gdb -q -batch -ex starti -ex 'p/x $pc' -ex 'p/x $rsp' -ex 'x/gd $rsp' -ex 'info proc mappings' ./stackdump   # 停在第一個指令，印 pc、rsp、rsp 指的值、記憶體映射
```

```text
Program stopped.
0x00007ffff7fe4530 in _start () from /lib64/ld-linux-x86-64.so.2
$1 = 0x7ffff7fe4530
$2 = 0x7fffffffd570
0x7fffffffd570:	1
process 8049
Mapped address spaces:
          Start Addr           End Addr       Size     Offset  Perms  objfile
      0x555555554000     0x555555555000     0x1000        0x0  r--p   …/stackdump
      0x555555555000     0x555555556000     0x1000     0x1000  r-xp   …/stackdump
      0x555555556000     0x555555557000     0x1000     0x2000  r--p   …/stackdump
      0x555555557000     0x555555559000     0x2000     0x2000  rw-p   …/stackdump
      0x7ffff7fbd000     0x7ffff7fc1000     0x4000        0x0  r--p   [vvar]
      0x7ffff7fc1000     0x7ffff7fc3000     0x2000        0x0  r--p   [vvar_vclock]
      0x7ffff7fc3000     0x7ffff7fc5000     0x2000        0x0  r-xp   [vdso]
      0x7ffff7fc5000     0x7ffff7fc6000     0x1000        0x0  r--p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
      0x7ffff7fc6000     0x7ffff7ff1000    0x2b000     0x1000  r-xp   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
      0x7ffff7ff1000     0x7ffff7ffb000     0xa000    0x2c000  r--p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
      0x7ffff7ffb000     0x7ffff7fff000     0x4000    0x36000  rw-p   /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
      0x7ffffffdd000     0x7ffffffff000    0x22000        0x0  rw-p   [stack]
  0xffffffffff600000 0xffffffffff601000     0x1000        0x0  --xp   [vsyscall]
```

- 第 2 行：第一個指令是 **`ld-linux-x86-64.so.2` 的 `_start`**，不是 `stackdump` 的——原文第 5 段「起跑位址換成直譯器的進入點」。
- 第 4～5 行：`%rsp` 指的那一格是 `1`，就是 `argc`（gdb 沒給參數）——① 的圖最底下那一格。
- 映射表裡**只有** `stackdump` 的 4 段、vDSO、`ld.so`、堆疊：**還沒有 `libc.so.6`**。kernel 只載入程式和 `ld.so`；`libc` 是 `ld.so` 接手後才自己 `mmap` 進來的。
- `stackdump` 的 4 段對上 ③ 的 4 個 `LOAD`，權限一樣是 `r--`、`r-x`、`r--`、`rw-`。
- gdb 預設**關掉 ASLR**，所以位址是好看的 `0x5555…`、`0x7ffff7…`；直接執行時每次都不一樣：

```sh
for i in 1 2; do env -i ./stackdump | head -1; done   # 連跑兩次，只看 argc 的位址
```

```text
0x7fff40241580: argc = 1
0x7ffe8ebf5b80: argc = 1
```

- 兩次 `argc` 的位址不同：原文第 3 段的「堆疊頂端往下隨機移一段」。

靜態版用同樣的方法看，第一個指令就是程式自己的 `_start`，位址等於 ② 的 `AT_ENTRY`：

```sh
gdb -q -batch -ex starti -ex 'p/x $pc' ./stackdump-static   # 靜態版的第一個指令
```

```text
0x0000000000401790 in _start ()
$1 = 0x401790
```

## 五、2015 年到現在改了什麼

2026-11-16 對照主線（torvalds/linux master，`Makefile` 寫 7.4-rc3）的 `fs/exec.c`、`fs/binfmt_elf.c`、`include/linux/binfmts.h`：

| 原文（3.18） | 現在的主線 | 影響 |
|---|---|---|
| `flush_old_exec()` 清掉舊程式 | 改名 **`begin_new_exec()`**，而且吸收了原本在 `setup_new_exec()` 的大半：決定能不能 dump、設 `comm`、`flush_signal_handlers()`、關掉 close-on-exec 的 fd（`close_cloexec_files()`） | 讀原始碼時找新名字；`setup_new_exec()` 還在，但只剩記憶體配置（`arch_pick_mmap_layout()`）這類事 |
| `install_exec_creds()` 另外裝身分 | 這個函式已經沒有了；`commit_creds()` 和兩個 LSM hook 都在 `begin_new_exec()` 裡 | 身分在「不能回頭」的那一刻一起換 |
| `buf` 前 128 byte | 256 byte（第 1 週[第五節](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md#五2015-年到現在改了什麼)） | — |
| 程式標頭在 `load_elf_binary()` 裡讀 | 拆出 `load_elf_phdrs()`；每一段的映射與 BSS 補 0 拆成 `elf_load()` | 函式變短 |
| 只看 `PT_INTERP`、`PT_GNU_STACK` | 另外看 **`PT_GNU_PROPERTY`**（例如 x86 的 CET／IBT、arm64 的 BTI 這類硬體保護要不要開）和架構專用的 `PT_LOPROC`～`PT_HIPROC` | 第四節 ③ 的 `GNU_PROPERTY` 那一列 |
| auxv 到 `AT_SYSINFO_EHDR` 為止 | 多了 `AT_HWCAP2`／`AT_HWCAP3`／`AT_HWCAP4`、`AT_BASE_PLATFORM`、`AT_EXECFD`、`AT_RSEQ_FEATURE_SIZE`／`AT_RSEQ_ALIGN`；x86 另外有 `AT_MINSIGSTKSZ` | 第四節 ① 看得到其中 4 個 |
| 直接呼叫 `start_thread()`、`arch_setup_additional_pages()` | 經過 `START_THREAD()`、`ARCH_SETUP_ADDITIONAL_PAGES()` 巨集 | 行為一樣 |
| `MMAP_PAGE_ZERO`（位址 0 放空頁） | 還在 | — |
| `compat_binfmt_elf.c` `#include "binfmt_elf.c"` | 還是這樣 | — |

**教訓**（跟第 1 週一樣）：觀念沒變，名字和切法變了。這次最大的變化是「哪個函式做哪件事」重新分了一次：以「從這裡開始失敗也不能回到舊程式」為界，前面的都收進 `begin_new_exec()`。

## 六、術語表

| 英文 | 中文說明 |
|---|---|
| program header / segment | 程式標頭／段：給載入器看的「把檔案哪一段放到記憶體哪裡」 |
| `PT_LOAD` | 要映射進記憶體的段 |
| `PT_INTERP` | 指定動態載入器（`ld.so`）的路徑 |
| `PT_GNU_STACK` | 堆疊能不能執行 |
| BSS | 初值為 0 的資料；檔案只記大小 |
| auxiliary vector（auxv，輔助向量） | kernel 放在新程式堆疊上的 `(id, 值)` 表，告訴使用者空間程式標頭位置、頁大小、進入點、vDSO 位址等 |
| entry point（進入點） | 第一個要執行的指令位址（ELF 標頭的 `e_entry`） |
| run-time linker / dynamic loader | 執行時連結器／動態載入器：`ld-linux-x86-64.so.2` |
| vDSO | kernel 映射進每個行程的小型共享函式庫 |
| personality | 行程的「相容模式」旗標，例如讓舊程式讀位址 0 不會當掉 |
| `comm` | kernel 記的行程名字（`ps`、`/proc/<pid>/comm` 看到的） |
| point of no return | `exec` 過程中「之後失敗也無法回到舊程式」的那一刻 |

## 七、社群觀察

- **同一位作者的系列文**：第 1 週介紹過作者 David Drysdale 為了 `execveat()` 讀懂了這一段。兩篇連著寫，這篇比第一篇深，原始碼連結密到幾乎每一步都有行號——好的 LWN 教學文就是「帶著讀原始碼」。
- **讀者留言**：
  - 有人修正文章：`AT_SYSINFO_EHDR` 指的是 vDSO 裡的 **ELF 標頭**，不是「vDSO 那一頁的開頭」（以前另一個 `AT_SYSINFO` 才是指頁的開頭）。作者就在留言區接受指正——社群的技術討論就是這樣，錯了被糾正很正常。
  - 有人問「位址 0 放空頁」是不是要明確開啟才會發生；作者回覆：只有透過 `personality()` 設了特定的舊 Unix 相容模式才會開，setuid／setgid 程式會清掉它。
  - 有人貼了一個只有 45 byte、回傳 42 的 ELF 程式（手工擠出來的最小執行檔），當作「kernel 最少需要什麼」的有趣延伸。
- **主線一直在整理這一段**：2015 年到現在，函式被改名、拆開、重新劃分責任（第五節）。到 K1 學 `git log -- fs/exec.c` 之後，可以自己看是哪些 patch 做的、commit message 怎麼說理由。

## 八、讀完要能回答的問題

> 在對話裡回答，Claude 批改；不排間隔複習。

1. kernel 載入 ELF 執行檔時只看程式標頭裡的哪三種？各自告訴 kernel 什麼？為什麼 BSS 在檔案裡只需要記大小？
   > **參考答案**【[第三節第 2 段〈The ELF format〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#三分段導讀)、[第四節 ③](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#四在本機實際看一次)】
   > 核心關鍵：
   > 1. `PT_LOAD`：要映射進記憶體的段（檔案的哪一段、放到哪個位址、多大、權限）。
   > 2. `PT_INTERP`：需要哪一支動態載入器（例如 `/lib64/ld-linux-x86-64.so.2`）。
   > 3. `PT_GNU_STACK`：堆疊能不能執行。
   > 4. BSS 的內容全是 0，存一堆 0 沒有資訊，只要知道多大，載入時給全 0 的頁就好（`MemSiz` 比 `FileSiz` 多出的部分）。
   >
   > 詳細說明：第四節 ③ 最後一個 `LOAD` 的 `MemSiz` `0x268` 比 `FileSiz` `0x260` 多 8 byte，就是 `.bss`。現在的 kernel 另外也看 `PT_GNU_PROPERTY`（第五節），但原文講的是這三種。
2. 用第四節 ① 的輸出說明：新程式開始時 `%rsp` 指著什麼？從那裡往高位址依序是哪幾塊？字串和隨機空隙的位置每次不同，程式為什麼還找得到 `envp` 和 auxv？
   > **參考答案**【[第三節第 4 段〈Populating the stack〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#三分段導讀)、[第四節 ①、圖一](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#四在本機實際看一次)】
   > 核心關鍵：
   > 1. `%rsp` 指著 `argc`。
   > 2. 往上依序是 `argv` 指標陣列（`NULL` 結尾）、`envp` 指標陣列（`NULL` 結尾）、auxv（到 `AT_NULL`），再上面才是字串、隨機 byte 這些被指的資料。
   > 3. 表是從 `argc` 開始**連續**排的：照 `argc` 和 `NULL` 結尾一路往上走就到 `envp`、auxv；表裡存的是指標，所以字串放在哪、空隙多大都不必知道。
   >
   > 詳細說明：`stackdump.c` 就是這樣走的：`argv - 1` 是 `argc`，`envp` 的 `NULL` 後面一格就是 auxv 的第一對。第四節 ④ 的 gdb `x/gd $rsp` 印出 `1`，證明一開始 `%rsp` 指的就是 `argc`。
3. 動態連結的程式，`execve` 回到使用者空間時執行的第一個指令在哪裡？為什麼那時候記憶體裡還沒有 `libc.so.6`？`ld.so` 做完事後，怎麼知道要跳到程式自己的進入點？
   > **參考答案**【[第三節第 5 段〈Dynamically linked programs〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#三分段導讀)、[第四節 ④](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#四在本機實際看一次)】
   > 核心關鍵：
   > 1. 在 `ld.so`（`ld-linux-x86-64.so.2`）的進入點 `_start`：有 `PT_INTERP` 時，kernel 把起跑位址設成直譯器的進入點，不是程式的。
   > 2. kernel 只映射程式本身和 `ld.so`；載入 `libc.so.6` 這些共享函式庫是 `ld.so` 接手後在使用者空間做的事。
   > 3. kernel 把程式的進入點放在 auxv 的 `AT_ENTRY`，`ld.so` 從那裡讀到。
   >
   > 詳細說明：第四節 ④ 的 `starti` 停在 `ld-linux-x86-64.so.2` 的 `_start`，映射表裡只有 `stackdump`、vDSO、`ld.so`、堆疊。靜態連結的程式沒有 `PT_INTERP`，第一個指令就是自己的 `_start`（`0x401790`，等於 `AT_ENTRY`），`AT_BASE` 是 0。

## 九、課後討論

追問與延伸討論集中在這一節，正文被問到的地方放一行連結指過來。

- [第 1 章](#1-堆疊往下長程式往上讀kernel-排初始堆疊跟組合語言的-rsp-往下減不衝突)：堆疊往下長、程式往上讀：kernel 排初始堆疊跟組合語言的 `%rsp` 往下減不衝突

### 1. 堆疊往下長、程式往上讀：kernel 排初始堆疊跟組合語言的 `%rsp` 往下減不衝突

> 2026-11-22 課後提問：「我發現lwn堆疊都是往上對,但我在看組語的時候常常見rsp往下減」
> 正文出處：[第四節〈在本機實際看一次〉① 的圖一](#四在本機實際看一次)（「程式從 `%rsp` 往上照指標走」）、[第三節第 4 段〈Populating the stack〉](#三分段導讀)

**結論：堆疊「長」的方向一直是往下（位址變小），kernel 排初始堆疊時也一樣；正文說的「往上」是程式「讀」這張表的方向——`argv` 是陣列，照索引走本來就是往高位址。**

#### 長：kernel 也是往下放

照時間順序，新程式的初始堆疊是這樣排出來的：

1. 第 1 週[第三節第 3 段](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md#三分段導讀)：檔名、環境變數、`argv` 的**字串**先放在最上面；
2. 本篇第三節第 4 段：**往下**放平台字串 `"x86_64"`、16 個隨機 byte；
3. 再**往下**要一塊空間，放 auxv、`envp` 指標陣列、`argv` 指標陣列、`argc`，`%rsp` 指著最底下的 `argc`。

越晚放的越低——跟第 5 課[第二節〈堆疊：`%rsp` 指著頂端，往低位址長〉](../c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.md#二堆疊rsp-指著頂端往低位址長)的規則一樣。程式開始跑以後，`_start`、`__libc_start_main`、`main` 的堆疊框、每一次 `call`，都接在 `argc` **下面**繼續往下長；組合語言裡的 `sub $…, %rsp`、`push` 就是這一段。

#### 讀：陣列照索引走，就是往上

`argv` 是陣列，`argv[1]` 一定在 `argv[0]` 的高位址那邊（第 3 課[第一節〈陣列：一段連續、同型別的格子〉](../c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.md#一陣列一段連續同型別的格子)）。程式拿到 `%rsp` 之後，`argc` → `argv[0]` → `argv[1]` → … → `envp` → auxv 一路是**往上**讀；這是讀一張已經排好的表，`%rsp` 沒有動。

#### 實測：`down.c`

印出字串、指標陣列、`argc`，以及 `main` 和它呼叫的函式的區域變數各在哪裡。`down.c`（檔案：[`down.c`](../small-project/lwn-w02-elf-binaries/examples/down/down.c)）完整原始碼：

```c
#include <stdio.h>

static void callee(void)
{
	int y = 2;
	printf("callee 的 y     %p\n", (void *)&y);
}

int main(int argc, char **argv)
{
	int x = 1;
	printf("argv[0] 字串    %p\n", (void *)argv[0]);
	printf("argv[1] 那一格  %p\n", (void *)&argv[1]);
	printf("argv[0] 那一格  %p\n", (void *)&argv[0]);
	printf("argc 那一格     %p\n", (void *)((long *)argv - 1));
	printf("main 的 x       %p\n", (void *)&x);
	callee();
	return argc - 1;
}
```

```sh
gcc -O0 -Wall -Wextra down.c -o down   # -O0：x、y 一定放在堆疊上
env -i ./down one                      # 清空環境、給一個參數
```

```text
argv[0] 字串    0x7fff081fefe6
argv[1] 那一格  0x7fff081fd260
argv[0] 那一格  0x7fff081fd258
argc 那一格     0x7fff081fd250
main 的 x       0x7fff081fd124
callee 的 y     0x7fff081fd0f4
```

- 6 行的位址由上往下一路變小：kernel 最早放的字串最高，`argc` 是 kernel 放的最後一格，`main` 的 `x`、`callee` 的 `y` 是程式跑起來後才放的，更低。這就是「往下長」。
- 第 2、3 行：`argv[1]` 那一格比 `argv[0]` 那一格大 8 byte。照索引讀是往上，這就是「往上讀」。
- `argc`（`…d250`）到 `x`（`…d124`）中間隔了約 300 byte：進 `main` 之前先經過 `_start`、`__libc_start_main`，它們的堆疊框夾在中間。
- 結束狀態是 1（`return argc - 1`，`argc` 是 2），只是讓 `argc` 有被用到，不是錯誤。

圖一：把上面的輸出畫成堆疊（高位址在上，跟正文圖一同一個畫法）：

```text
 高位址
 0x7fff081fefe6  "./down\0" …       ① kernel 最早放（第 1 週）
        ⋮        隨機 byte、auxv、envp …
 0x7fff081fd260  argv[1]   ▲         ③ 程式照索引往上讀
 0x7fff081fd258  argv[0]   │
 0x7fff081fd250  argc      │ ◀── 新程式開始時 %rsp 指這裡（② kernel 最後放的一格）
        ⋮        _start、__libc_start_main 的堆疊框
 0x7fff081fd124  main 的 x   │
 0x7fff081fd0f4  callee 的 y ▼        ④ 程式跑起來後繼續往下長（sub、push、call）
 低位址
```

重點：①②④ 是「放」的順序，一路往下；③ 是「讀」的方向，往上。圖的上下只是約定：正文圖一和第 5 課的堆疊圖都把高位址畫在上面，記住「上面＝高位址」，往下長就是位址變小。

