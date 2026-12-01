#include <stdio.h>

#define RESET(p)	do { (p)->len = 0; (p)->used = 0; } while (0)

struct buf {
	int len;
	int used;
};

int main(int argc, char **argv)
{
	struct buf b = { 7, 1 };

	(void)argv;
	if (argc > 5)
		RESET(&b);
	else
		puts("nothing to reset");
	printf("len = %d, used = %d\n", b.len, b.used);
	return 0;
}
