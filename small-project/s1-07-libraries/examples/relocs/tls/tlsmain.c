/* tlsmain.c：主程式讀 .so 裡的 TLS 變數 mine */
#include <stdio.h>

extern __thread int mine;
int get_theirs(void);

int main(void)
{
	printf("%d %d\n", mine, get_theirs());
	return 0;
}
