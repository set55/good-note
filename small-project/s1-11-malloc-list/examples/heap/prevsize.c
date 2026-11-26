#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 標頭前面那 8 byte 的三種用途：
 * ① 前一塊在用：是前一塊的資料；② 前一塊 free 成大的空閒塊：存前一塊的大小；
 * ③ 沒有前一塊（堆積最開頭）：空著。 */
int main(void)
{
	char *a = malloc(24);
	char *b = malloc(24);
	memset(a, 'A', 24);
	size_t *bh = (size_t *)b;
	printf("① a 用中：b[-2]=%#zx b[-1]=%#zx\n", bh[-2], bh[-1]);

	char *x = malloc(2000);	/* 夠大，free 後不進 tcache */
	char *y = malloc(24);
	free(x);
	size_t *yh = (size_t *)y;
	printf("② x free 後：y[-2]=%#zx y[-1]=%#zx\n", yh[-2], yh[-1]);

	size_t *heap = (size_t *)(a - 0x2a0);	/* a 在堆積起點 +0x2a0 */
	printf("③ 堆積起點：[0]=%#zx [1]=%#zx\n", heap[0], heap[1]);
	free(y);
	free(b);
	free(a);
	return 0;
}
