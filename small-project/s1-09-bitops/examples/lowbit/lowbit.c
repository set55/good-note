/* lowbit.c：x & (x - 1) 清掉最低的 1；x & -x 只留最低的 1 */
#include <stdio.h>

static void bin8(unsigned int v)
{
	for (int i = 7; i >= 0; i--)
		putchar((v >> i) & 1 ? '1' : '0');
}

int main(void)
{
	unsigned int xs[] = { 12, 40, 8, 1, 0 };

	for (int i = 0; i < 5; i++) {
		unsigned int x = xs[i];

		printf("x=%2u  x  =", x); bin8(x);
		printf("  x-1="); bin8(x - 1);
		printf("  x&(x-1)="); bin8(x & (x - 1));
		printf("  -x="); bin8(-x);
		printf("  x&-x="); bin8(x & -x);
		printf("  pow2=%s\n", x && !(x & (x - 1)) ? "yes" : "no");
	}
	return 0;
}
