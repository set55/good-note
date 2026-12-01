#include <stdio.h>

#define LOG(fmt, ...)		printf("[log] " fmt, __VA_ARGS__)
#define LOG2(fmt, ...)		printf("[log] " fmt, ##__VA_ARGS__)

#define pr_fmt(fmt)		"mydrv: " fmt
#define pr_info(fmt, ...)	printf(pr_fmt(fmt), ##__VA_ARGS__)

int main(void)
{
	int n = 3;

	LOG("n = %d\n", n);
#ifdef BAD
	LOG("start\n");
#endif
	LOG2("start\n");
	LOG2("n = %d, 2n = %d\n", n, n * 2);
	pr_info("probe ok, irq %d\n", 17);
	return 0;
}
