/* hexcase.c：十六進位常數的前綴與數字不分大小寫；printf 的 %x、%X、%#x */
#include <stdio.h>

int main(void)
{
	printf("%d %d %d %d\n", 0xA, 0xa, 0XA, 0Xa);
	printf("%d %d\n", 0xfF, 0XFf);
	printf("%x %X %#x %#X\n", 255, 255, 255, 255);
	return 0;
}
