/* post.c：後置 ++ 的「值」是加之前的舊值，「副作用」是把變數加 1 */
#include <stdio.h>

int main(void)
{
	int i = 5;
	int j = i++;			/* j 拿到 i++ 的值 */

	printf("j = %d, i = %d\n", j, i);

	char buf[4] = "abc";
	char *p = buf;			/* p 指著 buf[0] */
	char *q = p++;			/* q 拿到 p++ 的值 */

	printf("q -> buf[%td], p -> buf[%td]\n", q - buf, p - buf);

	p = buf;
	*(p++) = 'X';			/* 括號只決定 * 套在 p++ 這個運算式上 */
	printf("buf = \"%s\", p -> buf[%td]\n", buf, p - buf);
	return 0;
}
