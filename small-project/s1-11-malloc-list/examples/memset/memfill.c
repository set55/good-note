/* memfill.c：memset 一次填一個 byte；填 0 以外的值、指標的 sizeof */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void show(const char *what, const int *a)
{
	printf("%-24s %d %d %d %d  (a[0] = %#x)\n", what, a[0], a[1], a[2], a[3],
	       (unsigned int)a[0]);
}

int main(void)
{
	int a[4];
	double d[2];
	int *ptrs[2];
	char *p = malloc(16);

	if (!p)
		return 1;

	memset(a, 0, sizeof(a));
	show("memset(a, 0, ...)", a);
	memset(a, 1, sizeof(a));
	show("memset(a, 1, ...)", a);
	memset(a, -1, sizeof(a));
	show("memset(a, -1, ...)", a);
	memset(a, 0x1ff, sizeof(a));
	show("memset(a, 0x1ff, ...)", a);
	memset(a, 0, 2 * sizeof(a[0]));
	show("memset(a, 0, 2 * 4)", a);

	memset(d, 0, sizeof(d));
	memset(ptrs, 0, sizeof(ptrs));
	printf("double 全 0 byte = %g，指標全 0 byte == NULL：%d\n", d[0], ptrs[0] == NULL);

	memset(p, '.', 16);
	memset(p, 'A', sizeof(p));	/* 錯：sizeof(p) 是指標的大小 */
	printf("sizeof(p) = %zu，p = %.16s\n", sizeof(p), p);

	free(p);
	return 0;
}
