# 2026-11-16 複習：位元、wc、函式庫、多檔、interp、C資料、字元、陣列、組語、組語二

> 依[複習排程](../learning/複習排程.md)出 2026-11-16 到期的全部題目（每天出完所有到期題），共 **18 題、29 個作答框**，沒有過期的。2026-11-15 應使用者要求提前建立。
> 盒子 1：位元 1-1、1-3、4-1、4-2、5-2、5-3、6-1（11-15 不是「對」，已自我練習過關）；盒子 2：wc 6-4、函式庫 10-1（11-13 作答）；盒子 3：函式庫 7-3、7-4、多檔 1-3（11-09 作答）；盒子 4：interp 2、3，C資料 3、8、11，字元 3，陣列 3，組語 1、10，組語二 5（11-02 作答）。
> 陣列 3、組語 1、組語 10、組語二 5 是 11-09 以前的整題列，這次小題全考，批改後拆成小題各一列、各自升降。
> **排序**：盒子小的排前面——位元是昨天剛錯、剛練過的，排最前面。
> **題目更新**：位元 1-1 照 11-15 改寫後的新題（明問「把 `c` 換成任何 `unsigned char` 的值，為什麼也都不會成立」）。函式庫 7-3 只考 7-3、7-4，題目補上【前提】（7-1 的 `app` 連結成功）。
> 題目照原題複製，用到的程式碼都附在題目裡，「過去的作答」連到之前的作答（含批改與參考答案）。
>
> **怎麼寫**：闔上筆記，每題寫 1～2 句關鍵句就好。可以分幾次寫，寫完一部分就可以先說「幫我批改」。複習不重答，批改會直接附參考答案。
> 已拆小題的題目，每個小題一個作答框，每個小題各自排程。

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 位元 1-1、1-3、4-1、4-2、5-2、5-3、6-1 | 1 | 2026-11-16 |
| 2 | wc 6-4、函式庫 10-1 | 2 | 2026-11-16 |
| 3 | 函式庫 7-3、7-4，多檔 1-3 | 3 | 2026-11-16 |
| 4 | interp 2、3，C資料 3、8、11，字元 3，陣列 3（3 小題），組語 1（3 小題）、10（3 小題），組語二 5（2 小題） | 4 | 2026-11-16 |

---

### 位元 1. `~` 一個 `unsigned char`

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[1-1 quiz.md](../small-project/s1-09-bitops/quiz.md#1-1-為什麼-if-永遠不成立)、[1-2 quiz.md](../small-project/s1-09-bitops/quiz.md#1-2-gcc-的警告-comparison-of-promoted-bitwise-complement-of-an-unsigned-value-with-constant-裡的-promoted-指的是什麼)、[1-3 quiz.md](../small-project/s1-09-bitops/quiz.md#1-3-要怎麼改才對)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 1-2 下次 11-18，今天不考。

下面的程式想檢查「`c` 的每一位翻過來是不是 `0x0F`」。

```c
#include <stdio.h>

int main(void)
{
	unsigned char c = 0xF0;

	if (~c == 0x0F)
		printf("相等\n");
	else
		printf("不相等\n");
	return 0;
}
```

編譯：`gcc -Wall -Wextra q1.c -o q1`

#### 位元 1-1. 為什麼 `if` 永遠不成立？把 `c` 換成任何一個 `unsigned char` 的值，為什麼也都不會成立？

> 題目：為什麼 `if` 永遠不成立？把 `c` 換成任何一個 `unsigned char` 的值，為什麼也都不會成立？

```
```
#### 位元 1-3. 要怎麼改才對？

> 題目：要怎麼改才對？

```
```

---

### 位元 4. `1 << 32`

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[4-1 quiz.md](../small-project/s1-09-bitops/quiz.md#4-1-為什麼兩個結果不一樣)、[4-2 quiz.md](../small-project/s1-09-bitops/quiz.md#4-2-為什麼編譯器對-ushl1-n-沒有警告要怎麼在測試時抓到它)、[4-3 quiz.md](../small-project/s1-09-bitops/quiz.md#4-3-寫位元運算為什麼建議用無號型別例如-kernel-的-bitnr-用-ul1)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 4-3 下次 11-18，今天不考。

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

#### 位元 4-1. 為什麼兩個結果不一樣？

> 題目：為什麼兩個結果不一樣？

```
```
#### 位元 4-2. 為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

> 題目：為什麼編譯器對 `ushl(1, n)` 沒有警告？要怎麼在測試時抓到它？

```
```

---

### 位元 5. 浮點數

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[5-1 quiz.md](../small-project/s1-09-bitops/quiz.md#5-1-為什麼-16777217-存不進去)、[5-2 quiz.md](../small-project/s1-09-bitops/quiz.md#5-2-01f-為什麼不是-01)、[5-3 quiz.md](../small-project/s1-09-bitops/quiz.md#5-3-kernel-為什麼在-x86-上用--mno-sse--mno-80387-這類選項編譯不讓-gcc-產生浮點指令)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 5-1 下次 11-18，今天不考。

`float` 存 16777216.0f 和 16777217.0f 會得到同樣的 32 個位元（`0x4b800000`）；`0.1f` 印 20 位小數是 `0.10000000149011611938`。

#### 位元 5-2. `0.1f` 為什麼不是 0.1？

> 題目：`0.1f` 為什麼不是 0.1？

```
```
#### 位元 5-3. kernel 為什麼在 x86 上用 `-mno-sse -mno-80387` 這類選項編譯，不讓 gcc 產生浮點指令？

> 題目：kernel 為什麼在 x86 上用 `-mno-sse -mno-80387` 這類選項編譯，不讓 gcc 產生浮點指令？

```
```

---

### 位元 6. 情境：`st_mode` 的類型欄位與權限位元（11-11 課後討論第 2 章追加）

> 盒子 1｜過去的作答（第一次作答，含批改、參考答案與自我練習）：[6-1 quiz.md](../small-project/s1-09-bitops/quiz.md#6-1-m--s_ifmt-是多少用八進位寫這是哪一種檔案為什麼要先--s_ifmt-再看)、[6-2 quiz.md](../small-project/s1-09-bitops/quiz.md#6-2-同學判斷是不是一般檔案寫成-if-m--s_ifreg這個-m-會不會成立為什麼這樣寫是錯的s_isreg-的寫法是對的從s_ifmt-是遮罩s_ifreg-是類型欄位的一個值說明)、[6-3 quiz.md](../small-project/s1-09-bitops/quiz.md#6-3-m--s_irwxum--s_irusr-各是多少為什麼判斷擁有者能不能讀可以直接看-m--s_irusr-是不是-0判斷類型卻不行)、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 6-2 下次 11-18、6-3 下次 11-18，今天不考。

（2026-11-11 課後討論第 2 章延伸）情境題：用 `lstat` 讀到某個檔案的 `st_mode`，存在 `unsigned int m` 裡，`m` 是 `0120777`。用到的定義如下（[第十節第 2 章](../html/c/位元運算與型別轉換-遮罩、位移的陷阱、整數提升與浮點數.html#2-s_ifmts_ifregs_isregs_irwxus_irusr-逐行看每個遮罩蓋住哪幾位名字怎麼來)）：

```c
/* 本機 /usr/include/linux/stat.h 的定義（節錄） */
#define S_IFMT  00170000
#define S_IFLNK	 0120000
#define S_IFREG  0100000
#define S_ISREG(m)	(((m) & S_IFMT) == S_IFREG)
#define S_IRWXU 00700
#define S_IRUSR 00400
```

#### 位元 6-1. `m & S_IFMT` 是多少（用八進位寫）？這是哪一種檔案？為什麼要先 `& S_IFMT` 再看？

> 題目：`m & S_IFMT` 是多少（用八進位寫）？這是哪一種檔案？為什麼要先 `& S_IFMT` 再看？

```
```

---

### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 2｜過去的作答（第一次作答與之前的複習，含批改與參考答案）：[quiz.md 第 6 題](../small-project/s1-08-wc-cat/quiz.md)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md)、[11-13 複習](./2026-11-13-C資料-組語-wc-函式庫-hello-gcc-GNU-interp-ELF-字元-陣列.md)（6-4）、[11-15 複習](./2026-11-15-位元-wc-組語.md)

> 6-1 下次 11-22、6-2 下次 11-21、6-3 下次 11-22，今天不考。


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

> 題目：第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

```
```

---

### 函式庫 10. 共用的 `.so`：格子裡的位址與實體頁（10-26 追問新增）

> 盒子 2｜過去的作答：[s1-07 quiz.md 第 10 題](../small-project/s1-07-libraries/quiz.md#10-共用的-so格子裡的位址與實體頁10-26-追問新增)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-13 複習](./2026-11-13-C資料-組語-wc-函式庫-hello-gcc-GNU-interp-ELF-字元-陣列.md)
>

兩支程式 `m`、`n` 都連 `libshape.so`（兩支都沒有自己的 `area`），同時在跑。`libshape.so` 的 `calc()` 透過 `area@plt` 呼叫 `area()`。(1) 兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？(2) 兩個行程執行的 `area` 程式碼是同一份實體記憶體嗎？`/proc/<pid>/smaps` 裡哪個欄位、出現什麼數值可以證明？(3) 跳到那格裡的位址時，虛擬位址由誰翻成實體位址？翻譯用的表又是誰準備的？(4) 同學分別用 gdb 跑 `m` 和 `n`，`p area` 兩邊都印 `0x7ffff7fb7119`，他說「看吧，兩個行程的 `area` 在同一個位址」。這個推論哪裡有問題？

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


#### 函式庫 10-1. 兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？

> 題目：兩個行程第一次呼叫 `calc` 之後，各自 `.got.plt` 裡 `area` 那格裝的數字一樣嗎？為什麼？那個數字是哪個程式、在什麼時候算出來填進去的？用哪兩樣東西算出來的？

```
```

---

### 函式庫 7. 兩份同名全域變數：接 `.so` 為什麼不算重複定義（10-25 追問新增）

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 7 題](../small-project/s1-07-libraries/quiz.md#7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)（10-29 第一次作答）、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)、[11-06 複習](./2026-11-06-函式庫-GNU-C資料-組語-字元-hello.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)、[11-09 複習](./2026-11-09-函式庫-多檔-組語.md)、[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md)（7-1、7-2）

> 7-1 下次 11-19、7-2 下次 11-19，今天不考。

`libconf.so` 和主程式 `app.c` 都定義了 `verbose`。(1) `gcc -Wall app.c -L. -lconf -Wl,-rpath,'$ORIGIN' -o app` 會不會出現 `multiple definition`？為什麼？改成 `gcc -Wall app.c conf.pic.o -o app2` 呢？差別在 `ld` 怎麼處理 `.so` 和 `.o`。(2) 能連結成功的那一個，`./app` 會印出 `get_verbose() = ` 多少？用執行時 `ld.so` 怎麼找符號解釋。(3) 把 `conf.c` 第一行改成 `static int verbose = 0;`，重做 `libconf.so`，不重新連結就執行 `./app`，印出多少？為什麼跟 (2) 不同？

```c
/* conf.c */
int verbose = 0;

int get_verbose(void)
{
    return verbose;
}
```
```c
/* app.c */
#include <stdio.h>

int verbose = 3;
int get_verbose(void);

int main(void)
{
    printf("get_verbose() = %d\n", get_verbose());
    return 0;
}
```
做函式庫：`gcc -Wall -fPIC -c conf.c -o conf.pic.o && gcc -shared conf.pic.o -o libconf.so`（檔案：[`conf.c`](../small-project/s1-07-libraries/examples/pic/conf.c)、[`app.c`](../small-project/s1-07-libraries/examples/pic/app.c)）

#### 函式庫 7-3. 能連結成功的那一個，`./app` 會印出 `get_verbose() = ` 多少？用執行時 `ld.so` 怎麼找符號解釋。

> 題目：能連結成功的那一個，`./app` 會印出 `get_verbose() = ` 多少？用執行時 `ld.so` 怎麼找符號解釋。【前提：7-1 的 `app`（`-lconf` 接 `libconf.so`）連結成功】

```
```
#### 函式庫 7-4. 把 `conf.c` 第一行改成 `static int verbose = 0;`，重做 `libconf.so`，不重新連結就執行 `./app`，印出多少？為什麼跟 7-3 不同？

```
```

---

### 多檔 1. 忘了宣告：`square(100000)` 印出 1410065408

> 盒子 3｜過去的作答：[s1-06 quiz.md 第 1 題](../small-project/s1-06-multi-file/quiz.md#1-忘了宣告square100000-印出-1410065408)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#多檔-1-忘了宣告square100000-印出-1410065408)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#多檔-1-忘了宣告square100000-印出-1410065408)、[11-09 複習](./2026-11-09-函式庫-多檔-組語.md)

> 1-1 下次 11-23、1-2 下次 11-23，今天不考。

`main.c` 沒有 `square` 的宣告，`gcc -c main.c` 只有一個警告，連結也成功，但 `square(100000)` 印出 1410065408 而不是 10000000000。為什麼編譯器會產生錯的程式？為什麼連結器沒有發現兩邊型別不一樣？`main.o` 裡的 `cltq` 在這個錯誤裡扮演什麼角色？

```c
/* mathx.c */
long square(long x)
{
    return x * x;
}
```
```c
/* main.c */
#include <stdio.h>

int main(void)
{
    long r = square(100000);
    printf("%ld\n", r);
    return 0;
}
```
```asm
# objdump -dr --no-show-raw-insn main.o（main 的一部分）
  c:	mov    $0x186a0,%edi         # 第 1 個參數 = 100000
 11:	mov    $0x0,%eax
 16:	call   1b <main+0x1b>        # 呼叫 square（位址連結時才填）
			17: R_X86_64_PLT32	square-0x4
 1b:	cltq                         # 把 %eax 符號擴展成 %rax（= movslq %eax,%rax）
 1d:	mov    %rax,-0x8(%rbp)       # 存進 r
```
編譯與執行：`gcc -c main.c && gcc -c mathx.c && gcc -o calc main.o mathx.o && ./calc`

#### 多檔 1-3. `main.o` 裡的 `cltq` 在這個錯誤裡扮演什麼角色？

```
```

---

### interp 2. `ld` 和 `ld.so`（`ld-linux-x86-64.so.2`）各在什麼時間點、做什麼事？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 2 題](../small-project/s1-01-hello-compile/quiz.md#2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md#interp-2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#interp-2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#interp-2-ld-和-ldsold-linux-x86-64so2各在什麼時間點做什麼事)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

---

### interp 3. 腳本的 `#!/bin/sh` 和 ELF 的 interpreter，哪裡相同、哪裡不同？用 `#!/bin/cat` 的實驗說明「核心把什麼交給直譯器」。

題目說的 `#!/bin/cat` 實驗（筆記[第四節](../html/c/ELF的interpreter是什麼-動態載入器與井字號驚嘆號.html#四跟腳本的--是同一個機制)開頭）：寫一支第一行是 `#!/bin/cat` 的腳本，給它執行權限，再用 `./` 直接執行它。

腳本 `catscript` 的完整內容（兩行）：

```text
#!/bin/cat
這一行會被 cat 印出來
```

建檔與執行的指令：

```sh
printf '#!/bin/cat\n這一行會被 cat 印出來\n' > catscript
chmod +x catscript
./catscript
```

（執行結果不附，因為會洩漏答案。）

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[10-06 複習](./2026-10-06-字元-interp-ELF-gcc-GNU.md#interp-3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#interp-3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#interp-3-腳本的-binsh-和-elf-的-interpreter哪裡相同哪裡不同用-bincat-的實驗說明核心把什麼交給直譯器)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

---

### C資料 3. `int n = -1; unsigned int len = 5;`，`n < len` 為什麼是假？只加 `-Wall` 編譯，gcc 會不會提醒你？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 3 題](../small-project/s1-02-data-repr/quiz.md#3-int-n---1-unsigned-int-len--5n--len-為什麼是假只加--wall-編譯gcc-會不會提醒你)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-3-int-n---1-unsigned-int-len--5n--len-為什麼是假只加--wall-編譯gcc-會不會提醒你)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

**題目用到的程式**：筆記[第七節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#七陷阱有號和無號混在一起比較) `signs.c` 的最後一段（`n < len` 那段），抽出來成為能單獨編譯的版本：

```c
#include <stdio.h>

int main(void)
{
    int n = -1;
    unsigned int len = 5;

    if (n < len)
        printf("n < len\n");
    else
        printf("n < len is FALSE (n=%d, len=%u)\n", n, len);
    return 0;
}
```

```sh
$ gcc -Wall -o signcmp signcmp.c
$ ./signcmp
```

> 題目：`int n = -1; unsigned int len = 5;`，`n < len` 為什麼是假？只加 `-Wall` 編譯，gcc 會不會提醒你？

```
```

---

### C資料 8. `signed char c = -1; unsigned int u = c;` 之後 `u` 是多少？擴展時新補的高位是 0 還是 1，由哪個型別決定？如果把 `c` 改宣告成 `unsigned char c = 0xff;`，`u` 又是多少？

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 8 題](../small-project/s1-02-data-repr/quiz.md#8-signed-char-c---1-unsigned-int-u--c-之後-u-是多少擴展時新補的高位是-0-還是-1由哪個型別決定如果把-c-改宣告成-unsigned-char-c--0xffu-又是多少)、[10-05 複習](./2026-10-05-gcc-陣列-GNU-C資料-字元.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-8-signed-char-c---1-unsigned-int-u--c-之後-u-是多少擴展時新補的高位是-0-還是-1由哪個型別決定如果把-c-改宣告成-unsigned-char-c--0xffu-又是多少)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

---

### C資料 11. `unsigned x`、`unsigned int x`、`signed x` 各是什麼型別？為什麼 `char` 和 `signed char` 在本機的範圍完全一樣，gcc 卻說它們是不同型別、宣告衝突？情境題：同事在錯誤訊息裡看到 `long unsigned int`，說「我明明寫的是 `unsigned long`，gcc 是不是把型別搞錯了？」你怎麼回答？

> 盒子 4｜過去的作答：2026-10-06 在對話裡作答、[10-10 複習](./2026-10-10-C資料-GNU-interp-hello-gcc.md#c資料-11-unsigned-xunsigned-int-xsigned-x-各是什麼型別為什麼-char-和-signed-char-在本機的範圍完全一樣gcc-卻說它們是不同型別宣告衝突情境題同事在錯誤訊息裡看到-long-unsigned-int說我明明寫的是-unsigned-longgcc-是不是把型別搞錯了你怎麼回答)、[10-19 複習](./2026-10-19-interp-GNU-C資料-ELF-objdump-組語.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#c資料-11-unsigned-xunsigned-int-xsigned-x-各是什麼型別為什麼-char-和-signed-char-在本機的範圍完全一樣gcc-卻說它們是不同型別宣告衝突情境題同事在錯誤訊息裡看到-long-unsigned-int說我明明寫的是-unsigned-longgcc-是不是把型別搞錯了你怎麼回答)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

---

### 字元 3. `sizeof('A')`、`sizeof("A")`、`sizeof("字")` 在本機各是多少？分別解釋為什麼。

> 盒子 4｜過去的作答：[s1-02 quiz.md 第 3 題](../small-project/s1-02-data-repr/quiz.md#3-sizeofasizeofasizeof字-在本機各是多少分別解釋為什麼)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-22 複習](./2026-10-22-組語-C資料-objdump-字元-陣列.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#字元-3-sizeofasizeofasizeof字-在本機各是多少分別解釋為什麼)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

```
```

---

### 陣列 3. `char s1[]` 與 `char *s2`

> 盒子 4｜過去的作答：[s1-03 quiz.md 第 3 題](../small-project/s1-03-arrays-pointers/quiz.md#3-1-char-s1--hi-和-char-s2--hi-的-hi-分別在記憶體的哪裡)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#陣列-3-char-s1-與-char-s2)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

**題目用到的程式**：`strings.c`（檔案：[`strings.c`](../small-project/s1-03-arrays-pointers/strings.c)，筆記[第四節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#四字串以-0-結尾的-char-陣列)）：

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char s1[] = "hi";       /* 陣列：在堆疊上有自己的 3 個 byte */
    char *s2 = "hi";        /* 指標：指向字串常數 */

    printf("sizeof s1 = %zu, strlen(s1) = %zu\n", sizeof s1, strlen(s1));
    printf("sizeof s2 = %zu, strlen(s2) = %zu\n", sizeof s2, strlen(s2));
    printf("s1 在 %p\n", (void *)s1);
    printf("s2 指向 %p\n", (void *)s2);

    s1[0] = 'H';
    printf("改完 s1 = %s\n", s1);

    s2[0] = 'H';            /* 第 17 行：寫進唯讀記憶體 */
    printf("改完 s2 = %s\n", s2);
    return 0;
}
```

```sh
$ gcc -Wall -g -O0 -o strings strings.c
$ ./strings
$ gdb ./strings          # 3-3 用
```

#### 陣列 3-1. `char s1[] = "hi";` 和 `char *s2 = "hi";` 的 `"hi"` 分別在記憶體的哪裡？

```
```
#### 陣列 3-2. 為什麼改 `s1[0]` 沒事，改 `s2[0]` 卻 segfault？

> 題目：為什麼改 `s1[0]` 沒事，改 `s2[0]` 卻 segfault？

```
```
#### 陣列 3-3. 你會怎麼在 gdb 裡確認 3-2 的答案？

> 題目：你會怎麼在 gdb 裡確認 3-2 的答案（改 `s1[0]` 沒事、改 `s2[0]` 卻 segfault 的原因）？

```
```

---

### 組語 1. `mov` 與 `lea`

> `movl (%rdi,%rsi,4), %eax` 和 `leaq (%rdi,%rsi,4), %rax` 括號裡寫的一模一樣。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 1 題](../small-project/s1-04-asm-basics/quiz.md#1-mov-與-lea)、[10-12 複習](./2026-10-12-objdump-hello-ELF-陣列-組語.md)、[10-21 複習](./2026-10-21-字元-objdump-陣列-組語-interp-ELF-GNU.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-1-mov-與-lea)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

（`%rdi` 是第 1 個參數、`%rsi` 是第 2 個參數。）

#### 組語 1-1. 兩個指令做的事差在哪？

```
```
#### 組語 1-2. 各對應 C 的什麼寫法？

> 題目：`movl (%rdi,%rsi,4), %eax` 和 `leaq (%rdi,%rsi,4), %rax` 各對應 C 的什麼寫法？

```
```
#### 組語 1-3. 為什麼 gcc 會拿 `lea` 來算 `x * 3` 這種跟位址無關的東西？

`long times3(long x) { return x * 3; }` 用 `gcc -S -O2` 編出來是：

```asm
times3:
	endbr64                       # 給 CPU 的控制流程保護標記，跟計算無關
	leaq	(%rdi,%rdi,2), %rax       # 這一行就是本題要解釋的
	ret                           # 回傳 %rax
```

> 題目：為什麼 gcc 會拿 `lea` 來算 `x * 3` 這種跟位址無關的東西？

```
```

---

### 組語 10. 暫存器 vs 記憶體運算元

> `mov %rdi,%rax` 和 `mov (%rdi),%rax` 只差一對括號。
>
> 盒子 4｜過去的作答：[s1-04 quiz.md 第 10 題](../small-project/s1-04-asm-basics/quiz.md#10-暫存器-vs-記憶體運算元2026-10-06-課後提問新增)、[10-13 複習](./2026-10-13-組語-字元.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語-10-暫存器-vs-記憶體運算元)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

用到的程式（檔案：[`paren.c`](../small-project/s1-04-asm-basics/paren.c)）：

```c
#include <stdio.h>

__attribute__((noinline)) long copy_val(long x)  { return x; }    /* 回傳 x 本身 */
__attribute__((noinline)) long deref(long *p)    { return *p; }   /* 回傳 p 指向的值 */

int main(void)
{
    long v = 1234;
    printf("%ld %ld\n", copy_val(v), deref(&v));
    return 0;
}
```

```sh
gcc -O2 -g paren.c -o paren
objdump -d --no-show-raw-insn paren
```

```asm
copy_val:
	endbr64
	mov	%rdi,%rax       # 沒有括號（第 1 個參數在 %rdi）
	ret                 # 回傳 %rax
deref:
	endbr64
	mov	(%rdi),%rax     # 有括號
	ret
```

#### 組語 10-1. 兩個指令各拿 `%rdi` 裡的數字做什麼？

```
```
#### 組語 10-2. 各對應 C 的什麼寫法？

> 題目：`mov %rdi,%rax` 和 `mov (%rdi),%rax` 各對應 C 的什麼寫法？

```
```
#### 組語 10-3. 如果 `%rdi` 裡是 1234，哪一個會 segfault，為什麼？

```
```

---

### 組語二 5. 情境題：停在函式的第一條指令

> 盒子 4｜過去的作答：[s1-05 quiz.md 第 5 題](../small-project/s1-05-asm-calls/quiz.md#5-情境題停在函式的第一條指令)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md#組語二-5-情境題停在函式的第一條指令)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md)

你用 `break *add3` 停在 `add3` 的第一條指令（還沒執行 `push %rbp`），gdb 顯示 `add3 (a=0, b=0, c=0)`，可是 `main` 明明傳的是 1、2、3。

完整原始碼（檔案：[`frame.c`](../small-project/s1-05-asm-calls/frame.c)）與編譯指令（同組語二 1）：

```c
#include <stdio.h>

long add3(long a, long b, long c)
{
    long s = a + b;
    return s + c;
}

int main(void)
{
    long r = add3(1, 2, 3);
    printf("%ld\n", r);
    return 0;
}
```

```sh
gcc -O0 -g -fno-asynchronous-unwind-tables frame.c -o frame
objdump -d --no-show-raw-insn frame
```

`break *add3` 的 gdb 指令：`gdb -batch -ex 'break *add3' -ex run ./frame`

```asm
add3:
  endbr64                 ← 停在這裡
  push   %rbp
  mov    %rsp,%rbp
  mov    %rdi,-0x18(%rbp)
  mov    %rsi,-0x20(%rbp)
  mov    %rdx,-0x28(%rbp)
  ...
```

#### 組語二 5-1. 為什麼 gdb 印錯？這時候要看真正的參數，該看哪裡？

```
```
#### 組語二 5-2. 同一個時間點，你想知道「是誰呼叫了 `add3`」，可是不能用 `bt`。根據本課，你會看哪個暫存器指的位址？看到的值代表什麼？

```
```
