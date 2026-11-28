#include <stdio.h>
#include <unistd.h>

int hit(void);

int main(void)
{
	int r = 0;

	for (int i = 0; i < 3; i++)	/* y 呼叫 3 次 */
		r = hit();
	printf("y: &hit=%p  hit() 回傳 %d\n", (void *)hit, r);
	fflush(stdout);
	sleep(3);
	return 0;
}
