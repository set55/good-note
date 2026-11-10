/* fbits.c：把 float 的 32 個位元拆成符號、指數、有效數字 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void show(float f)
{
	uint32_t u;

	memcpy(&u, &f, sizeof u);	/* 原樣複製 4 個 byte，不做數值轉換 */
	printf("%-11.9g 0x%08x  sign=%u  exp=%3u (%4d)  frac=0x%06x\n", f, u,
	       u >> 31, u >> 23 & 0xff, (int)(u >> 23 & 0xff) - 127,
	       u & 0x7fffff);
}

int main(void)
{
	float vals[] = { 9.0f, 1.0f, -2.5f, 0.1f, 0.0f, -0.0f,
			 16777216.0f, 16777217.0f, INFINITY, NAN };

	for (size_t i = 0; i < sizeof vals / sizeof vals[0]; i++)
		show(vals[i]);
	printf("0.1 + 0.2 == 0.3 → %d\n", 0.1 + 0.2 == 0.3);
	printf("0.1 印 20 位小數：%.20f\n", 0.1);
	printf("0.1f 印 20 位小數：%.20f\n", 0.1f);
	return 0;
}
