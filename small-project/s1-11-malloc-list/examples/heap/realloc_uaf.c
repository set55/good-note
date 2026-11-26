#include <stdio.h>
#include <stdlib.h>

/* realloc 成功又搬家之後，舊指標指的那塊已經被 realloc 自己 free 掉。
 * 不帶參數：正常結束；帶任何一個參數：故意讀舊的位址，ASan 報 heap-use-after-free。
 * 編譯：gcc -Wall -Wextra -g -fsanitize=address realloc_uaf.c -o realloc_uaf */
int main(int argc, char *argv[])
{
	(void)argv;
	int *q = malloc(8 * sizeof(*q));
	if (!q)
		return 1;
	int *old = q;
	int *tmp = realloc(q, 100000 * sizeof(*q));
	if (!tmp) {
		free(q);
		return 1;
	}
	q = tmp;
	printf("realloc 後位址%s\n", q == old ? "沒變" : "換了");
	if (argc > 1)
		printf("%d\n", old[0]);	/* 讀舊的那塊 */
	free(q);
	return 0;
}
