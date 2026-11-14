/* layout.c：struct 的欄位照宣告順序放，中間與尾巴補 padding 讓每個欄位對齊 */
#include <stdio.h>
#include <stddef.h>	/* offsetof */
#include <string.h>	/* memset */

struct bad {		/* 欄位大小交錯 */
	char c;
	int i;
	char d;
	double x;
};

struct good {		/* 同樣四個欄位，由大排到小 */
	double x;
	int i;
	char c;
	char d;
};

int main(void)
{
	struct bad b;

	printf("sizeof(struct bad) = %zu, _Alignof = %zu\n",
	       sizeof(struct bad), _Alignof(struct bad));
	printf("  c @ %zu, i @ %zu, d @ %zu, x @ %zu\n",
	       offsetof(struct bad, c), offsetof(struct bad, i),
	       offsetof(struct bad, d), offsetof(struct bad, x));
	printf("sizeof(struct good) = %zu, _Alignof = %zu\n",
	       sizeof(struct good), _Alignof(struct good));
	printf("  x @ %zu, i @ %zu, c @ %zu, d @ %zu\n",
	       offsetof(struct good, x), offsetof(struct good, i),
	       offsetof(struct good, c), offsetof(struct good, d));

	/* 先把整塊填成 0xaa，再設欄位：沒被蓋掉的 aa 就是 padding */
	memset(&b, 0xaa, sizeof(b));
	b.c = 1;
	b.i = 2;
	b.d = 3;
	b.x = 0.0;
	for (size_t k = 0; k < sizeof(b); k++)
		printf("%02x%c", ((unsigned char *)&b)[k], k % 8 == 7 ? '\n' : ' ');
	return 0;
}
