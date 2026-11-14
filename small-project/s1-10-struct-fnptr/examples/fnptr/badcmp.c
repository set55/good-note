/* badcmp.c：比較函式寫成 a - b，遇到極端值會溢位，排序就錯了 */
#include <stdio.h>
#include <stdlib.h>
static int cmp_sub(const void *a, const void *b)
{
	return *(const int *)a - *(const int *)b;
}
int main(void)
{
	int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
	size_t n = sizeof(v) / sizeof(v[0]);
	qsort(v, n, sizeof(v[0]), cmp_sub);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	return 0;
}
