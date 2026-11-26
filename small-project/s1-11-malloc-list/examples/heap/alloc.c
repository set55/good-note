#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static void show(const char *tag, const int *p, int n)
{
	printf("%s address: %p\n", tag, (void *)p);
	printf("%-8s", tag);
	for (int i = 0; i < n; i++)
		printf(" %d", p[i]);
	printf("\n");
}

int main(void)
{
	int *p = malloc(8 * sizeof(*p));
	if (!p)
		return 1;
	for (int i = 0; i < 8; i++)
		p[i] = 100 + i;
	show("p", p, 8);
	printf("free p\n");
	free(p);

	int *q = malloc(8 * sizeof(*q));	/* 同樣大小，再要一次 */
	if (!q)
		return 1;
	printf("q == 舊的 p ? %s\n", q == p ? "是" : "不是");
	show("q", q, 8);

	int *z = calloc(8, sizeof(*z));
	if (!z)
		return 1;
	show("z", z, 8);

	/* realloc：長大，內容保留，位址可能換 */
	int *old = q;
	int *tmp = realloc(q, 100000 * sizeof(*q));
	if (!tmp) {
		free(q);
		printf("free q\n");
		return 1;
	}
	q = tmp;
	printf("realloc 後位址%s\n", q == old ? "沒變" : "換了");
	show("q", q, 8);

	/* calloc 會檢查乘法溢位，malloc(n * size) 不會 */
	size_t n = SIZE_MAX / 4 + 2;
	printf("n * 4 = %zu\n", n * 4);
	void *x = calloc(n, 4);
	printf("calloc(n, 4) = %p\n", x);

	free(q);
	printf("free q\n");
	free(z);
	printf("free z\n");
	return 0;
}
