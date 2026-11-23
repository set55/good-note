# 2026-11-23 複習：wc、組語、函式庫、多檔、gcc、GNU、C資料

> 依[複習排程](../learning/複習排程.md)出 2026-11-23 以前到期的全部題目（每天出完所有到期題），共 **9 列、9 個作答框**；沒有過期的題目。
>
> - **盒子 1**（11-22 錯，自我練習已過關）：wc 4-2、組語 16-1。組語 16-1 昨天考的是變形題、錯在變形題，照**昨天的變形題**再考一次（「原題」連結照舊）。
> - **盒子 3**：wc 6-4、函式庫 10-1。
> - **盒子 4～5 考變形題**：多檔 1-1、1-2（盒子 4），gcc 1、GNU 2、C資料 1（盒子 5）。標題開頭寫「（變形題，[原題](…)）」，點「原題」跳到上次考原題的複習檔。答案都在本機實際跑過。
>
> **依新題型改寫**（多原因的「為什麼」改成算值＋寫一個事實）：函式庫 10-1。筆記〈自我測驗〉的原題與核心關鍵同步改，盒子不變；標題裡標「（2026-11-23 依新題型改寫）」。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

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
```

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
```

---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 16. 變形題：`and` 與 `test`

> 盒子 1｜過去的作答：[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md)（16-1 變形題）、[11-08 複習](./2026-11-08-組語.md)（原題）

> 16-2 下次 12-22，今天不考。

#### 組語 16-1. （變形題，[原題](./2026-11-08-組語.md#組語-16-1-andl-1-edi-和-testl-1-edi-做完後旗標有什麼不同edi-有什麼不同)）`%edi` 原本是 5。預測：分別執行 `andl $2, %edi` 和 `testl $2, %edi`（各自從 5 開始），做完後 `%edi` 各是多少？ZF 各是 0 還是 1？

```
```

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
```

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
```

#### 多檔 1-2. （變形題，[原題](./2026-11-09-函式庫-多檔-組語.md#多檔-1-2-為什麼連結器沒有發現兩邊型別不一樣)）預測：`gcc -o use use.o data.o` 連結成功嗎（`link=` 多少）？成功的話，`./use` 印出什麼？`exit=` 是 0、1，還是被訊號殺掉？

```
```

---

## gcc：[gcc最佳化等級-O0到O3差在哪](../html/c/gcc最佳化等級-O0到O3差在哪.html)

### gcc 1. 變形題：`-O` 的寫法與預設

> 盒子 5｜過去的作答：[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gcc-1--o0-的-o-和-0-各是什麼為什麼說它是預設值不加任何--o-時會發生什麼)（原題）

#### gcc 1. （變形題，[原題](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gcc-1--o0-的-o-和-0-各是什麼為什麼說它是預設值不加任何--o-時會發生什麼)）預測下面三個指令各用哪一級最佳化（寫 `-O0`／`-O1`／`-O2`／`-O3`）：(a) `gcc -c sumto.c`；(b) `gcc -O -c sumto.c`；(c) `gcc -O3 -O0 -c sumto.c`。

```
```

---

## GNU：[GNU是什麼-Linux核心與GNU工具的分工](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html)

### GNU 2. 變形題：目標三元組

> 盒子 5｜過去的作答：[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gnu-2-目標三元組-x86_64-linux-gnu-的三段各代表什麼為什麼說它剛好說明了核心和c-函式庫是兩件事)（原題）

#### GNU 2. （變形題，[原題](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gnu-2-目標三元組-x86_64-linux-gnu-的三段各代表什麼為什麼說它剛好說明了核心和c-函式庫是兩件事)）(1) 預測：一台 64 位元 ARM（`aarch64`）的路由器，跑 Linux 核心、C 函式庫是 musl，照「架構-核心-C 函式庫」三段寫它的三元組；跟本機的 `x86_64-linux-gnu` 比，換了哪幾段？(2) 對或錯：「三元組最後一段是 `musl` 不是 `gnu`，代表它不是跑在 Linux 核心上。」錯的話寫一句理由。

```
```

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
```
