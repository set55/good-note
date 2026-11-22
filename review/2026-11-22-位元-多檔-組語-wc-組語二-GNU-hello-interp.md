# 2026-11-22 複習：位元、多檔、組語、wc、組語二、GNU、hello、interp

> 依[複習排程](../learning/複習排程.md)出 2026-11-22 以前到期的全部題目（每天出完所有到期題），共 **15 列、16 個作答框**；沒有過期的題目。2026-11-21 應使用者要求提前建立。
>
> - **盒子 1**（11-21 錯或不完整，自我練習已過關）：位元 4-2、多檔 6-3、組語 6-2、wc 7-1、組語二 2-3。組語 6-2、組語二 2-3 昨天考的是變形題、錯在變形題，所以照**昨天的變形題**再考一次（標題的「原題」連結照舊連到原本的題目）。
> - **盒子 3**：wc 3-1、3-2、4-2、6-1、6-3、7-3。
> - **盒子 4～5 考變形題**：組語 16（盒子 4，原題兩個框，變形題照樣分 16-1、16-2，批改後拆成兩列）、GNU 1、hello 4、interp 4（盒子 5）。標題開頭寫「（變形題，[原題](…)）」，點「原題」跳到上次考原題的複習檔。答案都在本機實際跑過。
>
> **依新題型改寫**（多原因的「為什麼」改成只寫值、或只問一個機制）：wc 4-2、wc 7-3。筆記〈自我測驗〉的原題與核心關鍵同步改，盒子不變；標題裡標「（2026-11-22 依新題型改寫）」。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 批改結果

（還沒批改）

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 位元 4-2，多檔 6-3，組語 6-2，wc 7-1，組語二 2-3 | 1 | 2026-11-22 |
| 2 | wc 3-1、3-2、4-2、6-1、6-3、7-3 | 3 | 2026-11-22 |
| 3 | 組語 16（2 框）——變形題 | 4 | 2026-11-22 |
| 4 | GNU 1、hello 4、interp 4——變形題 | 5 | 2026-11-22 |

---

## 位元：[位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html)

### 位元 4. `1 << 32`

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（4-2）

> 4-1、4-3 下次 11-28，今天不考。

下面的程式在本機沒有參數執行，`ushl(1, n)` 印出 `0x1`；但把同一個運算寫成常數 `1 << 32`，編譯時有警告、印出 `0`。

```c
#include <stdio.h>

unsigned int ushl(unsigned int x, int n)
{
	return x << n;
}

int main(int argc, char *argv[])
{
	int n = argc + 31;	/* 不給參數時 n = 32 */

	(void)argv;
	printf("0x%x\n", ushl(1, n));
	printf("%d\n", 1 << 32);
	return 0;
}
```

編譯：`gcc q4.c -o q4`（`1 << 32` 那行會有 `-Wshift-count-overflow` 警告）

#### 位元 4-2. 為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

```
```

---

## 多檔：[多檔案的C程式-標頭檔、static與extern、連結錯誤與make](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html)

### 多檔 6. 符號是什麼：`t.o` 的符號表裡有誰

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)

> 6-1 下次 12-18，6-2 下次 11-24，今天不考。

（2026-10-20 提問「符號代表什麼」追加，出處：[第一節](../html/c/多檔案的C程式-標頭檔、static與extern、連結錯誤與make.html#一本課在做什麼編譯器一次只看一個-c)〈上面說的「符號」到底是什麼〉）下面的 `t.c` 用 `gcc -c t.c` 編成 `t.o`。

```c
#include <stdio.h>

long total = 0;
extern long limit;

void add(long n)
{
    long sum = total + n;
    total = sum;
}

int main(void)
{
    for (int i = 0; i < 3; i++)
        add(i);
    if (total > limit)
        puts("big");
    return 0;
}
```

編譯：`gcc -c t.c`（只編不連結；`limit` 沒有定義，連結會失敗，這題不用連結）

6-3 用的 6 行（本機 `gcc -c t.c` 後 `objdump -dr --no-show-raw-insn t.o` 的節錄，重定位那幾行拿掉了；`0x0(%rip)` 的 `0x0` 是組譯時先填的 0）：

```asm
   8:	mov    %rdi,-0x18(%rbp)      # add：把參數 n 存進堆疊
   c:	mov    0x0(%rip),%rdx        # add：讀 total
  1a:	mov    %rax,-0x8(%rbp)       # add：把 sum 存進堆疊
  4e:	addl   $0x1,-0x4(%rbp)       # main：i++
  5f:	mov    0x0(%rip),%rax        # main：讀 limit
  75:	call   7a <main+0x4e>        # main：呼叫 puts
```

#### 多檔 6-3. （2026-11-18 依新題型改寫）預測：上面 6 行，哪幾行底下會有重定位項目？各標著哪個符號名字？（承上）連結器替每個洞找到那個名字的定義之後，還要做哪一件事？寫一句。

```
```

---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 6. 變形題：大小字尾、C 的 `long`、gdb 的 `x`

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（6-2 錯在變形題，照同一題再考）

> 6-1、6-3、6-4 下次 12-21，今天不考。

用到的程式：

```c
/* sizes.c */
#include <stdio.h>

long lv = 0x1122334455667788;
short sv = 0x1234;

void set(long *pl, short *ps, char *pc, long l, short s, char c)
{
	*pl = l;
	*ps = s;
	*pc = c;
}

int main(void)
{
	char cv;

	set(&lv, &sv, &cv, 5, 6, 7);
	printf("%ld %d %d\n", lv, sv, cv);
	return 0;
}
```

看組合語言：`gcc -O2 -fno-asynchronous-unwind-tables -S sizes.c`（看 `sizes.s` 裡的 `set`）；用 gdb：`gcc -g -O0 sizes.c -o sizes`、`gdb ./sizes`，`break main`、`run` 之後再下 `x` 命令。

#### 組語 6-2. （變形題，[原題](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#組語-6-2-本機-c-的-long-在組合語言裡對到哪個字尾)）改用 `gcc -m32 -O2 -fno-asynchronous-unwind-tables -S`（32 位元 x86，那裡 C 的 `long` 是 4 byte）編 `void set(long *pl, long l) { *pl = l; }`。預測：存進 `*pl` 的那個 `mov` 帶哪個字尾？

```
```

### 組語 16. 變形題：`and` 與 `test`

> 盒子 4｜過去的作答：[11-08 複習](./2026-11-08-組語.md)（原題的作答歷程從那裡往前連）

> 11-09 以前的整題列：兩個框全考，批改後拆成 16-1、16-2 各一列。

16-2 用的程式與組合語言：

程式（第 1 課的檔案：[`sumto.c`](../small-project/s1-01-hello-compile/sumto.c)）：

```c
#include <stdio.h>

int sum_to(int n)
{
    int total = 0;
    for (int i = 1; i <= n; i++)
        total += i;
    return total;
}

int answer(void)
{
    return sum_to(100);
}

int main(void)
{
	printf("answer:%d\n", answer());
	return 0;
}
```

```sh
gcc -S -O2 -fno-asynchronous-unwind-tables sumto.c -o sumto2.s
```

`sum_to` 的 `-O2` 組合語言（`%edi` 是參數 `n`）：

```asm
sum_to:
	endbr64
	testl	%edi, %edi            # 算 n & n，只設旗標
	jle	.L4                   # 結果 ≤ 0 就跳到 .L4（回傳 0）
	leal	1(%rdi), %ecx         # %ecx = %rdi + 1
	xorl	%edx, %edx            # %edx = 0（total）
	andl	$1, %edi              # %edi = %edi & 1，設旗標
	movl	$1, %eax              # %eax = 1（i），不改旗標
	je	.L3                   # 上一個設旗標的指令結果是 0 就跳 .L3
	movl	$2, %eax              # %eax = 2
	movl	$1, %edx              # %edx = 1
	cmpl	%ecx, %eax            # 比較 %eax 與 %ecx
	je	.L1                   # 相等就跳 .L1
.L3:
	leal	1(%rdx,%rax,2), %edx  # %edx = %edx + %rax×2 + 1（一圈加兩個數）
	addl	$2, %eax              # %eax += 2
	cmpl	%ecx, %eax            # 比較 %eax 與 %ecx
	jne	.L3                   # 不相等就再一圈
.L1:
	movl	%edx, %eax            # 回傳值 = %edx
	ret
.L4:
	xorl	%edx, %edx
	movl	%edx, %eax            # 回傳 0
	ret
```

改法：把 `.s` 開頭那行換掉，跟另一個呼叫 `sum_to(atoi(argv[1]))` 的 `.c` 一起編（`gcc drv.c sum.s -o t`），`./t 100`。

#### 組語 16-1. （變形題，[原題](./2026-11-08-組語.md#組語-16-1-andl-1-edi-和-testl-1-edi-做完後旗標有什麼不同edi-有什麼不同)）`%edi` 原本是 5。預測：分別執行 `andl $2, %edi` 和 `testl $2, %edi`（各自從 5 開始），做完後 `%edi` 各是多少？ZF 各是 0 還是 1？

```
```

#### 組語 16-2. （變形題，[原題](./2026-11-08-組語.md#組語-16-2-sum_to-的--o2-開頭為什麼一定要用-testl-edi-edi-而不能用-andl-1-edi-之類會改掉-edi-的指令中間的-andl-1-edi-卻可以改掉-edi)）大題裡的 `sum_to` `-O2` 組合語言，只改開頭那一行：把 `testl %edi, %edi` 換成 `andl %edi, %edi`，`sum_to(100)` 回傳多少？換成 `andl $1, %edi`，`sum_to(100)` 又回傳多少？決定這兩種改法結果不一樣的是哪一個條件？寫一句。

```
```

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 3. `EOF` 的兩種原因：開目錄、`ferror`

> 盒子 3｜過去的作答：[11-15 複習](./2026-11-15-位元-wc-組語.md)

下面的 `countch.c` 數一個檔案裡某個字元有幾個。`mkdir adir && ./countch adir a` 印出「`adir: Is a directory`」、結束狀態 1。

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

編譯：`gcc -Wall countch.c -o countch`

#### wc 3-1. 錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？

```
```

#### wc 3-2. 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

```
```

### wc 4. 情境：`stdout`／`stderr` 與結束狀態

> 盒子 3｜過去的作答：[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 4-1 下次 12-05，今天不考。

用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在）。GNU `wc one.txt nofile.txt nonl.txt` 遇到 `nofile.txt` 不會馬上停：兩個好檔案的結果、一行錯誤、`total` 都會印。

#### wc 4-2. （2026-11-22 依新題型改寫）預測：執行 `wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出`，終端機上會看到哪幾行？`report.txt` 有幾行？決定「寄出」印不印的是哪一個機制？寫一句。

```
```

### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 3｜過去的作答：[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 6-2 下次 12-05，6-4 下次 11-23，今天不考。

用第 3 題的 `countch.c` 跑 `strace -o tr.txt ./countch fruit.txt n`（`fruit.txt` 用 `printf 'banana\nbandana\n' > fruit.txt` 建、`gcc -Wall countch.c -o countch` 編），`cat -n tr.txt` 裡有下面幾行（行號是 `cat -n` 加的）：

```text
     4	access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
    33	openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3
    35	read(3, "banana\nbandana\n", 4096)      = 15
    36	read(3, "", 4096)                       = 0
    40	exit_group(0)                           = ?
    41	+++ exited with 0 +++
```

（`countch.c` 的完整原始碼見本檔 wc 3。）

#### wc 6-1. 第 4 行和第 36 行各代表什麼結果？為什麼第 36 行不算錯誤？

```
```

#### wc 6-3. 第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？

```
```

### wc 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

> 盒子 1（7-1）、盒子 3（7-3）｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（7-1）、[11-15 複習](./2026-11-15-位元-wc-組語.md)（7-3）

> 7-2 下次 12-05，今天不考。

情境題：下面的 `savemsg.c` 用 `fopen(…, "w")` 把一行訊息寫進檔案（檔案：[`savemsg.c`](../small-project/s1-08-wc-cat/examples/savemsg/savemsg.c)，編譯：`gcc -Wall savemsg.c -o savemsg`）。執行前 `note.txt` 不存在，`strace -o tr.txt ./savemsg note.txt hello` 裡跟這個檔案有關的是：

```c
/* savemsg.c：把第二個參數寫進第一個參數指定的檔案（檔案不存在就建立、存在就清空） */
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "用法：%s 檔名 訊息\n", argv[0]);
        return 2;
    }
    FILE *fp = fopen(argv[1], "w");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }
    fprintf(fp, "%s\n", argv[2]);
    fclose(fp);
    return 0;
}
```

```text
    33	openat(AT_FDCWD, "note.txt", O_WRONLY|O_CREAT|O_TRUNC, 0666) = 3
    34	fstat(3, {st_mode=S_IFREG|0664, st_size=0, ...}) = 0
    35	write(3, "hello\n", 6)                  = 6
    36	close(3)                                = 0
```

一般使用者換成執行 `strace -o tr.txt ./savemsg /etc/passwd hi 2>err.txt`（錯誤訊息導到 `err.txt`），`tr.txt` 第 33 行以後是：

```text
    33	openat(AT_FDCWD, "/etc/passwd", O_WRONLY|O_CREAT|O_TRUNC, 0666) = -1 EACCES (Permission denied)
    34	dup(2)                                  = 3
    35	fcntl(3, F_GETFL)                       = 0x8001 (flags O_WRONLY|O_LARGEFILE)
    36	close(3)                                = 0
    37	write(2, "/etc/passwd: Permission denied\n", 31) = 31
```

（第 34～36 行是 `perror` 先檢查 fd 2 的開檔模式，見[第十節第 6 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)，這題不考。2026-11-10 修正：原本附的輸出省略了這三行，而且沒有 `2>err.txt`；直接在終端機跑會看到 `write(3, …)`，原因也在第 6 章。）

#### wc 7-1. 第一次的 `openat` 多了第 4 個參數 `0666`，`countch` 開 `fruit.txt` 那次（`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = 3`）沒有，為什麼？

```
```

#### wc 7-3. （2026-11-22 依新題型改寫）預測：一般使用者執行 `./savemsg /etc/passwd hi > out.txt 2> err.txt; echo "exit=$?"`，`out.txt`、`err.txt` 各有幾 byte？`exit=` 多少？`"Permission denied"` 這段字是哪一個函式、根據什麼產生的？寫一句。

```
```

---

## 組語二：[x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例](../html/c/x86-64組合語言入門二-call與ret、堆疊框、參數與呼叫慣例.html)

### 組語二 2. 變形題：堆疊框的序言、`leave` 與紅區

> 盒子 1｜過去的作答：[11-21 複習](./2026-11-21-位元-陣列-多檔-函式庫-hello-GNU-組語-字元-wc-C資料-interp-組語二.md)（2-3 錯在變形題，照同一題再考）

> 2-1、2-2 下次 12-21，今天不考。

用到的程式：

```c
/* frames.c */
#include <stdio.h>

int small(int a)
{
	int t = a * 2;

	return t + 1;
}

int big(int a)
{
	volatile char buf[200];

	buf[0] = a;
	return buf[0];
}

int caller(int a)
{
	int t = small(a);

	return t + 1;
}

int main(void)
{
	printf("%d\n", caller(1) + big(2));
	return 0;
}
```

編譯：`gcc -O0 -g -fcf-protection=none -fno-stack-protector frames.c -o frames`（後兩個選項拿掉 `endbr64` 和堆疊保護，讓組合語言短一點）

`caller` 的組合語言（`disassemble caller`，本機實測）：

```asm
push   %rbp               # 序言第 1 行
mov    %rsp,%rbp          # 序言第 2 行
sub    $0x18,%rsp
mov    %edi,-0x14(%rbp)   # 參數 a 存進堆疊
mov    -0x14(%rbp),%eax
mov    %eax,%edi          # 準備 small 的參數
call   small
mov    %eax,-0x4(%rbp)    # t = small(a)
mov    -0x4(%rbp),%eax
add    $0x1,%eax          # 回傳 t + 1
leave
ret
```

#### 組語二 2-3. （變形題，[原題](./2026-11-07-函式庫-C資料-組語二.md#組語二-2-3-add3-把區域變數放在-rsp-下面沒有-sub-rspmain-卻要-sub-0x10rsp為什麼)）預測：`-O0` 的 `small`、`big` 兩個函式（都不呼叫別的函式），哪一個的序言後面有 `sub $…,%rsp`？決定它要 `sub`、另一個不用的，是哪一個限制？寫一句。

```
```

---

## GNU：[GNU是什麼-Linux核心與GNU工具的分工](../html/linux/GNU是什麼-Linux核心與GNU工具的分工.html)

### GNU 1. 變形題：「Linux」指的是什麼

> 盒子 5｜過去的作答：[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)（原題的作答歷程從那裡往前連）

#### GNU 1. （變形題，[原題](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#gnu-1-linux這個詞嚴格說指的是什麼那-gccbashglibc-屬於誰為什麼-fsf-主張叫-gnulinux)）(1) 預測：在本機 Ubuntu 24.04 執行 `uname -s` 印出什麼？`ls --version | head -1` 的括號裡是哪個專案？(2) 對或錯：「Alpine Linux 的 `ls` 是 BusyBox、C 函式庫是 musl，沒有 GNU coreutils 也沒有 glibc；它不是 GNU/Linux，所以嚴格說它不能叫 Linux。」錯的話寫一句理由。

```
```

---

## hello：[hello.c怎麼變成能跑的程式-編譯的四個階段](../html/c/hello.c怎麼變成能跑的程式-編譯的四個階段.html)

### hello 4. 變形題：`U` 符號與真正的連結失敗

> 盒子 5｜過去的作答：[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)（原題的作答歷程從那裡往前連）

下面的 `m.c` 呼叫數學函式庫的 `cos`（`x` 來自 `argc`，編譯器沒辦法事先算好）：

```c
/* m.c */
#include <math.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
	double x = argc;

	printf("%f\n", cos(x));
	return 0;
}
```

本機 Ubuntu 24.04、gcc 13.3，先 `gcc -Wall m.c -o m`（沒加 `-lm`），再 `gcc -Wall m.c -o m -lm`。

#### hello 4. （變形題，[原題](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#hello-4-連結完成後-nm-hello-仍然顯示-u-putsglibc_225這是連結失敗嗎為什麼)）預測：(1) 沒加 `-lm` 那次，有沒有產生 `m`？錯誤訊息裡是哪個關鍵詞組（照原文寫）？(2) 加了 `-lm` 編成功之後，`nm m | grep cos` 印出的那一行，符號種類的字母是哪一個？`cos` 後面接的版本是什麼？

```
```

---

## interp：[ELF的interpreter是什麼-動態載入器與井字號驚嘆號](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html)

### interp 4. 變形題：誰有 `INTERP` 段

> 盒子 5｜過去的作答：[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)（原題的作答歷程從那裡往前連）

```c
/* hi.c */
#include <stdio.h>

int main(void)
{
	puts("hi");
	return 0;
}
```

編譯兩個版本：`gcc hi.c -o hi`（一般的動態連結）、`gcc -static hi.c -o hi_s`（靜態連結）。

#### interp 4. （變形題，[原題](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#interp-4-為什麼靜態連結的程式沒有-interpreter-也能跑ld-linux-x86-64so2-自己又為什麼不需要-interpreter)）(1) 預測三個數字：`readelf -l hi | grep -c INTERP`、`readelf -l hi_s | grep -c INTERP`、`readelf -l /lib64/ld-linux-x86-64.so.2 | grep -c INTERP`。(2) 對或錯：「`./hi_s` 執行時，kernel 還是先把 `ld-linux-x86-64.so.2` 載進來，再由它跳到 `hi_s` 的進入點。」錯的話寫一句正確的過程。

```
```
