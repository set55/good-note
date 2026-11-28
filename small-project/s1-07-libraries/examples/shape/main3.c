#include <stdio.h>

const char *shape_version(void);
long area(long w, long h, long d);

int main(void)
{
	printf("%s %ld\n", shape_version(), area(3, 4, 5));
	return 0;
}
