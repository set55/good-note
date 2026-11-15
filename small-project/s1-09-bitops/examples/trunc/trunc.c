/* trunc.c：0.1 存進 float——截斷 vs 捨入 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

static void show(const char *name, uint32_t u)
{
	float f;

	memcpy(&f, &u, sizeof(f));
	printf("%-6s 0x%08x  %.20f  %s 0.1\n", name, (unsigned int)u, f,
	       (double)f > 0.1 ? ">" : "<");
}

int main(void)
{
	double d = 0.1;		/* double 有 52 位小數，夠看 float 切掉的那幾位 */
	uint64_t bits;
	float f = 0.1f;
	uint32_t u;
	int i;

	/* 印出 0.1 正規化後小數點後的前 30 位，在第 23 位後面畫一條線 */
	memcpy(&bits, &d, sizeof(bits));
	printf("0.1 = 1.");
	for (i = 51; i >= 22; i--) {
		putchar((bits >> i) & 1 ? '1' : '0');
		if (i == 29)
			printf(" | ");
	}
	printf("... x 2^%d\n", (int)((bits >> 52) & 0x7ff) - 1023);

	memcpy(&u, &f, sizeof(u));
	show("0.1f", u);		/* gcc 實際存的 */
	show("截斷", 0x3dcccccc);	/* 只留 23 位、後面直接丟掉 */
	return 0;
}
