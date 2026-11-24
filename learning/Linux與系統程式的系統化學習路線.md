# 知識點太零散，怎麼從頭系統化學 Linux 與 CS 基礎？—— 一條「系統程式」主線

> 課程：[Linux 與系統程式系統化學習](../learning/課程目錄.md#linux-與系統程式系統化學習)｜課程文件（課程定義）
> 日期：2026-09-22
> 情境：累積了幾十篇 Linux／網路筆記（fd、socket、TPROXY、nftables、shell…），但都是遇到問題才學，
> 覺得太零散；想從頭有系統地學 Linux，並把 process、thread、TCP 等 CS 基礎，搭配 C／C++／Rust 一起學
> 適用範圍：自學規劃；書與課程都是公開、長期被當作標準教材的版本
> 相關：[學了就忘-如何把知識轉成長期記憶.md](./學了就忘-如何把知識轉成長期記憶.md)（每一站怎麼讀、怎麼複習）
> 2026-11-09 重新規劃：六站之間插入 C 語言補完、Rust 入門（R 段）、git 與 Python（T 段）、驅動開發（D 段），K0 提早到第 ② 站之後；
> 全課程的逐課內容見[第九節](#九全課程逐課規劃2026-11-09-重新規劃)，討論經過見[課程重新規劃紀錄](./課程重新規劃紀錄-第一站收尾時的全面審視.md)
> 2026-11-24 使用者調整：R 段（Rust）從第 ① 站之後移到**第 ⑥ 站之後、E 段之前**，第 ②～⑥ 站的專案只做 C 版，Rust 版集中在 R 段逐一重寫（R 段從 4 課變 9 課），見第九節〈R 段〉

**一句話結論：不要「從頭重學 Linux」，而是換一條主線——用「一支程式從寫出來到跑起來、跟別人通訊」
這條路，依序學編譯與記憶體 → 行程 → 執行緒與同步 → 檔案與 I/O → 網路。這條線同時就是 CS 基礎、
Linux 系統呼叫、C 語言的交集。每一站用 C 寫一個小專案、用 `strace`／`gdb` 看核心在做什麼，
最後再用 Rust 重寫一次。零散的舊筆記不用丟，它們會變成這張地圖上已經點亮的點。
目標若是成為 kernel 維護者，這六站就是地基；上面再接第二段「kernel 開發」——而維護者不是考出來的職位，
是在**一個子系統**長期送 patch、審別人的 patch、被信任之後才被寫進 `MAINTAINERS` 的，以年為單位。**

---

## 目錄

- [一、為什麼會覺得零散：缺的是主線，不是知識量](#一為什麼會覺得零散缺的是主線不是知識量)
- [二、主線：六站](#二主線六站)
- [三、教材：只選這幾本](#三教材只選這幾本)
- [四、語言怎麼搭：C 先、Rust 後、C++ 延後](#四語言怎麼搭c-先rust-後c-延後)
- [五、每一站的固定節奏](#五每一站的固定節奏)
- [六、舊筆記在地圖上的位置與缺口](#六舊筆記在地圖上的位置與缺口)
- [七、目標是 kernel 維護者：第二段主線](#七目標是-kernel-維護者第二段主線)
- [八、為什麼建議從 netfilter 切入](#八為什麼建議從-netfilter-切入)
- [九、全課程逐課規劃（2026-11-09 重新規劃）](#九全課程逐課規劃2026-11-09-重新規劃)
- [十、教材章節對照表](#十教材章節對照表)
- [十一、職缺需求對照表](#十一職缺需求對照表)

---

## 一、為什麼會覺得零散：缺的是主線，不是知識量

問題驅動的學習（遇到 TPROXY 不通 → 學 ip rule → 學 socket）學得很深，但每個點是**從問題長出來的**，
彼此之間沒有一條「先有 A 才有 B」的骨架。結果是：

- 知道 `fd` 是什麼，但不知道它跟 `fork()`、`exec()`、管線（pipe）是同一套機制。
- 知道 socket 是端點，但沒寫過一支 `accept()` 迴圈，所以 backlog、thread、`epoll` 各自獨立。
- 知道 root 執行腳本要 x 位元，但 `execve()` 在行程生命週期裡的位置是空白的。

**缺的是一條依賴順序清楚的主線。** 有了主線，新問題學到的東西就有地方掛（這正是
[學了就忘](./學了就忘-如何把知識轉成長期記憶.md) 第五節說的「精緻化」：新知識要掛在舊知識上才留得住）。

---

## 二、主線：六站

順序是依「後面的站需要前面的站」排的：

```
① 程式怎麼變成能跑的東西      C、編譯、連結、資料在記憶體裡長怎樣、讀得懂組合語言
        ↓
② 行程（process）            fork / exec / wait、signal、fd、管線 —— shell 就是這一站的總和
        ↓
③ 虛擬記憶體                 位址空間、分頁、mmap、malloc 怎麼來的
        ↓
④ 執行緒與同步（thread）      thread vs process、競態條件、mutex、條件變數、死結
        ↓
⑤ 檔案與 I/O                 inode、權限、掛載、緩衝、阻塞 vs 非阻塞、epoll
        ↓
⑥ 網路                       socket API → TCP 交握與狀態 → 並行伺服器 → 路由與 netfilter
```

每一站一個**動手專案**，專案是這一站的「畢業考」：

| 站 | 專案 | 做完你會真正懂的東西 |
|---|---|---|
| ① | 用 C 寫幾個小工具（`wc`、`cat` 的簡化版），故意寫錯看 segfault，用 `gdb` 找 | 指標、陣列、字串、編譯與連結、`gdb` |
| ② | **寫一個迷你 shell**：執行命令、`$?`、`>` 重新導向、`\|` 管線、Ctrl-C | `fork`／`execve`／`waitpid`、`dup2`、`pipe`、signal——你的 shell 筆記全部串起來 |
| ③ | 讀 `/proc/<pid>/maps`、寫一個最簡單的 `malloc` | 虛擬記憶體、堆積（heap）、`brk`／`mmap` |
| ④ | 執行緒池（thread pool）＋一個會出競態的計數器，先重現 bug 再修 | race condition、mutex、condvar、死結 |
| ⑤ | 自己的 `ls -l`（讀 inode、權限位元）；用 `strace` 比較有無緩衝的寫檔 | inode、權限、`stat`、系統呼叫成本 |
| ⑥ | echo server → 多執行緒版 → `epoll` 版 → 最小 HTTP 伺服器；同時用 `tcpdump`／`ss` 看交握 | socket API、TCP 狀態、backlog、並行模型的取捨 |

⑥ 之後，你既有的 ip rule／nftables／TPROXY 筆記就是「⑦ 核心怎麼處理封包」這一站，已經走了一大段。

> 2026-11-09 更新：六站的順序不變，但之間插入了幾段：① 之後是 Rust 入門（R 段），② 之後是 git、Python（T 段）與 K0，⑥ 之後是驅動開發（D 段）再進 K1。
> 2026-11-24 更新：R 段移到 ⑥ 之後、E 段之前；K1 已在 2026-11-09 提早到 K0 之後。
> 完整順序、依賴關係圖與逐課內容見[第九節](#九全課程逐課規劃2026-11-09-重新規劃)。

---

## 三、教材：只選這幾本

教材越多越散。核心只有三本，其餘按需要查：

| 角色 | 教材 | 用在哪幾站 | 為什麼是它 |
|---|---|---|---|
| **主幹** | *Computer Systems: A Programmer's Perspective*（CS:APP，Bryant & O'Hallaron，第 3 版） | ①②③⑤⑥ | 從程式設計師的角度串起資料表示、連結、行程、虛擬記憶體、I/O、網路、並行，全用 C；CMU 公開了配套的實驗（lab），其中 shell lab、malloc lab 正好是上面的專案 |
| **作業系統觀念** | *Operating Systems: Three Easy Pieces*（OSTEP，Arpaci-Dusseau，免費線上） | ②③④⑤ | 行程排程、虛擬記憶體、並行、持久化講得最清楚；並行（concurrency）那一部分是 ④ 的主教材 |
| **Linux 系統呼叫字典** | *The Linux Programming Interface*（TLPI，Michael Kerrisk） | 全部，當字典查 | Linux 專屬的細節（`epoll`、`/proc`、signal 的邊角）最完整；作者也是 man-pages 的維護者 |
| 網路程式 | *Beej's Guide to Network Programming*（免費） | ⑥ | 最短路徑寫出第一支 socket 程式 |
| Rust | *The Rust Programming Language*（官方書，免費）→ *Rust Atomics and Locks*（Mara Bos，免費線上） | 第二輪 | 後者專講執行緒、原子操作、記憶體順序，是 ④ 的 Rust 版 |

（書名與作者依公開出版資訊；版本以你拿到的為準。）

**進階、可以之後再決定的**：MIT 6.1810（前身 6.S081）用教學作業系統 xv6 讓你**改核心**——做完主線
六站、還想知道「系統呼叫在核心那一側長怎樣」時再上。（2026-11-09：「核心那一側」改由第九節的 K 字尾課程在 Linux 上教；xv6 先不排。）網路協定本身想更深，再補 Kurose & Ross 的
*Computer Networking: A Top-Down Approach*。

---

## 四、語言怎麼搭：C 先、Rust 後、C++ 延後

| 語言 | 什麼時候 | 理由 |
|---|---|---|
| **C** | 主線全程 | Linux 的系統呼叫介面就是 C 函式；`man 2 fork` 的範例是 C；CS:APP 與 TLPI 都是 C。用 C 才看得到「核心交給你的是什麼」——沒有執行期（runtime）幫你藏起來 |
| **Rust** | 第 ⑥ 站之後的 R 段（2026-11-24 起；原本是每一站做完 C 版就重寫）：先學基礎，再把 ①～⑥ 的專案**逐一用 Rust 重寫** | 對照最有效：C 版的 use-after-free、資料競爭，在 Rust 會變成**編譯錯誤**。你會具體理解所有權（ownership）與 `Send`／`Sync` 在防什麼，而不是背規則 |
| **C++** | 延後，除非工作需要 | C++ 跟 C、Rust 的重疊太大，三個一起學只會三個都淺。主線要的「看得到底層」C 已經給了，「安全的抽象」Rust 已經給了 |

---

> 2026-11-09：C++ 排在整條路線的最後（第九節〈AN 段與 C++ 段〉），課數到時依職缺要求再排。

## 五、每一站的固定節奏

1. **讀**：主幹教材對應的章節（一次一章，不要一口氣讀完一本）。
2. **觀察**：用工具看真實系統——`strace -f` 看系統呼叫、`gdb` 看記憶體、`/proc/<pid>/` 看核心對行程的記帳、
   `ss`／`tcpdump` 看網路。**書上的每一個概念，都要在自己機器上找到它的影子。**
3. **做**：這一站的專案，C 版。
4. **寫筆記**：照本筆記庫的規範（根因、文法、自我測驗），放進對應領域資料夾。
5. **提取**：隔幾天、隔一週回頭做自我測驗（方法見 [學了就忘](./學了就忘-如何把知識轉成長期記憶.md)）。
6. **重寫**：Rust 版，筆記補一段「C 與 Rust 的差別」。2026-11-24 起，第 ②～⑥ 站先跳過這一步，Rust 版集中在第 ⑥ 站之後的 R 段做（第九節〈R 段〉）。

**問題驅動的學習不用停。** 路由器、K8s 上遇到的問題照樣追到底，只是寫完筆記後多做一步：
在下面的地圖上標記它屬於哪一站。

---

## 六、舊筆記在地圖上的位置與缺口

> 2026-11-24 依新路線（第九節）重排：原本只分到「站」，改成對到**第幾課**，並把 `docker/`、`kubernetes/`、`openwrt/`、`nginx/` 也排進來。
> 這些是上課前遇到問題才寫的筆記，**不代表已經學會**（課程以系統化課程的筆記與測驗為準）；它們的用處是：上到那一課時，拿來對照「當初卡在哪、現在懂了什麼」。
> 已經在課程裡用過、metadata 有 `> 課程：` 的延伸筆記（例如〈GNU是什麼〉〈分號與結束狀態〉）列在[課程目錄](./課程目錄.md)，這裡不重複。

**一句話結論：舊筆記幾乎都集中在 ②（shell、fd、終端機）和 ⑥K-1（netfilter、路由、透明代理）；③ 記憶體、④ 並行完全空白，K0 的模組與 DKMS 有三篇排查經驗可以接。**

### 對到課程的舊筆記

| 課 | 相關的舊筆記 | 上到這課時看什麼 |
|---|---|---|
| ② 第 3 課 `execve` 與程式載入 | [root執行腳本也Permission-denied](../linux/root執行腳本也Permission-denied-缺執行位元.md)、[bin與sbin的差別](../linux/bin與sbin的差別-以及怎麼正確找到執行檔.md) | `execve` 回傳 `EACCES` 的檢查在 kernel 哪裡；shell 用 `PATH` 找到檔案之後才呼叫 `execve` |
| ② 第 4 課 fd 與重新導向 | [fd是什麼](../linux/fd是什麼-行程的檔案描述符表.md)、[輸出重新導向與dev-null](../linux/輸出重新導向與dev-null.md) | `2>&1` 就是 `dup2(1, 2)`；fd 表、開啟檔案表、inode 三層 |
| ② 第 5 課 管線 | [把檔案內容複製到剪貼簿](../linux/把檔案內容複製到剪貼簿.md) | `cat f \| xclip` 中間的 `pipe` |
| ② 第 7 課 signal（二）與工作控制 | [PTY是什麼](../linux/PTY是什麼-終端機模擬器與虛擬終端.md)、[從終端機啟動GUI程式並脫離終端機](../linux/從終端機啟動GUI程式並脫離終端機.md)、tmux 三篇（[切換 window](../linux/tmux切換window的方法.md)、[重命名 session](../linux/tmux重命名session.md)、[用目錄名命名 session](../linux/用當前目錄名命名tmux-session.md)） | `nohup`／`setsid`／`&` 差在 session 與控制終端；關掉終端機為什麼會送 `SIGHUP`；tmux 的 session 為什麼關掉終端機還活著 |
| ② 第 9 課 Bash 腳本 | [shell條件判斷](../linux/shell條件判斷測試.md)、[for](../linux/shell的for迴圈語法.md)、[case](../linux/shell的case語法-樣式比對與分支.md)、[錢字號展開](../linux/錢字號展開的四種形式-bad-substitution的根因.md)、[sed怎麼用](../linux/sed怎麼用-逐行處理的串流編輯器與插入指定行.md) | 這幾篇是語法；第 9 課把每個語法對回行程、管線、signal |
| K0-2 第一個核心模組 | [核心模組檢查](../linux/核心模組檢查.md)、[dpkg與dkms的關係](../linux/dpkg與dkms的關係.md)、[NVIDIA-DKMS](../linux/NVIDIA-DKMS核心升級失敗排查.md)、[openvpn-dco-dkms](../linux/openvpn-dco-dkms核心升級編譯失敗-核心內部API改了.md) | 自己寫過模組之後，回頭看 DKMS 每次升級 kernel 都要重編的原因：模組綁定 kernel 版本與內部 API |
| K0-3 ARM64 與開機流程 | [GRUB開機選單](../linux/GRUB開機選單字太小-設定檔在哪與換大字體.md)、[自己寫systemd-service](../linux/自己寫systemd-service-讓程式能用systemctl-start啟動.md)、[journalctl](../linux/journalctl看服務日誌.md) | bootloader → kernel → init（systemd）這條線上，GRUB 與 systemd 各在哪一段 |
| K1 上游工作流程 | [Linus是怎樣的工程師](../linux/Linus是怎樣的工程師-務實、品味、資料結構與不破壞使用者空間.md)、同上 [openvpn-dco-dkms](../linux/openvpn-dco-dkms核心升級編譯失敗-核心內部API改了.md) | 「不破壞使用者空間」與「kernel 內部 API 隨時會改」是同一個政策的兩面 |
| ⑤ 第 1 課 inode 與權限 | 同上 [root執行腳本也Permission-denied](../linux/root執行腳本也Permission-denied-缺執行位元.md)（`chmod` 那段） | 權限位元存在 inode 裡（也接第 9 課的位元運算） |
| ⑤ 第 3～4 課 檔案系統與儲存裝置 | [查硬碟資訊與使用狀況](../linux/查硬碟資訊與使用狀況-從硬體到檔案分五層看lsblk、df、du與SMART.md) | 那篇的五層（硬體、分割區、檔案系統、目錄、檔案）對到 superblock、inode、掛載 |
| ⑥ 第 1 課 socket API | [socket是什麼](../linux/socket是什麼-從核心看連線的端點.md) | 自己寫一次 `socket`／`bind`／`listen`／`accept` |
| ⑥ 第 2 課 TCP 交握與 backlog | [什麼是backlog](../linux/什麼是backlog-TCP交握背後的兩個佇列.md)、[netstat與ss](../linux/netstat怎麼用-以及該改用ss的理由.md) | 用自己的 echo server 把兩個佇列塞滿，`ss -lnt` 的 `Recv-Q`／`Send-Q` 實際看一次 |
| ⑥K-1 kernel 的封包路徑與 netfilter | `linux/`：[iptables與nftables](../linux/iptables與nftables怎麼用.md)、[nft完整用法](../linux/nft完整用法-從命令到規則語法.md)、[多張nft表的執行順序](../linux/多張nft表的執行順序與ip-rule的位置.md)、[ip-rule與ip-route](../linux/ip-rule與ip-route完整指南.md)、[查詢轉發表與路由表](../linux/查詢轉發表與路由表.md)、[TPROXY與REDIRECT](../linux/TPROXY與REDIRECT的差別與原理.md)、[sysctl](../linux/sysctl是什麼-核心參數的讀寫與持久化.md)、[procfs與conntrack](../linux/procfs與conntrack遺失問題.md)、[代理與VPN](../linux/代理與VPN的根本差別-為什麼需要sniffing.md)、[clash-verge](../linux/clash-verge怎麼用-流量要先進得去核心.md)、[讓整個系統走SOCKS5代理](../linux/讓整個系統走SOCKS5代理.md)；`openwrt/`：[nftables與uci](../openwrt/nftables與uci是什麼-兩層設定的分工.md)、[讀懂fw4的nft規則](../openwrt/讀懂fw4的nft規則.md)、[LuCI能設定TPROXY嗎](../openwrt/LuCI能設定TPROXY嗎-fw4的uci抽象邊界.md)、[dokodemo-door](../openwrt/用dokodemo-door做TPROXY透明代理.md)、[TPROXY設定腳本](../openwrt/TPROXY設定腳本參數化與可重複執行.md)、[路由器上的透明代理](../openwrt/路由器上的透明代理-為什麼不是TUN模式.md)；`kubernetes/`：[Service與封包路徑](../kubernetes/Service與封包路徑-ClusterIP怎麼走到Pod.md) | 你最熟的一塊：這些規則都掛在 netfilter 的 hook 上，⑥K-1 用 `ftrace` 追一個封包經過哪些 hook，把它們串成一張圖 |
| ⑥K-2 TCP 的實作 | 同上〈什麼是backlog〉 | 兩個佇列在 `struct sock` 裡的樣子 |
| E3 Buildroot／Yocto | [OpenWrt上沒有readelf](../openwrt/OpenWrt上沒有readelf怎麼觀察ELF檔-BusyBox與proc的替代方法.md)、[OpenWrt的服務管理](../openwrt/OpenWrt的服務管理-service與procd.md) | OpenWrt 本身就是一套嵌入式 Linux 發行版：BusyBox 的 rootfs、procd 當 init |
| D2 跟使用者空間溝通 | 同上〈procfs與conntrack〉、〈sysctl〉 | procfs、sysctl 是驅動與子系統開給使用者空間的介面，D2 自己做一個 |
| D11 kernel 除錯 | [排查方法論](../linux/排查方法論.md) | 那篇的「先找東西該在的地方」套到 oops、`ftrace` |

### 課程沒有直接對到的舊筆記

不在任何一課的主題裡，照舊當查詢用，不排進課程：

- 套件管理：[apt的來源設定](../linux/apt的來源設定與簽章驗證-NO_PUBKEY是本機金鑰沒跟上.md)、[dpkg完整使用指南](../linux/dpkg完整使用指南.md)、[從dpkg反推套件的啟動命令](../linux/從dpkg反推套件的啟動命令.md)
- 網路維運：[DHCP完整流程](../linux/DHCP完整流程與封包逐位元組解剖.md)、[確認網路介面是否使用DHCP](../linux/確認網路介面是否使用DHCP.md)、[查詢目前使用的DNS伺服器](../linux/查詢目前使用的DNS伺服器.md)、[mtr](../linux/mtr改用TCP或UDP探測.md)、[RIR](../linux/RIR是什麼-IANA與ARIN-APNIC的分工.md)、[查ASN](../linux/查ASN屬於哪家公司.md)、[查詢請求經過哪些AS](../linux/查詢請求經過哪些AS與ISP.md)、[特殊用途IP](../linux/特殊用途IP位址區塊.md)、[SSH走代理](../linux/SSH走代理設定.md)、[scp](../linux/scp用法與OpenSSH9的協定變動.md)；`nginx/` 的〈讀懂V2Ray前面的nginx設定〉
- 桌面：[視窗最大化快捷鍵](../linux/視窗最大化快捷鍵-GNOME鍵位的三層來源.md)
- 容器：`docker/` 2 篇、`kubernetes/` 其餘 5 篇。**容器底下的 namespace 與 cgroup 目前沒有排進任何一課**，是課程的一個缺口；要補的話最順的位置是 ②K（行程）與 ③K（記憶體）之後，到時再跟使用者確認。

### 缺口

| 站 | 缺口 |
|---|---|
| ①（已上完 11 課） | 已經由第 ① 站補上 |
| ② | `fork`／`exec`／`wait` 本身、signal、行程狀態與排程 |
| ③ 記憶體、④ 並行 | 整站都沒有舊筆記 |
| ⑤ | inode、緩衝、`epoll` |
| ⑥ | 自己寫過 socket 程式、TCP 狀態機、並行模型 |
| 容器 | namespace、cgroup（課程沒排，見上） |

**這張表說明了「零散感」的來源**：⑥K-1（netfilter）很深，但它依賴的 ②③④⑥ 有大塊空白。
從 ① 開始往下走，會一站一站把它底下的地基補起來。

> 2026-11-09 檢討：上表第 ① 站的缺口寫了「C 語言本身」，但當初排的第 ① 站 9 課沒有一課在教它（`struct`、位元運算、`malloc`、函式指標都沒排），
> 到第 ① 站快結束才發現。補在第 ① 站第 9～12 課；為了不再漏，[第十節](#十教材章節對照表)把教材每一章都對到某一課或標明跳過。

---

## 七、目標是 kernel 維護者：第二段主線

### 先把「維護者」是什麼講清楚

kernel 原始碼根目錄的 `MAINTAINERS` 檔，每個子系統一段，裡面的欄位：

| 欄位 | 意思 |
|---|---|
| `M:` | 維護者（maintainer）：負責收 patch、決定合不合、送往上游 |
| `R:` | 指定審查者（designated reviewer）：patch 會自動抄送給他審 |
| `L:` | 這個子系統的郵件列表（mailing list），patch 與討論都在這裡 |
| `S:` | 狀態：`Maintained`、`Supported`、`Odd Fixes`、`Orphan`… |
| `F:` | 這個子系統管哪些檔案 |

沒有考試或申請流程。一般的路是：**在同一個子系統持續送出被接受的 patch → 持續審別人的 patch
（回 `Reviewed-by:`／`Tested-by:`）→ 被加成 `R:` → 某個區塊需要人時被加成 `M:`**。
這是以年為單位的事，核心是**信任**：維護者相信你的判斷，才會把一塊程式交給你。

所以目標要拆成兩件事：**技術上能改 kernel**，以及**在社群裡建立紀錄**。後者沒有捷徑，
只能靠長期、穩定、在同一塊地方出現。

### 第二段主線：K0～K4

**前提**：第一段的 ②③④（行程、虛擬記憶體、並行）是必要的地基——kernel 程式碼充滿
自旋鎖（spinlock）、RCU（Read-Copy-Update，讀取-複製-更新）、記憶體配置旗標，沒有 ④ 讀不懂。
但 **K0 不必等**，第一段學到 ② 就可以平行開始。

| 站 | 做什麼 | 完成的標準 |
|---|---|---|
| **K0 自己編 kernel** | 從原始碼設定、編譯 kernel，用 QEMU 開機；寫一個 hello world 核心模組，`insmod`／`rmmod`、看 `dmesg` | 能改一行 `printk`，重編、開機、看到它 |
| **K1 學會工作流程** | kernel 用**郵件**收 patch，不用 GitHub PR：`git format-patch` → `scripts/checkpatch.pl` 檢查風格 → `scripts/get_maintainer.pl` 查該寄給誰 → `git send-email` 寄出；用 `b4` 下載與套用列表上的 patch；在 lore.kernel.org 讀歷史討論 | 讀完 `Documentation/process/` 裡的 `howto.rst`、`submitting-patches.rst`、`coding-style.rst`；對自己的測試信箱完整走一次寄送 |
| **K2 第一批 patch** | 從風險低的開始：文件錯誤、編譯警告、`drivers/staging/` 的清理、syzbot（Google 的自動 fuzzing 機器人）回報的 bug；同時學會跑測試：kselftest、KUnit | 至少一個 patch 被合進主線（出現在 `git log --author` 裡） |
| **K3 選定一個子系統深耕** | 訂閱它的郵件列表、每週讀新 patch 與討論、在自己的環境跑它的測試、開始回覆審查意見 | 維護者開始認得你的名字；你審過的 patch 帶著你的 `Reviewed-by:` 被合進去 |
| **K4 成為審查者／維護者** | 持續 K3，主動接下沒人管的小區塊（例如某個 `S: Orphan` 的驅動或測試） | `MAINTAINERS` 裡出現你的名字 |

> 2026-11-09 更新：K0 與 K1 排在第 ② 站之後（前面先上 git、Python 的 T 段）；K2 改成平行軌道 C（K1 之後每月至少一個 patch），
> 另有平行軌道 D 每週讀 LWN（現在開始）。第 ⑥ 站之後是嵌入式平台（E 段）與**驅動開發（D 段）**——台灣的 kernel 相關職缺以驅動／BSP 為主。
> 各段內容見[第九節](#九全課程逐課規劃2026-11-09-重新規劃)。

### kernel 開發的教材（與第一段分開）

| 教材 | 用途 |
|---|---|
| kernel 原始碼裡的 `Documentation/process/` | **流程的權威來源**，其他教學都在轉述它 |
| Linux Foundation 免費課程 *A Beginner's Guide to Linux Kernel Development*（LFD103） | K0～K2 的導覽：編譯、第一個 patch、寄送 |
| Bootlin 的 *Linux kernel and driver development* 訓練教材（免費公開投影片與實驗） | 驅動、裝置模型、同步機制，內容跟著新版 kernel 更新 |
| LWN.net | 每週的 kernel 開發新聞與深度文章；讀它是理解「社群現在在吵什麼」最快的方法 |
| KernelNewbies（kernelnewbies.org） | 新手社群、每個版本的變更摘要 |
| 導師計畫：Linux Foundation 的 LFX Mentorship（Linux Kernel Bug Fixing）、Outreachy | 有人帶著做 K2，也是認識維護者的正式管道 |

較舊但仍常被推薦的書：Robert Love 的 *Linux Kernel Development*（2010，kernel 2.6，觀念仍有用、細節已過時）、
*Linux Device Drivers* 第 3 版（更舊，只適合讀觀念）。**以原始碼與 `Documentation/` 為準，書只當導讀。**

### Rust 在 kernel 裡的位置

Rust 支援從 6.1 版起進入主線，由 Rust for Linux 專案推動，目前主要用在新的驅動與抽象層。
**kernel 的主體仍然是 C**，要當任何子系統的維護者都必須能讀寫 C。Rust 是加分與未來的方向：
第一段「C 寫一次、Rust 重寫一次」（2026-11-24 起集中在 ⑥ 之後的 R 段）的習慣，正好對應 kernel 裡「C 的子系統、Rust 的抽象層」這個現況。

---

## 八、為什麼建議從 netfilter 切入

K3 要選一個子系統。選的原則是：**你已經在用、已經有問題想問、而且能自己測試的**。
你目前最深的正是 netfilter／nftables 與路由（地圖上的 ⑦），這是天然的候選：

- 你已經在讀它的使用者介面（`nft`）與語意（hook、priority、verdict）。
- 你有真實的使用場景（OpenWrt 的 fw4、TPROXY），遇到的問題能變成測試案例。
- 它有獨立的郵件列表（netfilter-devel）與測試（kselftest 裡的 netfilter 測試）。
- 它屬於網路子系統，流程規矩寫在 `Documentation/process/maintainer-netdev.rst`（例如 `net` 與
  `net-next` 兩棵樹的分工、合併窗口期間不收新功能），是必讀的「在地規則」。

**已經可以做的第一個 kernel 閱讀練習**：`net/netfilter/nft_tproxy.c` 的 `nft_tproxy_eval_v4()`，
不到 50 行。[TPROXY與REDIRECT的差別與原理.md](../linux/TPROXY與REDIRECT的差別與原理.md)
裡「找不到 socket 時規則會中斷」「先找已建立的 socket 再找監聽 socket」「只能用在 prerouting」
這幾件事，就是從這個函式讀出來的。**從你已經會用的功能讀進它的原始碼**，是進入 kernel 最自然的方式。

（這不是唯一選擇。若之後對檔案系統、排程或驅動更有興趣，換子系統也完全正常——重點是
選定之後要**長期待在同一個地方**。）

> 2026-11-09 補充：新規劃加了驅動開發（D 段），D 段做完時再決定 K3 要選 netfilter 還是跟驅動工作相關的子系統（例如做過的 I2C、IIO 感測器驅動）。


---

## 九、全課程逐課規劃（2026-11-09 重新規劃）

> 2026-11-09 第 ① 站收尾時重新審視整套課程：舊規劃只有第 ① 站排了逐課內容，而且是憑印象挑主題，漏了「C 語言本身」（第六節的缺口表其實寫了）；
> 也沒有驅動開發、ARM 與開機流程、面試準備。這次對照台灣大廠的職缺（第十一節）與 CS:APP、OSTEP、K&R、LDD3 的章節（第十節）重排，
> 每一章都分配到某一課或標明跳過的理由。討論與使用者的回答見[課程重新規劃紀錄](./課程重新規劃紀錄-第一站收尾時的全面審視.md)。
> 同一天追加：**kernel 那一側的課（K 字尾，約 10 課）**——前面的對照清單沒有一份講 kernel 內部實作，「kernel 自己怎麼做 `fork`、排程、page fault、VFS」整塊漏掉；
> 補上 *Linux Kernel Development* 當第五份對照清單（第十節）。xv6（MIT 6.1810）使用者決定先不排。

### 總順序

| 段 | 課數 | 內容 |
|---|---|---|
| ① 第 1～8 課 | 8 | 已上（2026-09-22～10-31） |
| ① 第 9～12 課 | 4 | C 語言補完 |
| ② | 9＋專案 | 行程與例外控制流（含 Bash 腳本）；專案：迷你 shell |
| T 段 | 3 | git、Python 兩課 |
| K0 | 3 | 自己編 kernel、第一個模組、ARM64 與開機流程 |
| K1 | 2 | 上游工作流程（提早到 K0 之後；之後 K2 改成平行軌道 C） |
| ②K | 3 | kernel 那一側：系統呼叫、`fork`／`execve`、排程器的實作 |
| ③ | 6＋專案 | 記憶體；專案：`malloc` |
| ③K | 3 | kernel 那一側：page fault、buddy 與 slab、page cache |
| ④ | 6＋專案 | 並行；專案：thread pool |
| ④K | 1 | kernel 那一側：spinlock、mutex、RCU、per-CPU 的實作 |
| ⑤ | 5＋專案 | 檔案與 I/O；專案：`ls -l` |
| ⑤K | 2 | kernel 那一側：VFS、區塊 I/O 層 |
| ⑥ | 3＋2＋專案 | 網路（3 課）＋kernel 那一側（⑥K 2 課：`sk_buff`、TCP 在 kernel 裡）；專案：echo server |
| R 段 | 9 | Rust 入門 3 課＋把 ①～⑥ 的專案逐一用 Rust 重寫 6 課（2026-11-24 從 ① 之後移到這裡） |
| E 段 | 4 | 嵌入式平台：ARM64 架構、在實體板子上開機、Buildroot／Yocto、讀 datasheet |
| D 段 | 13＋專案 | 驅動開發；專案：開發板上的 I2C 驅動 |
| AN 段 | 2 | Android 底層（排在最後） |
| C++ 段 | 到時再排 | C++（排在最後） |
| K3／K4 | 以年計 | 選一個子系統深耕（第八節） |

平行軌道 A（資料結構與演算法）從第 ① 站第 12 課學完的那一週開始（每週二、週五）；平行軌道 B（面試準備）從第 ④ 站開始；
平行軌道 C（上游 patch，即原本的 K2）從 K1 上完開始；平行軌道 D（社群閱讀：每週讀 LWN）**現在就開始**。第 ②～⑥ 站的專案只做 C 版，Rust 版集中在 ⑥ 之後的 R 段重寫（2026-11-24 使用者調整）。

使用者 2026-11-09 決定**紮實基礎最優先**，不縮減每課的份量；目標只鎖定大廠（使用者：「不成功，便成仁」）。照約每週 1 課估，全部約兩年。

### 為什麼是這個順序：照依賴關係排

純粹以學習來看，最順的排法是**每一課需要的東西都已經在前面教過**。各段之間的依賴：

```mermaid
flowchart TD
    C1["① 程式怎麼變成能跑的東西<br/>（含 C 語言補完）"] --> P2["② 行程與例外控制流"]
    P2 --> T["T 段：git、Python"]
    T --> K0["K0 自己編 kernel"]
    P2 --> M3["③ 記憶體"]
    M3 --> C4["④ 並行"]
    C4 --> F5["⑤ 檔案與 I/O"]
    F5 --> N6["⑥ 網路"]
    K0 --> K1["K1 上游流程<br/>→ 軌道 C 每月一個 patch"]
    N6 --> R["R 段：Rust 入門＋重寫 ①～⑥ 的專案"]
    R --> E["E 段：嵌入式平台"]
    K0 --> E
    E --> D["D 段：驅動開發"]
    M3 --> D
    C4 --> D
    F5 --> D
    D --> AN["AN 段：Android"]
    AN --> CPP["C++ 段"]
```

圖要看的重點：驅動開發（D 段）**同時依賴 ③④⑤ 和 K0**，所以從學習的角度，它要排在 ⑤ 之後：

- **③ → D**：驅動要配置記憶體（`kmalloc` 與 `GFP` 旗標的意思要懂分頁）、做 DMA（要懂虛擬與實體位址）、實作 `mmap`。
- **④ → D**：中斷處理、spinlock、RCU 都建立在使用者空間的並行觀念上；沒有 ④，kernel 的鎖只能背。
- **⑤ → D**：字元裝置的 `read`／`write`／`poll`／`mmap` 就是在**實作**第 ⑤ 站從使用者空間**呼叫**的東西（阻塞與非阻塞、等待佇列、`epoll`）。先在外面用過，再進去實作，最順。
- **kernel 那一側（K 字尾的課）排在每站之後**：先從使用者空間用過，再進自己編的 kernel 讀它的實作（加 `printk`、`ftrace` 追蹤、`gdb` 接 QEMU）。第 ② 站的 ②K 要等 K0 編好 kernel，所以排在 K0 之後；③K～⑥K 緊接在各站後面。
- **K1 提早到 K0 之後**（2026-11-09 使用者同意）：上游流程只需要會編 kernel 和用 git，不需要等驅動；越早開始送小 patch，貢獻紀錄越早開始累積（maintainer 看的是長期紀錄），也越早熟悉社群。
- **E 段排在 D 段前面**：寫板子上的驅動之前，要先懂 ARM64 的中斷與 MMU（需要 ③）、能在實體板子上把 kernel 開起來（需要 K0）。
- **K0 可以早**：K0 只是編 kernel、開機、載入模組，只需要 ① 和 ②。提早做還有一個學習上的好處：③④⑤ 站可以在自己編的 kernel 裡加 `printk`、看 `/proc`，直接觀察 kernel 那一側。
- **R 段排在 ⑥ 之後**（2026-11-24 使用者調整）：R 段後半要用 Rust 重寫 ①～⑥ 的專案，等六站的 C 版都做完再集中重寫，每一課都有寫好的 C 版可以逐行對照；Rust 也不是 E、D 段的前提（D13 Rust for Linux 在 D 段最後），所以放在 ⑥ 與 E 之間。
- **⑥ 不是 D 的前提**（除了網卡驅動），排在 ⑤ 後面是因為它要用到 ④（並行伺服器）和 ⑤（`epoll`）；它在 D 之前或之後都順。建議排在 D 之前：⑥K-1（kernel 的封包路徑）剛好是進 kernel 內部的過渡，也讓 D 段可以順帶講網卡驅動。

所以結論是**回到舊路線的順序（① → ⑥ 再進 kernel）**，把 K0、K1 提早到 ② 後面，⑥ 之後接 E 段、D 段；Android 與 C++ 排在最後（使用者 2026-11-09 決定）。

### 逐課內容

每一課照 `CLAUDE.md` 的固定流程：實驗、筆記、作業（寫程式的題目附 good taste 參考解答）、自我測驗、複習。
「教材」欄寫主要對照的章節；CS:APP 指第 3 版、OSTEP 指線上版的章號、TLPI 指 *The Linux Programming Interface* 的章號、
LDD3 指 *Linux Device Drivers* 第 3 版（觀念參考，細節以現行 kernel 原始碼與 `Documentation/` 為準）。課程中可以依實際情況拆課或合併，改了就更新這一節。

#### 第 ① 站（續）：C 語言補完

| 課 | 主題與內容 | 教材 | 作業方向 |
|---|---|---|---|
| 9 | **位元運算與型別轉換規則**：`&`／`\|`／`^`／`~`／`<<`／`>>`；遮罩的設定、清除、測試、切換；位移的未定義行為（移超過寬度、負數左移）；算術與邏輯右移；整數提升與一般算術轉換（為什麼 `char + char` 是 `int`）；**一節**浮點數 IEEE 754（符號、指數、有效數字，`0.1` 為什麼不精確，kernel 為什麼不用浮點） | CS:APP 2.1.7～2.1.10、2.3、2.4 | 解析權限位元／旗標的小工具；位元技巧題 |
| 10 | **`struct`、`union`、`enum`、`typedef`、`const`、函式指標**：記憶體版面、對齊與 padding（`offsetof`、`sizeof`、`packed`）；組語怎麼存取 `struct` 欄位與陣列；`union` 看同一段 byte；`const int *` 與 `int *const`；`volatile` 的真正意思與 kernel 為什麼不鼓勵；函式指標、callback（`qsort`）、操作表（`file_operations` 的預告） | CS:APP 3.8～3.9；K&R 第 5～6 章 | 用操作表寫一個可換後端的小程式 |
| 11 | **動態記憶體與鏈結串列**：`malloc`／`calloc`／`realloc`／`free`；記憶體錯誤五種（洩漏、use-after-free、double free、越界、未初始化）用 ASan／LeakSanitizer／Valgrind 抓；指標的指標；單向鏈結串列（Linus 的 `**pp` 刪節點）；kernel 的嵌入式串列 `list_head` 與 `container_of`；`goto` 集中清理資源 | CS:APP 9.9（只到 API）、9.11；Linux `include/linux/list.h` | 用 `container_of` 寫嵌入式串列 |
| 12 | **前處理器與安全的 C**：巨集的陷阱（括號、重複求值、`do { } while (0)`、`#`／`##`）、GNU 擴充（`typeof`、statement expression、`__attribute__`）、`#ifdef` 條件編譯（kernel 的 `CONFIG_`）、標頭檔裡的 `static inline`；字串函式的陷阱（`strcpy`／`strncpy`／`strscpy`／`snprintf`／`memcpy`）；緩衝區溢位攻擊與防禦（canary、ASLR、NX） | CS:APP 3.10；kernel `coding-style.rst` 第 12 節 | 讀懂並改寫 kernel 風格的巨集；溢位實驗 |

舊規劃的第 9 課「Rust 重寫 `wc`」改成 R 段第 4 課（2026-11-24 起 R 段排在第 ⑥ 站之後，見〈R 段〉）。

#### 第 ② 站：行程與例外控制流

| 課 | 主題與內容 | 教材 |
|---|---|---|
| 1 | **從使用者態進到核心**：user mode／kernel mode、例外的四種（中斷、trap、fault、abort）、`syscall` 指令與系統呼叫表、vDSO、`strace` 是怎麼辦到的（`ptrace` 預告）、context switch 的概念 | CS:APP 8.1；OSTEP 第 6 章 |
| 2 | **行程**：PID、`/proc/<pid>/`、`fork`、行程樹、`exit`／`wait`、殭屍與孤兒 | CS:APP 8.2～8.4；OSTEP 第 4～5 章；TLPI 第 24～26 章 |
| 3 | **`execve` 與程式載入**：接回第 1 課的 ELF 與 `ld.so`、環境變數、新程式的堆疊上放了什麼 | CS:APP 8.4、7.9；TLPI 第 27 章 |
| 4 | **fd 與重新導向**：fd 表、開啟檔案表、inode 三層；`open`／`read`／`write`／`close` 與 `stdio` 的差別；`dup2`、`O_CLOEXEC` | CS:APP 10.1～10.10；TLPI 第 4～5 章 |
| 5 | **管線**：`pipe`、兩個行程串起來、`SIGPIPE`、管線的緩衝 | TLPI 第 44 章 |
| 6 | **signal（一）**：產生、遞送、處理；`sigaction`；async-signal-safe；在 handler 裡保存 `errno` | CS:APP 8.5；TLPI 第 20～22 章 |
| 7 | **signal（二）與工作控制**：行程群組、session、控制終端、Ctrl-C／Ctrl-Z、前景與背景 | TLPI 第 34 章 |
| 8 | **CPU 排程**：排程要解決的問題、MLFQ、Linux 的 CFS 與 EEVDF、`nice`、CPU affinity；用 `chrt`、`taskset`、`/proc/<pid>/sched` 觀察 | OSTEP 第 7～10 章 |
| 9 | **Bash 腳本**：變數與引號、條件與迴圈、函式、`set -euo pipefail`、`trap`；排在學完行程、管線、signal 之後，每個語法都能對回本站的觀念 | `man bash`；*Bash Reference Manual* |
| 專案 | **迷你 shell**（C 版；Rust 版在 R5）：執行命令、`$?`、`>`／`<` 重新導向、`\|` 管線、Ctrl-C 不殺掉 shell | CS:APP shell lab |

#### T 段與 K0：git、Python 與自己編 kernel（第 ② 站之後）

| 課 | 主題與內容 | 教材 |
|---|---|---|
| T1 | **git 的資料模型**：blob／tree／commit、分支只是指標、`rebase`、`bisect`（kernel 找出哪個 commit 引入 bug 的標準工具）、`format-patch` | *Pro Git* 第 10 章 |
| T2 | **Python 入門**（給會 Go／PHP 的人）：型別、容器（`list`／`dict`／`set`）、例外、模組與套件、虛擬環境 | Python 官方教學 |
| T3 | **Python 自動化**：`subprocess`、正規表示式解析 log、`argparse`、寫測試腳本 | Python 官方文件 |
| K0-1 | **編譯 kernel 並用 QEMU 開機**：原始碼目錄結構、Kconfig／`make menuconfig`、`make`、用 busybox 做最小 initramfs、`qemu-system-x86_64` 開機 | LFD103；`Documentation/admin-guide/README.rst` |
| K0-2 | **第一個核心模組**：Kbuild、`insmod`／`rmmod`／`modinfo`、`printk` 與 `dmesg`、`module_param`、授權與 taint | LDD3 第 2 章 |
| K0-3 | **ARM64 與開機流程**：交叉編譯（`ARCH=arm64 CROSS_COMPILE=`）、`qemu-system-aarch64 -M virt`、開機流程（ROM → bootloader／U-Boot → kernel → init）、device tree 是什麼（`.dts` → `.dtb`） | Bootlin 的 embedded Linux 教材 |

#### K1：上游工作流程（K0 之後，2026-11-09 提早）

| 課 | 主題與內容 |
|---|---|
| K1-1 | `Documentation/process/` 導讀：`submitting-patches.rst`、`coding-style.rst`；`checkpatch.pl`、`get_maintainer.pl` |
| K1-2 | `git format-patch`／`send-email`、`b4`、在 lore.kernel.org 讀討論；寄給自己的測試信箱走一次 |

原本的 K2（第一批 patch）改成平行軌道 C，從 K1 上完開始。

#### ②K：kernel 那一側——行程（K1 之後）

用 K0 編好的 kernel：讀原始碼、加 `printk`、用 `ftrace` 追蹤、`qemu -s -S` 加 `gdb` 一步一步走。

| 課 | 主題與內容 | 教材 |
|---|---|---|
| ②K-1 | **系統呼叫的實作**：`entry_64.S` 的進入點、系統呼叫表、`SYSCALL_DEFINE` 巨集；**自己加一個系統呼叫**，從使用者程式呼叫它 | LKD 第 5 章；`arch/x86/entry/` |
| ②K-2 | **`task_struct` 與 `fork`／`execve` 的實作**：`copy_process` 複製了什麼、`execve` 在 kernel 裡怎麼載入 ELF（接回第 ① 站第 1 課） | LKD 第 3 章；`kernel/fork.c`、`fs/exec.c`、`fs/binfmt_elf.c` |
| ②K-3 | **排程器的實作**：排程類別（`sched_class`）、EEVDF、run queue、context switch 的 `switch_to` | LKD 第 4 章（CFS 時代，觀念可用）；`kernel/sched/`、`Documentation/scheduler/` |

#### 第 ③ 站：記憶體

| 課 | 主題與內容 | 教材 |
|---|---|---|
| 1 | **記憶體階層與快取**：locality、cache line、命中與失誤；寫程式量測不同步長的速度；false sharing 預告 | CS:APP 第 6 章 |
| 2 | **位址空間與分頁**：`/proc/<pid>/maps`、虛擬與實體位址、頁表、x86-64 與 ARM64 的四層頁表 | CS:APP 9.1～9.6；OSTEP 第 13、15～20 章 |
| 3 | **TLB、page fault、寫入時複製**：minor／major fault、demand paging、`fork` 的寫入時複製；第 7 課延到本站的 10-2、10-3 在這課作答 | CS:APP 9.7～9.8；OSTEP 第 19 章 |
| 4 | **`mmap`**：檔案對映與匿名對映、共享記憶體、`/proc/<pid>/smaps` 的 `Pss` | CS:APP 9.8；TLPI 第 49 章 |
| 5 | **`malloc` 怎麼來的**：`brk`／`mmap`、隱式與顯式空閒串列、分割與合併、glibc 的 arena | CS:APP 9.9；OSTEP 第 17 章 |
| 6 | **換頁與回收**：swap、page cache 預告、overcommit、OOM killer | OSTEP 第 21～22 章 |
| 專案 | **自己的 `malloc`**（C 版）；Rust 版在 R6（`unsafe`、原始指標與 `GlobalAlloc`） | CS:APP malloc lab |

#### ③K：kernel 那一側——記憶體

| 課 | 主題與內容 | 教材 |
|---|---|---|
| ③K-1 | **page fault 的處理路徑**：`exc_page_fault` → `handle_mm_fault`、`mm_struct` 與 VMA、寫入時複製在 kernel 裡怎麼做 | LKD 第 15 章；`mm/memory.c`、`arch/x86/mm/fault.c` |
| ③K-2 | **實體記憶體的配置**：zone、buddy allocator、slab（SLUB）；`/proc/buddyinfo`、`/proc/slabinfo` | LKD 第 12 章；`mm/page_alloc.c`、`mm/slub.c` |
| ③K-3 | **page cache 與回寫**：`address_space`、髒頁、writeback、`drop_caches` 實驗 | LKD 第 16 章；`mm/filemap.c` |

#### 第 ④ 站：並行

| 課 | 主題與內容 | 教材 |
|---|---|---|
| 1 | **執行緒**：跟行程差在哪、`pthread_create`／`join`、共享與不共享的東西 | CS:APP 12.3；OSTEP 第 26～27 章 |
| 2 | **競態條件**：重現計數器的 bug、從組語看 `i++` 為什麼不是原子操作、ThreadSanitizer | CS:APP 12.4～12.5 |
| 3 | **mutex 與死結**：臨界區、死結的四個條件、上鎖順序 | OSTEP 第 28～29、32 章 |
| 4 | **條件變數與 semaphore**：生產者與消費者 | OSTEP 第 30～31 章 |
| 5 | **原子操作與記憶體順序**：CAS、自己寫 spinlock、memory barrier、C11 `<stdatomic.h>`；為 kernel 的 spinlock、RCU 鋪路 | *Rust Atomics and Locks* 第 1～3 章的觀念（用 C 寫）；`Documentation/memory-barriers.txt` 導讀 |
| 6 | **執行緒安全與可重入**：`strtok` 與 `strtok_r`、signal 與執行緒、per-CPU 與 RCU 的觀念 | CS:APP 12.7 |
| 專案 | **thread pool＋會出競態的計數器**：先重現 bug 再修（C 版）；Rust 版在 R7（`Send`／`Sync`、`Arc`／`Mutex`、atomic） | — |

#### ④K：kernel 那一側——並行

| 課 | 主題與內容 | 教材 |
|---|---|---|
| ④K | **kernel 鎖的實作**：spinlock（qspinlock）、mutex 的快慢路徑、RCU 的原理（grace period）、per-CPU 變數；為什麼中斷裡不能睡 | LKD 第 9～10 章；`kernel/locking/`、`Documentation/RCU/whatisRCU.rst` |

#### 第 ⑤ 站：檔案與 I/O

| 課 | 主題與內容 | 教材 |
|---|---|---|
| 1 | inode、目錄項、硬連結與符號連結、`stat`、權限位元與 `umask` | CS:APP 10.6～10.7；TLPI 第 15、18 章 |
| 2 | 緩衝的層次：`stdio` 緩衝、page cache、磁碟；`fsync`、`O_DIRECT`；用 `strace` 比較 | TLPI 第 13 章 |
| 3 | 檔案系統的實作：superblock、bitmap、inode table；ext4 的 extent；VFS 與掛載 | OSTEP 第 39～41 章 |
| 4 | 崩潰一致性：`fsck` 與 journaling；SSD、eMMC、UFS（BSP 常碰到的儲存裝置） | OSTEP 第 42、44 章 |
| 5 | 阻塞與非阻塞、`select`／`poll`／`epoll`、`io_uring` 簡介 | TLPI 第 63 章 |
| 專案 | 自己的 `ls -l`（C 版；Rust 版在 R8）；有無緩衝寫檔的效能比較 | — |

#### ⑤K：kernel 那一側——檔案與 I/O

| 課 | 主題與內容 | 教材 |
|---|---|---|
| ⑤K-1 | **VFS**：superblock、inode、dentry、file 四種物件；路徑查找；`read` 怎麼從 VFS 轉給 ext4 | LKD 第 13 章；`fs/`、`Documentation/filesystems/vfs.rst` |
| ⑤K-2 | **區塊 I/O 層**：`bio`、request queue、I/O 排程器（mq-deadline 等）；用 `blktrace` 觀察 | LKD 第 14 章；`block/` |

#### 第 ⑥ 站：網路

| 課 | 主題與內容 | 教材 |
|---|---|---|
| 1 | socket API、TCP 的 client 與 server（echo） | CS:APP 11.4；Beej |
| 2 | TCP 交握與狀態機、backlog；用 `tcpdump`、`ss` 觀察 | TLPI 第 61 章 |
| 3 | 並行伺服器：多行程、多執行緒、`epoll` 三種版本比較 | CS:APP 12.1～12.2 |
| ⑥K-1 | **kernel 那一側：封包的路徑**：`sk_buff`、NAPI、網卡驅動在哪裡、netfilter hook（接回 `linux/` 的舊筆記）；用 `ftrace` 追一個封包從網卡到 socket | `Documentation/networking/`；`net/core/` |
| ⑥K-2 | **kernel 那一側：TCP 的實作**：`struct sock`、TCP 狀態機在 kernel 裡的樣子、backlog 的兩個佇列、`tcp_v4_rcv` | `net/ipv4/tcp*.c` |
| 專案 | echo server 三種版本＋最小 HTTP 伺服器（C 版）；Rust 版在 R9（`std::net`） | CS:APP Tiny |

#### R 段：Rust 入門與重寫各站專案（第 ⑥ 站之後、E 段之前，2026-11-24 調整）

使用者 2026-11-09 決定保留 Rust：C 版專案做完後用 Rust 重寫，筆記補一段「C 與 Rust 的差別」。
2026-11-24 使用者調整：R 段從第 ① 站之後移到這裡；第 ②～⑥ 站只做 C 版，六個專案的 Rust 版集中在 R 段後半逐一重寫，每課對照已經寫好的 C 版。

| 課 | 主題與內容 | 教材 |
|---|---|---|
| R1 | `cargo`、基本語法、所有權與 move | *The Rust Programming Language* 第 1～4 章 |
| R2 | 借用與生命週期、slice、`String` 與 UTF-8 | 同上第 4、8 章 |
| R3 | `enum`／`match`、`Result` 與 `?`、trait 入門 | 同上第 6、9、10 章 |
| R4 | **重寫第 ① 站的 `wc`**：命令列參數、檔案讀取、錯誤處理（`errno`／`perror` 對照 `Result`） | — |
| R5 | **重寫第 ② 站的迷你 shell**：`std::process::Command`、重新導向與管線、signal（Rust 沒有內建，用 `libc`／`nix` crate，第一次碰 `unsafe` 與 FFI） | 同上第 13 章（closure、iterator） |
| R6 | **重寫第 ③ 站的 `malloc`**：`unsafe`、原始指標、`GlobalAlloc` | 同上第 19 章；*The Rustonomicon* |
| R7 | **重寫第 ④ 站的 thread pool**：`Send`／`Sync`、`Arc`／`Mutex`、atomic；C 版的資料競爭在 Rust 變成編譯錯誤 | 同上第 16 章；*Rust Atomics and Locks* |
| R8 | **重寫第 ⑤ 站的 `ls -l`**：`std::fs`、metadata、權限位元 | — |
| R9 | **重寫第 ⑥ 站的 echo server**：`std::net`、多執行緒版 | 同上第 20 章 |

R4～R9 每課的筆記都補一段「C 與 Rust 的差別」。

#### E 段：嵌入式平台（R 段之後、D 段之前，2026-11-09 新增；2026-11-24 R 段插在 ⑥ 與 E 之間）

開發板在 E 段之前買好（使用者 2026-11-09 決定要買；到時再查型號與價格）。

| 課 | 主題與內容 | 教材 |
|---|---|---|
| E1 | **ARM64 架構**：exception level（EL0～EL3）、例外與中斷向量、GIC 中斷控制器、MMU 與頁表格式、PSCI；讀懂基本的 ARM64 組合語言（對照第 ① 站第 4、5 課的 x86-64） | *Arm Architecture Reference Manual* 導讀、`arch/arm64/` |
| E2 | **在實體板子上開機**：自己編 U-Boot、kernel 與 DTB；序列埠 console；開不了機時怎麼查（從 bootloader 的輸出到 `earlycon`） | U-Boot 文件；板子的官方文件 |
| E3 | **Buildroot／Yocto**：交叉工具鏈、root filesystem、映像檔怎麼組出來（兩個都介紹，實作選一個；職缺上哪個常見要先查證） | Buildroot 手冊、Yocto Project 文件 |
| E4 | **讀 datasheet 與暫存器表**、硬體介面基礎（GPIO、UART、I2C、SPI 的訊號）、用邏輯分析儀看匯流排 | 感測器與 SoC 的 datasheet |

#### D 段：驅動開發（E 段之後）

D1～D8 可以在 QEMU 上做，也可以直接在 E 段準備好的板子上做；D9 起一定用實體開發板。

| 課 | 主題與內容 | 教材 |
|---|---|---|
| D1 | **字元裝置**：`cdev` 與 `misc` 裝置、`file_operations`、`copy_to_user`／`copy_from_user` 為什麼不能直接用指標 | LDD3 第 3 章 |
| D2 | **跟使用者空間溝通**：`ioctl`、sysfs、debugfs、procfs，什麼時候用哪個 | LDD3 第 6 章；`Documentation/filesystems/sysfs.rst` |
| D3 | **kernel 的記憶體配置**：`kmalloc`／`vmalloc`／`GFP_KERNEL` 與 `GFP_ATOMIC`、slab、頁面配置 | LDD3 第 8 章；`Documentation/core-api/memory-allocation.rst` |
| D4 | **kernel 裡的並行**：spinlock、mutex、atomic、lockdep、RCU 入門 | LDD3 第 5 章；`Documentation/RCU/` |
| D5 | **時間與延後執行**：jiffies、timer、workqueue、softirq | LDD3 第 7 章 |
| D6 | **中斷**：`request_irq`、上半部與下半部、threaded IRQ | LDD3 第 10 章 |
| D7 | **裝置模型**：bus、device、driver、`probe`、platform driver | LDD3 第 14 章；`Documentation/driver-api/driver-model/` |
| D8 | **device tree**：語法、`compatible`、binding、在驅動裡讀屬性 | `Documentation/devicetree/` |
| D9 | **I2C 與 SPI 驅動**、GPIO 與 pinctrl | `Documentation/i2c/`、`Documentation/spi/` |
| D10 | **MMIO、DMA、PCIe 與 USB 的概念**：`ioremap`、DMA mapping、BAR | LDD3 第 9、12、13、15 章 |
| D11 | **kernel 除錯**：oops 解讀（`decode_stacktrace.sh`）、`ftrace`／`trace-cmd`、dynamic debug、KASAN／KCSAN、`kgdb`、`kdump` 與 `crash` | `Documentation/dev-tools/`、`Documentation/trace/` |
| D12 | **電源管理**：runtime PM、suspend／resume、clock 與 regulator 框架 | `Documentation/power/` |
| D13 | **Rust for Linux**：kernel 裡的 Rust 抽象層、用 Rust 寫一個簡單模組 | `Documentation/rust/` |
| 專案 | **在開發板上的 I2C 感測器驅動＋device tree**，放 GitHub 當作品 | — |

#### AN 段與 C++ 段：排在最後（2026-11-09 使用者決定）

| 課 | 主題與內容 |
|---|---|
| AN1 | **Android 的 kernel**：AOSP 的 kernel 怎麼建置、GKI 與 vendor module 的分工、`ramdisk` 與分割區 |
| AN2 | **Android 上除錯**：`adb`、`logcat` 與 `dmesg`、bugreport、Perfetto |
| C++ | 課數到時再排；以當時職缺的要求為準 |

#### 平行軌道

**A. 資料結構與演算法**（第 ① 站第 12 課學完（測驗全部過關）的那一週開始，每週二、週五各一次（2026-11-09 使用者指定開始時間，星期由 Claude 訂）；用 C 寫，R 段之後可以改用 Rust 或兩種都寫；使用者要考外商，練越多越好）：陣列與字串、鏈結串列、堆疊與佇列、雜湊表、二元樹與 BST、
heap、排序、二分搜尋、圖的 BFS／DFS、動態規劃入門；外加 kernel 會用到的 rbtree、bitmap、xarray 的觀念。
用 LeetCode 練題（用 C 寫）。不排進主線、不擋進度；練習照樣批改，但不排間隔複習（要排的話再決定）。

**B. 面試準備**（從第 ④ 站開始，每週 1 次）：C 語言筆試題型（把各課的觀念整理成考古題形式）、OS 高頻題口頭回答、
用英文說明自己的作品與 OS 觀念題（外商面試）、履歷與作品集（GitHub）。

**C. 上游 patch**（原本的 K2；K1 上完開始，**每個月至少送一個 patch**）：kselftest、KUnit；從 `drivers/staging/`、文件錯誤、編譯警告、syzbot 回報開始；
之後隨著 K 字尾的課與 D 段，往有興趣的子系統靠。每個 patch 的來回（審查意見、修改版本）記進進度檔。

**D. 社群閱讀**（**現在就開始**，每週 1 次，2026-11-09 使用者同意）：讀 LWN.net 當週的 kernel 文章（免費版晚一週開放），挑一篇在對話裡講給 Claude 聽或提問；
K1 之後加上在 lore.kernel.org 追一個子系統的郵件列表。目的是熟悉社群在討論什麼、誰在維護什麼。

---

## 十、教材章節對照表

每一章都要嘛分配到某一課，要嘛標明跳過並寫理由。新增或調整課程時，這張表要跟著改。

### CS:APP（第 3 版）

| 章 | 內容 | 放在哪 |
|---|---|---|
| 1 | 系統概覽 | 第 ① 站第 1 課（已上） |
| 2.1～2.3 | 資訊的儲存、整數的表示與運算 | 第 2 課（已上）；位元運算（2.1.7～2.1.10）補在第 9 課 |
| 2.4 | 浮點數 | 第 9 課的一節 |
| 3.1～3.7 | 機器碼、資料移動、算術、控制、函式呼叫 | 第 4、5 課（已上） |
| 3.8～3.9 | 陣列、`struct`、`union`、對齊 | 第 10 課 |
| 3.10 | 指標與緩衝區溢位 | 第 3 課（已上，部分）、第 12 課 |
| 3.11 | 浮點指令 | **跳過**：路線決定不學 SIMD 與浮點指令 |
| 4 | 處理器架構（Y86） | **跳過**：硬體設計，跟驅動與 kernel 工作關係小 |
| 5 | 程式效能最佳化 | **跳過，需要時補**：用到 `perf` 時（D11 或工作後）再教 |
| 6 | 記憶體階層 | 第 ③ 站第 1 課 |
| 7 | 連結 | 第 1、6、7 課（已上） |
| 8 | 例外控制流 | 第 ② 站第 1～7 課 |
| 9 | 虛擬記憶體 | 第 ③ 站第 2～6 課；9.9、9.11 的 API 部分在第 11 課 |
| 10 | 系統層級 I/O | 第 ② 站第 4 課、第 ⑤ 站 |
| 11 | 網路程式設計 | 第 ⑥ 站 |
| 12 | 並行程式設計 | 第 ④ 站、第 ⑥ 站第 3 課 |

### OSTEP

| 部分 | 章 | 放在哪 |
|---|---|---|
| 虛擬化 CPU | 4～6 行程、API、limited direct execution | 第 ② 站第 1～2 課 |
| | 7～10 排程 | 第 ② 站第 8 課 |
| 虛擬化記憶體 | 13～24 | 第 ③ 站 |
| 並行 | 26～33 | 第 ④ 站；第 33 章事件驅動在第 ⑤ 站第 5 課 |
| 持久化 | 36～37 I/O 裝置、硬碟 | D10（裝置與 DMA）、第 ⑤ 站第 4 課 |
| | 38 RAID | **跳過**：伺服器儲存方向才需要 |
| | 39～45 檔案系統、崩潰一致性、SSD、資料完整性 | 第 ⑤ 站第 1～4 課（第 43 章 LFS、第 45 章資料完整性只講觀念） |
| | 47～50 分散式系統 | **跳過**：不在目標職缺範圍 |
| 安全 | 52～57 | **跳過**：安全相關的部分（溢位、權限）已分散在第 12 課、第 ⑤ 站第 1 課 |

### C 語言（以 K&R 第 2 版章節為清單）

| 章 | 內容 | 放在哪 |
|---|---|---|
| 1 | 入門 | 第 1 課（已上） |
| 2 | 型別、運算子、運算式 | 第 2 課（已上）；位元運算與型別轉換在第 9 課 |
| 3 | 控制流程 | 第 4 課（從組語的角度，已上）；`goto` 在第 11 課 |
| 4 | 函式與程式結構、前處理器 | 第 1、6 課（已上）；巨集在第 12 課 |
| 5 | 指標與陣列 | 第 2、3 課（已上）；指標的指標、函式指標在第 10、11 課 |
| 6 | 結構 | 第 10、11 課 |
| 7 | 輸入與輸出 | 第 8 課（已上） |
| 8 | UNIX 系統介面 | 第 ② 站第 4 課 |

### kernel 內部（以 *Linux Kernel Development* 第 3 版的 20 章為清單）

2026-11-09 追加的第五份清單。這本書是 2010 年的（kernel 2.6），觀念還能用，細節以現行原始碼為準。

| 章 | 內容 | 放在哪 |
|---|---|---|
| 1 | kernel 簡介 | 第 ① 站延伸筆記〈GNU是什麼〉（已有）、K0-1 |
| 2 | 取得與編譯 kernel | K0-1 |
| 3 | 行程管理 | ②K-2 |
| 4 | 行程排程 | ②K-3 |
| 5 | 系統呼叫 | ②K-1 |
| 6 | kernel 的資料結構（list、queue、map、rbtree） | 第 11 課（`list_head`）、平行軌道 A（rbtree 等） |
| 7、8 | 中斷、下半部 | D5、D6 |
| 9、10 | 同步的觀念與方法 | ④K、D4 |
| 11 | 計時器與時間 | D5 |
| 12 | 記憶體管理 | ③K-2、D3 |
| 13 | VFS | ⑤K-1 |
| 14 | 區塊 I/O 層 | ⑤K-2 |
| 15 | 行程位址空間 | ③K-1 |
| 16 | page cache 與回寫 | ③K-3 |
| 17 | 裝置與模組 | K0-2、D7 |
| 18 | 除錯 | D11 |
| 19 | 可攜性 | K0-3、E1（ARM64）；**其餘跳過**：用到其他架構時再補 |
| 20 | patch、開發與社群 | K1、平行軌道 C、D |

### 另外的進階選項

- **xv6（MIT 6.1810）**：教學用的小作業系統，實驗是自己改 kernel。2026-11-09 使用者決定**先不排**；Linux 的 K 字尾課程涵蓋同樣的觀念，之後想更深入再挑幾個實驗做。

### Linux 驅動（以 LDD3 的章節與 Bootlin 教材為清單）

| 主題 | 放在哪 |
|---|---|
| 模組、Kbuild | K0-2 |
| 字元裝置、`ioctl`、sysfs | D1、D2 |
| 並行與競爭、時間、記憶體配置 | D3～D5 |
| 中斷 | D6 |
| 裝置模型、device tree、平台驅動 | D7、D8 |
| I2C、SPI、GPIO | D9 |
| PCI、USB、DMA、MMIO | D10（觀念為主） |
| 網路驅動 | ⑥K-1（觀念）；網通方向再深入 |
| TTY 驅動、區塊驅動 | **跳過**：職缺少，需要時再補 |
| 除錯工具 | D11 |
| 電源管理 | D12 |
| Android | AN 段（最後） |

---

## 十一、職缺需求對照表

2026-11-09 用網路搜尋整理台灣的 Linux kernel 相關職缺（聯發科、NVIDIA、Google、瑞昱、聯詠、高通、AMD 等）與面試心得；各公司的方向與共同點見[課程重新規劃紀錄第一節](./課程重新規劃紀錄-第一站收尾時的全面審視.md#一台灣的-linux-kernel-相關職缺在要什麼)。下表是反方向的對照：每一項要求在哪一課學到。

| 職缺或面試上的要求 | 在哪一課學到 |
|---|---|
| C：指標、指標的指標、陣列的指標 | 第 2、3、10、11 課 |
| C：位元運算 | 第 9 課 |
| C：`static`、`volatile`、`const`、巨集、函式指標 | 第 6、10、12 課 |
| 變數放在 stack／data／bss 哪裡 | 第 1、6 課（已上）、第 ③ 站第 2 課 |
| user mode 與 kernel mode、trap、系統呼叫流程 | 第 ② 站第 1 課 |
| 中斷、context switch | 第 ② 站第 1 課、②K-3、D6 |
| 系統呼叫在 kernel 裡的流程 | ②K-1 |
| kernel 內部（行程、排程、記憶體、VFS） | ②K、③K、⑤K |
| 虛擬與實體位址 | 第 ③ 站第 2～3 課 |
| spinlock、mutex、semaphore、atomic、死結 | 第 ④ 站、D4 |
| Linux device driver | D1～D10 |
| I2C、SPI、PCIe、USB | D9、D10 |
| device tree、U-Boot、board bring-up | K0-3、E2、D8 |
| ARM 架構 | K0-3（交叉編譯）、E1（exception level、GIC、MMU） |
| kernel 移植、CVE 修補 | T1（`git`）、K1（找 patch、套 patch）、D11 |
| 效能與功耗 | 第 ③ 站第 1 課（快取）、D12 |
| GCC、toolchain | 第 1、6、7 課（已上） |
| Git | T1、K1 |
| Python／Bash 腳本 | T2、T3；第 ② 站第 9 課 |
| TCP/IP、WiFi | 第 ⑥ 站（網通方向要提前） |
| Linux upstream 貢獻 | K1、平行軌道 C（每月 patch）、D（社群閱讀） |
| Android BSP | AN 段（最後） |
| Buildroot／Yocto、讀 datasheet | E3、E4 |
| C++ | C++ 段（最後） |
| 資料結構與演算法 | 平行軌道 A |
| Rust（加分） | R 段（含各站專案的 Rust 重寫）、D13 |

**來源**（職缺彙整網站的刊登日期不一，以各公司官網的現行職缺為準）：

- 聯發科：[1111 Linux嵌入式軟體工程師(Kernel)](https://www.1111.com.tw/job/97390313/)、[freehire 嵌入式 Linux 軟體資深工程師／技術經理_新竹](https://freehire.me/jobs/qian-ru-shi-linux-ruan-ti-zi-shen-gong-cheng-shi-ji-shu-jing-li-xin-zhu-lian-fa-ke-ji-gu-fen-you-xian-gong-si-daqp7l6o)、[Dcard 聯發科 GPU 系統軟體工程師](https://www.dcard.tw/f/tech_job/p/260919645)
- NVIDIA：[Senior Firmware Application Engineer - System Software（台北）](https://www.dreamworkhq.com/job/1d05ed04-e97b-45c5-9cb0-e5a980d32fa3)、[System Software Engineer - GPU and SOC（2027 研替實習）](https://nvidia.wd5.myworkdayjobs.com/en-US/NVIDIAExternalCareerSite/job/Taiwan-Taipei/System-Software-Engineer---GPU-and-SOC--2027-RDSS-Intern-_JR2023628)、[Senior Systems Software Engineer, Base OS - Kernel](https://jobs.nvidia.com/careers/job/893393655081)
- Google：[Senior Software Engineer, Kernel and AI Diagnostics, Pixel](https://freehire.me/jobs/senior-software-engineer-kernel-and-ai-diagnostics-pixel-google-mei-shang-ke-gao-guo-ji-you-xian-gong-si-slmbx3jx)、[Software Engineer III, Embedded, Pixel Core USB](https://workopia.io/jobs/84d247c2f6edd4c705ef708b8ddf5836)、[Software Engineer, Embedded Software, Silicon](https://www.google.com/about/careers/applications/jobs/results/81797496413528774)
- 瑞昱：[Driver/MCU firmware 系統設計開發工程師](https://freehire.me/jobs/driver-mcu-firmware-xi-tong-she-ji-kai-fa-gong-cheng-shi-realtek-dcsu4aud)、[Switch/Router/Gateway 軟韌體設計工程師](https://freehire.me/jobs/switch-router-gatewayruan-ren-ti-she-ji-gong-cheng-shi-realtek-5mjkv45l)、[WiFi 系統設計工程師](https://freehire.me/jobs/wifixi-tong-she-ji-gong-cheng-shi-c2-realtek-vjmf5zrn)
- 聯詠、研華、緯致：[聯詠 Linux BSP Engineer](https://freehire.me/jobs/linux-bsp-engineer-i6p-lian-yong-ke-ji-gu-fen-you-xian-gong-si-idb4wxh7)、[研華 Linux BSP Engineer](https://workopia.io/jobs/8bc1b5163b51d1fe3987cff63a8806f6)、[緯致 BSP Engineer](https://freehire.me/jobs/s-bsp-engineer-hsinchu-wei-zhi-ke-ji-gu-fen-you-xian-gong-si-y3tlj6ky)
- 整體行情：[Glassdoor 台灣 linux kernel 職缺](https://www.glassdoor.sg/Job/taiwan-linux-kernel-jobs-SRCH_IL.0,6_IN240_KO7,19.htm)、[智微 Firmware Engineer (SoC)](https://freehire.me/jobs/firmware-engineer-soc-zhi-wei-ke-ji-gu-fen-you-xian-gong-si-op4bc4sb)
- 面試心得（2016～2022 年，題型可參考）：[聯發科研替面試心得](https://medium.com/hungys-blog/mediatek-rdss-interview-562697e9fc03)、[面試紀錄＆練習（聯發科）](https://hackmd.io/@chiangkd/interview)、[2022 聯發科軟韌體實習面試](https://medium.com/@firmw.life/2022%E8%81%AF%E7%99%BC%E7%A7%91%E8%BB%9F%E9%9F%8C%E9%AB%94%E5%AF%A6%E7%BF%92%E9%9D%A2%E8%A9%A6-a5eef7a908d9)、[PTT 研替面試心得（聯發科）](https://www.ptt.cc/man/Tech_Job/DB04/D72B/DA3E/D98E/DB15/M.1472217025.A.0D8.html)

---
