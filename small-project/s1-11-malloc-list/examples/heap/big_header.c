#include <stdio.h>
#include <stdlib.h>

/* 偷看 mmap 來的大塊 big 前面兩格：[-1] 是 8 byte 標頭，[-2] 是前面空著的 8 byte。 */
int main(void)
{
	char *big = malloc(200000);
	size_t *h = (size_t *)big;

	printf("big = %p\n", (void *)big);
	printf("big[-1] = %#zx\n", h[-1]);
	printf("big[-2] = %#zx\n", h[-2]);
	free(big);
	return 0;
}
