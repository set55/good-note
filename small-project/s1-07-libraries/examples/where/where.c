/* where.c */
#include <stdio.h>
#include <unistd.h>

long area(long w, long h);

int main(void)
{
	printf("pid %d: area = %p, area(3, 4) = %ld\n", getpid(), (void *)area, area(3, 4));
	fflush(stdout);
	sleep(1);
	return 0;
}
