/* add.c */
#include <stdio.h>
#include <limits.h>

__attribute__((noinline)) int wraps(int x, int y)
{
	int sum = x + y;

	return sum < x;
}

int main(void)
{
	volatile int big = INT_MAX;

	printf("%d %d\n", wraps(big, 1), wraps(5, -3));
	return 0;
}
