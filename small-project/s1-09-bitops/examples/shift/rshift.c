/* rshift.c：有號右移、無號右移、除以 2 的差別 */
#include <stdio.h>

int sar1(int x)
{
	return x >> 1;
}

unsigned int shr1(unsigned int x)
{
	return x >> 1;
}

int div2(int x)
{
	return x / 2;
}

int main(void)
{
	int xs[] = { 8, 7, -8, -7, -1 };

	for (int i = 0; i < 5; i++) {
		int x = xs[i];

		printf("x = %2d  x >> 1 = %2d  x / 2 = %2d  (unsigned)x >> 1 = %u\n",
		       x, sar1(x), div2(x), shr1((unsigned int)x));
	}
	return 0;
}
