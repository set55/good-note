#include <stdio.h>

#define MAX(a, b)	((a) > (b) ? (a) : (b))

#define max(a, b) ({				\
	typeof(a) _a = (a);			\
	typeof(b) _b = (b);			\
	(void)(&_a == &_b);			\
	_a > _b ? _a : _b;			\
})

static int calls;

static int next(void)
{
	calls++;
	return calls * 10;
}

int main(void)
{
	int i = 5, j = 3;
	int m = max(i++, j);

	printf("m = %d, i = %d\n", m, i);

	m = max(next(), 5);
	printf("m = %d, calls = %d\n", m, calls);
	return 0;
}
