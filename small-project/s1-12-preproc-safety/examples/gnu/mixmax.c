#include <stdio.h>

#define MAX(a, b)	((a) > (b) ? (a) : (b))

#define max(a, b) ({				\
	typeof(a) _a = (a);			\
	typeof(b) _b = (b);			\
	(void)(&_a == &_b);			\
	_a > _b ? _a : _b;			\
})

int main(void)
{
	int n = -1;
	unsigned int len = 10;

	printf("MAX = %d\n", MAX(n, len));
	printf("max = %d\n", max(n, len));
	return 0;
}
