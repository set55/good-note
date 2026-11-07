/* use.c：同一份程式，用不同的 gcc 選項編，看重定位類型怎麼變 */
extern int g;            /* 別的檔案定義的變數 */
extern int arr[];        /* 別的檔案定義的陣列 */
extern void f(void);     /* 別的檔案定義的函式 */

int *gp = &g;            /* 資料裡放一個位址 */

int read_g(void)  { return g; }        /* 讀變數的值 */
int *addr_g(void) { return &g; }       /* 拿變數的位址 */
int index_arr(long i) { return arr[i]; } /* 用索引讀陣列 */
void call_f(void) { f(); }             /* 呼叫函式 */
