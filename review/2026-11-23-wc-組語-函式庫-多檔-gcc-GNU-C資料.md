# 2026-11-23 複習：wc、組語、函式庫、多檔、gcc、GNU、C資料

> 依[複習排程](../learning/複習排程.md)出 2026-11-23 以前到期的全部題目（每天出完所有到期題），共 **9 列、9 個作答框**；沒有過期的題目。
>
> - **盒子 1**（11-22 錯，自我練習已過關）：wc 4-2、組語 16-1。組語 16-1 昨天考的是變形題、錯在變形題，照**昨天的變形題**再考一次（「原題」連結照舊）。
> - **盒子 3**：wc 6-4、函式庫 10-1。
> - **盒子 4～5 考變形題**：多檔 1-1、1-2（盒子 4），gcc 1、GNU 2、C資料 1（盒子 5）。標題開頭寫「（變形題，[原題](…)）」，點「原題」跳到上次考原題的複習檔。答案都在本機實際跑過。
>
> **依新題型改寫**（多原因的「為什麼」改成算值＋寫一個事實）：函式庫 10-1。筆記〈自我測驗〉的原題與核心關鍵同步改，盒子不變；標題裡標「（2026-11-23 依新題型改寫）」。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 批改結果（2026-11-23）

> 9 個作答框全部批改完：對 8、大致對 1（多檔 1-2）；GNU 2 (1) 漏寫三元組，對話補答 `aarch64-linux-musl` 正確，判對。gcc 1、GNU 2、C資料 1 在盒子 5 又答對，**畢業**（不再排）。gcc 1 的 (b)、(c) 依使用者意見不計分（見該題上方的更正）。不對的要在自我練習框練到過關。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| wc 4-2 | 對 | 1 → 2 | 2026-11-26 | 終端機只有 `nofile.txt` 那行錯誤、`report.txt` 3 行、`&&` 看結束狀態 1 不印（11-22 錯的改對了） | — |
| wc 6-4 | 對 | 3 → 4 | 2026-12-07 | `exit_group` 不返回所以印 `?`；第 41 行是 `strace` 自己印的 | — |
| 組語 16-1 | 對 | 1 → 2 | 2026-11-26 | `andl`：0、ZF 1；`testl`：5、ZF 1（11-22 錯的改對了） | — |
| 函式庫 10-1 | 對 | 3 → 4 | 2026-12-07 | 基底 ＋ `0x1119` 兩個值都對；`ld.so` 在第一次呼叫 `area` 時填 | — |
| 多檔 1-1 | 對 | 4 → 5 | 2026-12-23 | `5 -1`：隱式宣告當 `int`，只取 `%eax` | — |
| 多檔 1-2 | 大致對 | 4 → 4 | 2026-12-07 | 連結成功、被訊號殺掉對；但會**先印 `start`** 才當掉，寫成「直接報錯」（11-23 核心關鍵拿掉 `SIGSEGV`／不可執行：第 ③ 站，判定不變） | ✅ 過關（11-23） |
| gcc 1 | 對 | 5 → 畢業 | — | (a) `-O0`；(b)(c) 不計分（正確是 `-O1`、`-O0`） | — |
| GNU 2 | 對 | 5 → 畢業 | — | `aarch64-linux-musl`（對話補答）、換架構與函式庫；(2) 錯，核心看第二段 | — |
| C資料 1 | 對 | 5 → 畢業 | — | `-2 65534 4294967294`、`fe ff` | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | wc 4-2，組語 16-1 | 1 | 2026-11-23 |
| 2 | wc 6-4，函式庫 10-1 | 3 | 2026-11-23 |
| 3 | 多檔 1-1、1-2——變形題 | 4 | 2026-11-23 |
| 4 | gcc 1、GNU 2、C資料 1——變形題 | 5 | 2026-11-23 |

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 4. 情境：`stdout`／`stderr` 與結束狀態

> 盒子 1｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md)（4-2）

> 4-1 下次 12-05，今天不考。

用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在）。GNU `wc one.txt nofile.txt nonl.txt` 遇到 `nofile.txt` 不會馬上停：兩個好檔案的結果、一行錯誤、`total` 都會印。

#### wc 4-2. （2026-11-22 依新題型改寫）預測：執行 `wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出`，終端機上會看到哪幾行？`report.txt` 有幾行？決定「寄出」印不印的是哪一個機制？寫一句。

```
1. 會看到 nofile.txt報錯的那行
2. 兩個好檔案的結果,還有total
3. && 如果前面的執行結果是0 就會執行 && 後面那句, 因爲有錯誤 exit不是0,所以不會寄出
```

> **批改**：**對**。三問都答到：終端機上只有 `nofile.txt` 那行錯誤（它寫在 `stderr`，`>` 只導走 `stdout`）；`report.txt` 是兩個好檔案的結果加 `total`，共 3 行；`&&` 看左邊的結束狀態，`wc` 有一個檔案失敗就回傳 1，所以「寄出」不印。11-22 三問都錯，今天全改對了。
>
> 本機實測：
>
> ```text
> $ wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出; echo "exit=$?"
> wc: nofile.txt: No such file or directory
> exit=1
> $ cat -n report.txt
>      1	 1  2 12 one.txt
>      2	 0  4 17 nonl.txt
>      3	 1  6 29 total
> ```
>
> **參考答案**【[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉、[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結果寫-stdout錯誤寫-stderr)〈結果寫 `stdout`，錯誤寫 `stderr`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 終端機上只有一行 `wc: nofile.txt: No such file or directory`（沒有「寄出」）；`report.txt` 有 3 行（`one.txt`、`nonl.txt`、`total`）。
> 2. 機制：`wc` 有一個檔案失敗，最後就回傳 1；`&&` 只在左邊的結束狀態是 0 時才執行右邊，所以「寄出」不印。
>
> **詳細說明**：`total` 只算讀得到的兩個檔案。如果 `wc` 回傳 0，`&&` 就會把不完整的報告「寄出」，跟 wc 3-2「刪掉 `ferror` 後回傳 0」是同一種錯。


### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 3｜過去的作答：[quiz.md 第 6 題](../small-project/s1-08-wc-cat/quiz.md)、[11-16 複習](./2026-11-16-位元-wc-函式庫-多檔-interp-C資料-字元-陣列-組語-組語二.md)（6-4）

> 6-1、6-3 下次 12-06，6-2 下次 12-05，今天不考。

用第 3 題的 `countch.c` 跑 `strace -o tr.txt ./countch fruit.txt n`（`fruit.txt` 用 `printf 'banana\nbandana\n' > fruit.txt` 建、`gcc -Wall countch.c -o countch` 編），`cat -n tr.txt` 裡有下面幾行（行號是 `cat -n` 加的）：

```text
     4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
    33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
    35	read(3, "banana\nbandana\n", 4096)      = 15
    36	read(3, "", 4096)                       = 0
    40	exit_group(0)                           = ?
    41	+++ exited with 0 +++
```

`countch.c` 完整原始碼（編譯：`gcc -Wall countch.c -o countch`）：

```c
/* countch.c */
#include <stdio.h>

/* 用法：./countch 檔名 字元 —— 數這個檔案裡有幾個該字元 */
int main(int argc, char *argv[])
{
    if (argc != 3 || argv[2][0] == '\0' || argv[2][1] != '\0') {
        fprintf(stderr, "用法：%s 檔名 單一字元\n", argv[0]);
        return 2;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    int target = (unsigned char)argv[2][0];
    long hits = 0;
    int c;
    while ((c = getc(fp)) != EOF)
        if (c == target)
            hits++;

    if (ferror(fp)) {                 /* 迴圈停下來，是讀完了還是出錯？ */
        perror(argv[1]);
        fclose(fp);
        return 1;
    }
    fclose(fp);

    printf("%ld %s\n", hits, argv[1]);
    return 0;
}
```

#### wc 6-4. 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

```
1. 這是結束行程的呼叫, 行程都結束了, kernel不會有回傳值 故 顯示?
2. 不是,這是strace自己打印出來的
```

> **批改**：**對**。`exit_group` 讓行程直接結束、不會返回，所以沒有回傳值，`strace` 印 `?`；第 41 行不是系統呼叫，是 `strace` 自己報告行程結束。
>
> **參考答案**【[wc 筆記課後討論第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `exit_group` **不會返回**（行程直接結束），所以沒有回傳值，`strace` 印 `?`。
> 2. 第 41 行**不是**系統呼叫，是 **`strace` 自己**報告行程結束、結束狀態 0。
>
> **詳細說明**：`exit_group(0)` 的參數 0 才是結束狀態，shell 的 `$?` 拿到的就是它；`?` 跟 shell 的 `$?` 沒有關係，只是 `strace` 表示「沒有回傳值」的寫法。第 41 行是 `strace` 收到 kernel「被追蹤的行程結束了」的通知後印的。


---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 16. 變形題：`and` 與 `test`

> 盒子 1｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md)（16-1 變形題）、[11-08 複習](./2026-11-08-組語.md)（原題）

> 16-2 下次 12-22，今天不考。

#### 組語 16-1. （變形題，[原題](./2026-11-08-組語.md#組語-16-1-andl-1-edi-和-testl-1-edi-做完後旗標有什麼不同edi-有什麼不同)）`%edi` 原本是 5。預測：分別執行 `andl $2, %edi` 和 `testl $2, %edi`（各自從 5 開始），做完後 `%edi` 各是多少？ZF 各是 0 還是 1？

```
andl $2, %edi: %edi = 0, zf = 1
testl $2, %edi: %edi = 5, zf = 1
```

> **批改**：**對**。`5 & 2`：`101 & 010 = 000`。`andl` 把結果寫回 `%edi`，所以是 0、ZF ＝ 1；`testl` 只設旗標、不寫回，`%edi` 還是 5，但 ZF 看的是同一個運算結果 0，所以也是 1。11-22 錯的兩處（`%edi` 寫成 4、兩個 ZF 寫成 0）都改對了。
>
> **參考答案**【[第五節](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html#cmp-與-test)〈`cmp` 與 `test`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `andl $2, %edi` 之後 `%edi` ＝ 0、ZF ＝ 1。
> 2. `testl $2, %edi` 之後 `%edi` ＝ 5、ZF ＝ 1。
>
> **詳細說明**：`test` 就是「做 `and`、丟掉結果、只留旗標」。ZF 看的是**運算結果**是不是 0，不是看暫存器裡留下什麼，所以兩個指令的 ZF 一樣、`%edi` 不一樣。


---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 10. 共用的 `.so`：格子裡的位址與實體頁（10-26 追問新增）

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 10 題](../small-project/s1-07-libraries/quiz.md#10-共用的-so格子裡的位址與實體頁10-26-追問新增)（10-29 第一次作答）、[11-16 複習](./2026-11-16-位元-wc-函式庫-多檔-interp-C資料-字元-陣列-組語-組語二.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)（之前的歷程從那裡往前連）

> 10-4 下次 11-26；10-2、10-3 延到第 ③ 站。今天不考。

兩支程式 `m`、`n` 都連 `libshape.so`（兩支都沒有自己的 `area`），同時在跑。`libshape.so` 的 `calc()` 透過 `area@plt` 呼叫 `area()`。

```c
/* shape.c */
long area(long w, long h)
{
    return w * h;
}

long calc(long w, long h)
{
    return area(w, h) + 1;
}
```
```c
/* m.c */
#include <stdio.h>
#include <unistd.h>

long calc(long w, long h);

int main(void)
{
    printf("m: calc(3, 4) = %ld\n", calc(3, 4));
    fflush(stdout);
    sleep(5);
    return 0;
}
```
```c
/* n.c */
#include <stdio.h>
#include <unistd.h>

long calc(long w, long h);

int main(void)
{
    printf("n: calc(5, 6) = %ld\n", calc(5, 6));
    fflush(stdout);
    sleep(5);
    return 0;
}
```
編譯與執行：`gcc -Wall -fPIC -c shape.c -o shape.pic.o && gcc -shared shape.pic.o -o libshape.so && gcc -Wall m.c -L. -lshape -Wl,-rpath,'$ORIGIN' -o m && gcc -Wall n.c -L. -lshape -Wl,-rpath,'$ORIGIN' -o n && ./m & ./n & wait`（檔案：[`shape.c`](../small-project/s1-07-libraries/examples/share/shape.c)、[`m.c`](../small-project/s1-07-libraries/examples/share/m.c)、[`n.c`](../small-project/s1-07-libraries/examples/share/n.c)）。`libshape.so` 的反組譯與重定位（`objdump -d --no-show-raw-insn libshape.so`、`readelf -r libshape.so`）：
```asm
    1156:	call   1050 <area@plt>                  ← calc 裡呼叫 area
0000000000001050 <area@plt>:
    1050:	endbr64                             ← 間接跳躍的保護標記，可以忽略
    1054:	jmp    *0x2fa6(%rip)        # 4000 <area+0x2ee7>   ← 照 0x4000 那格裡存的位址跳
```
```text
000000004000  000600000007 R_X86_64_JUMP_SLO 0000000000001119 area + 0
```

#### 函式庫 10-1. （2026-11-23 依新題型改寫）預測：`m` 的 `libshape.so` 載入基底是 `0x7ffff7fb6000`，`n` 的是 `0x7f1234560000`。第一次呼叫 `calc` 之後，`m`、`n` 各自 `.got.plt` 裡 `area` 那格各是多少？那個數字是哪一個程式、在哪個時間點寫進那格的？

```
1. m: 0x7ffff7fb7119
   n: 0x7f1234561119
2. 在第一次執行area的時候,跳到0x4000後,會去跑調動ld.so的程式碼,找到area的位址填入進去的
```

> **批改**：**對**。兩個值都對（各自的基底 ＋ `0x1119`）；誰寫的、什麼時候寫的也對：`ld.so` 在第一次呼叫 `area`、經過 `area@plt` 跳進去解析時（延遲綁定）填進去。作答寫「第一次執行 area 的時候」：題目說的是「第一次呼叫 `calc` 之後」，`calc` 裡第一次呼叫 `area`，正是同一個時間點。
>
> **參考答案**【[第九節第 7 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#7-函式那邊plt-跳板共用gotplt-每個行程各一份)〈函式那邊：PLT 跳板共用、`.got.plt` 每個行程各一份〉、[第九節第 8 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#8-ldso-填進格子的是什麼這個行程裡的虛擬位址)〈`ld.so` 填進格子的是什麼：這個行程裡的虛擬位址〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `m` 那格是 `0x7ffff7fb7119`、`n` 那格是 `0x7f1234561119`：各自的載入基底 ＋ `area` 在檔案裡的位置 `0x1119`（`R_X86_64_JUMP_SLOT` 那行）。
> 2. 是 **`ld.so`** 在這個行程**第一次呼叫 `area` 時**（延遲綁定）寫進去的。
>
> **詳細說明**：那格裝的是**這個行程裡的虛擬位址**，兩個行程的載入基底不同（ASLR），所以數字不同。連結時的 `ld` 做 `.so` 時還不知道基底，填不出這個數字。那格一共被寫兩次：載入時寫「基底 ＋ `0x1030`」（指回 PLT 裡準備呼叫 `ld.so` 的那幾行），第一次呼叫時改成「基底 ＋ `0x1119`」。


---

## 多檔：[多檔案的C程式-標頭檔、static與extern、連結錯誤與make](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html)

### 多檔 1. 變形題：忘了宣告、連結器只看名字

> 盒子 4｜過去的作答：[11-09 複習](./2026-11-09-函式庫-多檔-組語.md#多檔-1-忘了宣告square100000-印出-1410065408)（原題，之前的歷程從那裡往前連）

> 1-3 下次 11-30，今天不考。

1-1 用的程式（`main.c` 沒有 `big`、`huge` 的宣告；`gcc -c main.c` 有兩個 `implicit declaration` 警告，連結成功）：

```c
/* mathx.c */
long big(void)
{
    return 0x100000005;
}

long huge(void)
{
    return 0x1ffffffff;
}
```
```c
/* main.c */
#include <stdio.h>

int main(void)
{
    long a = big();
    long b = huge();
    printf("%ld %ld\n", a, b);
    return 0;
}
```

編譯與執行：`gcc -c main.c && gcc -c mathx.c && gcc -o calc main.o mathx.o && ./calc`

1-2 用的程式（`tick` 在 `data.c` 是**變數**，`use.c` 卻把它當函式呼叫，也沒有宣告）：

```c
/* data.c */
long tick = 7;
```
```c
/* use.c */
#include <stdio.h>

int main(void)
{
    printf("start\n");
    fflush(stdout);
    long r = tick();
    printf("%ld\n", r);
    return 0;
}
```

編譯與執行：`gcc -c use.c && gcc -c data.c && gcc -o use use.o data.o; echo "link=$?"; ./use; echo "exit=$?"`

#### 多檔 1-1. （變形題，[原題](./2026-11-09-函式庫-多檔-組語.md#多檔-1-1-為什麼編譯器會產生錯的程式)）預測：`./calc` 印出哪兩個數字？

```
5, -1
```

> **批改**：**對**。`main.c` 沒有宣告，編譯器當成回傳 `int`，只拿 `%eax` 的 32 位元再符號延伸成 `long`：`0x100000005` 的低 32 位元是 5；`0x1ffffffff` 的低 32 位元是 `0xffffffff`，當成 `int` 是 -1。
>
> 本機實測：
>
> ```text
> $ gcc -c main.c && gcc -c mathx.c && gcc -o calc main.o mathx.o && ./calc
> 5 -1
> ```
>
> **參考答案**【[第二節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#二宣告與定義沒有宣告編譯器只能猜)〈宣告與定義：沒有宣告，編譯器只能猜〉的[實驗](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#實驗忘了宣告square100000-印出-1410065408)】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `5 -1`。
>
> **詳細說明**：決定結果的機制是**隱式宣告：編譯器猜它回傳 `int`**。`mathx.c` 把完整的 64 位元放在 `%rax`，但 `main.o` 在每個 `call` 後面接 `cltq`（把 `%eax` 符號延伸成 `%rax`），高 32 位元直接丟掉。`objdump -d main.o` 可以看到 `call` 後緊接 `cltq`。連結器只對名字，兩邊型別不同它不知道。


#### 多檔 1-2. （變形題，[原題](./2026-11-09-函式庫-多檔-組語.md#多檔-1-2-為什麼連結器沒有發現兩邊型別不一樣)）預測：`gcc -o use use.o data.o` 連結成功嗎（`link=` 多少）？成功的話，`./use` 印出什麼？`exit=` 是 0、1，還是被訊號殺掉？

```
1. 成功
2. 直接報錯
3. 被訊號殺掉
```

> **批改**：**大致對**。連結成功（`link=0`）、`exit=` 是被訊號殺掉，這兩問對；但 `./use` **不是「直接報錯」**，它會先印出 **`start`** 才當掉。`printf("start\n")` 和 `fflush` 在呼叫 `tick()` 之前，那時一切正常；當掉發生在 `call tick` 跳到 `.data` 的那一刻。
>
> 本機實測：
>
> ```text
> $ gcc -c use.c && gcc -c data.c && gcc -o use use.o data.o; echo "link=$?"; ./use; echo "exit=$?"
> link=0
> start
> bash: line 40: 56721 Segmentation fault      (core dumped) ./use
> exit=139
> ```
>
> **參考答案**【[第四節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#四符號表o-之間靠名字接起來)〈符號表：`.o` 之間靠名字接起來〉、〈[三種錯誤，各發生在哪一步](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#三種錯誤各發生在哪一步)〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 連結成功，`link=0`。
> 2. `./use` 先印出 `start`，然後被訊號殺掉（是哪個訊號、為什麼會被殺不要求）。
>
> （11-23 依使用者意見調整核心關鍵：原本寫「被 `SIGSEGV` 殺掉（`exit=139`）」，但「資料所在的分頁不可執行」只在[第 1 課第九節第 1 題]({H}#第-1-題o-15k連結後為什麼變成-16k新觀念elf-的區段與分頁對齊)提過一句、屬於第 ③ 站，不能要求。判定不變：漏的是「先印 `start`」，那一點只要知道程式照順序跑、`printf`＋`fflush` 在 `tick()` 之前。）
>
> **詳細說明**：決定「連結成功」的機制是**連結器只對名字**：`use.o` 的符號表有 `U tick`（要用、沒定義），`data.o` 有 `D tick`（定義在 `.data`），名字對上就接起來，不檢查一個是函式、一個是變數。
>
> **補教（第 ③ 站的預告，不考）：為什麼跳進 `tick` 會被殺。** `call` 只是把 `%rip` 設成 `tick` 的位址，CPU 接著要從那裡**取指令**。可執行檔的載入段各有權限（`readelf -lW use`）：程式碼那段是 `R E`，`.data` 所在那段是 `RW`，沒有 `E`。核心照這個權限設定分頁，CPU 從沒有執行權限的分頁取指令會被硬體擋下（分頁錯誤），核心就送 `SIGSEGV`。`gdb` 實測：當掉時 `$pc` ＝ `0x555555558010 <tick>`，`info symbol $pc` 印 `tick in section .data`，也就是死在 `tick` 的第一個指令。完整實驗與流程圖寫在[多檔筆記第十節〈課後討論〉第 1 章](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#1-連結器把函式呼叫接到變數上執行時跳進-data-會怎樣)。shell 把「被訊號 N 殺掉」寫成 `128 + N`，`SIGSEGV` 是 11，所以是 139。`start` 印得出來，是因為 `fflush(stdout)` 在當掉前就把緩衝區寫出去了（沒有 `fflush`，導到檔案時 `start` 會跟著行程一起消失）。

**自我練習**（不批改）

```
1. 成功: 符號相同
2. start: 到start 與 fflush這兩個執行都沒有問題
3. 訊號殺掉: 執行到tick的時候 call會跳過去 tick的位址,但tick在.data裏,而這個沒有x的權限
```


---

## gcc：[gcc最佳化等級-O0到O3差在哪](../html/c/gcc最佳化等級-O0到O3差在哪.html)

### gcc 1. 變形題：`-O` 的寫法與預設

> 盒子 5｜過去的作答：[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gcc-1--o0-的-o-和-0-各是什麼為什麼說它是預設值不加任何--o-時會發生什麼)（原題）

> **11-23 更正（使用者提出）**：(b)、(c) **不計分**。這兩個事實筆記[第一節〈文法〉](../html/c/gcc最佳化等級-O0到O3差在哪.html#一文法-o等級)的表格與〈規則〉有寫，但原題的核心關鍵只考「`O` 是 Optimize、`0` 是等級、不加 `-O` 就是 `-O0`」，(b) 只寫 `-O`、(c) 好幾個 `-O` 取最後一個是原題沒考過的另一條查表規則，變形題不該越出原題的觀念。這題只照 (a) 判定，(b)、(c) 的答案批改時附在詳細說明。

#### gcc 1. （變形題，[原題](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gcc-1--o0-的-o-和-0-各是什麼為什麼說它是預設值不加任何--o-時會發生什麼)）預測下面三個指令各用哪一級最佳化（寫 `-O0`／`-O1`／`-O2`／`-O3`）：(a) `gcc -c sumto.c`；(b) `gcc -O -c sumto.c`；(c) `gcc -O3 -O0 -c sumto.c`。

```
a: -O0
b: -O0
c: -O3
```

> **批改**：**對**（只照 (a) 判定，見題目上方的 11-23 更正）。(a) 不加任何 `-O` 就是 `-O0`，對。
>
> (b)、(c) 不計分，但兩個都寫錯了，正確答案：(b) 只寫 `-O` 等於 **`-O1`**；(c) 同一行有好幾個 `-O`，**以最後一個為準**，是 **`-O0`**。本機用 `gcc <選項> -Q --help=optimizers | grep -c enabled` 數開了幾個最佳化：
>
> ```text
> 不加 -O     52
> -O          92
> -O1         92
> -O3 -O0     52
> -O0 -O3     150
> ```
>
> **參考答案**【[第一節](../html/c/gcc最佳化等級-O0到O3差在哪.html#一文法-o等級)〈文法：`-O<等級>`〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. (a) 是 `-O0`：不加任何 `-O` 時 gcc 用 `-O0`，所以它是預設值。
>
> **詳細說明**：`-O0` 的 `O` 是大寫字母 O（Optimize），`0` 是等級。(b)、(c) 是第一節表格第 2 列與〈規則〉第一條，查 `man gcc` 就有，不列入核心關鍵。


---

## GNU：[GNU是什麼-Linux核心與GNU工具的分工](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html)

### GNU 2. 變形題：目標三元組

> 盒子 5｜過去的作答：[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gnu-2-目標三元組-x86_64-linux-gnu-的三段各代表什麼為什麼說它剛好說明了核心和c-函式庫是兩件事)（原題）

#### GNU 2. （變形題，[原題](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gnu-2-目標三元組-x86_64-linux-gnu-的三段各代表什麼為什麼說它剛好說明了核心和c-函式庫是兩件事)）(1) 預測：一台 64 位元 ARM（`aarch64`）的路由器，跑 Linux 核心、C 函式庫是 musl，照「架構-核心-C 函式庫」三段寫它的三元組；跟本機的 `x86_64-linux-gnu` 比，換了哪幾段？(2) 對或錯：「三元組最後一段是 `musl` 不是 `gnu`，代表它不是跑在 Linux 核心上。」錯的話寫一句理由。

```
1. 架構與函式庫
2. 錯, 函式庫 與 核心是分開的
```

> **批改**：**對**（對話補答）。(1) 作答只寫了「換了架構與函式庫」，漏寫三元組本身；11-23 在對話裡補答 `aarch64-linux-musl`，正確，判對。(2) 錯，理由對：第三段講的是 C 函式庫，核心是第二段 `linux`，兩件事分開。
>
> **參考答案**【[第二節](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html#那個到處出現的-x86_64-linux-gnu-是什麼)〈那個到處出現的 `x86_64-linux-gnu` 是什麼〉、[第四節](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html#四不是-gnu-的-linux你已經遇過了)〈不是 GNU 的 Linux：你已經遇過了〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. (1) `aarch64-linux-musl`；跟 `x86_64-linux-gnu` 比，換了第一段（架構）和第三段（C 函式庫），第二段 `linux` 不變。
> 2. (2) 錯：第三段只說 C 函式庫是哪一套，跑不跑在 Linux 核心上看第二段，這台是 `linux`。
>
> **詳細說明**：三元組正是「核心和 C 函式庫是兩件事」的證據：同一個 `linux` 核心可以配 `gnu`（glibc）、`musl`，Android 則是 `linux-android`（Bionic）。工具鏈實際的名字常多一段廠商，例如 `aarch64-unknown-linux-musl`，`unknown` 是廠商欄位，不影響這三段的意思。

---

## C資料：[C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html)

### C資料 1. 變形題：同一段 byte，有號與無號

> 盒子 5｜過去的作答：[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-1-一個-int-變數存著--1用-d-印出--1轉成-unsigned-再用-u-印出-4294967295記憶體裡的內容有沒有變為什麼同一個東西會印出兩個不同的數)（原題）

程式（編譯：`gcc -Wall -Wextra -o s s.c && ./s`，本機 x86-64）：

```c
/* s.c */
#include <stdio.h>

int main(void)
{
    short s = -2;
    unsigned char *p = (unsigned char *)&s;

    printf("%d %u %u\n", s, (unsigned short)s, (unsigned)s);
    printf("%02x %02x\n", p[0], p[1]);
    return 0;
}
```

#### C資料 1. （變形題，[原題](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-1-一個-int-變數存著--1用-d-印出--1轉成-unsigned-再用-u-印出-4294967295記憶體裡的內容有沒有變為什麼同一個東西會印出兩個不同的數)）預測：`./s` 印出的兩行是什麼？

```
-2 65534 4294967294

fe ff
```

> **批改**：**對**。兩行都對。`-2` 的 16 位元是 `0xfffe`：當 `unsigned short` 讀是 65534；轉成 32 位元的 `unsigned` 時先符號延伸成 `0xfffffffe`，所以是 4294967294。記憶體裡是小端序，低位的 byte `fe` 放在 `p[0]`。
>
> 本機實測：
>
> ```text
> $ gcc -Wall -Wextra -o s s.c && ./s
> -2 65534 4294967294
> fe ff
> ```
>
> **參考答案**【[第五節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#五有號整數二補數)〈有號整數：二補數〉、[第六節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#六有號與無號之間的轉換位元不變換個讀法)〈有號與無號之間的轉換：位元不變，換個讀法〉、[第三節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#三位元組順序endianness)〈位元組順序〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 第一行 `-2 65534 4294967294`。
> 2. 第二行 `fe ff`。
>
> **詳細說明**：記憶體裡的兩個 byte 從頭到尾都沒變，三個數只是不同的讀法。`(unsigned)s` 會先把 `short` 轉成 `int`（符號延伸，值還是 -2），再換成 `unsigned` 讀，所以高 16 位元也是 1；`(unsigned short)s` 則只有 16 位元。

