/* mask4.c：同一組 x、m，把設定、清除、切換、測試各算一次，逐位看 */
#include <stdio.h>

static void bits4(unsigned int v)
{
	for (int i = 3; i >= 0; i--)
		putchar((v >> i) & 1 ? '1' : '0');
}

static void row(const char *what, unsigned int v)
{
	printf("%-10s ", what);
	bits4(v);
	putchar('\n');
}

int main(void)
{
	unsigned int x = 0xC;	/* 1100 */
	unsigned int m = 0x6;	/* 0110：要動第 2、1 位 */

	row("x", x);
	row("m", m);
	row("x | m", x | m);
	row("~m", ~m);
	row("x & ~m", x & ~m);
	row("x ^ m", x ^ m);
	row("x & m", x & m);
	row("x | 1", x | 1);
	return 0;
}
