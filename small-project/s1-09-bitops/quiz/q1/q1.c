#include <stdio.h>

int main(void)
{
	unsigned char c = 0xF0;

	if (~c == 0x0F)
		printf("相等\n");
	else
		printf("不相等\n");
	return 0;
}
