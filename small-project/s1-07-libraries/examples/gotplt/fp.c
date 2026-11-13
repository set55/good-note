/* fp.c：取函式的位址，存進函式指標再呼叫 */
#include <stdio.h>

int main(void)
{
	int (*f)(const char *) = puts;	/* 取函式的位址 */

	f("via pointer");
	return 0;
}
