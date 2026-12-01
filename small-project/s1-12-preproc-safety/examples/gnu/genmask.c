#include <stdio.h>

/* 照 Linux 7.0 的 BUILD_BUG_ON_ZERO 與 GENMASK 簡化（型別固定成 unsigned long，64 位元） */
#define BUILD_BUG_ON_ZERO(e) \
	((int)sizeof(struct { _Static_assert(!(e), #e " is true"); }))

#define GENMASK(h, l)							\
	((unsigned long)(BUILD_BUG_ON_ZERO((l) > (h)) +			\
			 (~0UL << (l) & ~0UL >> (64 - 1 - (h)))))

int main(void)
{
	printf("BUILD_BUG_ON_ZERO(1 > 2) = %d\n", BUILD_BUG_ON_ZERO(1 > 2));
	printf("GENMASK(7, 4)   = %#lx\n", GENMASK(7, 4));
	printf("GENMASK(39, 21) = %#lx\n", GENMASK(39, 21));
	printf("GENMASK(0, 0)   = %#lx\n", GENMASK(0, 0));
	printf("GENMASK(63, 0)  = %#lx\n", GENMASK(63, 0));
#ifdef BAD
	printf("GENMASK(4, 7)   = %#lx\n", GENMASK(4, 7));
#endif
	return 0;
}
