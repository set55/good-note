#include <stdio.h>

extern int table[4];
int sum4(void);

int main(void)
{
	printf("table[0] = %d\n", table[0]);
	table[0] = 10;
	printf("sum4() = %d\n", sum4());
	return 0;
}
