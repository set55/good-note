#include <stdio.h>

int main(void)
{
	unsigned long reg = 0;
	unsigned long m = 1u << 31;

	reg |= m;
	printf("0x%016lx\n", reg);
	return 0;
}
