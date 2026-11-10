/* const32.c：位移量是常數時，編譯器在編譯時就看得出來 */
#include <stdio.h>
int main(void)
{
	printf("%d\n", 1 << 32);
	return 0;
}
