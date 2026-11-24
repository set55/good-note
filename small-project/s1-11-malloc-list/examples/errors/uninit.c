#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int *sum = malloc(sizeof(*sum));	/* 沒給初值 */

	if (!sum)
		return 1;
	for (int i = 1; i <= 3; i++)
		*sum += i;
	printf("sum = %d\n", *sum);
	free(sum);
	return 0;
}
