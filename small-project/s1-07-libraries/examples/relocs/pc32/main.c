/* main.c：讀別的檔案的 counter，看 R_X86_64_PC32 最後填了什麼 */
#include <stdio.h>

extern int counter;          /* 定義在 counter.c */

int main(void)
{
	printf("%d\n", counter);
	return 0;
}
