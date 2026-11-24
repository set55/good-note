#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	char *small = malloc(1000);
	char *big = malloc(200000);

	printf("small = %p\nbig   = %p\n", (void *)small, (void *)big);
	free(big);
	free(small);
	return 0;
}
