/* pp.c：用 *p++ 依序寫 10 個字元，每寫一格印出 p 走到第幾格 */
#include <stdio.h>

int main(void)
{
	const char *want = "-rwsr-xr-x";	/* 104755 該產生的 10 個字元 */
	char out[11];
	char *p = out;

	for (int i = 0; i < 10; i++) {
		*p++ = want[i];			/* 先寫 *p，再把 p 往後移一格 */
		printf("wrote '%c' into out[%td], p now at out[%td]\n",
		       want[i], p - out - 1, p - out);
	}
	*p = '\0';				/* p 正好停在第 10 格 */
	printf("'\\0' into out[%td]; out = \"%s\"\n", p - out, out);
	return 0;
}
