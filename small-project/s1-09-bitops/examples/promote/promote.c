/* promote.c：比 int 小的型別一參加運算就先變成 int */
#include <stdio.h>

int main(void)
{
	char a = 100, b = 100;
	unsigned char c = 0xF0;
	unsigned char x = 200, y = 100;
	unsigned char s = x + y;

	printf("sizeof a = %zu，sizeof(a + b) = %zu，sizeof(~c) = %zu\n",
	       sizeof a, sizeof(a + b), sizeof(~c));
	printf("a + b = %d\n", a + b);
	printf("~c = %d (0x%x)\n", ~c, ~c);
	printf("~c == 0x0F → %d\n", ~c == 0x0F);
	printf("(unsigned char)~c == 0x0F → %d\n", (unsigned char)~c == 0x0F);
	printf("c << 4 = 0x%x\n", c << 4);
	printf("x + y = %d，存回 unsigned char 是 %d\n", x + y, s);
	return 0;
}
