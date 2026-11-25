# 2026-11-26 複習：函式庫、wc、組語、C資料、陣列、objdump

> 依[複習排程](../learning/複習排程.md)出 2026-11-26 以前到期的全部題目（每天出完所有到期題），共 **22 列、22 個作答框**；沒有過期的題目。
>
> - **盒子 1**：函式庫 6-5（11-25 變形題錯、自我練習過關，照同一個變形題再考一次）。
> - **盒子 2**：wc 4-2、組語 16-1（照 11-23 考過的同一題）。
> - **盒子 4 考變形題**：函式庫 2-1～2-3、4-1～4-3、8-1～8-3、10-4、13-1～13-4，C資料 9，陣列 2-1～2-3，objdump 3。標題開頭寫「（變形題，原題）」，點「原題」跳到上次考原題的 [11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md)。題目的程式都是新的，答案都在本機實際跑過。
>
> **每個小題標了能不能用終端機**：【預測題】看程式推結果，不准編譯執行；【回想題】闔上筆記寫。今天沒有實測題。
> **排序**：依筆記分節，節的順序照最小的盒子（盒子 1 的在前）。同一大題沒到期的小題不放作答框，大題下註明下次日期。用到的程式碼都附在題目裡。

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | 函式庫 6-5 | 1 | 2026-11-26 |
| 2 | wc 4-2，組語 16-1 | 2 | 2026-11-26 |
| 3 | 函式庫 2-1～2-3、4-1～4-3、8-1～8-3、10-4、13-1～13-4，C資料 9，陣列 2-1～2-3，objdump 3——變形題 | 4 | 2026-11-26 |

---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 6. 變形題：`int` 變數的 GOT 那一格

> 盒子 1｜過去的作答：[11-25 複習](./2026-11-25-struct-位元-多檔-組語-wc-組語二-函式庫-ELF.md#函式庫-6-變形題int-變數的-got-那一格)（同一個變形題）、[11-11 複習](./2026-11-11-函式庫-ELF.md#函式庫-6-gotdrip-的距離got-那一格與變數本身10-25-追問新增)（原題用 `libtally.so` 的 `long total`）

> 6-1～6-4 下次 12-25，今天不考。

一個函式庫，變數是 `int`（檔案：[`meter.c`](../small-project/s1-07-libraries/examples/meter/meter.c)）。

```c
/* meter.c */
int calls = 0;
int level = 0;

void bump(int v)
{
	calls = calls + 1;
	level = level + v;
}
```

編譯與觀察：`gcc -Wall -fPIC -c meter.c -o meter.pic.o && gcc -shared meter.pic.o -o libmeter.so`，再 `objdump -d --no-show-raw-insn libmeter.so`。`level = level + v;` 那一段是（`objdump` 原本在 `1119`、`1127` 右邊印的 `# …` 註解拿掉了，中文註解是加上去的）：

```asm
    1119:	mov    0x2ea8(%rip),%rax      ← 從 %rip 加 0x2ea8 的地方讀 8 byte 放進 %rax
    1120:	mov    (%rax),%edx            ← 照 %rax 裡的位址讀，放進 %edx
    1122:	mov    -0x4(%rbp),%eax        ← 從堆疊取出參數 v 放進 %eax
    1125:	add    %eax,%edx              ← %edx = %edx + v
    1127:	mov    0x2e9a(%rip),%rax      ← 同第一行，D 不同
    112e:	mov    %edx,(%rax)            ← 把 %edx 寫到 %rax 裡的位址
```

`readelf -s libmeter.so` 裡 `level` 那一行（`Value` 是符號的位址，`Ndx 20` 是 `.bss`）：

```text
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     7: 0000000000004010     4 OBJECT  GLOBAL DEFAULT   20 level
```

#### 函式庫 6-5. 【預測題】（變形題，[原題](./2026-11-11-函式庫-ELF.md#函式庫-6-5-為什麼用-objdump--s--j-got-libtallyso-看0x3fd0-那格在檔案裡是-0)）【前提：`1119` 那一行去讀的是 GOT 的 `0x3fc8` 那一格】`objdump -s -j .got libmeter.so` 看 `0x3fc8` 那一格，檔案裡存的是多少？把 `int level = 0;` 改成 `int level = 7;` 重新做 `.so`，那一格又是多少？決定這一格在檔案裡是這個值的是哪一件事？寫一句。

```
```

### 函式庫 2. 變形題：兩個靜態函式庫誰寫前面

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-2-順序-ltxt-寫在-mainc-前面)（原題用一個 `libtxt.a`、`-ltxt` 寫在 `main.c` 前面）

這次有**兩個**函式庫：`libsq.a` 只有 `sq.o`，`libarea.a` 只有 `area.o`，而 `area()` 會呼叫 `sq()`。`main.c` 只呼叫 `area`。（檔案：[`examples/order2/`](../small-project/s1-07-libraries/examples/order2/)）

```c
/* sq.c */
long sq(long x)
{
	return x * x;
}
```

```c
/* area.c */
long sq(long x);

long area(long side)
{
	return sq(side);
}
```

```c
/* main.c */
#include <stdio.h>

long area(long side);

int main(void)
{
	printf("%ld\n", area(7));
	return 0;
}
```

建兩個 `.a`：`gcc -Wall -c sq.c area.c && ar rcs libsq.a sq.o && ar rcs libarea.a area.o`

#### 函式庫 2-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-2-1-gcc--wall--l--ltxt-mainc--o-app-會失敗錯誤訊息是-undefined-reference-to-trim用-ld-處理輸入檔的方式解釋為什麼)）`gcc -Wall main.c -L. -lsq -larea -o app`（`-l` 都寫在 `main.c` 後面）連結成功嗎？失敗的話，錯誤訊息裡 `undefined reference to` 的是哪一個符號？

```
```

#### 函式庫 2-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-2-2-這個錯誤跟-cannot-find--ltxt-差在哪各是什麼東西找不到cannot-find--ltxt-可以這樣產生同樣的檔案指令改成漏掉--l-的-gcc--wall-mainc--ltxt--o-app)）下面兩個指令各會怎樣？每個寫「成功」、`cannot find -l…`（寫出是哪個 `-l`）或 `undefined reference to '…'`（寫出是哪個符號）：(a) `gcc -Wall main.c -larea -lsq -o app`；(b) `gcc -Wall main.c -L. -larea -o app`。

```
```

#### 函式庫 2-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-2-3-在-ubuntu-上把-libtxta-換成-libtxtso命令一樣寫成--l--ltxt-mainc也會失敗原因是什麼)）把兩個函式庫改做成 `.so`（`gcc -Wall -fPIC -shared sq.c -o libsq.so && gcc -Wall -fPIC -shared area.c -o libarea.so`，`.a` 刪掉）。在 Ubuntu 上 `gcc -Wall -L. -lsq -larea main.c -o app` 失敗。**不移動任何一個 `-l` 和 `main.c` 的位置**，只加一個選項讓它連結成功：寫出改好的整行指令。

```
```

### 函式庫 4. 變形題：執行檔放在 `bin/`、函式庫放在 `lib/`

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-4-情境連結成功執行找不到-libfooso)（原題的 `app` 跟 `lib/` 在同一層）

這次的專案 `/home/me/tool/` 長這樣：執行檔放 `bin/`，函式庫放 `lib/`，另外 `debug/` 裡有一份你同事改過的 `libfoo.so`。（檔案：[`examples/bindir/`](../small-project/s1-07-libraries/examples/bindir/)）

```text
/home/me/tool/
├── main.c
├── foo_v1.c
├── foo_v2.c
├── bin/            （執行檔放這裡）
├── lib/libfoo.so   （foo_v1.c 做的，印 v1）
└── debug/libfoo.so （foo_v2.c 做的，印 v2）
```

```c
/* foo_v1.c */
const char *foo_version(void)
{
	return "v1";
}
```

```c
/* foo_v2.c */
const char *foo_version(void)
{
	return "v2";
}
```

```c
/* main.c */
#include <stdio.h>

const char *foo_version(void);

int main(void)
{
	printf("%s\n", foo_version());
	return 0;
}
```

做兩個 `.so`（在 `/home/me/tool/` 下）：`gcc -Wall -fPIC -shared foo_v1.c -o lib/libfoo.so && gcc -Wall -fPIC -shared foo_v2.c -o debug/libfoo.so`

#### 函式庫 4-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-4-1-這個訊息是誰印的為什麼連結時找得到執行時找不到)）用 `gcc -Wall main.c -Llib -lfoo -o bin/app` 連結（成功）。(1) `readelf -d bin/app | grep -E 'NEEDED|RUNPATH|RPATH'` 會印出哪幾行（寫出每行最後方括號裡的內容）？(2) `cd lib && ../bin/app`（站在 `libfoo.so` 所在的目錄執行）印 `v1` 還是出錯？出錯的話，訊息是哪一個程式印的？

```
```

#### 函式庫 4-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-4-2-你想讓-app-和-lib-一起打包給同事同事解壓到任何地方都能直接執行連結指令要怎麼改為什麼要用單引號)）有人照「和 `lib/` 同一層」的習慣寫成 `gcc -Wall main.c -Llib -lfoo -Wl,-rpath,'$ORIGIN/lib' -o bin/app`，`./bin/app` 還是找不到 `libfoo.so`。(1) 只改這行指令裡的一個地方，讓整個 `tool/` 搬到哪裡都能跑：寫出改好的 `-Wl,-rpath,…` 那一段。(2) 改好之後，如果把單引號換成雙引號，`readelf -d bin/app | grep RUNPATH` 方括號裡會是什麼？

```
```

#### 函式庫 4-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-4-3-同事想臨時用-ld_library_path-換成他自己編的-libfooso-來除錯在你的做法runpath下換得掉嗎如果是-rpath-呢為什麼)）做兩個執行檔：`app_new` 用 4-2 改好的指令（`RUNPATH`）；`app_old` 同一行再加 `-Wl,--disable-new-dtags`（寫成舊式的 `RPATH`）。預測三種情況各印 `v1` 還是 `v2`：(a) `LD_LIBRARY_PATH=/home/me/tool/debug ./bin/app_old`；(b) 先把 `lib/libfoo.so` 改名移開，再跑 (a) 同一行；(c) （`lib/libfoo.so` 放回來）`LD_LIBRARY_PATH=/home/me/tool/debug ./bin/app_new`。

```
```

### 函式庫 8. 變形題：`tick@plt` 與 `.got.plt` 那一格

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)（原題用 `liblogger.so` 的 `log_msg`）

`libcounter.so` 的 `run2()` 呼叫 `tick()` 兩次，`tick()` 讀寫全域變數 `calls`；主程式 `drive.c` 只呼叫 `run2()`。（檔案：[`counter.c`](../small-project/s1-07-libraries/examples/counter/counter.c)、[`drive.c`](../small-project/s1-07-libraries/examples/counter/drive.c)）

```c
/* counter.c */
#include <stdio.h>

int calls = 0;

void tick(const char *who)
{
	calls = calls + 1;
	printf("%s %d\n", who, calls);
}

void run2(void)
{
	tick("first");
	tick("second");
}
```

```c
/* drive.c */
void run2(void);

int main(void)
{
	run2();
	return 0;
}
```

編譯：`gcc -Wall -fPIC -c counter.c -o counter.pic.o && gcc -shared counter.pic.o -o libcounter.so && gcc -Wall drive.c -L. -lcounter -Wl,-rpath,'$ORIGIN' -o drive`

`objdump -d --no-show-raw-insn libcounter.so` 的三段（`objdump` 原本在 `jmp`、`mov` 右邊印的 `# …` 註解拿掉了，中文註解是加上去的）：

```asm
0000000000001060 <tick@plt>:
    1060:	endbr64                            ← 間接跳躍的保護標記，可以忽略
    1064:	jmp    *0x2f96(%rip)               ← 跳到「%rip 加 0x2f96 那格裡存的位址」
    106a:	nopw   0x0(%rax,%rax,1)            ← 不做事的填充指令

0000000000001139 <tick>:
    1139:	endbr64
    ...
    1149:	mov    0x2e80(%rip),%rax           ← 從 %rip 加 0x2e80 的地方讀 8 byte 放進 %rax
    1150:	mov    (%rax),%eax                 ← 照 %rax 裡的位址讀 4 byte（calls 的值）
    1152:	lea    0x1(%rax),%edx              ← %edx = calls + 1
    ...

0000000000001185 <run2>:
    ...
    1197:	call   1060 <tick@plt>             ← 第一次呼叫 tick（參數 "first"）
    ...
    11a6:	call   1060 <tick@plt>             ← 第二次呼叫 tick（參數 "second"）
```

`readelf -SW libcounter.so` 的幾個區段、`readelf -r libcounter.so` 的兩個重定位項目：

```text
  [11] .plt              PROGBITS        0000000000001020 001020 000030 10  AX  0   0 16
  [13] .plt.sec          PROGBITS        0000000000001060 001060 000020 10  AX  0   0 16
  [22] .got              PROGBITS        0000000000003fc0 002fc0 000028 08  WA  0   0  8
  [23] .got.plt          PROGBITS        0000000000003fe8 002fe8 000028 08  WA  0   0  8
000000003fd0  000600000006 R_X86_64_GLOB_DAT 000000000000401c calls + 0
000000004000  000700000007 R_X86_64_JUMP_SLO 0000000000001139 tick + 0
```

`objdump -s -j .got.plt libcounter.so`（檔案裡的內容，每行開頭是位址，後面每 4 byte 一組）：

```text
 3fe8 003e0000 00000000 00000000 00000000  .>..............
 3ff8 00000000 00000000 30100000 00000000  ........0.......
 4008 40100000 00000000                    @.......
```

#### 函式庫 8-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-1-反組譯裡的-log_msgplt-是一張存位址的表嗎如果不是它是什麼log_msg-的位址存在哪個區段的哪一格用-jmp-那行的數字算出來)）(1) `tick@plt` 是存位址的表，還是程式碼？從 `readelf -SW` 的哪一欄看得出來？(2) `1064` 那行的 `jmp` 實際去讀哪個位址（寫算式）？那個位址在哪個區段？

```
```

#### 函式庫 8-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-2-第一次和第二次-call-1070-log_msgplt從-call-到進入-log_msg-各經過哪些地方ldso-在哪一次介入做了什麼)）用 gdb 跑 `./drive`（gdb 關掉 ASLR），`libcounter.so` 的載入基底是 `0x7ffff7fb6000`。用 `x/gx` 看 8-1 算出的那一格在記憶體裡的值，預測三個時間點各是多少（寫十六進位）：(a) 剛進 `run2`、還沒呼叫 `tick`；(b) 第一次 `call 1060 <tick@plt>` 回來之後；(c) 第二次回來之後。`ld.so` 在這兩次呼叫的哪一次介入？

```
```

#### 函式庫 8-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-8-3-全域變數為什麼不能用這種第一次用到才查的方式一定要載入時就把-got-那格填好)）假設 `ld.so` 把 `calls` 那一格（`0x3fd0`，在檔案裡是 0）也留到「第一次用到才填」，載入時不填。執行到 `1150` 那行 `mov (%rax),%eax` 時，`%rax` 是多少、這一行的結果是什麼？決定「函式可以延後填、變數不行」的是哪一件事？寫一句。

```
```

### 函式庫 10. 變形題：兩個行程印出不同的 `area` 位址

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-10-4-同學分別用-gdb-跑-m-和-np-area-兩邊都印-0x7ffff7fb7119他說看吧兩個行程的-area-在同一個位址這個推論哪裡有問題)（原題是 gdb 裡兩邊印出**相同**的位址）

> 10-1 下次 12-07，今天不考。

`libshape.so` 跟筆記一樣（`shape.c`），主程式改成印出 `area` 的位址（檔案：[`where.c`](../small-project/s1-07-libraries/examples/where/where.c)、[`shape.c`](../small-project/s1-07-libraries/examples/share/shape.c)）。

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
/* where.c */
#include <stdio.h>
#include <unistd.h>

long area(long w, long h);

int main(void)
{
	printf("pid %d: area = %p, area(3, 4) = %ld\n", getpid(), (void *)area, area(3, 4));
	fflush(stdout);
	sleep(1);
	return 0;
}
```

編譯與執行（不用 gdb，同時跑兩個）：`gcc -Wall -fPIC -c shape.c -o shape.pic.o && gcc -shared shape.pic.o -o libshape.so && gcc -Wall where.c -L. -lshape -Wl,-rpath,'$ORIGIN' -o where && (./where & ./where & wait)`，印出：

```text
pid 7970: area = 0x7e47d3969119, area(3, 4) = 12
pid 7971: area = 0x7ac131e87119, area(3, 4) = 12
```

#### 函式庫 10-4. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-10-4-同學分別用-gdb-跑-m-和-np-area-兩邊都印-0x7ffff7fb7119他說看吧兩個行程的-area-在同一個位址這個推論哪裡有問題)）同學看到這兩行說：「`area` 的位址不一樣，所以兩個行程各自把 `area` 的程式碼載進了一份實體記憶體，用了兩倍。」對或錯？錯的話寫一句：為什麼從這兩個位址推不出這個結論。

```
```

### 函式庫 13. 變形題：兩個 `.so`，讀到時清單裡有誰

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13---as-needed讀到-so-那一刻的清單)（原題用一個 `libtxt.so`）

檔案同上面〈函式庫 2〉的 `sq.c`、`area.c`、`main.c`（`area()` 呼叫 `sq()`，`main.c` 只呼叫 `area`），另外加一個什麼都不呼叫的 `none.c`（檔案：[`examples/order2/`](../small-project/s1-07-libraries/examples/order2/)）：

```c
/* none.c */
int main(void)
{
	return 0;
}
```

做成兩個 `.so`（`libarea.so` 做的時候**沒有**連 `libsq.so`，所以 `sq` 在 `libarea.so` 裡是未定義符號）：`gcc -Wall -fPIC -shared sq.c -o libsq.so && gcc -Wall -fPIC -shared area.c -o libarea.so`。Ubuntu 的 gcc 預設傳 `--as-needed`。

#### 函式庫 13-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13-1-用-gcc--wall--l--ltxt-mainc--o-app_bad-ltxt-寫在-mainc-前面連結時gcc--v-顯示-gcc-交給-ld-的順序是-scrt1o-crtio-crtbeginso---ltxt-mainc-的-o---lc-讀到--ltxt-那一刻還沒找到定義的符號清單是空的嗎裡面有-trim-嗎為什麼)）連結 `gcc -Wall main.c -L. -lsq -larea -o app2`（`main.c` 在最前面）。`ld` 讀到 `libsq.so` 那一刻，「還沒找到定義的符號」清單裡有沒有 `area`？有沒有 `sq`？

```
```

#### 函式庫 13-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13-2-預設下-gcc--wall--l--ltxt-mainc--o-app_bad-失敗把--wl--no-as-needed-放在--ltxt-前面gcc--wall--l--wl--no-as-needed--ltxt-mainc--o-app_no就成功讀到-libtxtso-時兩種模式各做了什麼maino-要的-trim-最後是怎麼被解決的是-libtxtso-把-trim-加進了清單嗎)）（承上）`gcc -Wall main.c -L. -lsq -larea -o app2` 連結成功嗎？失敗的話，`undefined reference to` 的是哪個符號、錯誤訊息開頭寫的是哪一個檔案要它？

```
```

#### 函式庫 13-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13-3-nonec-用-gcc--wall-nonec--l--wl--no-as-needed--ltxt--o-none_no-和-gcc--wall-nonec--l--ltxt--o-none_as-各連結一次readelf--d-的-needed-會差在哪ubuntu-為什麼預設開---as-needed)）`gcc -Wall none.c -L. -larea -Wl,--no-as-needed -lsq -o none_mix`（`--no-as-needed` 只放在 `-lsq` 前面）連結成功。`readelf -d none_mix | grep NEEDED` 會列出哪幾個函式庫？

```
```

#### 函式庫 13-4. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#函式庫-13-4-把-libtxtso-換成同樣三個-o-做成的-libtxta並刪掉-libtxtsogcc--wall--l--wl--no-as-needed--ltxt-mainc--o-app_a-會成功嗎為什麼)）改回〈函式庫 2〉的 `libsq.a`、`libarea.a`（`.so` 刪掉）。`gcc -Wall -L. -Wl,--no-as-needed -lsq -larea main.c -o app_a` 會成功嗎？失敗的話，`undefined reference to` 的是哪個符號？

```
```

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 4. 情境：`stdout`／`stderr` 與結束狀態

> 盒子 2｜過去的作答：[11-23 複習](./2026-11-23-wc-組語-函式庫-多檔-gcc-GNU-C資料.md#wc-4-情境stdoutstderr-與結束狀態)、[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md)（4-2）

> 4-1 下次 12-05，今天不考。

用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在）。GNU `wc one.txt nofile.txt nonl.txt` 遇到 `nofile.txt` 不會馬上停：兩個好檔案的結果、一行錯誤、`total` 都會印。

#### wc 4-2. 【預測題】（2026-11-22 依新題型改寫）預測：執行 `wc one.txt nofile.txt nonl.txt > report.txt && echo 寄出`，終端機上會看到哪幾行？`report.txt` 有幾行？決定「寄出」印不印的是哪一個機制？寫一句。

```
```

---

## 組語：[x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍](../html/c/x86-64組合語言入門-暫存器、mov與lea、cmp與條件跳躍.html)

### 組語 16. 變形題：`and` 與 `test`

> 盒子 2｜過去的作答：[11-23 複習](./2026-11-23-wc-組語-函式庫-多檔-gcc-GNU-C資料.md#組語-16-變形題and-與-test)、[11-22 複習](./2026-11-22-位元-多檔-組語-wc-組語二-GNU-hello-interp.md)（16-1 變形題）、[11-08 複習](./2026-11-08-組語.md)（原題）

> 16-2 下次 12-22，今天不考。

#### 組語 16-1. 【預測題】（變形題，[原題](./2026-11-08-組語.md#組語-16-1-andl-1-edi-和-testl-1-edi-做完後旗標有什麼不同edi-有什麼不同)）`%edi` 原本是 5。預測：分別執行 `andl $2, %edi` 和 `testl $2, %edi`（各自從 5 開始），做完後 `%edi` 各是多少？ZF 各是 0 還是 1？

```
```

---

## C資料：[C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html)

### C資料 9. 變形題：無號相減與溢位檢查

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#c資料-9-情境題有人寫了-if-len---used--0-判斷緩衝區還有沒有剩餘空間lenused-都是-size_t用--wall--wextra-編譯沒有任何警告這個判斷在什麼情況下會出錯為什麼為什麼-gcc-對-len---used--0-會警告對--0-卻不會另外有人用-int-sum--x--y-if-sum--x-檢查x-加上一個正數-y-會不會溢位為什麼這個檢查在--o2-下可能完全失效)（原題是三問的「為什麼」，今天改成兩支程式的預測）

程式一（檔案：[`room.c`](../small-project/s1-02-data-repr/examples/room/room.c)），`gcc -Wall -Wextra room.c -o room && ./room`：

```c
/* room.c */
#include <stdio.h>
#include <stddef.h>

int main(void)
{
	size_t len = 8, used = 10;

	if (len - used > 0)
		puts("還有空間");
	else
		puts("滿了");
	printf("%zu\n", len - used);
	return 0;
}
```

程式二（檔案：[`add.c`](../small-project/s1-02-data-repr/examples/wraps/add.c)），`wraps` 想回答「`x + y` 有沒有繞回去」；`noinline` 讓它不被併進 `main`，`volatile` 讓 gcc 編譯時不知道 `big` 的值。分別用 `gcc -Wall -Wextra -O0 add.c -o add0 && ./add0` 和 `gcc -Wall -Wextra -O2 add.c -o add2 && ./add2` 執行：

```c
/* add.c */
#include <stdio.h>
#include <limits.h>

__attribute__((noinline)) int wraps(int x, int y)
{
	int sum = x + y;

	return sum < x;
}

int main(void)
{
	volatile int big = INT_MAX;

	printf("%d %d\n", wraps(big, 1), wraps(5, -3));
	return 0;
}
```

#### C資料 9. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#c資料-9-情境題有人寫了-if-len---used--0-判斷緩衝區還有沒有剩餘空間lenused-都是-size_t用--wall--wextra-編譯沒有任何警告這個判斷在什麼情況下會出錯為什麼為什麼-gcc-對-len---used--0-會警告對--0-卻不會另外有人用-int-sum--x--y-if-sum--x-檢查x-加上一個正數-y-會不會溢位為什麼這個檢查在--o2-下可能完全失效)）(1) `./room` 印出的兩行是什麼（第二行寫出確切的數字，`size_t` 在本機是 8 byte）？(2) `./add0` 和 `./add2` 各印出哪兩個數字？

```
```

---

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 2. 變形題：`double` 陣列傳進 `average`

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-陣列傳進函式之後)（原題用筆記的 `decay.c`，`int a[10]`）

有人寫了一個算平均的函式，參數還特地寫成 `double t[6]`（檔案：[`temps.c`](../small-project/s1-03-arrays-pointers/examples/temps/temps.c)），編譯：`gcc -Wall -Wextra -O0 temps.c -o temps && ./temps`（gcc 會給一個警告，但照樣編出執行檔）。

```c
/* temps.c */
#include <stdio.h>

double average(double t[6])
{
	size_t n = sizeof t / sizeof t[0];
	double sum = 0;

	for (size_t i = 0; i < n; i++)
		sum += t[i];
	return sum / n;
}

int main(void)
{
	double t[6] = {10, 20, 30, 40, 50, 60};

	printf("%zu %zu\n", sizeof t, sizeof t[0]);
	printf("%.1f\n", average(t));
	printf("%p %p %p\n", (void *)t, (void *)(t + 1), (void *)(&t + 1));
	return 0;
}
```

#### 陣列 2-1. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-1-int-a10-在-main-裡-sizeof-a-是-40傳進-void-fint-a-之後-sizeof-a-變成-8為什麼)）`./temps` 的第一行、第二行各印什麼？

```
```

#### 陣列 2-2. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-2-這件事對怎麼設計接收陣列的函式有什麼影響)）`average` 算錯了。指出錯在哪一行，並寫出改法：`average` 的函式頭一行、`main` 裡呼叫它的那一行。

```
```

#### 陣列 2-3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#陣列-2-3-a-和-a-印出來的位址一樣它們差在哪裡)）第三行的第一個 `%p` 印出 `0x7ffe53208a20`，第二個、第三個各是多少？

```
```

---

## objdump：[objdump能不能代替ldd找依賴庫-需求單與實際載入](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html)

### objdump 3. 變形題：只把執行檔複製走

> 盒子 4｜過去的作答：[11-12 複習](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)（原題是沒寫 `rpath`）

在 `/home/me/proj/` 下做 `lib/libfoo.so` 和用它的 `app`，這次有寫 `rpath`（檔案：[`examples/origin/`](../small-project/s1-01-hello-compile/examples/origin/)）：

```c
/* foo_v1.c */
const char *foo_version(void)
{
	return "v1";
}
```

```c
/* main.c */
#include <stdio.h>

const char *foo_version(void);

int main(void)
{
	printf("%s\n", foo_version());
	return 0;
}
```

```sh
cd /home/me/proj
gcc -Wall -fPIC -shared foo_v1.c -o lib/libfoo.so
gcc -Wall main.c -Llib -lfoo -Wl,-rpath,'$ORIGIN/lib' -o app
./app                       # 印 v1
mkdir -p /home/me/elsewhere
cp app /home/me/elsewhere/  # 只複製 app，沒有複製 lib/
cd /home/me/elsewhere
```

#### objdump 3. 【預測題】（變形題，[原題](./2026-11-12-C資料-wc-函式庫-陣列-objdump.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)）在 `/home/me/elsewhere` 裡：(1) `./app` 印 `v1` 還是出錯？(2) `objdump -p app | grep -E 'NEEDED|RUNPATH'` 印出哪幾行（寫每行的值）？(3) `ldd ./app | grep foo` 印出什麼？

```
```
