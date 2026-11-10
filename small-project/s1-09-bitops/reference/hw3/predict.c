/* predict.c：作業第 3 題的程式（題目原文照抄，這裡只是 Claude 驗證用的副本） */
#include <stdio.h>

int main(void)
{
	unsigned char u = 0x82;
	signed char s = (signed char)0x82;	/* 同一個 byte，當有號讀 */
	unsigned int top = 0x80000000u;
	int neg = -20;

	printf("A: %d\n", u >> 1);
	printf("B: %d\n", s >> 1);
	printf("C: %d\n", u << 1);
	printf("D: 0x%x\n", (unsigned char)(u << 1));
	printf("E: %zu\n", sizeof(u << 1));
	printf("F: %u\n", top >> 31);
	printf("G: %d\n", (int)top >> 31);
	printf("H: %d %d\n", neg >> 2, neg / 3 >> 1);
	printf("I: %d\n", (u & 0x80) == 0x80);
	printf("J: %d\n", u & 0x80 == 0x80);
	return 0;
}
