/* three.c：*p++、*++p、(*p)++ 三種寫法，各從同一個起點做一次 */
#include <stdio.h>

static void show(const char *what, const char *buf, const char *p, int v)
{
	printf("%-8s 值 = '%c'  p -> buf[%td]  buf = \"%s\"\n", what, v, p - buf, buf);
}

int main(void)
{
	char buf[4];
	char *p;
	int v;

	snprintf(buf, sizeof buf, "abc"); p = buf;
	v = *p++;			/* 取 buf[0]，p 移到 buf[1] */
	show("*p++", buf, p, v);

	snprintf(buf, sizeof buf, "abc"); p = buf;
	v = *++p;			/* p 先移到 buf[1]，再取 buf[1] */
	show("*++p", buf, p, v);

	snprintf(buf, sizeof buf, "abc"); p = buf;
	v = (*p)++;			/* 取 buf[0] 的舊值，buf[0] 加 1，p 不動 */
	show("(*p)++", buf, p, v);
	return 0;
}
