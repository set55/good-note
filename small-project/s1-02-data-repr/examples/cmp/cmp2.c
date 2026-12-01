#include <stdio.h>

int main(void)
{
	short a = -1;
	unsigned short b = 1;

	int c = -1;
	unsigned int d = 1;

	long e = -1;
	unsigned int f = 1;

	printf("a < b: %d\n", a < b);
	printf("c < d: %d\n", c < d);
	printf("e < f: %d\n", e < f);
	return 0;
}
