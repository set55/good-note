/* lib.c：做成 libdyn.so，看動態重定位（ld.so 載入時才填的洞） */
#include <stdio.h>

int shared_var = 7;                 /* 給主程式用的變數 */
static int local_var = 1;           /* 只有這個檔案看得到 */

int *p_local = &local_var;          /* 存「自己檔案裡」的位址 */
int *p_shared = &shared_var;        /* 存「可能被別人蓋掉」的符號的位址 */

int read_shared(void) { return shared_var; } /* 經 GOT 讀 */

void hello(void) { puts("hello from lib"); } /* 呼叫 libc 的 puts */
