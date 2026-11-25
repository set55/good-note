#include <stdlib.h>

int main(void)
{
	char *a = malloc(10);

	a[12] = 1;	/* 越界：只要了 10 byte，但還在 glibc 給的 24 byte 裡 */
	free(a);
	return 0;
}
