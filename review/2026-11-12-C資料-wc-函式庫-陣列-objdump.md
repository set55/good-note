# 2026-11-12 複習：C資料、wc、函式庫、陣列、objdump

> 依[複習排程](../learning/複習排程.md)出 2026-11-12 到期的全部題目（每天出完所有到期題），共 **14 題、30 個作答框**，沒有過期的。2026-11-11 應使用者要求提前建立。
> wc 的 7 個小題是 11-11 不是「對」的（盒子 1）；函式庫 7-1、7-2 在盒子 2（11-09 作答）；函式庫 2、4、8、10、13，C資料 9，陣列 2，objdump 3 在盒子 3（11-05 作答）；objdump 2 在盒子 4（10-29 作答）。
> 函式庫 2、4、8、10、13，陣列 2 還是 11-09 以前的整題列，這次到期的小題全考，批改後拆成小題各一列、各自升降（2026-11-09 起每個小題各自排程）。C資料 9、objdump 2、3 是沒拆小題的舊題，照舊一個作答框。
> **排序**：目前在讀第 9 課（位元運算與型別轉換），C資料 9（`size_t` 相減、有號溢位）跟它直接相關，排在最前面；其餘依盒子小的筆記排前面。
> **題目更新**：函式庫 10-1 照 11-05 改寫後的題目（明問「哪個程式、在什麼時候算出來填進去的」）。
> 題目照原題複製，用到的程式碼都附在題目裡，「過去的作答」連到之前每一次作答（含批改與參考答案）。
>
> **怎麼寫**：闔上筆記，每題寫 1～2 句關鍵句就好。可以分幾次寫，寫完一部分就可以先說「幫我批改」。複習不重答，批改會直接附參考答案。
> 已拆小題的題目，每個小題一個作答框，每個小題各自排程。

## 批改結果（2026-11-12）

> 30 個小題全部批改：對 28（wc 7-3、函式庫 8-1、13-1 對話補答；wc 3-2、6-1、函式庫 2-1、2-3、10-4、objdump 3 改判）、大致對 1（wc 6-4）、錯 1（函式庫 10-1）；不對的 2 題已自我練習過關。
> 函式庫 2、4、8、10、13，陣列 2 是 11-09 以前的整題列，批改後拆成小題各一列，每個小題從盒子 3 出發各自升降。
> 這次要注意的地方：**函式庫 10-1 結論寫反**（把共用的實體頁當成同一個虛擬位址）。函式庫 2-1、2-3 兩題答案寫反了框，改判為對。

| 題目 | 結果 | 盒子 | 下次 | 錯在哪／缺什麼 | 過關 |
|---|---|---|---|---|---|
| C資料 9 | 對 | 3 → 4 | 2026-11-26 | 抓到：`len < used` 無號相減變成正數；`< 0` 永遠假才警告、`> 0` 不固定；UB → 化簡成 `y < 0`，`y` 為正抓不到。小修：講「回繞成很大的正數」 | — |
| wc 3-1 | 對 | 1 → 2 | 2026-11-15 | 抓到：`fopen` 之後、`getc` 讀目錄時出錯並做記號（11-10、11-11 錯在 `ferror` 的這次改對）。小修：補「kernel 允許唯讀開目錄」、底下是 `read` 回 `EISDIR` | — |
| wc 3-2 | 對（改判） | 1 → 2 | 2026-11-15 | 改判：「內容為 0 不合理」＋「應該要返回 1」已涵蓋輸出是假結果、結束狀態錯誤（11-11 沒講結束狀態，這次有）。小修：講完後果——呼叫者以為成功 | — |
| wc 4-2 | 對 | 1 → 2 | 2026-11-15 | 抓到：不讓壞檔案影響好檔案；回傳 1 讓呼叫者知道（11-11 的「回傳 `errno`」改對） | — |
| wc 6-1 | 對（改判） | 1 → 2 | 2026-11-15 | 抓到：第 4 行 `ld.so.preload` 不存在、第 36 行 0 ＝ 檔尾、0 不是代表失敗的值。改判：題目沒要求寫出失敗值 −1，核心關鍵 3 改寫（11-11 缺的「0 是規定的檔尾」這次有了） | — |
| wc 6-3 | 對 | 1 → 2 | 2026-11-15 | 抓到：`AT_FDCWD` ＝ 目前工作目錄（11-11 改對）；fd 3、0～2 被佔、給最小號碼 | — |
| wc 6-4 | 大致對 | 1 → 1 | 2026-11-13 | 第 41 行是 `strace` 印的對（11-11 改對）；第 40 行方向寫反：回傳值是 kernel 給行程的，`exit_group` 不返回、沒人收，不是「行程不回傳給 kernel」 | ✅ 過關（11-12） |
| wc 7-3 | 對（對話補答） | 1 → 2 | 2026-11-15 | 抓到：kernel −1 → glibc 存 `errno`、回 `NULL` → 查表 → 寫 fd 2；作答漏寫 `perror`，對話補答判對（11-11 錯的全改對）。小修：是 `strerror` | — |
| 函式庫 7-1 | 對 | 2 → 3 | 2026-11-19 | 抓到：`ld` 不把 `.so` 複製進執行檔（11-03、11-06、11-09 漏的理由這次有了） | — |
| 函式庫 7-2 | 對 | 2 → 3 | 2026-11-19 | 抓到：`.o` 整個放進輸出檔、兩份定義 | — |
| 函式庫 2-1 | 對（改判） | 3 → 4 | 2026-11-26 | 改判：2-1、2-3 答案寫反，2-3 框裡的內容（照順序、清單沒有 `trim`、不回頭）就是這題的答案。小修：`.a` 是「不拉成員」不是「丟棄」 | — |
| 函式庫 2-2 | 對 | 3 → 4 | 2026-11-26 | 抓到：`cannot find` 找不到檔案、`undefined reference` 是符號沒解決 | — |
| 函式庫 2-3 | 對（改判） | 3 → 4 | 2026-11-26 | 改判：同 2-1，2-1 框裡的內容（Ubuntu 預設 `--as-needed`、讀到時沒人需要就丟掉）就是這題的答案 | — |
| 函式庫 4-1 | 對 | 3 → 4 | 2026-11-26 | 抓到：`ld.so` 印的、連結時命令列有路徑、執行時 `lib/` 不在 `ld.so` 找的地方。小修：`-Llib` 不寫進執行檔；不只預設目錄（第五次同一個小修） | — |
| 函式庫 4-2 | 對 | 3 → 4 | 2026-11-26 | 抓到：`'$ORIGIN/lib'`；不用單引號 `$ORIGIN` 變空字串 → `/lib` | — |
| 函式庫 4-3 | 對 | 3 → 4 | 2026-11-26 | 抓到：`RUNPATH` 換得掉、`RPATH` 換不掉。小修：寫出 `RPATH` → `LD_LIBRARY_PATH` → `RUNPATH` 的順序 | — |
| 函式庫 8-1 | 對（對話補答） | 3 → 4 | 2026-11-26 | 抓到：跳板是程式碼、`.got.plt` 的 `0x4008`；計算對話補答 `0x107a + 0x2f8e`。小修：是讀那格內容再跳（第三次） | — |
| 函式庫 8-2 | 對 | 3 → 4 | 2026-11-26 | 抓到：第一次經 `ld.so` 查、寫回、跳進；第二次直接跳。小修：又寫成「jmp 到 4008」——是讀那格、照內容跳（**第三次**）；「將 4008 寫到 4008」是筆誤 | — |
| 函式庫 8-3 | 對 | 3 → 4 | 2026-11-26 | 抓到：變數只是一條 `mov`，沒地方攔下來查。小修：`mov` 是讀出不是寫入 | — |
| 函式庫 10-1 | 錯 | 3 → 1 | 2026-11-13 | 結論寫反：兩個行程的數字**不一樣**（載入基底不同，ASLR）；把共用的實體頁當成同一個虛擬位址。「基底 ＋ `0x1119`、`ld.so` 第一次呼叫時填」對。11-05 是對的 | ✅ 過關（11-12，對話：實體頁相同、格子裡的虛擬位址因基底不同而不同） |
| 函式庫 10-4 | 對（改判） | 3 → 4 | 2026-11-26 | 改判：題目只問推論哪裡有問題，根因是不能拿虛擬位址做跨行程推論（作答有）；gdb 關 ASLR 是「為什麼數字相同」，題目沒問，移到詳細說明 | — |
| 函式庫 13-1 | 對（對話補答） | 3 → 4 | 2026-11-26 | 抓到：不是空的、沒有 `trim`、`main.o` 還沒讀；對話補答「啟動檔已讀」。小修：是它們帶進來的未定義符號（`main`、`__libc_start_main`） | — |
| 函式庫 13-2 | 對 | 3 → 4 | 2026-11-26 | 抓到：兩種模式的差別、`trim` 用記住的定義解決、不是加進清單 | — |
| 函式庫 13-3 | 對 | 3 → 4 | 2026-11-26 | 抓到：`none_no` 有 `NEEDED libtxt.so`、`none_as` 沒有。小修：「不必要的工作」具體寫 `ld.so` 多找多載入 | — |
| 函式庫 13-4 | 對 | 3 → 4 | 2026-11-26 | 抓到：不會成功、選項只管 `.so`。小修：`.a` 是「不拉成員」不是「丟棄」 | — |
| 陣列 2-1 | 對 | 3 → 4 | 2026-11-26 | 抓到：`main` 裡不退化、40；參數是 `int *`、8（11-05 的型別錯誤改對） | — |
| 陣列 2-2 | 對 | 3 → 4 | 2026-11-26 | 抓到：長度另外傳 | — |
| 陣列 2-3 | 對 | 3 → 4 | 2026-11-26 | 抓到：`a` +1 走 4、`&a` +1 走 40 | — |
| objdump 3 | 對（改判） | 3 → 4 | 2026-11-26 | 改判：原題只問「各會顯示什麼」，沒明問哪個看得出找不到（題目已改）；連結 `ld`、執行 `ld.so`、`objdump -p` 列需求單都對。照規則升一格 | — |
| objdump 2 | 對 | 4 → 5 | 2026-12-12 | 抓到：`ldd` 讓載入器實際處理、舊版用 `INTERP` 會被利用、`objdump -p` 只讀 | — |

## 今天的題目

| # | 題目 | 盒子 | 原本該考的日期 |
|---|---|---|---|
| 1 | C資料 9 | 3 | 2026-11-12 |
| 2 | wc 3-1、3-2、4-2、6-1、6-3、6-4、7-3（7 小題） | 1 | 2026-11-12 |
| 3 | 函式庫 7-1、7-2 | 2 | 2026-11-12 |
| 4 | 函式庫 2、4、8、10（10-1、10-4）、13（15 小題） | 3 | 2026-11-12 |
| 5 | 陣列 2（3 小題） | 3 | 2026-11-12 |
| 6 | objdump 3 | 3 | 2026-11-12 |
| 7 | objdump 2 | 4 | 2026-11-12 |

---

## C資料：[C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html)

### C資料 9. 情境題：有人寫了 `if (len - used > 0)` 判斷「緩衝區還有沒有剩餘空間」，`len`、`used` 都是 `size_t`，用 `-Wall -Wextra` 編譯沒有任何警告。這個判斷在什麼情況下會出錯、為什麼？為什麼 gcc 對 `len - used < 0` 會警告、對 `> 0` 卻不會？另外，有人用 `int sum = x + y; if (sum < x)` 檢查「`x` 加上一個**正數** `y` 會不會溢位」，為什麼這個檢查在 `-O2` 下可能完全失效？

> 盒子 3｜過去的作答：[s1-02 quiz.md 第 9 題](../small-project/s1-02-data-repr/quiz.md#9-情境題有人寫了-if-len---used--0-判斷緩衝區還有沒有剩餘空間lenused-都是-size_t用--wall--wextra-編譯沒有任何警告這個判斷在什麼情況下會出錯為什麼-gcc-對-len---used--0-會警告對--0-卻不會另外為什麼-int-sum--x--y-if-sum--x-這種溢位檢查在--o2-下可能完全失效)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-24 複習](./2026-10-24-gcc-GNU-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-27 複習](./2026-10-27-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-30 複習](./2026-10-30-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語.md#c資料-9-情境題有人寫了-if-len---used--0-判斷緩衝區還有沒有剩餘空間lenused-都是-size_t用--wall--wextra-編譯沒有任何警告這個判斷在什麼情況下會出錯為什麼-gcc-對-len---used--0-會警告對--0-卻不會另外為什麼-int-sum--x--y-if-sum--x-這種溢位檢查在--o2-下可能完全失效)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#c資料-9-情境題有人寫了-if-len---used--0-判斷緩衝區還有沒有剩餘空間lenused-都是-size_t用--wall--wextra-編譯沒有任何警告這個判斷在什麼情況下會出錯為什麼-gcc-對-len---used--0-會警告對--0-卻不會另外有人用-int-sum--x--y-if-sum--x-檢查x-加上一個正數-y-會不會溢位為什麼這個檢查在--o2-下可能完全失效)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#c資料-9-情境題有人寫了-if-len---used--0-判斷緩衝區還有沒有剩餘空間lenused-都是-size_t用--wall--wextra-編譯沒有任何警告這個判斷在什麼情況下會出錯為什麼為什麼-gcc-對-len---used--0-會警告對--0-卻不會另外有人用-int-sum--x--y-if-sum--x-檢查x-加上一個正數-y-會不會溢位為什麼這個檢查在--o2-下可能完全失效)

```
1. unsigned long 加減一定爲正或0, 所以如果len - used < 0, 則會被誤判爲正
2. len -used < 0會警告是因爲這是無號類型,只有可能正或0, <0 必爲false, if沒有意義故gcc發出警告
, >0不會 也是因爲可能爲0或正.
3. -O2 未定義溢位, 所以假定溢位不會發生, 那就可以直接簡化這個數學式, sum < x => y < 0 => 只有在y <0 所以y >0 的溢位這裏判斷不到
```

> **批改**：**對**。三問都答到：`len < used` 時無號相減不會是負的、被當成正數（「還有空間」）；無號數 `< 0` 永遠為假才警告，`> 0` 結果不固定所以不警告；有號溢位是 UB，gcc 把 `sum < x` 化簡成 `y < 0`，`y` 是正數時永遠抓不到。小修（11-05 也提過）：講出「回繞成很大的正數」比「被誤判為正」精確；另外是 `size_t`（本機是 `unsigned long`），題目的型別名照寫比較好。
>
> **參考答案**【[第七節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#七陷阱有號和無號混在一起比較)〈`-Wtype-limits` 只抓「永遠成立／永遠不成立」的比較〉、[第八節](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#八溢位無號回繞有號是未定義行為)〈另一種寫法：`x + y < x` 被改寫成 `y < 0`〉】（2026-10-11 改寫成核心關鍵格式）
>
> 核心關鍵：
> 1. `len < used` 時，`len - used` 回繞成很大的正數，判斷誤以為「還有空間」。
> 2. 無號數 `< 0` 永遠為假，所以 gcc 警告；`> 0` 等於 `!= 0`，結果不固定，是合法寫法，所以不警告。
> 3. 有號溢位是 UB，gcc 假設它不會發生，把 `x + y < x` 改寫成 **`y < 0`**；真的溢位時（`y` 是正的），這個檢查抓不到。
>
> 詳細說明：`len == used` 時結果是 0，`> 0` 為假，所以不是「永遠為真」，只有 `len < used` 會出錯。警告來自 `-Wtype-limits`（`-Wextra` 會開啟）。溢位那一問的記法：「`x + y < x`」在數學上（沒有溢位）跟「`y < 0`」完全等價，gcc 只是做了這個代數化簡，而這個化簡只在「不會溢位」時才成立。`sum < x` 這個寫法只在 `y ≥ 0` 時才是溢位檢查（`y` 是負數時，沒溢位也會成立；2026-10-27 題目補上了「正數」的前提），見[第十一節第 1 章](../html/c/C的資料在記憶體裡長怎樣-位元組、指標、位元組順序與有號無號.html#1-sum--x-這個溢位檢查前提化簡的根據怎麼確定-gcc-化簡了)。正確的溢位檢查要在運算**之前**，用不會溢位的式子判斷，例如 `y > 0 && x > INT_MAX - y`。

---

## wc：[寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html)

### wc 3. `EOF` 的兩種原因：開目錄、`ferror`

> 盒子 1｜過去的作答（第一次作答，含批改與參考答案）：[3-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#3-1-錯誤是在-fopen-那一步還是之後才發生的為什麼)、[3-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#3-2-如果把-while-迴圈後面的-if-ferrorfp----整段刪掉countch-adir-a-會印出什麼結束狀態是多少為什麼這樣是錯的)、[11-11 複習](./2026-11-11-函式庫-ELF.md#wc-3-eof-的兩種原因開目錄ferror)

下面的 `countch.c` 數一個檔案裡某個字元有幾個。`mkdir adir && ./countch adir a` 印出「`adir: Is a directory`」、結束狀態 1。(1) 錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？(2) 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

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

> 題目：錯誤是在 `fopen` 那一步還是之後才發生的？為什麼？

```
之後
因爲是在getc的時候fp被標記錯誤,getc發現這是一個目錄
```

> **批改**：**對**。抓到：錯誤在 `fopen` **之後**，是 `getc` 讀的時候發現是目錄、在 `fp` 上做錯誤記號（11-10、11-11 寫成錯在 `ferror`，這次改對了）。小修：補一句 `fopen` 為什麼會成功——kernel 允許用唯讀打開目錄（`openat(…, O_RDONLY) = 3`）；真正失敗的是 `getc` 底下的 `read` 系統呼叫（`EISDIR`）。
>
> **參考答案**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉、[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 錯誤發生在 `fopen` **之後**：`fopen` 成功（kernel 允許用唯讀打開目錄，`openat(…, O_RDONLY) = 3`）。
> 2. 是迴圈裡**第一次 `getc`** 底下的 `read` 系統呼叫失敗（`EISDIR`），`getc` 回傳 `EOF`、迴圈停下；`ferror(fp)` 只是事後檢查這個 `FILE` 的錯誤記號，把它認出來、回報。
>
> **詳細說明**：本機 `strace -e trace=openat,read ./countch adir a`：`openat(AT_FDCWD, "adir", O_RDONLY) = 3`、`read(3, …, 4096) = -1 EISDIR (Is a directory)`，接著 `perror` 印出 `adir: Is a directory`、`exited with 1`。所以 `fopen` 回傳的不是 `NULL`；`errno` 是 `read` 失敗時設成 21 的。

#### wc 3-2. 如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

> 題目：如果把 `while` 迴圈後面的 `if (ferror(fp)) { ... }` 整段刪掉，`./countch adir a` 會印出什麼、結束狀態是多少？為什麼這樣是錯的？

```
印出 0 adir, exit = 0
因爲 實際上 應該要返回1, 事實上adir根本沒輸出,內容爲0不合理,getc無法正常讀目錄
```

> **批改**：**對（改判，2026-11-12）**。改判說明：使用者認為意思已經跟核心關鍵相同。重新對照：核心關鍵 2 的兩半——輸出 `0 adir` 是假的正常結果（作答：「`adir` 根本沒讀出東西，內容為 0 不合理」）、結束狀態 0 是錯的訊號（作答：「實際上應該要返回 1」）——作答都有，而且有寫出背後是一個讀取錯誤（`getc` 讀不了目錄）。原批改說「跟 11-10、11-11 缺在同一處」不準：11-11 沒有講結束狀態錯在哪，這次有。意見合理，改判為對。小修：把「應該返回 1」的後果講完——結束狀態 0 會讓**呼叫者**（`&&`、腳本的 `if`）以為成功、繼續往下做。
>
> 原批改（大致對）：`0 adir`、結束狀態 0 對；「應該返回 1」「內容為 0 不合理」方向對。缺的還是「為什麼錯」的核心：輸出 `0 adir` 跟「這個檔案裡沒有 `a`」**一模一樣**，結束狀態 0 又讓**呼叫者**（shell 的 `&&`、腳本的 `if`）以為成功——錯誤被靜靜吞掉。**跟 11-10、11-11 缺在同一處（第三次）**；11-11 自我練習寫出來了，這次又掉了。
>
> **參考答案**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#eof-有兩種意思讀完了或出錯了)〈`EOF` 有兩種意思：讀完了，或出錯了〉、[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 印出 `0 adir`，結束狀態 0。
> 2. 錯在：錯誤被靜靜吞掉——輸出 `0 adir` 看起來像正常結果（「這個檔案裡沒有 `a`」），結束狀態 0 又告訴呼叫者（shell 的 `&&`、腳本）成功了。
>
> **詳細說明**：`getc` 出錯和讀到檔尾都回傳 `EOF`，不檢查 `ferror` 就分不出來，讀取錯誤因此被當成「正常讀完」（這是「為什麼會印 0」的機制，題目沒問，2026-11-11 依使用者意見從核心關鍵移到這裡）。本機實測刪掉 `if (ferror(fp)) { … }` 那段後：`./noferr adir a` 印 `0 adir`、`exit=0`，什麼錯誤訊息都沒有。對照空檔案或沒有 `a` 的檔案，輸出一模一樣，使用者和腳本都分不出來。

---

### wc 4. 情境：`stdout`／`stderr` 與結束狀態

> 盒子 1｜過去的作答（第一次作答，含批改與參考答案）：[4-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#4-2-gnu-wc-onetxt-nofiletxt-nonltxt-印了兩個檔案的結果和一行錯誤結束狀態卻是-1為什麼這類工具遇到壞檔案不馬上停但最後要回傳-1)、[11-11 複習](./2026-11-11-函式庫-ELF.md#wc-4-情境stdoutstderr-與結束狀態)

情境題：用第 3 題的 `countch`（`./countch 檔名 字元` 把「次數 檔名」用 `printf` 印到 `stdout`、回傳 0；開檔失敗時用 `perror(檔名)` 印到 `stderr`、回傳 1；完整原始碼在本檔 wc 3），`printf 'banana\n' > fruit.txt` 之後執行 `./countch fruit.txt a > result.txt; ./countch nofile.txt a >> result.txt; echo "exit=$?"`。(1) 終端機上會看到哪幾行？`result.txt` 裡有什麼？為什麼？(2) 用 `printf 'hello world\n' > one.txt; printf 'no newline at end' > nonl.txt` 建兩個檔案（`nofile.txt` 不存在），GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果、一行錯誤和 `total`，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

#### wc 4-2. GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果和一行錯誤，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

> 題目：GNU `wc one.txt nofile.txt nonl.txt` 印了兩個檔案的結果和一行錯誤，結束狀態卻是 1。為什麼這類工具遇到壞檔案不馬上停，但最後要回傳 1？

```
1. 不想讓壞的結果影響好的
2. 要讓呼叫者知道這次的執行有問題
```

> **批改**：**對**。抓到：不馬上停是為了不讓一個壞檔案拿不到其他檔案的結果；回傳 1 是讓**呼叫者**知道這次有問題（11-11 寫成回傳 `errno`，這次改對了）。小修：「呼叫者」具體是腳本的 `if`、`&&` 這類靠結束狀態判斷的人。
>
> **參考答案**【[第五節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#結束狀態return-的值)〈結束狀態：`return` 的值〉的「為什麼 `wc`、`cat` 遇到一個壞檔案不馬上停」】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 不馬上停：使用者要的還是其他檔案的結果，一個壞檔案不該讓好檔案的結果拿不到；所以每個檔案各自處理，壞的印錯誤到 `stderr`、繼續下一個。
> 2. 最後回傳 1：結束狀態是給**呼叫者**（腳本的 `if`、`&&`）判斷的；有一個失敗就回傳 1，呼叫者才知道結果不完整，錯誤不會被吞掉。
>
> **詳細說明**：本機實測 `wc one.txt nofile.txt nonl.txt`：印 ` 1  2 12 one.txt`、`wc: nofile.txt: No such file or directory`、` 0  4 17 nonl.txt`、` 1  6 29 total`，`exit=1`。`total` 只算讀得到的兩個檔案。如果回傳 0，`wc *.txt > report && 寄出 report` 就會把不完整的報告寄出去——跟第 3-2 題「刪掉 `ferror` 後回傳 0」是同一種錯。

---

### wc 6. `strace` 輸出怎麼讀（2026-11-04 追加，課後討論第 1 章）

> 盒子 1｜過去的作答（第一次作答，含批改與參考答案）：[6-1 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-1-第-4-行和第-36-行各代表什麼結果為什麼第-36-行不算錯誤)、[6-2 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-2-第-35-行的-4096-和-15-各是什麼為什麼兩個數字不一樣引號裡的字串是傳進去的還是讀出來的)、[6-3 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-3-第-33-行的-at_fdcwd-是什麼意思回傳的-3-是什麼為什麼剛好是-3)、[6-4 quiz.md](../small-project/s1-08-wc-cat/quiz.md#6-4-第-40-行的回傳值為什麼是-第-41-行是不是系統呼叫)、[11-11 複習](./2026-11-11-函式庫-ELF.md#wc-6-strace-輸出怎麼讀2026-11-04-追加課後討論第-1-章)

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

> 6-2 下次 11-14，今天不考。

#### wc 6-1. 第 4 行和第 36 行各代表什麼結果？為什麼第 36 行不算錯誤？

> 題目：第 4 行和第 36 行各代表什麼結果？為什麼第 36 行不算錯誤？

```
4: 存取ld.so.preload找不到檔案
36: 讀fruit.txt的時候 沒有讀到任何值(0) ,讀到檔尾

因爲回傳值不是代表錯誤的回傳值,0 read代表沒有讀到任何東西了,意思是檔案的尾巴了
```

> **批改**：**對（改判，2026-11-12）**。第 4 行（`ld.so.preload` 不存在）、第 36 行（`read` 回 0 ＝ 檔尾）都對；「為什麼不算錯誤」寫的是「0 不是代表錯誤的回傳值，是規定的檔尾」，這就是理由。原本要你補「失敗時回傳 −1」；使用者指出題目只問為什麼 0 不算錯誤、沒有要求寫出失敗值，意見合理，改判為對，核心關鍵 3 同步改寫（筆記也改了）。小修：第 4 行可以補是 `ld.so` 在檢查有沒有強制預先載入的設定檔。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、〈`countch` 自己用到的 7 個系統呼叫〉、〈`ld.so` 與 libc 初始化的那 30 行〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. 第 4 行：`access` **失敗**（`-1 ENOENT`）——`ld.so` 檢查有沒有 `/etc/ld.so.preload` 這個「每支程式都強制預先載入函式庫」的設定檔，`ENOENT` ＝ 沒有這個檔，所以不用預先載入任何東西。
> 2. 第 36 行：`read` 回傳 **0** ＝ 讀到檔案結尾。
> 3. 不算錯誤：0 不是代表失敗的回傳值，而是規定好的「沒有資料了」（檔尾），`getc` 因此回傳 `EOF`、迴圈正常結束。
>
> **詳細說明**：`strace` 一行的格式是 `名稱(參數…) = 回傳值`；失敗的寫成 `= -1 錯誤碼 (說明)`（glibc 讓函式回傳 −1、把錯誤碼存進 `errno`）。失敗時具體回傳什麼（`read` 是 −1 加錯誤碼）查 `man 2 read` 的 RETURN VALUE 就有，題目只問為什麼 0 不算錯誤，不必寫出 −1（2026-11-12 使用者意見，從核心關鍵移到這裡）。第 4 行雖然是失敗，但對程式沒有影響：這個檔本來就不一定存在。

#### wc 6-3. 第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？

> 題目：第 33 行的 `AT_FDCWD` 是什麼意思？回傳的 `3` 是什麼、為什麼剛好是 3？

```
執行當下所在的目錄

3是檔案描述符 代表fruit.txt
檔案描述符是當下最小的分配, 0,1,2 分別給stdin, stdout, stderr用掉,所以最小的是3
```

> **批改**：**對**。抓到：`AT_FDCWD` ＝ 目前工作目錄（11-11 寫成執行檔那一層，這次改對了）；`3` 是 fd、0～2 被三個標準串流佔了、給最小沒用到的號碼。小修：講出 `AT_FDCWD` 是 `openat` 的第 1 個參數 `dirfd`，相對路徑從它算起。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈`countch` 自己用到的 7 個系統呼叫〉`openat` 那一列；正文[第六節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#用-strace-看-fopengetcprintf-底下是哪些系統呼叫)〈用 `strace` 看 `fopen`、`getc`、`printf` 底下是哪些系統呼叫〉】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `AT_FDCWD` 是 `openat` 的第 1 個參數 `dirfd`：相對路徑（`"fruit.txt"`）從**目前工作目錄**算起。
> 2. `3` 是 `openat` 回傳的**檔案描述符**（fd），之後 `read`、`close` 都用這個號碼指這個檔。
> 3. 剛好是 3：0、1、2 已經被 `stdin`、`stdout`、`stderr` 佔了，kernel 給的是**目前沒用到的最小號碼**。
>
> **詳細說明**：`openat` 可以給一個目錄的 fd 當起點；給 `AT_FDCWD` 就等於舊的 `open()`。本機實測：在子資料夾裡跑 `../countch fruit.txt n`，`openat(AT_FDCWD, "fruit.txt", O_RDONLY) = -1 ENOENT`——路徑是從目前目錄（子資料夾）算的，那裡沒有 `fruit.txt`。`close(3)` 之後，下一次 `openat` 又可以拿到 3。

#### wc 6-4. 第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

> 題目：第 40 行的回傳值為什麼是 `?`？第 41 行是不是系統呼叫？

```
40: 因爲行程結束不會回傳值給kernel, kernel也不知道回什麼, 因此是?
41: 不是那是strace自己打印出來的
```

> **批改**：**大致對**。第 41 行不是系統呼叫、是 `strace` 自己印的，對（11-11 寫成 shell，這次改對了）。第 40 行**方向寫反**：系統呼叫的回傳值是 **kernel 回給行程**的，不是「行程回傳給 kernel」。`exit_group` 讓行程直接結束、**不會返回**，沒有人可以收回傳值，所以 `strace` 印 `?`；「kernel 也不知道回什麼」也不對——不是不知道，是不返回。
>
> **參考答案**【[第十節第 1 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#1-strace-輸出逐行讀格式7-個系統呼叫的參數ldso-那-30-行)〈`strace` 輸出逐行讀〉的〈一行的格式〉、`exit_group` 那一列】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. `exit_group` **不會返回**（行程直接結束），所以沒有回傳值，`strace` 印 `?`。
> 2. 第 41 行**不是**系統呼叫，是 **`strace` 自己**報告行程結束、結束狀態 0。
>
> **詳細說明**：`exit_group(0)` 的參數 0 才是結束狀態，shell 的 `$?` 拿到的就是它；`?` 跟 shell 的 `$?` 沒有關係，只是 `strace` 表示「沒有回傳值」的寫法。第 41 行是 `strace` 從 kernel 收到「被追蹤的行程結束了」的通知後印的，寫在 `-o tr.txt` 的檔案裡，跟 zsh 無關。

**自我練習**（不批改）

```
40: 因爲行程已經結束, kernel不用返回值
41: 不是,這是strace的打印
```

---

### wc 7. 情境：`fopen` 用 `"w"` 寫檔的系統呼叫（2026-11-04 追加，課後討論第 1 章）

> 盒子 1｜過去的作答（第一次作答，含批改與參考答案）：[7-3 quiz.md](../small-project/s1-08-wc-cat/quiz.md#7-3-第二次從-openat-失敗到第-37-行的-write中間發生了什麼誰把錯誤碼交給誰誰印出訊息為什麼寫到-fd-2為什麼程式不必自己寫-permission-denied-這段字)、[11-11 複習](./2026-11-11-函式庫-ELF.md#wc-7-情境fopen-用-w-寫檔的系統呼叫2026-11-04-追加課後討論第-1-章)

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

（第 34～36 行是 `perror` 先檢查 fd 2 的開檔模式，見[第十節第 6 章](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#6-perror-為什麼有時寫到-fd-3dup2-與-fd-2-的開檔模式)，這題不考。）

#### wc 7-3. 第二次從 `openat` 失敗到第 37 行的 `write`，中間發生了什麼（誰把錯誤碼交給誰、誰印出訊息、為什麼寫到 fd 2）？為什麼程式不必自己寫 `"Permission denied"` 這段字？

> 題目：第二次從 `openat` 失敗到第 37 行的 `write`，中間發生了什麼（誰把錯誤碼交給誰、誰印出訊息、為什麼寫到 fd 2）？為什麼程式不必自己寫 `"Permission denied"` 這段字？

```
系統呼叫要打開並建立/etc/passwd權限不夠,核心會錯誤-1, glibc 收到回應將錯誤寫入errno, 返回null, 所以程式碼走到fp == null ,然後將errno用strerr 找出對應的信息,然後將檔案與訊息都 寫到stderr 也就是fd 2

因爲strerr有個errno與錯誤信息對映的表,對應出來就好
```

> **批改**：**對（對話補答）**。kernel 回 −1（`EACCES`）→ glibc 存進 `errno`、`fopen` 回 `NULL` → 寫到 `stderr`（fd 2）→ 文字是依 `errno` 查表來的，都對。作答沒寫「誰」印出訊息，對話中補答 **`perror`** → 判對（11-11 錯的這次全改對了）。小修：函式名是 `strerror`（不是 `strerr`），而且是 `perror` 在裡面查的，程式本身沒呼叫它。
>
> **參考答案**【[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#錯誤回報的慣例回傳值說失敗了errno-說為什麼)〈錯誤回報的慣例：回傳值說「失敗了」，`errno` 說「為什麼」〉、[第四節](../html/c/寫自己的wc與cat-命令列參數、讀到EOF與errno錯誤處理.html#實驗四種開檔結果)〈實驗：四種開檔結果〉最後一段】
>
> **核心關鍵**（答到這幾點就算對）：
>
> 1. **kernel** 讓 `openat` 回傳 −1、帶回錯誤碼 `EACCES`；**glibc** 把 `EACCES` 存進 `errno`，讓 `fopen` 回傳 `NULL`。
> 2. 程式看到 `NULL`，呼叫 **`perror`**；`perror` 讀 `errno`，用 `strerror` 查出說明字串，前面加上參數（檔名）和 `": "`，**寫到 `stderr`**。`stderr` 就是 fd 2，所以第 37 行是 `write(2, …)`。
> 3. 程式不必自己寫 `"Permission denied"`：kernel 只給一個數字（錯誤碼 13），翻成文字是 `perror`／`strerror` 依 `errno` 查表做的。
>
> **詳細說明**：寫到 `stderr` 是 `perror` 固定的行為（錯誤訊息的慣例：結果寫 `stdout`、錯誤寫 `stderr`），跟錯誤是不是 kernel 發出的無關。`strerror(13)` 就是 `"Permission denied"`。這次 fd 2 被 `2>err.txt` 導到檔案，所以訊息進了 `err.txt`；第 34～36 行的 `dup`／`fcntl`／`close` 是 `perror` 先檢查 fd 2 的開檔模式（第十節第 6 章），跟這題的主線無關。

---

## 函式庫：[靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html)

### 函式庫 7. 兩份同名全域變數：接 `.so` 為什麼不算重複定義（10-25 追問新增）

> 盒子 2｜過去的作答：[s1-07 quiz.md 第 7 題](../small-project/s1-07-libraries/quiz.md#7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)（10-29 第一次作答）、[11-03 複習](./2026-11-03-函式庫-gcc-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)、[11-06 複習](./2026-11-06-函式庫-GNU-C資料-組語-字元-hello.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)、[11-09 複習](./2026-11-09-函式庫-多檔-組語.md#函式庫-7-兩份同名全域變數接-so-為什麼不算重複定義10-25-追問新增)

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

> 7-3、7-4 下次 11-16，今天不考。

#### 函式庫 7-1. `gcc -Wall app.c -L. -lconf -Wl,-rpath,'$ORIGIN' -o app` 會不會出現 `multiple definition`？為什麼？

```
不會,
ld 並不會把.so複製進入執行檔,因此不會發生multiple definition
```

> **批改**：**對**。抓到：`ld` 不把 `.so` 複製進執行檔，所以只有 `app.c` 那一份 `verbose`（11-03、11-06、11-09 漏的理由這次寫出來了）。小修：補上 `ld` 對 `.so` 做的事——讀它的動態符號表、記進 `NEEDED`。
>
> **參考答案**【[第九節第 2 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#2-兩份-counter接-so-為什麼不算重複定義)〈兩份 `counter`：接 `.so` 為什麼不算重複定義〉】核心關鍵：
>
> 1. 不會。
> 2. `ld` 不把 `.so` 的內容複製進輸出檔，只讀它的動態符號表（解決未定義符號）並記進 `NEEDED`；輸出檔裡只有 `app.c` 那份 `verbose`，`multiple definition` 只檢查放進同一個輸出檔的定義。
>
> 詳細說明：連結成功後兩份 `verbose` 都還在，各在各的檔案裡，要到執行時才由 `ld.so` 挑一份。

#### 函式庫 7-2. 改成 `gcc -Wall app.c conf.pic.o -o app2` 呢？差別在 `ld` 怎麼處理 `.so` 和 `.o`。

```
那就會報重複定義的錯誤,因爲ld會直接把多個.o包在一起到執行檔,如果.o們有相同定義就會衝突
```

> **批改**：**對**。抓到：會 `multiple definition`；`.o` 被整個放進輸出檔，兩份 `verbose` 在同一個執行檔裡（11-09 漏的「複製進輸出檔」這次有了）。
>
> **參考答案**【[第九節第 2 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#2-兩份-counter接-so-為什麼不算重複定義)〈兩份 `counter`：接 `.so` 為什麼不算重複定義〉】核心關鍵：
>
> 1. 會出現 `multiple definition of 'verbose'`。
> 2. `.o` 的內容會被整個**複製進**輸出檔，`app.c` 和 `conf.pic.o` 的 `verbose` 都進了 `app2`，同一個輸出檔裡兩份定義。
>
> 詳細說明：同樣兩份定義，接 `.o` 是連結錯誤、接 `.so` 是執行時的符號插入。

---

### 函式庫 2. 順序：`-ltxt` 寫在 `main.c` 前面

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 2 題](../small-project/s1-07-libraries/quiz.md#2-順序-ltxt-寫在-mainc-前面)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-2-順序-ltxt-寫在-mainc-前面)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-2-順序-ltxt-寫在-mainc-前面)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-2-順序-ltxt-寫在-mainc-前面)

一個靜態函式庫 `libtxt.a` 由下面的 `case.c`、`space.c`、`trim.c` 三個成員組成，`main.c` 只呼叫 `trim`（檔案同第 1 題）。`gcc -Wall -L. -ltxt main.c -o app` 會失敗，錯誤訊息是 `undefined reference to 'trim'`。用 `ld` 處理輸入檔的方式解釋為什麼。這個錯誤跟 `cannot find -ltxt` 差在哪（各是什麼東西找不到）？`cannot find -ltxt` 可以這樣產生：同樣的檔案，指令改成漏掉 `-L.` 的 `gcc -Wall main.c -ltxt -o app`。在 Ubuntu 上把 `libtxt.a` 換成 `libtxt.so`、命令一樣寫成 `-L. -ltxt main.c`，也會失敗，原因是什麼？

```c
/* case.c */
void to_upper_str(char *s) { for (; *s; s++) if (*s >= 'a' && *s <= 'z') *s -= 32; }
void to_lower_str(char *s) { for (; *s; s++) if (*s >= 'A' && *s <= 'Z') *s += 32; }
```
```c
/* space.c */
int is_space(char c) { return c == ' ' || c == '\t' || c == '\n'; }
```
```c
/* trim.c */
int is_space(char c);

char *trim(char *s)
{
    while (is_space(*s))
        s++;
    return s;
}
```
```c
/* main.c */
#include <stdio.h>

char *trim(char *s);

int main(void)
{
    char buf[] = "   hello";
    printf("[%s]\n", trim(buf));
    return 0;
}
```
建立與連結：`gcc -Wall -c case.c space.c trim.c && ar rcs libtxt.a case.o space.o trim.o && gcc -Wall main.c -L. -ltxt -o app`

#### 函式庫 2-1. `gcc -Wall -L. -ltxt main.c -o app` 會失敗，錯誤訊息是 `undefined reference to 'trim'`。用 `ld` 處理輸入檔的方式解釋為什麼。

```
一樣的道理,找到.a的時候清單表沒有main.o的符號,因此還是會被丟棄,等找到main.o已經來不及了
```

> **批改**：**對（改判，2026-11-12）**。改判說明：使用者說明 2-1、2-3 的答案寫反了，並請 Claude 把兩框內容對調（2026-11-12 已對調，現在這個框裡就是原本寫在 2-3 框的作答；下面「原批改」講的是對調前的內容）。對照內容確實如此：原本寫在 2-3 框裡的「找到 `.a` 的時候清單沒有 `main.o` 要的符號、丟棄、等讀到 `main.o` 已經來不及」正是這題的答案（照順序處理、清單沒有 `trim`、不回頭），而且 13-4 也寫對了「`--no-as-needed` 只管 `.so`」，看得出觀念沒有混，只是寫錯框，意見合理，改判為對。小修：`.a` 不叫「丟棄」，是「一個成員都不拉」；「來不及」要講明是 `ld` **不回頭重掃**。
>
> 原批改（不完整）：這題是**靜態函式庫 `libtxt.a`**（大題開頭：「一個靜態函式庫 `libtxt.a` 由……三個成員組成」），你答的是 `.so` 的 `--as-needed`——那是 2-3 的答案，`.a` 跟 `--as-needed` 無關（你 13-4 自己也寫了「`--no-as-needed` 只有 `.so` 才能用」）。第二行「讀到時不被需要、要等到 `main.o` 才需要」的順序觀念對；缺：`ld` 讀到 `libtxt.a` 時清單上沒有 `trim`，**一個成員都不拉**，之後也**不回頭重掃**，所以 `undefined reference`。11-05 是對的，這次把 2-1 和 2-3 的答案對調了。
>
> **參考答案**【[第二節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#順序ld-由左往右只掃一次)〈順序：`ld` 由左往右只掃一次〉】核心關鍵：
>
> 1. `ld` 照命令列順序處理輸入檔，手上維持一張「還沒找到定義的符號」清單。
> 2. 遇到 `libtxt.a` 時 `main` 的 `.o` 還沒讀，清單裡沒有 `trim`（只有啟動檔帶進來的 `main` 等，第九節第 15 章），一個成員都不拉就略過。
> 3. 讀到 `main` 才多了 `trim`，命令列結束時還在清單上，`ld` 不會回頭重掃 `libtxt.a` → `undefined reference`。
>
> 詳細說明：規則：函式庫寫在用到它的檔案後面（`main.c -L. -ltxt`）。函式庫之間互相需要時，寫兩次或用 `-Wl,--start-group … -Wl,--end-group`。

#### 函式庫 2-2. 這個錯誤跟 `cannot find -ltxt` 差在哪（各是什麼東西找不到）？`cannot find -ltxt` 可以這樣產生：同樣的檔案，指令改成漏掉 `-L.` 的 `gcc -Wall main.c -ltxt -o app`。

```
cannot find -ltxt是在預設的目錄底下找不到這個依賴
undefined reference to 'trim' 的情況是有被找到,但被丟棄,導致trim找不到定義
```

> **批改**：**對**。抓到：`cannot find` 是在搜尋目錄裡找不到函式庫**檔案**；`undefined reference` 是檔案有找到、`trim` 這個**符號**最後沒被解決。小修：「預設的目錄」要包含 `-L` 給的目錄（這題就是漏了 `-L.`）；`.a` 的情況不叫「丟棄」，是「一個成員都沒拉」。
>
> **參考答案**【[第三節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#三-l-與--l連結時去哪裡找找什麼名字)、[第二節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#順序ld-由左往右只掃一次)〈順序：`ld` 由左往右只掃一次〉】核心關鍵：
>
> 1. `cannot find -ltxt`：連結時在搜尋目錄裡找不到 `libtxt.so`／`libtxt.a` **這個檔案**（例如沒給 `-L.`、名字拼錯）。
> 2. `undefined reference to 'trim'`：檔案找到了，但 `trim` 這個**符號**到最後都沒有被解決（這題是因為順序，一個成員都沒拉）。
>
> 詳細說明：兩者都是連結時 `ld` 的錯。對照第五節的 `cannot open shared object file`：那是**執行時** `ld.so` 找不到 `.so` 檔，第 4 題會用到。

#### 函式庫 2-3. 在 Ubuntu 上把 `libtxt.a` 換成 `libtxt.so`、命令一樣寫成 `-L. -ltxt main.c`，也會失敗，原因是什麼？

```
因爲gcc默認是--as-need, ld在讀.so的時候會看未定義的符號清單有沒有.so可以提供的,如果沒有需要,那就會丟棄
因爲着命令順序,導致讀到.so的時候他不被需要,要等到main.o纔會有需要他的符號
```

> **批改**：**對（改判，2026-11-12）**。改判說明：同 2-1，兩題答案寫反了（2026-11-12 依使用者要求已把兩框內容對調，現在這個框裡就是原本寫在 2-1 框的作答；下面「原批改」講的是對調前的內容）。原本寫在 2-1 框裡的「gcc 預設 `--as-needed`，`ld` 讀到 `.so` 時看清單有沒有人需要它，沒有就丟棄；因為順序，讀到時還沒人需要、要等到 `main.o` 才需要」涵蓋這題全部核心關鍵，改判為對。小修：是 **Ubuntu** 的 gcc 預設 `--as-needed`（上游 gcc 不是）。
>
> 原批改（不完整）：這題是換成 **`libtxt.so`**，你寫成「找到 `.a` 的時候」，而且沒講到核心原因：**Ubuntu 的 gcc 預設傳 `--as-needed`**，`.so` 只有在當下有人需要它的符號時才留下（寫進 `NEEDED`）。「清單沒有、丟棄、等到 `main.o` 已經來不及」的形狀對，但沒有 `--as-needed` 就解釋不了「為什麼 `.so` 也有順序問題」（沒有這個選項時 `.so` 寫在前面也會成功）。跟 2-1 對調了；11-05 是對的。
>
> **參考答案**【[第四節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#so-在-ubuntu-上也有順序問題)〈`.so` 在 Ubuntu 上也有順序問題〉】核心關鍵：
>
> 1. Ubuntu 的 gcc 預設傳 `--as-needed` 給 `ld`：`.so` 只有在**目前有人需要它的符號**時才寫進 `NEEDED`、才拿來解決符號。
> 2. 遇到 `-ltxt` 時 `main` 還沒讀、沒人需要 `trim`，`libtxt.so` 就被丟掉 → 之後 `main` 的 `trim` 沒人提供 → `undefined reference`。
>
> 詳細說明：本機實測：`gcc -Wall -fPIC -shared case.c space.c trim.c -o libtxt.so && gcc -Wall -L. -ltxt main.c -o app3` 得到 `undefined reference to 'trim'`；把 `-Wl,--no-as-needed` 放在 `-ltxt` 前面（`gcc -Wall -L. -Wl,--no-as-needed -ltxt main.c -o app4`）就成功，`readelf -d app4` 有 `NEEDED libtxt.so`。`gcc -v` 印出的 `collect2` 那一行看得到 `--as-needed`。所以 `.a` 和 `.so` 一律把 `-l` 寫在後面。你寫的「`.a` 把要用的 `.o` 合併進執行檔、`.so` 只寫進動態區段給執行時用」是對的，只是不是這題的原因。

---

### 函式庫 4. 情境：連結成功、執行找不到 `libfoo.so`

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 4 題](../small-project/s1-07-libraries/quiz.md#4-情境連結成功執行找不到-libfooso)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-4-情境連結成功執行找不到-libfooso)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-4-情境連結成功執行找不到-libfooso)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-4-情境連結成功執行找不到-libfooso)

情境題：你在 `/home/me/proj/` 下做了 `lib/libfoo.so` 和用它的 `app`，連結指令是 `gcc main.c -Llib -lfoo -o app`。連結成功，`./app` 卻印出 `error while loading shared libraries: libfoo.so: cannot open shared object file`。(1) 這個訊息是誰印的？為什麼連結時找得到、執行時找不到？(2) 你想讓 `app` 和 `lib/` 一起打包給同事，同事解壓到任何地方都能直接執行，連結指令要怎麼改？為什麼要用單引號？(3) 同事想臨時用 `LD_LIBRARY_PATH` 換成他自己編的 `libfoo.so` 來除錯，在你的做法（`RUNPATH`）下換得掉嗎？如果是 `RPATH` 呢？為什麼？

#### 函式庫 4-1. 這個訊息是誰印的？為什麼連結時找得到、執行時找不到？

```
是ld.so印的, libfoo不再ld.so預設的目錄底下
連接時不同,命令行有提供明確的路徑給ld
```

> **批改**：**對**。抓到：`ld.so` 印的；連結時命令列給了 `-Llib`，`ld` 找得到；執行時 `lib/` 不在 `ld.so` 找的地方。小修：（1）講明 `-Llib` **不會寫進執行檔**，執行檔的 `NEEDED` 只記名字——這是 `ld.so` 不知道 `lib/` 的原因；（2）`ld.so` 找的不只「預設目錄」，還有 `RPATH`、`LD_LIBRARY_PATH`、`RUNPATH`、`/etc/ld.so.cache`（跟 10-29、11-01、11-02、11-05 同一個小修，第五次）。
>
> **參考答案**【[第五節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#ldso-去了哪些地方找)〈`ld.so` 去了哪些地方找〉】核心關鍵：
>
> 1. 是動態連結器 `ld.so`（執行檔的 interpreter）在執行時印的。
> 2. `-Llib` 只告訴**連結時**的 `ld` 去哪找，不會寫進執行檔；執行檔的 `NEEDED` 只記名字 `libfoo.so`。
> 3. 執行時 `ld.so` 只找 `RPATH`、`LD_LIBRARY_PATH`、`RUNPATH`、`/etc/ld.so.cache`、預設目錄，`lib/`（和當前目錄）都不在裡面。
>
> 詳細說明：`LD_DEBUG=libs ./app` 會印出它試過的每個路徑，最後放棄。

#### 函式庫 4-2. 你想讓 `app` 和 `lib/` 一起打包給同事，同事解壓到任何地方都能直接執行，連結指令要怎麼改？為什麼要用單引號？

```
gcc main.c -Llib -lfoo -Wl,-rpath,'$ORIGIN/lib' -o app

雙引號會把變數展開, 單引號是純字符串, 用雙引號展開變數,因爲shell沒有這個變數會變成'/lib'
```

> **批改**：**對**。抓到：`-Wl,-rpath,'$ORIGIN/lib'`；不用單引號時 shell 把 `$ORIGIN` 換成空字串，寫進去的變成 `/lib`。小修：「雙引號會把變數展開，單引號是純字串，用雙引號展開變數」第三句有點繞，寫成「不加引號或用雙引號都會被 shell 展開」就好。
>
> **參考答案**【[第五節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#方法二-wl-rpath把路徑寫進執行檔)〈方法二：`-Wl,-rpath`——把路徑寫進執行檔〉】核心關鍵：
>
> 1. `gcc main.c -Llib -lfoo -Wl,-rpath,'$ORIGIN/lib' -o app`：把 `$ORIGIN/lib` 寫進執行檔的 `RUNPATH`。
> 2. 要讓 `$ORIGIN` **原封不動**寫進執行檔；不用單引號（包括用雙引號）時 shell 會先把 `$ORIGIN` 換成空字串，寫進去的就變成 `/lib`。
>
> 詳細說明：為什麼要字面保留：`$ORIGIN` 不是給 shell 的變數，而是 `ld.so` 認得的記號，**執行時 `ld.so` 把它換成執行檔所在的目錄**——這是解壓到哪都能跑的原因（2026-11-02 從核心關鍵移到這裡：題目沒有直接問）。單引號裡 shell 什麼都不展開；一定要用雙引號時寫成 `"\$ORIGIN/lib"`。用 `readelf -d app | grep RUNPATH` 檢查實際寫進去的是什麼。只要 `app` 和 `lib/` 的相對位置不變，解壓到哪裡都找得到。

#### 函式庫 4-3. 同事想臨時用 `LD_LIBRARY_PATH` 換成他自己編的 `libfoo.so` 來除錯，在你的做法（`RUNPATH`）下換得掉嗎？如果是 `RPATH` 呢？為什麼？

```
runpath換得掉 rpath不行

runpath是LD優先
rpath是自己優先
```

> **批改**：**對**。抓到：`RUNPATH` 換得掉、`RPATH` 換不掉；理由是 `LD_LIBRARY_PATH` 排在 `RUNPATH` 前、`RPATH` 後。小修：「LD 優先」「自己優先」太簡略，寫成 `ld.so` 的搜尋順序 `RPATH` → `LD_LIBRARY_PATH` → `RUNPATH` 才看得出是誰排在誰前面（11-05 也提過）。
>
> **參考答案**【[第五節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#rpath-和-runpath-差在哪跟-ld_library_path-誰優先)〈`RPATH` 和 `RUNPATH` 差在哪：跟 `LD_LIBRARY_PATH` 誰優先〉、[第五節](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#ldso-去了哪些地方找)〈`ld.so` 去了哪些地方找〉】核心關鍵：
>
> 1. `RUNPATH` 換得掉：`ld.so` 的搜尋順序裡 `LD_LIBRARY_PATH`（第 2 步）排在 `RUNPATH`（第 3 步）前面，先找到同事自己的版本。
> 2. `RPATH` 換不掉：`RPATH`（第 1 步，只在沒有 `RUNPATH` 時用）排在 `LD_LIBRARY_PATH` 前面，先找到原本 `lib/` 裡的版本。
>
> 詳細說明：筆記的 `v1`／`v2` 實驗：`LD_LIBRARY_PATH=v2 ./app_runpath` 印 1005（用了 v2），`./app_rpath` 印 5（還是 v1）。`RUNPATH` 是故意排在後面的：讓使用者能臨時換版本來除錯；所以 `ld` 預設寫 `RUNPATH`，加 `--disable-new-dtags` 才寫舊式的 `RPATH`，`man ld.so` 也標明 `DT_RPATH` 不建議使用。`LD_DEBUG=libs` 每段 `search path=` 後面的括號會寫來源（`(LD_LIBRARY_PATH)`、`(RPATH from file …)`）。

---

### 函式庫 8. PLT 與 GOT：函式的位址存在哪、延遲綁定（10-26 追問新增）

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 8 題](../small-project/s1-07-libraries/quiz.md#8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-8-plt-與-got函式的位址存在哪延遲綁定10-26-追問新增)

`liblogger.so` 的 `run()` 呼叫了 `log_msg()` 兩次，主程式 `runner.c` 只呼叫 `run()`。(1) 反組譯裡的 `log_msg@plt` 是一張存位址的表嗎？如果不是，它是什麼？`log_msg` 的位址存在哪個區段的哪一格？用 `jmp` 那行的數字算出來。(2) 第一次和第二次 `call 1070 <log_msg@plt>`，從 `call` 到進入 `log_msg` 各經過哪些地方？`ld.so` 在哪一次介入、做了什麼？(3) 全域變數為什麼不能用這種「第一次用到才查」的方式，一定要載入時就把 `.got` 那格填好？

```c
/* logger.c */
#include <stdio.h>

void log_msg(const char *s)
{
    printf("[log] %s\n", s);
}

void run(void)
{
    log_msg("start");
    log_msg("stop");
}
```
```c
/* runner.c */
void run(void);

int main(void)
{
    run();
    return 0;
}
```
編譯：`gcc -Wall -fPIC -c logger.c -o logger.pic.o && gcc -shared logger.pic.o -o liblogger.so && gcc -Wall runner.c -L. -llogger -Wl,-rpath,'$ORIGIN' -o runner`（檔案：[`logger.c`](../small-project/s1-07-libraries/examples/pic/logger.c)、[`runner.c`](../small-project/s1-07-libraries/examples/pic/runner.c)）。觀察到的反組譯與區段（`objdump -d --no-show-raw-insn liblogger.so`、`readelf -SW liblogger.so`、`readelf -r liblogger.so`）：
```asm
    1179:	call   1070 <log_msg@plt>        ← 第一次呼叫 log_msg（參數 "start" 已放進 %rdi）
    ...
    1188:	call   1070 <log_msg@plt>        ← 第二次呼叫 log_msg（參數 "stop"）

0000000000001070 <log_msg@plt>:
    1070:	endbr64                          ← 間接跳躍的保護標記，可以忽略
    1074:	jmp    *0x2f8e(%rip)        # 4008 <log_msg@@Base+0x2ecf>   ← 跳到「%rip 加 0x2f8e 那格裡存的位址」
    107a:	nopw   0x0(%rax,%rax,1)        ← 不做事的填充指令
```
```text
  [11] .plt              PROGBITS        0000000000001020 001020 000030 10  AX  0   0 16
  [13] .plt.sec          PROGBITS        0000000000001060 001060 000020 10  AX  0   0 16
  [22] .got              PROGBITS        0000000000003fc8 002fc8 000020 08  WA  0   0  8
  [23] .got.plt          PROGBITS        0000000000003fe8 002fe8 000028 08  WA  0   0  8
000000004008  000700000007 R_X86_64_JUMP_SLO 0000000000001139 log_msg + 0
```

#### 函式庫 8-1. 反組譯裡的 `log_msg@plt` 是一張存位址的表嗎？如果不是，它是什麼？`log_msg` 的位址存在哪個區段的哪一格？用 `jmp` 那行的數字算出來。

```
不是,他是一個程式碼, 可以從程式嗎jmp到.got.plt裏應該存log_msg位址的位址
.got.plt: 4008
```

> **批改**：**對（對話補答）**。跳板是程式碼不是表、位址存在 `.got.plt` 的 `0x4008` 都對；作答沒寫計算，對話中補答 `0x107a + 0x2f8e` → 判對（`= 0x4008`）。小修：作答裡又寫成「jmp 到 `.got.plt` 裡」——是**讀出** `0x4008` 那格的內容、照它跳（同 8-2 的小修，第三次）。
>
> **參考答案**【[第九節第 4 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#4-plt-存函式位址got-存變數位址嗎plt-是跳板以及延遲綁定)〈PLT 存函式位址、GOT 存變數位址嗎？PLT 是跳板，以及延遲綁定〉】核心關鍵：
>
> 1. 不是：`log_msg@plt` 是**程式碼**（`.plt.sec` 裡的跳板，權限 `AX`），不存位址。
> 2. `log_msg` 的位址存在 `.got.plt`（`0x3fe8` 起）的 `0x4008` 那格（`R_X86_64_JUMP_SLOT`）。
> 3. `jmp *0x2f8e(%rip)` 的下一條是 `0x107a`：`0x107a ＋ 0x2f8e ＝ 0x4008`。
>
> 詳細說明：`*` 表示「跳到記憶體裡存的那個位址」。函式和變數的位址都在 GOT 裡，只是函式那些放在 `.got.plt`。

#### 函式庫 8-2. 第一次和第二次 `call 1070 <log_msg@plt>`，從 `call` 到進入 `log_msg` 各經過哪些地方？`ld.so` 在哪一次介入、做了什麼？

```
先說:ld.so只有第一次會介入
第一次: 跳到1070, 開始jmp到.got.plt 4008 然後跳到程式碼 call ld.so找出log_msg實際位址 將4008寫到.got.plt 4008再jmp to log_msg.
第二次: 跳到1070, jmp to 4008, 直接在跳到 log_msg實際位址
```

> **批改**：**對**。抓到：第一次 跳板 → 照 `0x4008` 那格跳到 `.plt` 裡叫 `ld.so` 的程式碼 → `ld.so` 查出位址、寫回 `0x4008`、跳進 `log_msg`；第二次 跳板 → 照 `0x4008` 直接進 `log_msg`，`ld.so` 不介入。兩個小修：（1）「將 4008 寫到 .got.plt 4008」是筆誤，寫進去的是 **`log_msg` 的位址**；（2）又寫成「jmp 到 `.got.plt` 4008」——`jmp *0x2f8e(%rip)` 是**讀出 `0x4008` 那格的內容**、照內容跳，從來不會跳到 `0x4008`（那裡是資料，不是程式碼）。**這個小修是第三次**（11-02、11-05），下次請一定寫成「讀那格、照裡面的位址跳」。
>
> **參考答案**【[第九節第 4 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#4-plt-存函式位址got-存變數位址嗎plt-是跳板以及延遲綁定)〈PLT 存函式位址、GOT 存變數位址嗎？PLT 是跳板，以及延遲綁定〉、[第九節第 8 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#8-ldso-填進格子的是什麼這個行程裡的虛擬位址)〈`ld.so` 填進格子的是什麼：這個行程裡的虛擬位址〉】核心關鍵：
>
> 1. 第一次：`call` → `log_msg@plt` 跳板 → `jmp *(0x4008 那格)`，那格載入時填的是 `.plt` 裡「叫 `ld.so` 去查」的程式碼 → `ld.so` 查出 `log_msg` 的位址、寫回 `0x4008`、跳進 `log_msg`。
> 2. 第二次：`call` → 跳板 → 照 `0x4008`（已經是 `log_msg` 的位址）直接跳進去，`ld.so` 不再介入。
>
> 詳細說明：這叫延遲綁定（lazy binding）：好處是啟動時不必查完所有函式。跳板只是照格子跳，不判斷格子「空不空」。

#### 函式庫 8-3. 全域變數為什麼不能用這種「第一次用到才查」的方式，一定要載入時就把 `.got` 那格填好？

```
全域變數是用mov, mov就直接把記憶體位址存的值寫入了,沒有方式去call ld.so的程式碼
```

> **批改**：**對**。抓到：讀變數只是一條 `mov`，沒有程式碼可以攔下來先叫 `ld.so` 查；對照函式是先經過 PLT 跳板才有機會。小修：`mov` 是從記憶體**讀出**（GOT 那格的位址、再照位址讀值），不是「寫入」（跟 11-02、11-05 同一個小修）。
>
> **參考答案**【[第九節第 4 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#4-plt-存函式位址got-存變數位址嗎plt-是跳板以及延遲綁定)〈PLT 存函式位址、GOT 存變數位址嗎？PLT 是跳板，以及延遲綁定〉】核心關鍵：
>
> 1. 延遲綁定靠跳板：呼叫函式時一定先經過 PLT 這段程式碼，第一次才有機會轉去叫 `ld.so` 查。
> 2. 讀變數就是一條 `mov`（從 GOT 拿位址、再照位址讀），中間沒有程式碼可以攔下來「先去查」，所以 `.got` 裡變數那格一定要在載入時就填好。
>
> 詳細說明：如果 `.got` 那格沒填，`mov (%rax),…` 會直接拿檔案裡的 0 當位址去讀，當場 segfault。

---

### 函式庫 10. 共用的 `.so`：格子裡的位址與實體頁（10-26 追問新增）

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 10 題](../small-project/s1-07-libraries/quiz.md#10-共用的-so格子裡的位址與實體頁10-26-追問新增)（10-29 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-10-共用的-so格子裡的位址與實體頁10-26-追問新增)
>
> 本題只考 10-1、10-4；10-2、10-3 延到第 ③ 站（2026-10-31 使用者決定）。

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

```
一樣, 因爲libshape的程式碼是共用的

是執行的時候, ld.so根據需求單,載入libshape.so的時候,把libshape 映射到記憶體, 因此area的位址就是base+0x1119, 然後等
呼叫着呼叫calc的時候 第一次跳到.got.plt,ld.so再把area的位址填進去

libshape映射的基底+0x1119
```

> **批改**：**錯**。結論寫反了：兩個行程那格的數字**不一樣**。你後面自己寫出了公式「`libshape.so` 的載入基底 ＋ `0x1119`」，也寫對是 `ld.so` 在第一次呼叫時填的（這兩點對）；但兩個行程的載入基底不同（ASLR），所以算出來的虛擬位址不同。「程式碼是共用的」講的是**實體頁**（10-2 的 `Shared_Clean`），跟格子裡的**虛擬位址**是兩回事——同一個實體頁可以在兩個行程裡被映射到不同的虛擬位址。這正是 10-4 要考的觀念。11-05 是對的。
>
> **參考答案**【[第九節第 7 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#7-函式那邊plt-跳板共用gotplt-每個行程各一份)〈函式那邊：PLT 跳板共用、`.got.plt` 每個行程各一份〉、[第九節第 8 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#8-ldso-填進格子的是什麼這個行程裡的虛擬位址)〈`ld.so` 填進格子的是什麼：這個行程裡的虛擬位址〉】核心關鍵：
>
> 1. 不一樣。
> 2. 那格裝的是**這個行程裡的虛擬位址**：`libshape.so` 在這個行程的載入基底 ＋ `area` 在檔案裡的位置 `0x1119`（`.dynsym`，也就是 `R_X86_64_JUMP_SLOT` 那行的 `0x1119`）。
> 3. 兩個行程的載入基底不同（ASLR），所以數字不同。
> 4. （2026-11-05 改題後新增）是 **`ld.so`** 在這個行程**第一次呼叫 `area` 時**（延遲綁定）算出來、寫進那格的；連結時的 `ld` 做 `.so` 時還不知道基底，填不出這個數字。
>
> 詳細說明：`0x1119` 確實在做 `.so` 時就定了，但它只是「檔案內的位置」，還要加上基底；基底要到 `ld.so` 把檔案映射進來時才知道，每個行程不同。那格一共被寫兩次：載入時寫「基底 ＋ `0x1030`」，第一次呼叫時改成「基底 ＋ `0x1119`」。筆記第 7 章的 `q`、`r` 實測兩個行程的格子分別是 `0x7187194b9139`、`0x7125ada21139`。

#### 函式庫 10-4. 同學分別用 gdb 跑 `m` 和 `n`，`p area` 兩邊都印 `0x7ffff7fb7119`，他說「看吧，兩個行程的 `area` 在同一個位址」。這個推論哪裡有問題？

```
虛擬記憶體不代表實體記憶體的位址,兩個不同的虛擬記憶體也有可能在相同的實體位址上,用虛擬記憶體
不適合做這種推論
```

> **批改**：**對（改判，2026-11-12）**。改判說明：使用者指出題目只問「這個推論哪裡有問題」，根因是**不該拿虛擬位址做跨行程的推論**，gdb 關 ASLR 只是「為什麼數字剛好相同」，題目沒問。意見合理（照「題目沒明問的理由不扣分」），改判為對；核心關鍵改成只剩「虛擬位址只在自己的行程裡有意義，數字相同不代表同一個東西或實體頁」，gdb 關 ASLR 移到詳細說明（筆記同步）。作答「虛擬位址不代表實體位址……用虛擬位址不適合做這種推論」涵蓋這一點。小修：講明是「每個行程有自己的位址空間」，比只說「虛擬不代表實體」更直接。
>
> 原批改（大致對）：「虛擬位址相同不能推論是同一個東西，不同也可能是同一個實體頁」方向對。缺：**為什麼兩邊剛好印同一個數字**——gdb 預設關掉 ASLR，兩次載入基底一樣，所以是巧合（11-05 有寫到，這次掉了）。另外核心是「虛擬位址只在自己行程的位址空間有意義」：你寫的是反方向（不同虛擬可能同一實體），這題要的是正方向（相同虛擬不代表相同東西）。
>
> **參考答案**【[第九節第 9 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#9-虛擬位址怎麼變成實體位址核心準備頁表cpu-的-mmu-翻譯)〈虛擬位址怎麼變成實體位址：核心準備頁表，CPU 的 MMU 翻譯〉】核心關鍵：
>
> 1. 兩個行程各有自己的位址空間和頁表，虛擬位址只在自己的行程裡有意義；拿兩個行程的虛擬位址互相比較，數字一樣不代表是同一個東西或同一個實體頁（反過來，數字不同也可能是同一個實體頁，像 9-1）。
>
> 詳細說明：兩邊剛好印出同一個數字，是因為 gdb 預設關掉 ASLR，兩次的載入基底一樣，只是巧合（2026-11-12 依使用者意見從核心關鍵移到這裡）。要證明兩個行程用的是同一份實體記憶體，看 `smaps` 的 `Shared_Clean`、`Pss`（10-2）。一般程式拿不到實體位址：`/proc/self/pagemap` 沒有 `CAP_SYS_ADMIN` 時 PFN 會被遮成 0（筆記第 9 章 `pfn.c`）。

---

### 函式庫 13. `--as-needed`：讀到 `.so` 那一刻的清單

> 盒子 3｜過去的作答：[s1-07 quiz.md 第 13 題](../small-project/s1-07-libraries/quiz.md#13---as-needed讀到-so-那一刻的清單)（10-31 第一次作答）、[11-01 複習](./2026-11-01-函式庫-組語.md#函式庫-13---as-needed讀到-so-那一刻的清單)、[11-02 複習](./2026-11-02-函式庫-interp-C資料-字元-陣列-組語-組語二-多檔.md#函式庫-13---as-needed讀到-so-那一刻的清單)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#函式庫-13---as-needed讀到-so-那一刻的清單)

`libtxt.so` 由下面的 `case.c`、`space.c`、`trim.c` 做成；`main.c` 只呼叫 `trim`，`none.c` 什麼都不呼叫。(1) 用 `gcc -Wall -L. -ltxt main.c -o app_bad`（`-ltxt` 寫在 `main.c` 前面）連結時，`gcc -v` 顯示 gcc 交給 `ld` 的順序是 `Scrt1.o crti.o crtbeginS.o … -ltxt <main.c 的 .o> … -lc …`。讀到 `-ltxt` 那一刻，「還沒找到定義的符號」清單是空的嗎？裡面有 `trim` 嗎？為什麼？(2) 預設下 `gcc -Wall -L. -ltxt main.c -o app_bad` 失敗；把 `-Wl,--no-as-needed` 放在 `-ltxt` 前面（`gcc -Wall -L. -Wl,--no-as-needed -ltxt main.c -o app_no`）就成功。讀到 `libtxt.so` 時兩種模式各做了什麼？`main.o` 要的 `trim` 最後是怎麼被解決的——是 `libtxt.so` 把 `trim` 加進了清單嗎？(3) `none.c` 用 `gcc -Wall none.c -L. -Wl,--no-as-needed -ltxt -o none_no` 和 `gcc -Wall none.c -L. -ltxt -o none_as` 各連結一次，`readelf -d` 的 `NEEDED` 會差在哪？Ubuntu 為什麼預設開 `--as-needed`？(4) 把 `libtxt.so` 換成同樣三個 `.o` 做成的 `libtxt.a`（並刪掉 `libtxt.so`），`gcc -Wall -L. -Wl,--no-as-needed -ltxt main.c -o app_a` 會成功嗎？為什麼？

```c
/* case.c */
void to_upper_str(char *s) { for (; *s; s++) if (*s >= 'a' && *s <= 'z') *s -= 32; }
void to_lower_str(char *s) { for (; *s; s++) if (*s >= 'A' && *s <= 'Z') *s += 32; }
```
```c
/* space.c */
int is_space(char c) { return c == ' ' || c == '\t' || c == '\n'; }
```
```c
/* trim.c */
int is_space(char c);

char *trim(char *s)
{
    while (is_space(*s))
        s++;
    return s;
}
```
```c
/* main.c */
#include <stdio.h>

char *trim(char *s);

int main(void)
{
    char buf[] = "   hello";
    printf("[%s]\n", trim(buf));
    return 0;
}
```
```c
/* none.c */
int main(void)
{
    return 0;            /* 完全不呼叫 libtxt 的函式 */
}
```
做 `.so`：`gcc -Wall -fPIC -shared case.c space.c trim.c -o libtxt.so`；做 `.a`：`gcc -Wall -c case.c space.c trim.c && ar rcs libtxt.a case.o space.o trim.o && rm libtxt.so`（檔案都在 [`examples/asneeded/`](../small-project/s1-07-libraries/examples/asneeded/)）。啟動檔 `Scrt1.o` 未定義的符號可以用 `nm -u $(gcc -print-file-name=Scrt1.o)` 看。

#### 函式庫 13-1. 用 `gcc -Wall -L. -ltxt main.c -o app_bad`（`-ltxt` 寫在 `main.c` 前面）連結時，`gcc -v` 顯示 gcc 交給 `ld` 的順序是 `Scrt1.o crti.o crtbeginS.o … -ltxt <main.c 的 .o> … -lc …`。讀到 `-ltxt` 那一刻，「還沒找到定義的符號」清單是空的嗎？裡面有 `trim` 嗎？為什麼？

```
不是空的
裏面沒有trim
因爲還沒有讀到main.o
```

> **批改**：**對（對話補答）**。不是空的、沒有 `trim`、因為 `main.o` 還沒讀，都對；作答沒寫為什麼不是空的，對話中補答「`Scrt1.o`、`crti.o`、`crtbeginS.o` 已經讀過了」→ 判對。小修：要說的是它們帶進來的**未定義符號**（例如 `Scrt1.o` 要的 `main`、`__libc_start_main`），不是「它們的符號清單」。
>
> **參考答案**【[第九節第 15 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#15-ld-還沒讀到-maino怎麼知道誰需要什麼未定義符號清單與---as-needed)〈`ld` 還沒讀到 `main.o`，怎麼知道誰需要什麼〉】核心關鍵：
>
> 1. **不是空的**：`-ltxt` 前面的啟動檔已經讀過，`Scrt1.o` 帶進 `main`、`__libc_start_main` 等未定義符號。
> 2. **沒有 `trim`**：需要 `trim` 的是 `main.c` 的 `.o`，它排在 `-ltxt` 後面、還沒讀到；`ld` 由左往右、不往後看，只用此刻的清單做決定。
>
> 詳細說明：`nm -u $(gcc -print-file-name=Scrt1.o)` 列出 `U _GLOBAL_OFFSET_TABLE_`、`U __libc_start_main`、`U main`；`crtbeginS.o` 另外帶進 `U __TMC_END__`（`w` 開頭的是弱符號，找不到也不算錯）。所以正文第二節說「這時清單裡沒有 `calc_add`」，不是嚴格意義的空清單。

#### 函式庫 13-2. 預設下 `gcc -Wall -L. -ltxt main.c -o app_bad` 失敗；把 `-Wl,--no-as-needed` 放在 `-ltxt` 前面（`gcc -Wall -L. -Wl,--no-as-needed -ltxt main.c -o app_no`）就成功。讀到 `libtxt.so` 時兩種模式各做了什麼？`main.o` 要的 `trim` 最後是怎麼被解決的——是 `libtxt.so` 把 `trim` 加進了清單嗎？

```
--no-as-needed: 不管讀到的當下有沒有被需要都寫入需求單
--as-needed: 讀到的當下,在未定義的符號清單找到需要自己,才能被寫入需求單

不是, 是-ltxt沒有被丟棄,而是被記憶起來了,所以trim需求一出現就立刻被解決了
```

> **批改**：**對**。抓到：`--as-needed` 讀到時沒人需要就丟掉、`--no-as-needed` 一律留下記進 `NEEDED`；`trim` 是讀到 `main.o` 時用記住的 `libtxt.so` 定義當場解決，不是 `.so` 把 `trim` 加進清單。小修：`--as-needed` 那邊把後果講完（之後 `main.o` 要 `trim` 沒人提供 → `undefined reference`）。
>
> **參考答案**【[第九節第 15 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#15-ld-還沒讀到-maino怎麼知道誰需要什麼未定義符號清單與---as-needed)〈`ld` 還沒讀到 `main.o`，怎麼知道誰需要什麼〉】核心關鍵：
>
> 1. `--as-needed`（預設）：讀到 `libtxt.so` 時看此刻的清單，沒人需要它的符號 → 整個丟掉、不記進 `NEEDED`；後面 `main.o` 要 `trim` 時沒人提供 → `undefined reference`。
> 2. `--no-as-needed`：不看清單，一律留下、記進 `NEEDED`，並**記住它提供的定義**。
> 3. `trim` 是讀到 `main.o` 時，`ld` 用已經記住的 `libtxt.so` 定義當場解決的；不是 `libtxt.so` 把 `trim` 加進清單——清單只放「還沒找到定義的符號」，`.so` 提供的是定義。
>
> 詳細說明：`nm -D --defined-only libtxt.so` 看得到它提供的四個定義：`is_space`、`to_lower_str`、`to_upper_str`、`trim`。`.so` 本來就有「先記住、後面再用」的能力，順序問題完全是 `--as-needed` 在那一刻「丟掉」造成的。實測：`gcc -Wall -L. -Wl,--no-as-needed -ltxt main.c -o app_no` 成功，`LD_LIBRARY_PATH=. ./app_no` 印 `[hello]`，`readelf -d app_no` 有 `libtxt.so` 與 `libc.so.6` 兩個 `NEEDED`。

#### 函式庫 13-3. `none.c` 用 `gcc -Wall none.c -L. -Wl,--no-as-needed -ltxt -o none_no` 和 `gcc -Wall none.c -L. -ltxt -o none_as` 各連結一次，`readelf -d` 的 `NEEDED` 會差在哪？Ubuntu 為什麼預設開 `--as-needed`？

```
1. 差在none_no的需求單看得到libtxt, 而none_as沒有, 原因前面的題目都有了,而且你只問差在哪
2. 有需要的纔開需求單,避免沒用到的也加入,導致不必要的工作.
```

> **批改**：**對**。抓到：`none_no` 有 `NEEDED libtxt.so`、`none_as` 沒有；沒用到的不記進需求單。小修：「不必要的工作」要具體：執行時 `ld.so` 得多找、多載入一個 `.so`，別台機器沒有它就跑不起來（11-05 也提過）。（第一句的意思你是對的，題目只問差在哪；但差別也可以把兩邊都有的 `libc.so.6` 寫出來，讀的人比較清楚。）
>
> **參考答案**【[第九節第 15 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#15-ld-還沒讀到-maino怎麼知道誰需要什麼未定義符號清單與---as-needed)〈`ld` 還沒讀到 `main.o`，怎麼知道誰需要什麼〉】核心關鍵：
>
> 1. `none_no` 有 `libtxt.so` 與 `libc.so.6` 兩個 `NEEDED`；`none_as` 只有 `libc.so.6`。
> 2. `--no-as-needed` 讓用不到的 `.so` 也記進 `NEEDED`，執行時 `ld.so` 就得多找、多載入一個；`--as-needed` 讓沒用到的自動消失。
>
> 詳細說明：多出來的 `NEEDED` 不只是浪費：換到沒裝 `libtxt.so` 的機器，`ld.so` 找不到它，程式會整個跑不起來，即使根本沒用到。建置系統常把一長串 `-l` 套到每個程式上，`--as-needed` 讓沒用到的自動消失；代價就是 `-l` 一定要寫在用到它的檔案後面。

#### 函式庫 13-4. 把 `libtxt.so` 換成同樣三個 `.o` 做成的 `libtxt.a`（並刪掉 `libtxt.so`），`gcc -Wall -L. -Wl,--no-as-needed -ltxt main.c -o app_a` 會成功嗎？為什麼？

```
不會
--no-as-needed只有.so才能用, .a還是按照看到的當下有沒有被需要,沒有就是丟棄
```

> **批改**：**對**。抓到：不會成功；`--no-as-needed` 只管 `.so`，`.a` 照樣只拉此刻清單需要的成員。小修：`.a` 不叫「丟棄」，是「一個成員都不拉、也不記」（跟 2-2 同一個用詞）。
>
> **參考答案**【[第九節第 15 章](../html/c/靜態與動態函式庫-ar與.a、-fPIC與.so、執行時怎麼找到.so.html#15-ld-還沒讀到-maino怎麼知道誰需要什麼未定義符號清單與---as-needed)〈`ld` 還沒讀到 `main.o`，怎麼知道誰需要什麼〉】核心關鍵：
>
> 1. **不會成功**：`undefined reference to 'trim'`。
> 2. `--as-needed`／`--no-as-needed` 只管 `.so`；`.a` 讀到時只拉此刻清單需要的成員，此刻清單沒有 `trim` → 一個都不拉、也不記，之後不回頭。
>
> 詳細說明：`.a` 的順序問題不管加什麼選項都存在，只能把 `-ltxt` 寫在 `main.c` 後面，或用 `--start-group … --end-group` 讓群組反覆掃（正文第二節）。`rm libtxt.so` 是因為 `-ltxt` 會先找 `.so`（正文第三節）。

---

## 陣列：[陣列、字串與指標運算-C不檢查邊界與用gdb找segfault](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html)

### 陣列 2. 陣列傳進函式之後

> 盒子 3｜過去的作答：[s1-03 quiz.md 第 2 題](../small-project/s1-03-arrays-pointers/quiz.md#2-1-int-a10-在-main-裡-sizeof-a-是-40傳進-void-fint-a-之後-sizeof-a-變成-8為什麼)、[10-09 複習](./2026-10-09-陣列-gcc-GNU-C資料-interp-ELF.md)、[10-16 複習](./2026-10-16-interp-ELF-gcc-GNU-陣列-C資料.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-29 複習](./2026-10-29-hello-GNU-objdump-陣列-組語.md#陣列-2-陣列傳進函式之後)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#陣列-2-陣列傳進函式之後)

**題目用到的程式**：筆記[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)的 `decay.c`（筆記用 `int a[5]`，題目用 `int a[10]`，道理相同）：

```c
#include <stdio.h>

void show(int a[])
{
    printf("函式裡 sizeof a = %zu\n", sizeof a);
}

int main(void)
{
    int a[5] = {0};
    int *p = a;

    printf("main 裡 sizeof a = %zu, sizeof p = %zu\n", sizeof a, sizeof p);
    show(a);
    printf("a      = %p   a + 1  = %p\n", (void *)a, (void *)(a + 1));
    printf("&a     = %p   &a + 1 = %p\n", (void *)&a, (void *)(&a + 1));
    return 0;
}
```

```sh
$ gcc -Wall -Wextra -g -O0 -o decay decay.c
$ ./decay
```

#### 陣列 2-1. `int a[10];` 在 `main` 裡 `sizeof a` 是 40，傳進 `void f(int a[])` 之後 `sizeof a` 變成 8。為什麼？

```
main: sizeof a 這裏沒有退化稱int *, 他還是int [10]的陣列,也就是40byte
f: 這裏的a就是int*所以是8byte
```

> **批改**：**對**。抓到：`main` 裡 `sizeof a` 不退化、量整個 `int[10]` ＝ 40；參數 `int a[]` 其實是 `int *`，8 byte。11-05 把 `sizeof a` 說成量 `int (*)[10]` 的錯這次改對了。小修：「退化稱」是「退化成」的筆誤。
>
> **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉、〈`a` 和 `&a`：位址一樣，型別不一樣〉】（2026-10-09 改寫成核心關鍵格式）
>
> 核心關鍵：
> - `sizeof` 為什麼變 8：
>   1. 在 `main` 裡，`sizeof a` 是「陣列名稱不退化」的例外，量的是整個陣列：10 × 4 = 40 byte。
>   2. 參數寫成 `int a[]` 其實就是 `int *a`，`f(a)` 傳過去的只是 `a[0]` 的位址，所以 `f` 裡的 `sizeof a` 是指標的 8 byte。
> - 對函式設計的影響：
>   1. 函式不知道陣列多長，**長度一定要另外當參數傳**（例如 `long sum(int *p, int n)`）。
> - `a` 和 `&a`：
>   1. 位址相同，但指的東西不同：`a` 退化成指向第一個元素（`int`）的指標，`&a` 是指向**整個陣列**的指標。
>   2. 所以 `a + 1` 走 4 byte（一個 `int`），`&a + 1` 走 40 byte（一整個陣列）。
>
> 詳細說明：gcc 對這種寫法有 `-Wsizeof-array-argument` 警告。呼叫端用 `sizeof a / sizeof a[0]` 算長度，標準函式庫的 `memcpy`、`read` 也是這樣設計的；字串是例外，靠結尾的 `\0`。用型別的話說，`a` 是 `int *`，`&a` 是 `int (*)[10]`（2026-10-16 改判後從核心關鍵移到這裡：題目沒要求寫出型別）；括號讓 `*` 先跟名字結合，宣告變數時寫成 `int (*p)[10] = &a;`；沒有括號的 `int *[10]` 是「10 個 `int *` 組成的陣列」。

#### 陣列 2-2. 這件事對「怎麼設計接收陣列的函式」有什麼影響？

> 題目：這件事（陣列傳進函式之後 `sizeof a` 從 40 變成 8）對「怎麼設計接收陣列的函式」有什麼影響？

```
函式要多提供陣列長度的參數,纔有完整的陣列信息
```

> **批改**：**對**。抓到：函式只拿到指標，長度要另外當參數傳。
>
> **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉、〈`a` 和 `&a`：位址一樣，型別不一樣〉】（2026-10-09 改寫成核心關鍵格式）
>
> 核心關鍵：
> - `sizeof` 為什麼變 8：
>   1. 在 `main` 裡，`sizeof a` 是「陣列名稱不退化」的例外，量的是整個陣列：10 × 4 = 40 byte。
>   2. 參數寫成 `int a[]` 其實就是 `int *a`，`f(a)` 傳過去的只是 `a[0]` 的位址，所以 `f` 裡的 `sizeof a` 是指標的 8 byte。
> - 對函式設計的影響：
>   1. 函式不知道陣列多長，**長度一定要另外當參數傳**（例如 `long sum(int *p, int n)`）。
> - `a` 和 `&a`：
>   1. 位址相同，但指的東西不同：`a` 退化成指向第一個元素（`int`）的指標，`&a` 是指向**整個陣列**的指標。
>   2. 所以 `a + 1` 走 4 byte（一個 `int`），`&a + 1` 走 40 byte（一整個陣列）。
>
> 詳細說明：gcc 對這種寫法有 `-Wsizeof-array-argument` 警告。呼叫端用 `sizeof a / sizeof a[0]` 算長度，標準函式庫的 `memcpy`、`read` 也是這樣設計的；字串是例外，靠結尾的 `\0`。用型別的話說，`a` 是 `int *`，`&a` 是 `int (*)[10]`（2026-10-16 改判後從核心關鍵移到這裡：題目沒要求寫出型別）；括號讓 `*` 先跟名字結合，宣告變數時寫成 `int (*p)[10] = &a;`；沒有括號的 `int *[10]` 是「10 個 `int *` 組成的陣列」。

#### 陣列 2-3. `a` 和 `&a` 印出來的位址一樣，它們差在哪裡？

> 題目：`a` 和 `&a` 印出來的位址一樣，它們差在哪裡？（`int a[10];`）

```
a 是 int*, 他每位移一格就是4byte

&a 指的是這個陣列的位址,他的類別是 int (*) [10] , 他位移一格就是40byte
```

> **批改**：**對**。抓到：`a` 退化成 `int *`、+1 走 4 byte；`&a` 是 `int (*)[10]`、+1 走 40 byte。
>
> **參考答案**【[第三節](../html/c/陣列、字串與指標運算-C不檢查邊界與用gdb找segfault.html#三陣列名稱什麼時候變成指標什麼時候不會)〈函式參數寫成 `int a[]`，其實就是 `int *a`〉、〈`a` 和 `&a`：位址一樣，型別不一樣〉】（2026-10-09 改寫成核心關鍵格式）
>
> 核心關鍵：
> - `sizeof` 為什麼變 8：
>   1. 在 `main` 裡，`sizeof a` 是「陣列名稱不退化」的例外，量的是整個陣列：10 × 4 = 40 byte。
>   2. 參數寫成 `int a[]` 其實就是 `int *a`，`f(a)` 傳過去的只是 `a[0]` 的位址，所以 `f` 裡的 `sizeof a` 是指標的 8 byte。
> - 對函式設計的影響：
>   1. 函式不知道陣列多長，**長度一定要另外當參數傳**（例如 `long sum(int *p, int n)`）。
> - `a` 和 `&a`：
>   1. 位址相同，但指的東西不同：`a` 退化成指向第一個元素（`int`）的指標，`&a` 是指向**整個陣列**的指標。
>   2. 所以 `a + 1` 走 4 byte（一個 `int`），`&a + 1` 走 40 byte（一整個陣列）。
>
> 詳細說明：gcc 對這種寫法有 `-Wsizeof-array-argument` 警告。呼叫端用 `sizeof a / sizeof a[0]` 算長度，標準函式庫的 `memcpy`、`read` 也是這樣設計的；字串是例外，靠結尾的 `\0`。用型別的話說，`a` 是 `int *`，`&a` 是 `int (*)[10]`（2026-10-16 改判後從核心關鍵移到這裡：題目沒要求寫出型別）；括號讓 `*` 先跟名字結合，宣告變數時寫成 `int (*p)[10] = &a;`；沒有括號的 `int *[10]` 是「10 個 `int *` 組成的陣列」。

---

## objdump：[objdump能不能代替ldd找依賴庫-需求單與實際載入](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html)

### objdump 3. 一支程式連結時用了 `-L./lib -lfoo`，編譯成功；執行時卻出現 `error while loading shared libraries: libfoo.so`。用「連結時」與「執行時」分別是誰在找檔案，解釋為什麼連結找得到、執行卻找不到。這時 `objdump -p` 與 `ldd` 各會顯示什麼？

> 盒子 3｜過去的作答：[s1-01 quiz.md 第 3 題](../small-project/s1-01-hello-compile/quiz.md#3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)、[10-04 複習](./2026-10-04-字元-C資料-objdump-hello-ELF.md)、[10-08 複習](./2026-10-08-字元-C資料-objdump-hello-ELF-陣列.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-20 複習](./2026-10-20-C資料-objdump-字元-陣列-gcc.md)、[10-23 複習](./2026-10-23-大複習-hello-gcc-GNU-interp-ELF-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-26 複習](./2026-10-26-hello-GNU-interp-objdump-C資料-字元-陣列-組語-組語二-多檔.md)、[10-29 複習](./2026-10-29-hello-GNU-objdump-陣列-組語.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)、[11-05 複習](./2026-11-05-函式庫-C資料-hello-GNU-objdump-陣列-組語.md#objdump-3-一支程式連結時用了--llib--lfoo編譯成功執行時卻出現-error-while-loading-shared-libraries-libfooso用連結時與執行時分別是誰在找檔案解釋為什麼連結找得到執行卻找不到這時-objdump--p-與-ldd-各會顯示什麼)

```
執行時: 是ld.so再找,從預設的依賴目錄找,但libfoo不再這些目錄,所以找不到,(dynamic section只有libfoo的名字)
連接時:是ld再找,libfoo的目錄就在命令行,所以ld可以找到
objdmp -p 顯示他的需求單,也就是直接要載入的.so
ldd顯示linux虛擬庫, interpreter路徑, 直接的.so 與這些.so他們的.so
```

> **批改**：**對（改判，2026-11-12）**。改判說明：使用者指出原題「這時 `objdump -p` 與 `ldd` 各會顯示什麼」容易讀成「列出兩者平常顯示的項目」，題目沒明問「哪一個看得出找不到」；照「核心關鍵要求的每一點，題目都要明確問到」，意見合理，改判為對。筆記〈自我測驗〉第 3 題已改成明問「哪一個看得出 `libfoo.so` 找不到，為什麼」。（使用者一度指定直接升到盒子 5，隨後更正為照規則升到盒子 4。）
>
> 原批改（大致對）：連結時 `ld` 照命令列的 `-L./lib` 找到、執行時 `ld.so` 只拿到名字（dynamic section 只有 `libfoo` 的名字）找不到，對；`objdump -p` 顯示需求單也對。缺：**這時 `ldd` 顯示 `libfoo.so => not found`**——你寫的是 `ldd` 平常會列的東西（vdso、interpreter、間接依賴），題目問的是「這時」。**跟 10-26、11-05 缺在同一處（第三次）**。另外「再找」是「在找」的筆誤。
>
> **參考答案**【[第四節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#四找不到函式庫時兩者各看到什麼)、[第二節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#二為什麼會差這麼多兩者看的是不同時間點)】（2026-10-11 改寫成核心關鍵格式）
>
> 核心關鍵：
> 1. 連結時是 **`ld`** 在找：照 `-L./lib` 找到 `libfoo.so`，在執行檔寫下 `NEEDED libfoo.so`，**只有名字、沒有路徑**。
> 2. 執行時是**動態載入器**在找：它不知道當初的 `-L`，只找自己的預設路徑（加上 `LD_LIBRARY_PATH` 等），所以找不到。
> 3. `objdump -p` 照樣列出 `NEEDED libfoo.so`（只讀需求單，看不出問題）；`ldd` 請載入器實際找一次，所以會**報出 `libfoo.so` 找不到**（實際印 `libfoo.so => not found`，字面不用背，講出「`ldd` 會顯示找不到」就算答到）。
>
> 詳細說明：執行時找函式庫的是 `ld-linux-x86-64.so.2`，搜尋順序是：執行檔裡的 `RUNPATH`、`LD_LIBRARY_PATH`、`/etc/ld.so.cache`、預設目錄（`/lib`、`/usr/lib`）。修法是在連結時加 `-Wl,-rpath,…` 把路徑寫進執行檔（這時才真的有路徑進 dynamic section，記成 `RUNPATH`），或執行時設 `LD_LIBRARY_PATH`。`error while loading shared libraries` 是載入器在真正執行時發出的；`ldd` 是請載入器「找一次、印結果」，找不到的就標 `not found`，兩者是同一件事的兩種呈現。

---

### objdump 2. `ldd` 是怎麼得到依賴清單的？從這個機制解釋：為什麼對來路不明的執行檔用 `ldd` 有風險，`objdump -p` 卻沒有？

> 盒子 4｜過去的作答：[s1-01 quiz.md 第 2 題](../small-project/s1-01-hello-compile/quiz.md#2-ldd-是怎麼得到依賴清單的從這個機制解釋為什麼對來路不明的執行檔用-ldd-有風險objdump--p-卻沒有)、[10-07 複習](./2026-10-07-GNU-C資料-hello-objdump-字元.md)、[10-11 複習](./2026-10-11-字元-C資料-objdump-GNU-陣列.md)、[10-22 複習](./2026-10-22-組語-C資料-objdump-字元-陣列.md)、[10-29 複習](./2026-10-29-hello-GNU-objdump-陣列-組語.md#objdump-2-ldd-是怎麼得到依賴清單的從這個機制解釋為什麼對來路不明的執行檔用-ldd-有風險objdump--p-卻沒有)

```
用預設的interpreter去載入.so,但不跳入start.
舊版的ldd是用執行檔指定的interpreter去找.so,如果interpreter是攻擊程式,就會被執行
objdump -p 只是去看執行檔的dynamic section
```

> **批改**：**對**。抓到：`ldd` 讓載入器實際處理這支程式、載入依賴但不進程式本體；舊版 `ldd` 用執行檔的 `INTERP` 指定的載入器，攻擊者可以把它換成自己的程式；`objdump -p` 只讀 dynamic section、不啟動任何東西。小修：「預設的 interpreter」是本機 glibc 2.39 的作法；你不一定知道眼前的 `ldd` 是哪一種，所以兩種都要防。
>
> **參考答案**【[第三節](../html/c/objdump能不能代替ldd找依賴庫-需求單與實際載入.html#三ldd-會執行東西這是它的代價)】（2026-10-11 改寫成核心關鍵格式）
>
> 核心關鍵：
> 1. `ldd` 讓動態載入器實際處理這支程式：載入器照常找、載入全部依賴（含間接依賴），在進 `main` 前停下來印清單。
> 2. 風險：`ldd` 要讓載入器真的去處理這個檔案。有些版本的 `ldd`（上游 glibc 2.27 以前）直接執行程式，這時載入器由檔案的 `INTERP` 決定，攻擊者可以寫成自己的程式，跑 `ldd` 就執行了它；你不一定知道眼前的 `ldd` 是哪一種。（2026-10-24 修正：原本寫成所有 `ldd` 都照 `INTERP` 啟動；本機 glibc 2.39 的 `ldd` 只用自己清單裡的本機載入器，見第三節〈本機的 `ldd` 到底會不會照 `INTERP` 啟動載入器？〉）
> 3. `objdump -p` 只讀檔案裡的 `NEEDED`，不啟動任何東西。
>
> 詳細說明：`grep -n LD_TRACE /usr/bin/ldd` 可以看到腳本裡的 `LD_TRACE_LOADED_OBJECTS=1`；直接設這個變數跑程式（`LD_TRACE_LOADED_OBJECTS=1 /usr/bin/curl`）會得到跟 `ldd` 一樣的清單。所以對來路不明的檔案要看依賴，用 `objdump -p` 或 `readelf -d`。

---
