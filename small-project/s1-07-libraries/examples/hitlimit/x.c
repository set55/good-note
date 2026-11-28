#include <stdio.h>
#include <unistd.h>

int hit(void);

int main(void)
{
	int r = 0;

	for (int i = 0; i < 4; i++)	/* x 呼叫 4 次 */
		r = hit();
	printf("x: &hit=%p  hit() 回傳 %d\n", (void *)hit, r);
	fflush(stdout);
	sleep(3);
	return 0;
}
