#include <stdio.h>
#include <stdlib.h>

void secret(void)
{
}

int main(void)
{
	int local;
	int *heap = malloc(sizeof(int));

	printf("secret %p\n", (void *)secret);
	printf("stack  %p\n", (void *)&local);
	printf("heap   %p\n", (void *)heap);
	printf("puts   %p\n", (void *)puts);
	free(heap);
	return 0;
}
