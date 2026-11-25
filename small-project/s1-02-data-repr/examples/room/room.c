/* room.c */
#include <stdio.h>
#include <stddef.h>

int main(void)
{
	size_t len = 8, used = 10;

	if (len - used > 0)
		puts("還有空間");
	else
		puts("滿了");
	printf("%zu\n", len - used);
	return 0;
}
