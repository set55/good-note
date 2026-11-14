#include <stdio.h>

__attribute__((noinline)) int divv(int a, int b)
{
	return a / b;
}

__attribute__((noinline)) int modv(int a, int b)
{
	return a % b;
}

int main(void)
{
	int xs[] = { 7, -7 };

	for (int i = 0; i < 2; i++) {
		int a = xs[i];

		printf("a = %2d  a / 2 = %2d  a %% 2 = %2d  (a / 2) * 2 + a %% 2 = %2d  a >> 1 = %2d\n",
		       a, divv(a, 2), modv(a, 2), divv(a, 2) * 2 + modv(a, 2), a >> 1);
	}
	return 0;
}
