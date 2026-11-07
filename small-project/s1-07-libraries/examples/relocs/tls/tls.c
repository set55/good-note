/* tls.c：執行緒區域變數（__thread），看 TLS 存取模型各用哪種重定位 */
__thread int mine = 1;          /* 這個檔案定義、別人也看得到的 TLS 變數 */
static __thread int hidden = 2; /* 只有這個檔案看得到的 TLS 變數 */
extern __thread int theirs;     /* 別的檔案（或 .so）定義的 TLS 變數 */

int get_mine(void)    { return mine; }
int bump_hidden(void) { return ++hidden; }   /* 有寫入，編譯器才不會把它當常數 */
int get_theirs(void)  { return theirs; }
