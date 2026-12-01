#include <stdio.h>
#include "kconfig.h"

static void dump_stats(int n)
{
	printf("stats: %d packets\n", n);
}

int main(void)
{
	int n = 42;

#ifdef CONFIG_STATS
	dump_stats(n);
#endif

	if (IS_ENABLED(CONFIG_STATS))
		dump_stats(n);

	printf("IS_ENABLED = %d\n", IS_ENABLED(CONFIG_STATS));
	return 0;
}
