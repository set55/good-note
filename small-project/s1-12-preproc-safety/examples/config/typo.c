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
	dump_stat(n);
#endif
	if (IS_ENABLED(CONFIG_STATS))
		dump_stat(n);
	return 0;
}
