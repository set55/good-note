/* enum.c：列舉常數就是 int 常數；switch 漏掉一個值時 -Wswitch 會警告 */
#include <stdio.h>

enum color { RED, GREEN, BLUE };		/* 0, 1, 2 */
enum errno_like { E_OK = 0, E_NOENT = 2, E_IO = 5, E_NEXT };	/* E_NEXT = 6 */

static const char *color_name(enum color c)
{
	switch (c) {
	case RED:
		return "red";
	case GREEN:
		return "green";
	}			/* 故意漏掉 BLUE */
	return "?";
}

int main(void)
{
	enum color c = BLUE;

	printf("RED=%d GREEN=%d BLUE=%d\n", RED, GREEN, BLUE);
	printf("E_IO=%d E_NEXT=%d\n", E_IO, E_NEXT);
	printf("sizeof(enum color) = %zu, sizeof(RED) = %zu\n",
	       sizeof(enum color), sizeof(RED));
	printf("color_name(BLUE) = %s\n", color_name(c));

	c = 42;			/* C 不檢查：42 不是任何一個列舉值，照樣存進去 */
	printf("c = %d\n", c);
	return 0;
}
