#include <stdio.h>
#include <string.h>

static void dump(const char *label, const char *p, size_t n)
{
	printf("%-8s", label);
	for (size_t i = 0; i < n; i++)
		printf(" %02x", (unsigned char)p[i]);
	printf("\n");
}

int main(void)
{
	char a[8], b[8];

	memset(a, 'X', sizeof(a));
	memset(b, 'X', sizeof(b));

	strncpy(a, "hi", sizeof(a));
	strncpy(b, "kernel-dev", sizeof(b));

	dump("a:", a, sizeof(a));
	dump("b:", b, sizeof(b));
	printf("strnlen(b, 8) = %zu\n", strnlen(b, sizeof(b)));
	return 0;
}
