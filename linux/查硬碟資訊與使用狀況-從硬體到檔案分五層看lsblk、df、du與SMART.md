# 我的硬碟是什麼、切成幾塊、還剩多少、健不健康？——從硬體到檔案分五層看 `lsblk`、`df`、`du` 與 SMART

> 日期：2026-11-17
> 情境：使用者提問「我該怎麼查我的硬碟情況與資訊」。既有筆記只有 [fd 那篇](./fd是什麼-行程的檔案描述符表.md) 順帶用到 `df -h` 與 `lsof +L1`，沒有系統講過。
> 對應檔案：無（只讀系統資訊，沒有改任何設定檔）。
> 適用範圍：本機 Ubuntu 24.04、kernel 7.0.0-43、util-linux 的 `lsblk`／`findmnt`／`blkid`、coreutils 的 `df`／`du`。本機一顆 Samsung 1 TB NVMe SSD，Windows＋Ubuntu 雙系統。
> 權限：第二～五節全部用一般使用者實測；第六節的 SMART 健康資料要 root 加另外裝的套件，**未實測**（本機沒有 `smartctl`、`nvme`，`sudo` 要密碼）。

**一句話結論：「硬碟的情況」其實是五層不同的問題——哪顆硬體（`lsblk -d`）、怎麼切（`lsblk -f`）、掛在哪（`findmnt`）、還剩多少（`df` 看整個檔案系統、`du` 看某個目錄）、健不健康（`smartctl`／`nvme smart-log`，要 root）；先想清楚你問的是哪一層，再挑工具。**

---

## 目錄

- [一、先分層：一顆硬碟從下到上的五層](#一先分層一顆硬碟從下到上的五層)
- [二、硬體層：有幾顆、什麼型號、SSD 還是 HDD](#二硬體層有幾顆什麼型號ssd-還是-hdd)
- [三、分割區與檔案系統層：切成幾塊、每塊是什麼格式](#三分割區與檔案系統層切成幾塊每塊是什麼格式)
- [四、掛載層：哪一塊接在目錄樹的哪裡](#四掛載層哪一塊接在目錄樹的哪裡)
- [五、空間層：`df` 看整個檔案系統、`du` 看目錄](#五空間層df-看整個檔案系統du-看目錄)
- [六、健康層：SMART、溫度與 I/O 統計](#六健康層smart溫度與-io-統計)
- [七、本篇用到的工具：選項只列了哪些、完整清單去哪查](#七本篇用到的工具選項只列了哪些完整清單去哪查)
- [自我測驗](#自我測驗)

---

## 一、先分層：一顆硬碟從下到上的五層

「查硬碟」這句話太模糊。同樣問「硬碟怎麼了」，可能是想知道型號、想知道為什麼滿了、或想知道會不會壞。這幾件事在 Linux 裡**分屬不同層**，由不同的東西負責、用不同的工具看：

```text
  ⑤ 檔案／目錄        /home/set/.cache  28G          ← du
  ─────────────────────────────────────────────
  ④ 掛載點            /  ←→ /dev/nvme0n1p6          ← findmnt、df
  ─────────────────────────────────────────────
  ③ 檔案系統          ext4 / vfat / ntfs，有 UUID   ← lsblk -f、blkid、df
  ─────────────────────────────────────────────
  ② 分割區（partition） nvme0n1p1 … p6              ← lsblk、fdisk -l（root）
  ─────────────────────────────────────────────
  ① 硬體（整顆磁碟）   nvme0n1  SAMSUNG 953.9G       ← lsblk -d、/sys/class/nvme
                       └ 健康：SMART               ← smartctl、nvme（root）
```

| 你想知道的 | 屬於哪一層 | 工具 | 要 root？ |
|---|---|---|---|
| 有幾顆硬碟、型號、容量、SSD 或 HDD | ① 硬體 | `lsblk -d -o …`、`/sys/class/nvme/*/model` | 不用 |
| 切成幾個分割區、每塊多大 | ② 分割區 | `lsblk`、`sudo fdisk -l`、`sudo parted -l` | `lsblk` 不用 |
| 每塊是什麼檔案系統、UUID | ③ 檔案系統 | `lsblk -f`、`blkid` | `lsblk -f` 不用 |
| 哪塊掛在哪個目錄、用什麼選項掛 | ④ 掛載 | `findmnt` | 不用 |
| 還剩多少空間／inode | ③④ | `df -hT`、`df -i` | 不用 |
| 是哪個目錄吃掉空間 | ⑤ 檔案 | `du -h -d1` | 讀不到的目錄要 |
| 硬碟會不會壞、寫入量、溫度 | ① 健康 | `smartctl -a`、`nvme smart-log`；溫度可讀 sysfs | SMART 要 |

為什麼要分層：**每一層的「大小」都不一樣**。本機同一顆硬碟，`lsblk` 說根分割區 345.2G、`df` 說檔案系統 339G、`df` 的 Used＋Avail 又只有 323G——這不是工具算錯，是每一層各自扣掉了自己的東西（第五節會算給你看）。

---

## 二、硬體層：有幾顆、什麼型號、SSD 還是 HDD

`lsblk`（list block devices，列出區塊裝置）的文法：

```text
lsblk [選項] [裝置...]
```

- **選項**：控制「列哪些裝置、印哪些欄位、用什麼格式印」，第七節列出分類。
- **裝置**：可省略。省略時列出**所有**區塊裝置（含 `loop` 這種虛擬裝置）；給了（例如 `/dev/nvme0n1`）就只列它和它底下的分割區。

`lsblk` 不碰硬碟本身，它讀的是 kernel 在 `/sys/block/` 底下攤出來的資訊，所以**一般使用者就能跑**。

**① 只看整顆硬碟（`-d`），挑欄位（`-o`）**

```bash
lsblk -d -o NAME,SIZE,MODEL,REV,TRAN,ROTA,LOG-SEC,PHY-SEC /dev/nvme0n1   # 看這顆硬碟的硬體資訊
```

```text
NAME      SIZE MODEL                           REV TRAN   ROTA LOG-SEC PHY-SEC
nvme0n1 953.9G SAMSUNG MZVL81T0HELB-00BTW KXJ72W1Q nvme      0     512     512
```

- `-d`（`--nodeps`）：不列底下的分割區，只列裝置本身。
- `MODEL`：型號，`SAMSUNG MZVL81T0HELB` 是 Samsung PM9C1a 系列 1 TB（`lspci` 也印出 `Samsung … NVMe SSD Controller PM9C1a`）。
- `REV`：韌體版本 `KXJ72W1Q`。要查韌體有沒有已知問題、有沒有更新，看的就是這個。
- `TRAN`（transport）：怎麼接到主機。`nvme`＝走 PCIe 的 NVMe（Non-Volatile Memory Express，非揮發性記憶體高速介面），其他常見值是 `sata`、`usb`。
- `ROTA`（rotational）：`0`＝不會轉的（SSD），`1`＝會轉的（傳統 HDD）。**這是判斷 SSD／HDD 最直接的欄位。**
- `SIZE` 953.9G：買的時候標 1 TB＝10¹² byte，`lsblk` 用 2 的次方（1 G＝2³⁰ byte）換算，10¹² ÷ 2³⁰ ≈ 931……但這裡是 953.9G，因為這顆實際容量是 1,024,209,543,168 byte（`udisksctl info` 印出的 `Size`），÷ 2³⁰ ＝ 953.9。「標 1 TB 卻顯示不到 1000」大多是十進位與二進位的差。
- `LOG-SEC`／`PHY-SEC`：邏輯／實體區塊（sector）大小，都是 512 byte。

**② 同樣的資訊，直接從 sysfs 讀**

```bash
cd /sys/class/nvme/nvme0 && for f in model firmware_rev transport state; do printf '%s: ' $f; cat $f; done
```

```text
model: SAMSUNG MZVL81T0HELB-00BTW              
firmware_rev: KXJ72W1Q
transport: pcie
state: live
```

- 這就是 `lsblk` 資料的來源：kernel 的 NVMe 驅動把控制器回報的資訊放在 `/sys/class/nvme/nvme0/`。跟 [procfs 那篇第二節](./procfs與conntrack遺失問題.md) 講的 `/proc` 一樣，是 kernel 攤出來、讀的時候現場產生的檔案。
- 注意命名：`nvme0` 是**控制器**，`nvme0n1` 是它底下的第 1 個**命名空間**（namespace，一顆 NVMe 可以切成好幾個獨立的「邏輯硬碟」，家用的幾乎都只有 1 個），`nvme0n1p6` 是命名空間裡的第 6 個**分割區**（partition）。SATA 硬碟則叫 `sda`、`sda1`。

---

## 三、分割區與檔案系統層：切成幾塊、每塊是什麼格式

**① 不加選項：看樹狀結構**

```bash
lsblk /dev/nvme0n1   # 只看這顆硬碟（不給裝置會連 22 個 snap 的 loop 裝置一起列）
```

```text
NAME        MAJ:MIN RM   SIZE RO TYPE MOUNTPOINTS
nvme0n1     259:0    0 953.9G  0 disk 
├─nvme0n1p1 259:1    0   300M  0 part /boot/efi
├─nvme0n1p2 259:2    0   128M  0 part 
├─nvme0n1p3 259:3    0 585.9G  0 part 
├─nvme0n1p4 259:4    0   900M  0 part 
├─nvme0n1p5 259:5    0  21.4G  0 part 
└─nvme0n1p6 259:6    0 345.2G  0 part /
```

- `TYPE`：`disk` 是整顆，`part` 是分割區。不給裝置時還會看到一堆 `loop`：那是 snap 套件的映像檔被當成虛擬硬碟掛起來，**不是真的硬碟**，看硬碟時可以忽略，或用 `lsblk -e7`（排除主編號 7＝loop）濾掉。
- `MAJ:MIN`：裝置編號（主:次）。主編號 259 是 NVMe 用的區塊擴充編號，kernel 靠這兩個數字找到對應的驅動。
- `RM`（removable）：可移除，USB 隨身碟是 1。`RO`（read-only）：唯讀。
- `MOUNTPOINTS`：空白表示**沒掛載**——p2～p5 都是 Windows 的，Ubuntu 沒掛它們。

**② 加 `-f`：看每一塊的檔案系統**

```bash
lsblk -f /dev/nvme0n1   # -f = --fs，印檔案系統資訊
```

```text
NAME        FSTYPE FSVER LABEL    UUID                                 FSAVAIL FSUSE% MOUNTPOINTS
nvme0n1                                                                               
├─nvme0n1p1 vfat   FAT32 SYSTEM   D22E-A26F                             257.6M    13% /boot/efi
├─nvme0n1p2                                                                           
├─nvme0n1p3 ntfs                  5C52A2A652A2847C                                    
├─nvme0n1p4 ntfs                  CA60EA8160EA741B                                    
├─nvme0n1p5 ntfs         BIOS_RVY E446319B46316F82                                    
└─nvme0n1p6 ext4   1.0            0fee32e6-9029-4724-b36d-2e2dbd256c09  194.2G    38% /
```

逐列讀，就看得出這是一台 Windows＋Ubuntu 雙系統的筆電：

| 分割區 | 檔案系統 | 是什麼 |
|---|---|---|
| p1 300M | `vfat`（FAT32），標籤 `SYSTEM` | **EFI 系統分割區**（ESP，EFI System Partition）：UEFI 韌體開機時讀的分割區，Windows 開機程式與 GRUB 都放這裡，Ubuntu 掛在 `/boot/efi`（[GRUB 那篇](./GRUB開機選單字太小-設定檔在哪與換大字體.md) 提到的 ESP 就是它） |
| p2 128M | 空白 | Windows 的 MSR（Microsoft Reserved，微軟保留分割區），裡面沒有檔案系統，所以 `FSTYPE` 是空的 |
| p3 585.9G | `ntfs` | Windows 的 C: 槽 |
| p4 900M | `ntfs` | Windows 修復環境（WinRE） |
| p5 21.4G | `ntfs`，標籤 `BIOS_RVY` | 廠商的還原分割區（BIOS recovery，從標籤推測） |
| p6 345.2G | `ext4` | Ubuntu 的根目錄 `/` |

- `UUID`：檔案系統建立（格式化）時產生的唯一編號。**它屬於檔案系統，不屬於分割區或硬碟**——重新格式化就換一個。`/etc/fstab` 用 UUID 指定開機要掛哪塊，是因為 `nvme0n1p6` 這種名字會隨插槽、偵測順序改變，UUID 不會。`/dev/disk/by-uuid/` 底下就是 UUID → 裝置名的符號連結。
- `FSAVAIL`／`FSUSE%`：只有**掛載中**的檔案系統才有，因為要問 kernel 才知道。它跟 `df` 算出來的使用率不一樣（38% vs 40%），原因見第五節。
- 對照組：`blkid` 也印 UUID 與 `TYPE`，但它是直接讀分割區開頭的「超級區塊」（superblock），一般使用者常因為沒有讀裝置的權限而只能拿到快取；`lsblk -f` 讀的是 udev 已經整理好的資料，不用 root。

---

## 四、掛載層：哪一塊接在目錄樹的哪裡

Linux 只有一棵目錄樹，硬碟上的檔案系統要**掛載**（mount）到某個目錄才看得到。`findmnt` 的文法：

```text
findmnt [選項] [裝置 | 掛載點]
```

- 省略最後一個參數：列出**整棵**掛載樹（包括 `/proc`、`/sys`、`tmpfs`、snap 的 loop，很長）。
- 給了：只列那一個。

```bash
findmnt /           # 根目錄是哪塊、用什麼選項掛的
```

```text
TARGET SOURCE         FSTYPE OPTIONS
/      /dev/nvme0n1p6 ext4   rw,relatime
```

- `TARGET`：掛載點；`SOURCE`：來源裝置；`OPTIONS`：掛載選項。
- `rw`＝可讀寫。**如果這裡變成 `ro`，常常是檔案系統出錯後 kernel 為了保護資料自動改成唯讀**——寫不進檔案、`df` 又顯示還有空間時要看這一欄。
- `relatime`：只在必要時更新檔案的「最後讀取時間」，減少寫入。

```bash
findmnt /boot/efi
```

```text
TARGET    SOURCE         FSTYPE OPTIONS
/boot/efi /dev/nvme0n1p1 vfat   rw,relatime,fmask=0022,dmask=0022,codepage=437,iocharset=iso8859-1,shortname=mixed,errors=remount-ro
```

- `errors=remount-ro`：寫到這個檔案系統出錯時，自動重掛成唯讀。上一點說的「自動變 `ro`」就是這種設定造成的。
- `fmask`／`dmask`：FAT 沒有 Unix 權限位元，所以掛載時統一指定檔案／目錄的權限遮罩。

---

## 五、空間層：`df` 看整個檔案系統、`du` 看目錄

### `df`：整個檔案系統還剩多少

```text
df [選項] [檔案...]
```

- `df`（disk free）問的是**檔案系統**，不是目錄。給一個檔案或目錄當參數，它會印出「那個東西所在的檔案系統」的整體用量——`df ~/projects` 和 `df /` 印的是同一列。
- 省略參數：列出所有掛載中的檔案系統（含一堆 `tmpfs`、snap）。

**① `-h` 人類可讀、`-T` 印檔案系統型別、`-x` 排除不想看的型別**

```bash
df -hT -x tmpfs -x devtmpfs -x efivarfs -x squashfs   # 只看真的硬碟上的檔案系統
```

```text
Filesystem     Type  Size  Used Avail Use% Mounted on
/dev/nvme0n1p6 ext4  339G  128G  195G  40% /
/dev/nvme0n1p1 vfat  296M   39M  258M  13% /boot/efi
```

- 根目錄：339G 裡用了 128G、還能用 195G。
- 細心的話會發現 **128 + 195 = 323，不是 339**；而且 `lsblk` 說這個分割區有 345.2G。差在哪，看下一小節。

### 三個「大小」為什麼對不上：分割區 > 檔案系統 > Used＋Avail

用 `stat -f` 看檔案系統的區塊計數（一般使用者就能跑）：

```bash
stat -f /   # -f：印檔案系統的資訊，而不是檔案的
```

```text
  File: "/"
    ID: cb1c83bc2d2b0c2d Namelen: 255     Type: ext2/ext3
Block size: 4096       Fundamental block size: 4096
Blocks: Total: 88788335   Free: 55433549   Available: 50905037
Inodes: Total: 22626304   Free: 20370055
```

- `Free` 和 `Available` 不一樣：**Free 是真的沒人用的區塊，Available 是「一般使用者還能用的」區塊**。差的 55433549 − 50905037 ＝ 4,528,512 個區塊 × 4096 byte ≈ **17.3 GiB**，佔 Total 的 5.1%。這就是 ext4 預設的「保留區塊」（reserved blocks，預設 5%）：只有 root 能寫，讓硬碟被一般程式寫滿時，root 的服務（例如寫 log 的 daemon）還能運作、管理員還能登入清理。
- 所以 `df` 的三欄是：`Size` ＝ Total、`Used` ＝ Total − Free、`Avail` ＝ Available。Used＋Avail 比 Size 少的就是保留區。

把三層的大小排在一起：

| 數字 | 哪一層 | 從哪來 |
|---|---|---|
| 345.2G | ② 分割區 | `lsblk`：分割表上這塊的大小 |
| 339G | ③ 檔案系統的總區塊 | `df` Size：分割區扣掉 ext4 自己的管理資料（inode 表、日誌 journal 等）後，能放資料的區塊 |
| 128G＋195G＝323G | 一般使用者看得到的 | `df` Used＋Avail：再扣掉 root 的保留區（約 17G） |

**使用率為什麼 `df` 說 40%、`lsblk -f` 說 38%**：

- `df` 的 `Use%` ＝ Used ÷ (Used＋Avail) ＝ 33354787 ÷ (33354787＋50905036) ＝ 39.6% → **無條件進位**成 40%。分母不含保留區，所以它回答的是「一般使用者能用的空間用了幾成」——到 100% 時一般使用者就寫不進去了（root 還能用保留區）。
- `lsblk` 的 `FSUSE%` ＝ (Total − Free) ÷ Total ＝ 33354787 ÷ 88788335 ＝ 37.6% → 38%。分母含保留區。
- 兩個都沒算錯，只是分母不同。**判斷「快滿了沒」看 `df`**，因為它的 100% 就是程式開始寫入失敗（`ENOSPC`，No space left on device）的那一刻。

**② `-i`：看 inode 剩多少**

```bash
df -i /   # -i：印 inode 用量而不是區塊用量
```

```text
Filesystem       Inodes   IUsed    IFree IUse% Mounted on
/dev/nvme0n1p6 22626304 2256249 20370055   10% /
```

- ext4 在格式化時就決定好 inode 的總數，每個檔案（含目錄）佔一個 inode。**大量的小檔案會在空間還很多時就把 inode 用完**，這時 `df -h` 還有 100G，寫檔卻照樣 `No space left on device`。看到這個錯誤、`df -h` 又沒滿，就跑 `df -i`。

### `du`：哪個目錄吃掉空間

```text
du [選項] [檔案...]
```

- `du`（disk usage）從你給的目錄**往下走一遍、把每個檔案佔的區塊加總**。省略參數就是目前目錄。
- 跟 `df` 的本質差別：`df` 一瞬間問 kernel 檔案系統的計數器；`du` 要真的走過每個檔案，目錄大就會跑很久，而且讀不到（沒權限）的目錄會略過並印錯誤。

```bash
du -h -d1 ~ 2>/dev/null | sort -h | tail -5   # 家目錄下第一層各佔多少，取最大的 5 個
```

```text
7.5G	/home/set/go
8.4G	/home/set/.config
15G	/home/set/miniconda3
28G	/home/set/.cache
83G	/home/set
```

- `-h`：人類可讀；`-d1`（`--max-depth=1`）：只印到第一層子目錄的小計（不加的話每個子目錄都印一行）。
- `2>/dev/null`：丟掉「Permission denied」之類的錯誤訊息（[重新導向那篇](./輸出重新導向與dev-null.md)）；`sort -h` 能排序 `7.5G`、`28G` 這種帶單位的數字。
- 讀法：家目錄總共 83G，最大的是 `~/.cache` 28G（各程式的快取，例如瀏覽器、pip、go build cache）。要清空間就從最大的往下找，再對它跑一次 `du -h -d1`。

**`df` 和 `du` 加不起來**：`df` 說用了 128G，但 `du -sh /`（要 root 才走得完）加不到那麼多，最常見的原因是**檔案被刪了、但還有行程開著它**——目錄裡已經沒有這個名字（`du` 走不到），但 inode 還在、空間還沒釋放（`df` 照算）。[fd 那篇第四節〈`(deleted)` 的意義：空間沒被釋放的元兇〉](./fd是什麼-行程的檔案描述符表.md#四deleted-的意義空間沒被釋放的元兇) 講過這個情況，用 `lsof +L1` 找兇手。

---

## 六、健康層：SMART、溫度與 I/O 統計

### SMART：硬碟自己記的健康紀錄（未實測）

SMART（Self-Monitoring, Analysis and Reporting Technology，自我監測、分析與回報技術）是**硬碟控制器自己記錄**的健康資料：用了多少壽命、寫入多少資料、有沒有錯誤、通電多久、溫度。上面所有工具都看不到這些，因為要對硬碟送管理命令，需要 root 和專門的工具：

```bash
sudo apt install smartmontools nvme-cli   # 本機兩個都沒裝
sudo smartctl -a /dev/nvme0               # 通用：SATA、NVMe 都能讀
sudo nvme smart-log /dev/nvme0            # NVMe 專用
```

**以上未實測**（本機沒裝、`sudo` 要密碼）。依 NVMe 規格的 SMART／Health Information 日誌，NVMe 硬碟要看的幾個欄位：

| 欄位（`smartctl` 的叫法） | 意思 | 什麼時候該擔心 |
|---|---|---|
| `Critical Warning` | 控制器自己舉的警告旗標 | 不是 `0x00` 就該備份 |
| `Percentage Used` | 廠商估計的壽命用掉幾成（SSD 的快閃記憶體寫入次數有上限） | 接近或超過 100% |
| `Available Spare` | 備用區塊還剩幾成 | 低於 `Available Spare Threshold` |
| `Data Units Written` | 累計寫入量 | 對照廠商標的 TBW（Total Bytes Written，保固寫入量） |
| `Media and Data Integrity Errors` | 無法修正的資料錯誤次數 | 不是 0 而且在增加 |
| `Unsafe Shutdowns` | 沒正常關機就斷電的次數 | 參考用 |

SATA HDD 的欄位不同（例如 `Reallocated_Sector_Ct` 重新配置的壞軌數），一樣是 `smartctl -a` 看。

### 溫度：不用 root，從 hwmon 讀

NVMe 驅動把溫度感測器註冊到 kernel 的 hwmon（hardware monitoring，硬體監控）子系統，一般使用者就能讀：

```bash
cat /sys/class/nvme/nvme0/hwmon*/temp1_label /sys/class/nvme/nvme0/hwmon*/temp1_input
```

```text
Composite
37850
```

- 單位是**千分之一攝氏度**：37850 ＝ 37.85 °C。`Composite` 是控制器綜合幾個感測器算出來的代表溫度。
- 同目錄還有 `temp1_max`、`temp1_crit`（過熱降速、危險的門檻），以及 `temp2`、`temp3`（`Sensor 1`、`Sensor 2`）。

### I/O 統計：kernel 累計的讀寫次數

```bash
grep ' nvme0n1 ' /proc/diskstats   # 開機以來這顆硬碟的累計 I/O
```

```text
 259       0 nvme0n1 213440 84159 6252827 41284 16507 61387 1114698 469384 0 44200 513211 0 0 0 0 1956 2541
```

- 前 3 欄是主編號、次編號、名字；接下來第 1 個數字 213440 是**完成的讀取次數**，第 3 個 6252827 是**讀了幾個 sector**（×512 byte ≈ 3.0 GiB），第 5、7 個是寫入的次數與 sector（1114698 × 512 ≈ 0.53 GiB）。欄位定義在 kernel 文件 `Documentation/admin-guide/iostats.rst`。
- 這是**開機以來**的計數，不是壽命；要看「現在忙不忙」用 `iostat -dx 1`（sysstat 套件，每秒印一次，`%util` 是硬碟忙碌的時間比例）。

---

## 七、本篇用到的工具：選項只列了哪些、完整清單去哪查

這篇是「查硬碟要看哪一層」的觀念筆記，每個工具**只用到幾個選項**，沒有全列。用到的與完整數量（本機 `--help` 的選項行數）：

| 工具 | 本篇用到 | 全部 | 完整清單 |
|---|---|---|---|
| `lsblk` | `-d`、`-o`、`-f`、`-e`（4 個） | 33 個選項；欄位另有幾十個 | `lsblk --help`（最後一段 `Available output columns` 是全部欄位）、`man lsblk` |
| `findmnt` | 無（只給掛載點） | 43 個 | `findmnt --help`、`man findmnt` |
| `df` | `-h`、`-T`、`-x`、`-i`（4 個） | 18 個 | `df --help`、`man df` |
| `du` | `-h`、`-d`（2 個） | 30 個 | `du --help`、`man du` |
| `stat` | `-f`（1 個） | 見 `stat --help` | `man stat` |
| `smartctl`、`nvme` | 未實測 | — | 裝了之後 `man smartctl`、`nvme help` |

其他會用到、本篇沒示範的：`sudo fdisk -l`、`sudo parted -l`（看分割表的細節，例如 GPT 或 MBR）、`blkid`（讀 UUID）、`udisksctl info -b /dev/nvme0n1`（一般使用者可跑，印 udisks 服務整理的裝置資訊）、`sudo lshw -class disk`、`hdparm`（SATA 硬碟的參數與測速）。

**常用組合速查**：

```bash
lsblk -e7 -o NAME,SIZE,TYPE,FSTYPE,MOUNTPOINTS,MODEL,ROTA,TRAN   # 一眼看完：哪顆、怎麼切、掛哪、SSD/HDD
df -hT -x tmpfs -x devtmpfs -x squashfs                          # 剩多少空間
df -i /                                                          # 寫不進去但 df -h 沒滿 → 看 inode
du -h -d1 <目錄> 2>/dev/null | sort -h                            # 誰吃掉空間
lsof +L1                                                         # df 與 du 對不上 → 刪掉但還開著的檔案
findmnt /                                                        # 掛載選項（rw 變 ro？）
sudo smartctl -a /dev/nvme0                                      # 健康（要裝 smartmontools）
```

---

## 自我測驗

> 參考答案寫在每題下面，HTML 版預設收起；作答時先不要打開，答完再對照。

1. 本機 `lsblk` 說根分割區 `nvme0n1p6` 是 345.2G，`df -h /` 卻說 `Size 339G`、`Used 128G`、`Avail 195G`。為什麼 345.2、339、128＋195＝323 三個數字都不一樣？每一段差距各是被什麼吃掉的？

   > **參考答案**【[第五節〈三個「大小」為什麼對不上〉](../html/linux/查硬碟資訊與使用狀況-從硬體到檔案分五層看lsblk、df、du與SMART.html#三個大小為什麼對不上分割區--檔案系統--usedavail)】
   > **核心關鍵**
   > 1. 345.2G 是分割區大小；339G 是檔案系統能放資料的總區塊，差的被 ext4 自己的管理資料（inode 表、journal 等）用掉。
   > 2. 339 與 323 差的約 17G 是 ext4 的保留區塊（預設 5%），只有 root 能用，所以不算進一般使用者的 Avail。
   >
   > **詳細說明**：`stat -f /` 印出 Free 55433549、Available 50905037，差 4,528,512 個 4 KiB 區塊 ≈ 17.3 GiB，就是保留區；`df` 的 Size＝Total、Used＝Total−Free、Avail＝Available。保留區的用途是一般程式把硬碟寫滿時，root 的服務與管理員還有空間可用。

2. 同一個根目錄，`df` 的 `Use%` 是 40%，`lsblk -f` 的 `FSUSE%` 是 38%。哪一個算錯了？要判斷「快寫不進去了沒」該看哪一個，為什麼？

   > **參考答案**【[第五節〈三個「大小」為什麼對不上〉](../html/linux/查硬碟資訊與使用狀況-從硬體到檔案分五層看lsblk、df、du與SMART.html#三個大小為什麼對不上分割區--檔案系統--usedavail)】
   > **核心關鍵**
   > 1. 兩個都沒算錯，分母不同：`df` 是 Used ÷ (Used＋Avail)，不含保留區；`lsblk` 是已用 ÷ 總區塊，含保留區。
   > 2. 看 `df`，因為它的 100% 就是一般使用者（一般程式）開始寫入失敗的時候。
   >
   > **詳細說明**：39.6% 被 `df` 無條件進位成 40%；37.6% 四捨五入成 38%。`df` 到 100% 時 root 還能寫保留區，所以 root 的程式不會立刻壞，但你自己的程式會收到 `ENOSPC`。

3. 情境：你的程式寫檔時收到 `No space left on device`，但 `df -h` 顯示那個檔案系統還有 100G 可用。最可能是什麼原因？用什麼指令確認？為什麼 `df -h` 看不出來？

   > **參考答案**【[第五節〈`-i`：看 inode 剩多少〉](../html/linux/查硬碟資訊與使用狀況-從硬體到檔案分五層看lsblk、df、du與SMART.html#五空間層df-看整個檔案系統du-看目錄)】
   > **核心關鍵**
   > 1. inode 用完了，用 `df -i` 看 `IUse%`（接近 100%）。
   > 2. `df -h` 只算資料區塊；ext4 的 inode 總數在格式化時就固定、每個檔案佔一個，大量小檔案會在區塊還很多時先把 inode 用光。
   >
   > **詳細說明**：另一個要排除的是「看錯檔案系統」：寫入的路徑其實掛在別的檔案系統上，用 `df <那個路徑>` 就會印出它真正所在的那一列。保留區不是這題的答案——`df` 的 Avail 已經扣掉保留區了。檔案系統變成唯讀（`findmnt` 看到 `ro`）的錯誤訊息是 `Read-only file system`，不是 `No space left`。

4. 情境：朋友說「我用 `lsblk -f` 看到 Windows 的 C: 槽 `nvme0n1p3` 沒有 `FSAVAIL` 也沒有 `MOUNTPOINTS`，是不是壞了？」你怎麼回答？要看 C: 槽還剩多少空間，他得先做什麼，為什麼？

   > **參考答案**【[第三節〈加 `-f`〉](../html/linux/查硬碟資訊與使用狀況-從硬體到檔案分五層看lsblk、df、du與SMART.html#三分割區與檔案系統層切成幾塊每塊是什麼格式)】
   > **核心關鍵**
   > 1. 沒壞：它只是沒有被 Ubuntu 掛載（`MOUNTPOINTS` 空白），`FSTYPE` 仍認得出是 `ntfs`。
   > 2. 要先掛載（例如在檔案管理員點它，或 `udisksctl mount -b /dev/nvme0n1p3`（本機未實測）），因為「還剩多少」是檔案系統的計數，要掛載後 kernel 才讀得到，`lsblk` 與 `df` 都是問 kernel。
   >
   > **詳細說明**：`FSTYPE`、`UUID` 是 udev 從分割區開頭的超級區塊讀出來的，不必掛載就有；`FSAVAIL`、`FSUSE%` 要問「已掛載的檔案系統」，所以沒掛就是空的。Windows 開著快速啟動（Fast Startup）時 NTFS 會處於休眠狀態，Linux 可能只肯唯讀掛載。
