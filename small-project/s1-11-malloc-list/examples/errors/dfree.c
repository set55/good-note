#include <stdlib.h>

int main(void)
{
	char *p = malloc(32);
	char *alias = p;

	free(p);
	free(alias);			/* 同一塊 free 兩次 */
	return 0;
}
