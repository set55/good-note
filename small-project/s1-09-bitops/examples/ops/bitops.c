/* bitops.c：六個位元運算子，結果印成二進位 */
#include <stdio.h>

/* 把 x 的低 n 個位元印成 0／1，高位在左 */
static void print_bits(unsigned int x, int n)
{
	for (int i = n - 1; i >= 0; i--)
		putchar((x >> i) & 1 ? '1' : '0');
}

static void show(const char *expr, unsigned int v)
{
	printf("%-7s = ", expr);
	print_bits(v, 8);
	printf("  (0x%x, %u)\n", v, v);
}

int main(void)
{
	unsigned int a = 0xC;	/* 1100 */
	unsigned int b = 0xA;	/* 1010 */

	show("a", a);
	show("b", b);
	show("a & b", a & b);
	show("a | b", a | b);
	show("a ^ b", a ^ b);
	show("~a", ~a);
	show("a << 2", a << 2);
	show("a >> 2", a >> 2);
	printf("1 & 2 = %d，1 && 2 = %d\n", 1 & 2, 1 && 2);
	return 0;
}
