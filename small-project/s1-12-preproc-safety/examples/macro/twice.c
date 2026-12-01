#include <stdio.h>

#define MAX(a, b)	((a) > (b) ? (a) : (b))

static int calls;

static int next(void)
{
	calls++;
	return calls * 10;
}

int main(void)
{
	int i = 5, j = 3;
	int m = MAX(i++, j);

	printf("m = %d, i = %d\n", m, i);

	m = MAX(next(), 5);
	printf("m = %d, calls = %d\n", m, calls);
	return 0;
}
