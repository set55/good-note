#include <stdio.h>

#define RESET_BAD(p)	(p)->len = 0; (p)->used = 0

struct buf {
	int len;
	int used;
};

int main(int argc, char **argv)
{
	struct buf b = { 7, 1 };

	(void)argv;
	if (argc > 5)
		RESET_BAD(&b);
	printf("len = %d, used = %d\n", b.len, b.used);
	return 0;
}
