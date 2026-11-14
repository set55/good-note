/* castaway.c：const 只是編譯器的檢查；把 const 轉型拿掉再寫，是未定義行為 */
#include <stdio.h>

static const int limit = 100;		/* 全域 const：放在唯讀的 .rodata */

int main(void)
{
	const int local = 5;			/* 區域 const：放在堆疊 */
	int *p = (int *)&local;

	*p = 6;				/* 未定義行為：堆疊可寫，所以「好像成功了」 */
	printf("local = %d, *p = %d\n", local, *p);

	char *s = "hello";		/* 字串常數也在 .rodata，型別卻是 char *（歷史原因） */
	printf("s = %s\n", s);

	int *q = (int *)&limit;
	printf("about to write limit\n");
	fflush(stdout);
	*q = 200;			/* .rodata 是唯讀分頁：segfault */
	printf("limit = %d\n", limit);
	return 0;
}
