/* dec2bin.c：123.34 換成二進位——整數部分除以 2 取餘數，小數部分乘以 2 取整數部分 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* 整數部分：除以 2 取餘數；餘數從最低位先出來，所以從緩衝區尾端往前放 */
static void print_int_bin(unsigned n)
{
	char buf[33];
	char *p = buf + sizeof(buf);

	*--p = '\0';
	do {
		*--p = '0' + n % 2;
		n /= 2;
	} while (n);
	fputs(p, stdout);
}

/*
 * 小數部分 num/den（0.34 就是 34/100）：乘以 2，整數部分就是下一位，
 * 再把整數部分拿掉。用整數的分子分母算，不會有浮點誤差。
 */
static void print_frac_bin(unsigned num, unsigned den, int nbits, int trace)
{
	for (int i = 1; i <= nbits; i++) {
		unsigned twice = num * 2;
		int bit = twice >= den;

		if (trace)
			printf("%2d: 0.%02u x 2 = %u.%02u -> %d\n",
			       i, num, twice / den, twice % den, bit);
		else
			putchar('0' + bit);
		num = twice % den;
	}
}

int main(void)
{
	float f = 123.34f;
	uint32_t u;

	printf("123 = ");
	print_int_bin(123);
	printf("\n\n0.34 一步一步乘以 2：\n");
	print_frac_bin(34, 100, 21, 1);

	printf("\n123.34 = ");
	print_int_bin(123);
	putchar('.');
	print_frac_bin(34, 100, 45, 0);
	printf("...\n\n");

	memcpy(&u, &f, sizeof(u));
	printf("float  %%a: %a\n", f);
	printf("double %%a: %a\n", 123.34);
	printf("bits: 0x%08x\n", u);
	printf("float 存進去的值: %.20f\n", f);
	return 0;
}
