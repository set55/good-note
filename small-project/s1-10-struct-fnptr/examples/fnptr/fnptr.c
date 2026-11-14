/* fnptr.c：函式指標——把「要呼叫哪個函式」存進變數 */
#include <stdio.h>
#include <stdlib.h>	/* qsort */

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }

/* qsort 的比較函式：a 該排在 b 前面回傳負數，相等回傳 0，後面回傳正數 */
static int cmp_int(const void *a, const void *b)
{
	int x = *(const int *)a;
	int y = *(const int *)b;

	return (x > y) - (x < y);	/* 不寫 x - y：會溢位 */
}

static int cmp_int_desc(const void *a, const void *b)
{
	return cmp_int(b, a);
}

typedef int (*binop_fn)(int, int);	/* 幫函式指標型別取名字 */

int main(void)
{
	int (*op)(int, int) = add;	/* op 是指標，指向「收兩個 int、回傳 int」的函式 */

	printf("op(7, 3) = %d\n", op(7, 3));
	op = sub;
	printf("op(7, 3) = %d\n", op(7, 3));
	printf("(*op)(7, 3) = %d\n", (*op)(7, 3));	/* 跟 op(7, 3) 一樣 */
	printf("add = %p, &add = %p, sizeof(op) = %zu\n",
	       (void *)add, (void *)&add, sizeof(op));

	binop_fn table[] = { add, sub };	/* 函式指標的陣列 */

	for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); i++)
		printf("table[%zu](10, 4) = %d\n", i, table[i](10, 4));

	int v[] = { 42, -7, 0, 2147483647, -2147483647 - 1, 5 };
	size_t n = sizeof(v) / sizeof(v[0]);

	qsort(v, n, sizeof(v[0]), cmp_int);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	qsort(v, n, sizeof(v[0]), cmp_int_desc);
	for (size_t i = 0; i < n; i++)
		printf("%d%c", v[i], i + 1 < n ? ' ' : '\n');
	return 0;
}
