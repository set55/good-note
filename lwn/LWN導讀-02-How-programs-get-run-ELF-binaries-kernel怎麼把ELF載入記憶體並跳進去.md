# LWN 導讀第 2 週：How programs get run: ELF binaries —— kernel 怎麼把一個 ELF 檔載入記憶體、跳到第一個指令？

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜平行軌道 D（社群閱讀）・第 2 週
> 日期：2026-11-16
> 原文：David Drysdale，[How programs get run: ELF binaries](https://lwn.net/Articles/631631/)，LWN.net，2015-02-04（免費公開）。上一篇是第 1 週的 [How programs get run](https://lwn.net/Articles/630727/)（[導讀](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md)）
> 情境：第 1 週導讀預告「下週接著讀第二篇」；這篇剛好也接上第 10 課的函式指標操作表（`struct linux_binfmt`）
> 適用範圍：原文以 Linux 3.18 為準；跟 2026-11-16 主線（7.4-rc3）不同的地方整理在[第五節](#五2015-年到現在改了什麼)。本機實驗是 Ubuntu 24.04、gcc 13.3
> 對應檔案：範例在 [`small-project/lwn-w02-elf-binaries/`](../small-project/lwn-w02-elf-binaries/README.md)，會進 git

**一句話結論：ELF 處理器只看程式標頭（program header）裡的三種：`PT_LOAD` 告訴 kernel 把檔案哪幾段映射到哪裡、`PT_INTERP` 告訴它還要載入哪支動態載入器、`PT_GNU_STACK` 決定堆疊能不能執行；
清掉舊程式、映射好新程式、在堆疊頂端排好 `argc`／`argv`／`envp`／輔助向量（auxv）之後，把「回到使用者空間時的 `%rip`」改成進入點——動態連結的程式，這個進入點是 `ld.so` 的，不是你的 `main`。**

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

原文分七段（第一段沒有標題）。下面照原文順序逐段對照：原文每一段是一則（¶1、¶2……），先引那段的一句英文關鍵句，再用中文把整段完整講一遍。原文的圖重畫在對應的那一則，下面附原圖連結；kernel 檔案連到原文根據的版本（v3.18）。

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

### 第 1 段：（開頭，沒有標題）接上一篇

**¶1**

> *"That recursion almost always ends with the invocation of an ELF binary program, which is the subject of this article."*

[上一篇](https://lwn.net/Articles/630727/)（第 1 週）講了使用者空間呼叫 `execve()` 之後，kernel 執行程式的一般機制：各種格式處理器（`#!` 腳本、`binfmt_misc`）都不自己執行，而是換成直譯器、再呼叫一次 `search_binary_handler()` 遞迴下去。這個遞迴幾乎都停在一個 ELF 執行檔上，這一篇就講 ELF 處理器做了什麼。

### 第 2 段：The ELF format——ELF 格式

**¶1**

> *"The ELF format ... is the main binary format in use on modern Linux systems"*

[ELF](https://en.wikipedia.org/wiki/Executable_and_Linkable_Format)（Executable and Linkable Format，可執行與可連結格式）是現代 Linux 上主要的執行檔格式，kernel 的支援在 [`fs/binfmt_elf.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_elf.c)。對 kernel 來說它相當複雜：主函式 `load_elf_binary()` 超過 400 行，整個 ELF 支援的程式碼是舊的 a.out 格式（[`fs/binfmt_aout.c`](https://github.com/torvalds/linux/blob/v3.18/fs/binfmt_aout.c)）的四倍多。

**¶2**

> *"must always contain a program header table near the start of the file"*

可執行程式的 ELF 檔（不是共享函式庫或 `.o` 目的檔）一定要在檔案前段、緊接著 [ELF 標頭](http://www.sco.com/developers/gabi/latest/ch4.eheader.html)之後，放一張[程式標頭表](http://www.sco.com/developers/gabi/latest/ch5.pheader.html)（program header table）。表裡每一項都描述執行這支程式需要的一樣資訊。

**¶3**

> *"The kernel only really cares about three types of program header entries."*

kernel 真正在乎的程式標頭只有三種：

- **`PT_LOAD`**：新程式記憶體裡的一塊區域——執行檔裡的程式碼、資料，以及 BSS 的大小。BSS 開頭全是 0，所以檔案裡只需要存它的長度，不必存內容。
- **`PT_INTERP`**：執行期連結器（run-time linker）是哪一支，由它把程式組裝完整（載入共享函式庫）。作者先假設程式是**靜態連結**的，動態連結留到第 5 段。
- **`PT_GNU_STACK`**（有的話）：只提供一個位元——這支程式的堆疊要不要設成可執行。

**🔬 動手：準備（`stackdump.c`）**

（2026-11-30 起實驗跟原文穿插，讀一段做一段；沿用原本的編號 ①～④，照讀到的順序是 ③ → ① → ② → ④。）範例在 [`small-project/lwn-w02-elf-binaries/examples/stack/`](../small-project/lwn-w02-elf-binaries/README.md)。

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

**🔬 動手 ③：kernel 看的程式標頭：`PT_LOAD`、`PT_INTERP`、`PT_GNU_STACK`**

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

- 第 4 行 `There are 13 program headers` 對上後面第 4 段〈🔬 動手 ①〉會印出的 `AT_PHNUM` `0xd`（13）；`starting at offset 64`（`0x40`）對上 `AT_PHDR` 的尾數 `…040`：kernel 把「程式標頭在記憶體的哪裡」經 auxv 告訴 `ld.so`。
- 4 個 `LOAD` 就是 kernel 要映射的 4 段，權限分別是 `R`、`R E`（程式碼）、`R`、`RW`（資料）。
- 最後一個 `LOAD` 的 `MemSiz` `0x268` 比 `FileSiz` `0x260` 多 8 byte：這 8 byte 就是 `.bss`（檔案裡沒有，載入時補 0）——原文說的「BSS 只存長度」。
- `INTERP` 那一列直接寫出要的直譯器；`GNU_STACK` 的旗標是 `RW`，沒有 `E`：堆疊不可執行。
- `GNU_PROPERTY` 是原文沒提到的第四種，現在的 kernel 也會看（第五節）。

**¶4**

> *"This article only focuses on what's needed to load an ELF program"*

（括號裡的附註）這篇只講**載入** ELF 程式需要的部分，不深入格式的所有細節。想深入的人可以看 Wikipedia ELF 條目列的[參考資料](https://en.wikipedia.org/wiki/Executable_and_Linkable_Format#References)，或用 [`objdump`](https://man7.org/linux/man-pages/man1/objdump.1.html) 實際看真正的執行檔（第 1 課教過）。

### 第 3 段：Processing ELF binaries——處理 ELF

這一段的 8 則正好是總覽圖的【段 3-1】～【段 3-8】。

**¶1【段 3-1】**

> *"The handler needs the whole of the ELF program header"*

`load_elf_binary()` 一開始先檢查 ELF 標頭，確認這看起來是它支援的 ELF 格式（魔術數字、架構等）。它需要**整張**程式標頭表，但表不一定落在 `linux_binprm` 的 `buf` 讀進來的前 128 byte 裡，所以要另外把它讀進一塊暫存空間。

**¶2【段 3-2】**

> *"the code needs to initialize those attributes of the new program that are not inherited from the old program"*

接著用迴圈掃程式標頭：有沒有 `PT_INTERP`（要不要載入執行期連結器）、`PT_GNU_STACK` 說堆疊要不要可執行。準備好之後，就要初始化新程式那些「**不從舊程式繼承**」的屬性。哪些屬性要重設、哪些保留，大部分寫在 [SUSv3](https://en.wikipedia.org/wiki/Single_UNIX_Specification) 的 [`exec` 規範](http://pubs.opengroup.org/onlinepubs/009695399/functions/exec.html)裡；[The Linux Programming Interface](https://man7.org/tlpi/index.html) 的表 28-4 有整理。

**¶3【段 3-3】**

> *"clears up state in the kernel that refers to the previous program"*

設定新程式的第一步是呼叫 `flush_old_exec()`，把 kernel 裡指向**舊程式**的狀態清掉：

- 舊程式的其他執行緒全部殺掉，新程式只剩一條執行緒；
- 行程的訊號處理資訊取消共用（unshare），之後才能安全地改；
- 舊程式留著的 POSIX 計時器清掉；
- 更新 `/proc/<pid>/exe` 看到的執行檔位置；
- 釋放舊程式的虛擬記憶體映射，順便終止還沒完成的非同步 I/O、釋放 [uprobes](https://lwn.net/Articles/499190/)；
- 更新行程的 [personality](https://man7.org/linux/man-pages/man2/personality.2.html)，拿掉可能影響安全的功能（第 1 週記在 `per_clear` 的那些）。

另外，ELF 處理器自己呼叫 `SET_PERSONALITY()` 巨集，替新的 64 位元程式設好執行緒旗標。（從這一步開始，失敗也回不去舊程式了：舊的記憶體已經放掉。）

**¶4【段 3-4】**

> *"this is disabled by default for setuid or setgid programs"*

接著呼叫 `setup_new_exec()`，設定 kernel 內部關於新程式的狀態：

- 判斷新程式能不能產生 core dump、能不能被 `ptrace()` 附加：setuid／setgid 程式預設不行；程式檔在目前身分下不可讀時，也不准 dump（不然讀不到的檔案可以從 core 檔拿到內容）。
- `__set_task_comm()` 把這個 task 的 `comm` 欄位設成被執行檔名的 basename（不含路徑）。這就是執行緒名稱，使用者空間可以用 [`prctl()`](https://man7.org/linux/man-pages/man2/prctl.2.html) 的 `PR_GET_NAME`／`PR_SET_NAME` 讀寫。
- `flush_signal_handlers()` 重設訊號處置：不是 `SIG_IGN`（忽略）的一律改回 `SIG_DFL`（預設）——舊程式的處理函式在新程式裡已經不存在；但**被忽略的訊號會繼承**給新程式。
- `do_close_on_exec()` 關掉舊程式裡設了 `O_CLOEXEC` 旗標的檔案描述符；其他 fd 留給新程式（所以 shell 的重新導向在 `execve` 之後還有效）。

**¶5【段 3-5】**

> *"the highest address for the stack is typically moved downward by a random offset"*

接著建新的記憶體版面：

- 為了讓[堆疊溢位攻擊](https://en.wikipedia.org/wiki/Stack_buffer_overflow)更難，堆疊的最高位址通常會往下移一個**隨機**的距離。
- 呼叫 `setup_arg_pages()`，把 kernel 追蹤這段記憶體的結構建好，並把（第 1 週已經放好字串的）堆疊搬到新的位置。
- 用迴圈走過每一個 `PT_LOAD`，映射進行程的位址空間；再替 BSS 準備好填 0 的頁。
- 用 `arch_setup_additional_pages()` 映射 [vDSO](https://lwn.net/Articles/615809/)（virtual dynamic shared object，kernel 放進每個行程的一小段程式碼）這類特殊頁。
- 最後，為了相容，可能會在**位址 0** 映射一頁空的：作者說舊的 SVr4 程式似乎假設讀 NULL 指標會讀到 0，而不是收到 `SIGSEGV`。

**¶6【段 3-6】**

> *"the inner commit_creds() function performs the assignment"*

接著呼叫 `install_exec_creds()` 換上新程式的身分。它透過 `bprm_committing_creds`、`bprm_committed_creds` 兩個 LSM 掛勾，先後通知啟用中的 LSM「身分要換了」「身分換好了」；真正的賦值在裡面的 `commit_creds()`。

**¶7【段 3-7】**

> *"set up the rest of its stack (in its new randomized location)"*

最後一項準備是在（隨機移過位置的）堆疊上把剩下的部分排好，由 `create_elf_tables()` 做——第 4 段專門講。

**¶8【段 3-8】**

> *"returns to user space — but to a completely different user space"*

準備完成，新程式可以開始了。[之前的一篇文章](https://lwn.net/Articles/604287/)講過：系統呼叫一進來，使用者空間的 CPU 暫存器就被推到 kernel 堆疊上，系統呼叫結束時再還原。那塊存暫存器的區域可以當成 `struct pt_regs` 來用，所以 kernel 可以**直接改寫這些存起來的暫存器**，換成新程式起跑要的值（大部分清成 0）。`start_thread()` 把存起來的指令指標（`rip`）設成程式的進入點（動態連結的話是動態連結器的進入點），把存起來的堆疊指標設成目前堆疊的頂端（`linux_binprm` 的 `p`）。處理器回傳 0 表示成功，`execve()` 就「回到」使用者空間——但已經是**完全不同的使用者空間**：記憶體重新映射過了，暫存器的值讓 CPU 從新程式的第一個指令開始跑。

### 第 4 段：Populating the stack: the auxiliary vector, environment and arguments——把堆疊排好

**¶1**

> *"adds more information to the new program's stack"*

`create_elf_tables()` 在新程式的堆疊上再加資訊，放在第 1 週通用程式碼已經放好的參數與環境變數字串**下面**，分成兩大塊。它先呼叫 `arch_align_stack()`，把目前的堆疊位置往下對齊到 16 byte 邊界，可能再隨機往下移一點。

**¶2**

> *"The first collection of information forms the ELF auxiliary vector"*

第一塊是 ELF 的**輔助向量**（auxiliary vector，auxv）：一串 (id, value) 配對，由 kernel 交給使用者空間，描述這支程式和它的執行環境。建 auxv 之前，要先把「放不進一個 64 位元值」的資料推上堆疊：一是描述平台能力的字串（x86-64 上是 `"x86_64"`），二是 16 byte 的隨機資料（給使用者空間的亂數產生器當種子）。

**¶3**

> *"assembles the (id, value) pairs for the auxiliary vector in the saved_auxv space within the mm_struct"*

接著把 (id, value) 配對先組在 `mm_struct` 的 `saved_auxv` 欄位裡。每一項的意思 Michael Kerrisk 在[另一篇 LWN 文章](https://lwn.net/Articles/519085/)講過，這裡只挑幾個：

- 第一項（跟架構有關）：x86-64 上是 `AT_SYSINFO_EHDR`，指向 vDSO 那一頁（第 3 段 ¶5）；
- `AT_PLATFORM`：指向剛推上去的 `"x86_64"` 字串；
- `AT_RANDOM`：指向剛推上去的 16 byte 隨機資料；
- `AT_EXECFN`：指向第 1 週最先推上堆疊的程式檔名（位置記在 `linux_binprm` 的 `exec` 欄位），在參數和環境變數字串的上面；
- `AT_ENTRY`：程式碼段的進入點，也就是**程式本身**開始執行的位址。

**¶4**

> *"the code now assembles the rest of the new program's stack"*

auxv 準備好之後，先算出總共要多少空間，再從低位址往高位址依序放：

1. `argc`（參數個數）；
2. 參數的**指標**陣列，NULL 結尾——之後 `main()` 的 `argv` 就指著這裡；
3. 環境變數的**指標**陣列，NULL 結尾——[`environ`](https://man7.org/linux/man-pages/man7/environ.7.html) 指著這裡；
4. auxv，放在這幾塊裡最高的位址，就在它指到的那些值（平台字串、隨機資料）的正下方。

**¶5**

> *"the top of the new program's address space will have contents like the following example"*

全部放好之後，新程式位址空間的頂端長這樣（[這一頁](http://www.win.tue.nl/~aeb/linux/hh/stack-layout.html)也有類似的例子）。重畫原文的圖：原圖是作者用一支 `stackdump` 程式、帶 3 個參數實際印出來的，最頂端在 `0x7fff6c845000`、`argc` 在 `0x7fff6c842e90`；下面把中間的位址換成名字（上面是高位址）：

```text
0x7fff6c845000 ┌──────────────────────────────────────┐ ← 堆疊頂端（記憶體上限，已隨機往下移過）
               │ 0（8 byte 的結尾）                    │
               │ "./stackdump"（程式檔名）              │ ← AT_EXECFN 指這裡
               │ 環境變數字串 …                         │ ← environ[0]、environ[1] 指這些
               │ 參數字串 …                            │ ← argv[0]～argv[2] 指這些
               ├──────────────────────────────────────┤
               │ 隨機空隙（random gap，對齊到 16 byte）  │
               │ "x86_64"                             │ ← AT_PLATFORM 指這裡
               │ 16 byte 隨機資料                      │ ← AT_RANDOM 指這裡
               │ 填 0 對齊                             │
               ├──────────────────────────────────────┤
               │ auxv：AT_NULL(0) 結尾                 │ ← auxv 從這裡往下排：
               │   AT_PLATFORM、AT_EXECFN、AT_RANDOM、  │
               │   AT_SECURE、AT_EGID、AT_GID、AT_EUID、 │
               │   AT_UID、AT_ENTRY、AT_FLAGS、AT_BASE、 │
               │   AT_PHNUM、AT_PHENT、AT_PHDR、        │
               │   AT_CLKTCK、AT_PAGESZ、AT_HWCAP、     │
               │   AT_SYSINFO_EHDR                    │
               ├──────────────────────────────────────┤
               │ environ[2] = NULL                    │
               │ environ[1]、environ[0]（指標）         │
               ├──────────────────────────────────────┤
               │ argv[3] = NULL                       │
               │ argv[2]、argv[1]、argv[0]（指標）      │
               ├──────────────────────────────────────┤
0x7fff6c842e90 │ argc = 3                             │ ← 新程式的 %rsp 指著這裡
               └──────────────────────────────────────┘
```

原圖：[How programs get run: ELF binaries〈Populating the stack〉](https://lwn.net/Articles/631631/)（原圖每一格都標了實際位址，並用箭頭畫出每個指標指向哪個字串）。本機自己跑的版本在下面 ¶5 之後的〈🔬 動手 ①〉。

**🔬 動手 ①：新程式一開始的堆疊：`argc` → `argv` → `envp` → auxv，由低往高**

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

**¶6**

> *"the newly running program can still figure out where all of the information on the stack is"*

這個版面有兩處是隨機的：堆疊頂端的位置，以及字串和 auxv 之間那段空隙的大小。即使這樣，新程式還是找得到堆疊上的每一樣東西：堆疊指標 `%rsp` 指著堆疊頂端（**最低的位址**）的 `argc`；從那裡往高位址走，先是參數指標、NULL，再是環境變數指標、NULL，接著是連續的 auxv、以 `AT_NULL` 結尾。這些值本身就是參數字串、環境變數字串、輔助資料的位址，所以**不需要知道隨機空隙有多大**。

### 第 5 段：Dynamically linked programs——動態連結的程式

**¶1**

> *"most programs are dynamically linked"*

前面一直假設程式是靜態連結的，跳過了有 `PT_INTERP` 時才會做的步驟。但大多數程式是動態連結的：需要的[共享函式庫](http://lurklurk.org/linkers/linkers.html#sharedlibs)要在執行期找出來、連起來。做這件事的是[執行期連結器](https://man7.org/linux/man-pages/man8/ld.so.8.html)，例如 `/lib64/ld-linux-x86-64.so.2`，它是哪一支由 `PT_INTERP` 指定（第 1 課的 `ld.so`）。

**¶2**

> *"the ELF handler first reads the ELF interpreter file name into scratch space"*

為了處理執行期連結器，ELF 處理器先把直譯器的檔名讀進暫存空間，用 `open_exec()` 打開它，再把它的前 128 byte 讀進 `bprm->buf`（蓋掉原本程式檔的內容），以便看它的 ELF 標頭。所以**直譯器本身必須是 ELF 執行檔**，不能是腳本或其他格式。

**¶3**

> *"the ELF handler also loads the ELF interpreter program into memory with load_elf_interp()"*

原程式載入記憶體之後，處理器再用 `load_elf_interp()` 把直譯器也載入記憶體，步驟跟載入原程式差不多：檢查 ELF 標頭的格式資訊、讀進程式標頭表、把直譯器檔案的每一個 `PT_LOAD` 映射進新程式的記憶體，並替直譯器的 BSS 留好空間。

**🔬 動手 ②：靜態連結：沒有 `ld.so`，`AT_BASE` 是 0**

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

**¶4**

> *"The execution start address for the program is also set to be the entry point of the interpreter"*

程式的起始位址也改成**直譯器的進入點**，不是程式本身的。所以 `execve()` 完成後，先跑的是 ELF 直譯器：它在使用者空間把連結做完——找出並載入程式依賴的共享函式庫，把程式裡沒定義的符號解析到那些函式庫裡的正確定義（作者說這需要比 kernel 懂得多得多的 ELF）。做完之後，直譯器跳到 auxv 裡 `AT_ENTRY` 記的位址，程式本身才開始執行（作者連到 glibc 的 `elf/dl-sysdep.c` 讀 `AT_ENTRY` 的地方）。

**🔬 動手 ④：第一個指令在 `ld.so` 裡，不在你的程式裡**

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

### 第 6 段：Compatibility with other architectures——32 位元程式

**¶1**

> *"a modern 64-bit (x86_64) Linux system can also support running 32-bit binaries of two types"*

[之前的文章](https://lwn.net/Articles/604515/)講過，64 位元的 x86-64 Linux 也能跑兩種 32 位元執行檔：一般的 32 位元程式（x86_32），以及 [x32 ABI](https://en.wikipedia.org/wiki/X32_ABI) 的程式（指標是 32 位元，但可以用 x86-64 多出來的暫存器）。kernel 怎麼支援它們？

**¶2**

> *"The key file that provides support for these formats is compat_binfmt_elf.c"*

關鍵是 [`fs/compat_binfmt_elf.c`](https://github.com/torvalds/linux/blob/v3.18/fs/compat_binfmt_elf.c)，設了 `CONFIG_COMPAT_BINFMT_ELF` 才編進 kernel。它自己幾乎沒有程式碼：用 `#include` 把整個 `binfmt_elf.c` 包進來，再用前置處理器把裡面的函式和數值**重新導向**到 32 位元相容版本。除此之外，它的行為跟前面講的 ELF 處理器一模一樣——這也是第 1 週那份格式清單裡沒有它的原因。

**¶3**

> *"which ensures that the compatibility handler only claims support for the relevant ELF binary types"*

其中一組改動是改用 32 位元版本的 ELF 檔案結構和對應的 32 位元常數，確保相容處理器只認領 32 位元的 ELF。特別是 `elf_check_arch()` 換成 `compat_elf_check_arch()`，檢查的是 x86_32，或（有設定的話）x32。

**¶4**

> *"the start_thread() function is replaced with compat_start_thread()"*

前置處理器也把處理器內部的一些功能導到別處：`SET_PERSONALITY()` 改成呼叫 `set_personality_ia32()`，設定 32 位元的執行緒旗標；`arch_setup_additional_pages()` 換成映射 32 位元 vDSO 的版本。更重要的是 `start_thread()` 換成 `compat_start_thread()`（對應到 `start_thread_ia32()`）：傳給內部 `start_thread_common()` 的參數不同，存起來的區段暫存器（segment registers）的初始值跟 x86-64 程式不一樣；`ELF_PLAT_INIT()` 巨集也跟著調整。

### 第 7 段：Epilogue——結語

**¶1**

> *"it only needs to understand just enough ELF to load segments into memory"*

Linux 上每一支程式都要經過 `execve()` 這道門，所以它值得好好理解。kernel 本身支援腳本和其他幾種機器碼格式，但在現代 Linux 上，執行最後通常都落到 ELF。ELF 很複雜，但 kernel 可以忽略大部分細節：它只需要懂**夠把各段載入記憶體**的那一點 ELF，剩下的交給使用者空間的執行期連結器去完成。

### 句型拆解

從上面的關鍵句挑 3 句結構最難的，拆開來讀。讀法：先找**主幹**（主詞＋動詞），其他部分都是掛在主幹上的修飾。

**① 第 1 段 ¶1**

> *"That recursion almost always ends with the invocation of an ELF binary program, which is the subject of this article."*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | **That recursion almost always ends** | **主幹**：主詞＋頻率副詞＋動詞 | 那個遞迴幾乎總是結束在 |
| 2 | with the invocation | `end with X`（以 X 結束） | 呼叫……上 |
| 3 | of an ELF binary program, | `of` 片語，說是呼叫什麼 | 一支 ELF 執行檔 |
| 4 | which is the subject of this article. | 逗號後的 `which`：**補充說明**，指前面的「呼叫 ELF 執行檔」這件事 | ——那就是這篇的主題。 |

- 逗號＋`which` 是「順便補一句」，拿掉也不影響主句；沒有逗號的 `which`／`that` 才是用來限定前面的名詞。
- `the invocation of X`：英文喜歡把動詞（invoke）變成名詞（invocation）再接 `of`，中文翻回動詞比較順：「執行 X」。
- **帶走的句型**：`X almost always ends with Y, which is …`（X 幾乎總是以 Y 收尾，而 Y 正是……）。

**② 第 5 段 ¶4**

> *"The execution start address for the program is also set to be the entry point of the interpreter"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | **The execution start address** | **主詞**：三個名詞疊在一起，最後一個 `address` 才是中心，前面兩個當形容詞用 | 執行的起始位址 |
| 2 | for the program | 修飾主詞 | 這支程式的 |
| 3 | **is also set to be** | **動詞**：被動式 `is set`＋`to be`（被設成） | 也被設成 |
| 4 | the entry point of the interpreter | 補語 | 直譯器的進入點 |

- 名詞疊名詞（`execution start address`）要**從最後一個往前讀**：address（位址）← start（起始的）← execution（執行的）。kernel 文件裡很常見：`page table entry`、`file descriptor table`。
- **帶走的句型**：`X is set to (be) Y.`（X 被設成 Y）。

**③ 第 7 段 ¶1**

> *"it only needs to understand just enough ELF to load segments into memory"*

| 塊 | 原文 | 是什麼 | 中文 |
|---|---|---|---|
| 1 | **it only needs** | **主幹**：`it` 指 kernel，`only` 修飾 `needs` | 它只需要 |
| 2 | to understand | `need` 的受詞：不定詞 | 懂 |
| 3 | just enough ELF | `understand` 的受詞：`enough` ＋ 名詞 | 剛好夠用的 ELF |
| 4 | to load segments into memory | 接在 `enough` 後面的不定詞：「夠用來做什麼」 | 把各段載入記憶體 |

- `enough X to V` 是一組：「夠（拿來）做 V 的 X」。中文：「只要懂到能把各段載入記憶體的程度就夠了」。
- **帶走的句型**：`only need just enough X to V`（只需要剛好夠做 V 的 X）。


## 四、在本機實際看一次

> 2026-11-30 起，這一節的實驗都搬進〈分段導讀〉，標「🔬 動手」，讀一段做一段：
>
> - 準備（`stackdump.c`）與 ③ 程式標頭：[第 2 段 ¶3 後面](#第-2-段the-elf-formatelf-格式)
> - ① 新程式一開始的堆疊：[第 4 段 ¶5 後面](#第-4-段populating-the-stack-the-auxiliary-vector-environment-and-arguments把堆疊排好)
> - ② 靜態連結的 `AT_BASE`：[第 5 段 ¶3 後面](#第-5-段dynamically-linked-programs動態連結的程式)
> - ④ 第一個指令在 `ld.so` 裡：[第 5 段 ¶4 後面](#第-5-段dynamically-linked-programs動態連結的程式)

## 五、2015 年到現在改了什麼

2026-11-16 對照主線（torvalds/linux master，`Makefile` 寫 7.4-rc3）的 `fs/exec.c`、`fs/binfmt_elf.c`、`include/linux/binfmts.h`：

| 原文（3.18） | 現在的主線 | 影響 |
|---|---|---|
| `flush_old_exec()` 清掉舊程式 | 改名 **`begin_new_exec()`**，而且吸收了原本在 `setup_new_exec()` 的大半：決定能不能 dump、設 `comm`、`flush_signal_handlers()`、關掉 close-on-exec 的 fd（`close_cloexec_files()`） | 讀原始碼時找新名字；`setup_new_exec()` 還在，但只剩記憶體配置（`arch_pick_mmap_layout()`）這類事 |
| `install_exec_creds()` 另外裝身分 | 這個函式已經沒有了；`commit_creds()` 和兩個 LSM hook 都在 `begin_new_exec()` 裡 | 身分在「不能回頭」的那一刻一起換 |
| `buf` 前 128 byte | 256 byte（第 1 週[第五節](./LWN導讀-01-How-programs-get-run-kernel怎麼決定一個檔案怎麼執行.md#五2015-年到現在改了什麼)） | — |
| 程式標頭在 `load_elf_binary()` 裡讀 | 拆出 `load_elf_phdrs()`；每一段的映射與 BSS 補 0 拆成 `elf_load()` | 函式變短 |
| 只看 `PT_INTERP`、`PT_GNU_STACK` | 另外看 **`PT_GNU_PROPERTY`**（例如 x86 的 CET／IBT、arm64 的 BTI 這類硬體保護要不要開）和架構專用的 `PT_LOPROC`～`PT_HIPROC` | 第 2 段〈🔬 ③〉的 `GNU_PROPERTY` 那一列 |
| auxv 到 `AT_SYSINFO_EHDR` 為止 | 多了 `AT_HWCAP2`／`AT_HWCAP3`／`AT_HWCAP4`、`AT_BASE_PLATFORM`、`AT_EXECFD`、`AT_RSEQ_FEATURE_SIZE`／`AT_RSEQ_ALIGN`；x86 另外有 `AT_MINSIGSTKSZ` | 第 4 段〈🔬 ①〉看得到其中 4 個 |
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
   > **參考答案**【[第三節第 2 段〈The ELF format〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#三分段導讀)、[第三節第 2 段〈🔬 ③〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#第-2-段the-elf-formatelf-格式)】
   > 核心關鍵：
   > 1. `PT_LOAD`：要映射進記憶體的段（檔案的哪一段、放到哪個位址、多大、權限）。
   > 2. `PT_INTERP`：需要哪一支動態載入器（例如 `/lib64/ld-linux-x86-64.so.2`）。
   > 3. `PT_GNU_STACK`：堆疊能不能執行。
   > 4. BSS 的內容全是 0，存一堆 0 沒有資訊，只要知道多大，載入時給全 0 的頁就好（`MemSiz` 比 `FileSiz` 多出的部分）。
   >
   > 詳細說明：第 2 段〈🔬 ③〉最後一個 `LOAD` 的 `MemSiz` `0x268` 比 `FileSiz` `0x260` 多 8 byte，就是 `.bss`。現在的 kernel 另外也看 `PT_GNU_PROPERTY`（第五節），但原文講的是這三種。
2. 用第 4 段〈🔬 ①〉的輸出說明：新程式開始時 `%rsp` 指著什麼？從那裡往高位址依序是哪幾塊？字串和隨機空隙的位置每次不同，程式為什麼還找得到 `envp` 和 auxv？
   > **參考答案**【[第三節第 4 段〈Populating the stack〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#三分段導讀)、[第三節第 4 段〈🔬 ①〉、圖一](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#第-4-段populating-the-stack-the-auxiliary-vector-environment-and-arguments把堆疊排好)】
   > 核心關鍵：
   > 1. `%rsp` 指著 `argc`。
   > 2. 往上依序是 `argv` 指標陣列（`NULL` 結尾）、`envp` 指標陣列（`NULL` 結尾）、auxv（到 `AT_NULL`），再上面才是字串、隨機 byte 這些被指的資料。
   > 3. 表是從 `argc` 開始**連續**排的：照 `argc` 和 `NULL` 結尾一路往上走就到 `envp`、auxv；表裡存的是指標，所以字串放在哪、空隙多大都不必知道。
   >
   > 詳細說明：`stackdump.c` 就是這樣走的：`argv - 1` 是 `argc`，`envp` 的 `NULL` 後面一格就是 auxv 的第一對。第 5 段〈🔬 ④〉的 gdb `x/gd $rsp` 印出 `1`，證明一開始 `%rsp` 指的就是 `argc`。
3. 動態連結的程式，`execve` 回到使用者空間時執行的第一個指令在哪裡？為什麼那時候記憶體裡還沒有 `libc.so.6`？`ld.so` 做完事後，怎麼知道要跳到程式自己的進入點？
   > **參考答案**【[第三節第 5 段〈Dynamically linked programs〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#三分段導讀)、[第三節第 5 段〈🔬 ④〉](../html/lwn/LWN導讀-02-How-programs-get-run-ELF-binaries-kernel怎麼把ELF載入記憶體並跳進去.html#第-5-段dynamically-linked-programs動態連結的程式)】
   > 核心關鍵：
   > 1. 在 `ld.so`（`ld-linux-x86-64.so.2`）的進入點 `_start`：有 `PT_INTERP` 時，kernel 把起跑位址設成直譯器的進入點，不是程式的。
   > 2. kernel 只映射程式本身和 `ld.so`；載入 `libc.so.6` 這些共享函式庫是 `ld.so` 接手後在使用者空間做的事。
   > 3. kernel 把程式的進入點放在 auxv 的 `AT_ENTRY`，`ld.so` 從那裡讀到。
   >
   > 詳細說明：第 5 段〈🔬 ④〉的 `starti` 停在 `ld-linux-x86-64.so.2` 的 `_start`，映射表裡只有 `stackdump`、vDSO、`ld.so`、堆疊。靜態連結的程式沒有 `PT_INTERP`，第一個指令就是自己的 `_start`（`0x401790`，等於 `AT_ENTRY`），`AT_BASE` 是 0。

## 九、課後討論

追問與延伸討論集中在這一節，正文被問到的地方放一行連結指過來。

- [第 1 章](#1-堆疊往下長程式往上讀kernel-排初始堆疊跟組合語言的-rsp-往下減不衝突)：堆疊往下長、程式往上讀：kernel 排初始堆疊跟組合語言的 `%rsp` 往下減不衝突

### 1. 堆疊往下長、程式往上讀：kernel 排初始堆疊跟組合語言的 `%rsp` 往下減不衝突

> 2026-11-22 課後提問：「我發現lwn堆疊都是往上對,但我在看組語的時候常常見rsp往下減」
> 正文出處：[第三節第 4 段〈🔬 動手 ①〉的圖一](#第-4-段populating-the-stack-the-auxiliary-vector-environment-and-arguments把堆疊排好)（「程式從 `%rsp` 往上照指標走」）、[第三節第 4 段〈Populating the stack〉](#三分段導讀)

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

## 十、commit message 精讀

這週讀一則改 `exec` 的 commit，主題是第 3 段 ¶3【段 3-3】那一句「從這一步開始，失敗也回不去舊程式了」：kernel 用一個旗標 `point_of_no_return`（不歸點）記住「已經過了那一刻」，這則 commit 把設旗標的地方往前移。

> commit：[`6834e0bb41bbe144d42b8cd843f3ee30bfe2c825`](https://github.com/torvalds/linux/commit/6834e0bb41bbe144d42b8cd843f3ee30bfe2c825)（作者 Eric W. Biederman；只改 [`fs/exec.c`](https://github.com/torvalds/linux/blob/6834e0bb41bbe144d42b8cd843f3ee30bfe2c825/fs/exec.c) +5 −7）。
> 這時原文的 `flush_old_exec()` 已經改名叫 `begin_new_exec()`（見[第五節](#五2015-年到現在改了什麼)），所以 diff 裡看到的是新名字。
> （放在第十節，是因為這篇已經有第九節〈課後討論〉；規則是新的一節接在最後，不重排舊的編號。）

### 1. 完整的 commit message

```text
exec: Set the point of no return sooner

Make the code more robust by marking the point of no return sooner.
This ensures that future code changes don't need to worry about how
they return errors if they are past this point.

This results in no actual change in behavior as __do_execve_file does
not force SIGSEGV when there is a pending fatal signal pending past
the point of no return.  Further the only error returns from de_thread
and exec_mmap that can occur result in fatal signals being pending.

Reviewed-by: Kees Cook
Link: https://lkml.kernel.org/r/87sgga5klu.fsf_-_@x220.int.ebiederm.org
Signed-off-by: Eric W. Biederman
```

（GitHub 網頁把內文的換行壓平了，這裡照 kernel 慣例每行約 72 字重排、段落照內容分；文字一字不改。trailer 原本後面有 email，這裡拿掉。）

### 2. 格式

| 部分 | 這則的內容 | 說明 |
|---|---|---|
| **標題** | `exec: Set the point of no return sooner` | 子系統 `exec`，祈使句 `Set`（有些子系統習慣冒號後大寫開頭，有些小寫，跟著那個子系統的歷史走） |
| **第一段** | 做了什麼、好處是什麼 | `Make the code more robust by …`：改動＋理由 |
| **第二段** | 為什麼這樣改**不會改變行為** | 重構類的 commit 一定要說明「行為不變」的根據，維護者才敢收 |
| **trailer** | `Reviewed-by`、`Link`、`Signed-off-by` | 見下面 |

- `Reviewed-by: Kees Cook`：他**仔細審過**程式碼，認為正確。比上週的 `Acked-by`（同意這個方向）強。
- `Link:`：這個 patch 在郵件論壇上的討論串網址，之後的人可以去看當初的討論。
- `Signed-off-by: Eric W. Biederman`：作者。他當時也負責整理 exec 這一塊的 patch，放在自己的樹裡、再請 Linus 用 pull 合併；pull 合併不會在每個 commit 加 Signed-off-by，所以這則只有一個。

### 3. 逐句讀

| 原文 | 中文 |
|---|---|
| Make the code more robust by marking the point of no return sooner. | 提早標記不歸點，讓程式碼更穩健。 |
| This ensures that future code changes don't need to worry about how they return errors if they are past this point. | 這保證以後改程式碼的人，只要是在這個點之後，就不用擔心要怎麼回傳錯誤。 |
| This results in no actual change in behavior as __do_execve_file does not force SIGSEGV when there is a pending fatal signal pending past the point of no return. | 這實際上不改變行為，因為過了不歸點之後，如果已經有一個待處理的致命訊號，`__do_execve_file` 不會再強制送 `SIGSEGV`。 |
| Further the only error returns from de_thread and exec_mmap that can occur result in fatal signals being pending. | 而且，`de_thread` 和 `exec_mmap` 可能發生的錯誤返回，都只會造成「有致命訊號待處理」的結果。 |

- **為什麼要有不歸點**：舊的記憶體放掉之後（第 3 段 ¶3），就算後面失敗，也沒有舊程式可以回去了，`execve()` 不能像平常一樣回傳 −1。kernel 的做法是：過了不歸點之後出錯，就直接讓行程收到 `SIGSEGV` 死掉。旗標 `point_of_no_return` 就是用來判斷「這個錯誤要回傳，還是要殺掉行程」。
- **為什麼提早不改變行為**：提早的那一段裡會出錯的只有 `de_thread`（殺掉其他執行緒，第 3 段 ¶3 第一項）和 `exec_mmap`（換上新的記憶體），而它們出錯時都已經有致命訊號在等著了，行程反正會死；所以把旗標提早設，結果一樣。第二段就是在講這個。
- **原文有一個重複的字**：`a pending fatal signal pending`——`pending` 寫了兩次。跟上週的 `implements` 一樣，連資深維護者的 commit message 也有這種小錯，照樣被收進去。
- `This results in no actual change in behavior`：「這不會造成實際的行為改變」——重構類 commit 的標準句子，值得背。`result in X`（造成 X）和第二句的 `result in fatal signals being pending` 是同一個片語。
- `Further`：放在句首當「而且、再者」（＝ Furthermore），後面原文沒加逗號。

### 4. 對照程式碼

[`fs/exec.c`](https://github.com/torvalds/linux/blob/6834e0bb41bbe144d42b8cd843f3ee30bfe2c825/fs/exec.c) 的完整 diff（縮排照 kernel 風格重排；GPL）：

```diff
@@ -1304,6 +1304,11 @@ int begin_new_exec(struct linux_binprm * bprm)
 	struct task_struct *me = current;
 	int retval;
 
+	/*
+	 * Ensure all future errors are fatal.
+	 */
+	bprm->point_of_no_return = true;
+
 	/*
 	 * Make this the only thread in the thread group.
 	 */
@@ -1326,13 +1331,6 @@ int begin_new_exec(struct linux_binprm * bprm)
 	if (retval)
 		goto out;
 
-	/*
-	 * With the new mm installed it is completely impossible to
-	 * fail and return to the original process. If anything from
-	 * here on returns an error, the check in __do_execve_file()
-	 * will SEGV current.
-	 */
-	bprm->point_of_no_return = true;
-
 	bprm->mm = NULL;
 
 #ifdef CONFIG_POSIX_TIMERS
```

- `-` 開頭的行是刪掉的、`+` 開頭的是加上的。設旗標那一行從「換上新記憶體之後」搬到 `begin_new_exec()` 的**最開頭**、殺掉其他執行緒（`Make this the only thread in the thread group`）之前。
- 刪掉的那段註解本身就是很好的英文教材：*With the new mm installed it is completely impossible to fail and return to the original process.*（新的 mm 裝上之後，就完全不可能失敗並回到原本的行程）——`With X installed`（X 裝好之後）、`it is impossible to V`（不可能 V）。
- 新的註解只有一句：*Ensure all future errors are fatal.*（確保之後所有的錯誤都是致命的）——祈使句，跟 commit 標題同一種語氣。

### 5. 生字

| 字 | 這裡的意思 |
|---|---|
| point of no return | 不歸點（過了就回不去的那一刻） |
| robust | 穩健的、不容易壞的 |
| ensure | 確保 |
| worry about | 擔心 |
| result in | 造成、導致 |
| pending | 待處理的、還沒送達的（訊號） |
| fatal | 致命的 |
| further（句首） | 而且、再者 |

還有不認得的字，寫進 [`small-project/lwn-w02-elf-binaries/README.md`〈生字〉](../small-project/lwn-w02-elf-binaries/README.md#生字)。
