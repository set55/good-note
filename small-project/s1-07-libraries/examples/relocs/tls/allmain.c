/* allmain.c：把 tls.c、theirs.c 全部連進同一個執行檔，看連結器把 TLS 存取「放鬆」 */
int get_mine(void);
int bump_hidden(void);
int get_theirs(void);

int main(void)
{
	return get_mine() + bump_hidden() + get_theirs();   /* 1 + 3 + 3 = 7 */
}
