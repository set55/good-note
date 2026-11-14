/* widen.c：int 的 1 << 31 是負數，存進 unsigned long 會符號擴展 */
#include <stdio.h>

int main(void)
{
	unsigned long a = 1 << 31;	/* int 的 1 */
	unsigned long b = 1U << 31;	/* unsigned int 的 1 */
	unsigned long c = 1UL << 31;	/* unsigned long 的 1 */
	unsigned long d = -16;		/* 沒有任何位移、沒有溢位的負數 */

	printf("1   << 31 → 0x%016lx\n", a);
	printf("1U  << 31 → 0x%016lx\n", b);
	printf("1UL << 31 → 0x%016lx\n", c);
	printf("-16       → 0x%016lx\n", d);
	printf("1UL << 40 → 0x%016lx\n", 1UL << 40);
	return 0;
}
