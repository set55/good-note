#include <stdio.h>

char buf[] = "ok";	/* 全域陣列 */
char *msg = "ok";	/* 全域指標，指向字串常數 */

int main(void)
{
	buf[0] = 'O';
	printf("buf = %s\n", buf);

	msg[0] = 'O';	/* 第 11 行 */
	printf("msg = %s\n", msg);
	return 0;
}
