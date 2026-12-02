/* stackval.c：沒給初值的區域變數不是 0，是那格堆疊上一次留下的值；全域、static 才保證是 0 */
#include <stdio.h>
#include <unistd.h>

int g;				/* 全域，沒給初值：放 .bss，保證是 0 */

static void dirty(void)
{
	volatile int x = 12345;	/* 在堆疊上寫一個值就回去 */

	(void)x;
}

static void show(void)
{
	int out;		/* 區域變數，沒給初值 */

	printf("out = %d\n", out);
}

int main(void)
{
	static int s;		/* 函式裡的 static，沒給初值：也放 .bss，保證是 0 */

	printf("g = %d, s = %d\n", g, s);
	show();			/* ① 這格堆疊之前被誰用過，就是誰留下的值 */
	dirty();
	show();			/* ② 跟 dirty 的 x 用同一格 */
	printf("close(0) = %d\n", close(0));	/* fd 0 也關得掉 */
	return 0;
}
