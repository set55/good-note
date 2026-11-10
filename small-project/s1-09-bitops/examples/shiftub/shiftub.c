/* shiftub.c：位移的未定義行為。位移量放在執行時才知道的變數裡，編譯器沒辦法事先警告 */
#include <stdio.h>

unsigned int ushl(unsigned int x, int n)
{
	return x << n;
}

int shl(int x, int n)
{
	return x << n;
}

int twice(int x)
{
	return x << 1;
}

int main(int argc, char *argv[])
{
	int n = argc + 31;	/* 不給參數時 argc = 1，n = 32 */

	(void)argv;
	printf("ushl(1, 31) = 0x%x\n", ushl(1, 31));
	printf("ushl(1, %d) = 0x%x\n", n, ushl(1, n));
	printf("shl(1, 30)  = %d\n", shl(1, 30));
	printf("shl(1, 31)  = %d\n", shl(1, 31));
	printf("twice(-1)   = %d\n", twice(-1));
	return 0;
}
