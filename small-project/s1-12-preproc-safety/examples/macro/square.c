#include <stdio.h>

#define SQ_BAD(x)	x * x
#define SQ_HALF(x)	(x) * (x)
#define SQ(x)		((x) * (x))

int main(void)
{
	printf("%d %d %d\n", SQ_BAD(1 + 2), SQ_HALF(1 + 2), SQ(1 + 2));
	printf("%d %d %d\n", 36 / SQ_BAD(3), 36 / SQ_HALF(3), 36 / SQ(3));
	return 0;
}
