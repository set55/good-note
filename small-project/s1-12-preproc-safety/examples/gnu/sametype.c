#include <stdio.h>

#define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))

int main(void)
{
	int i = 0;
	const int ci = 0;
	unsigned int u = 0;
	long l = 0;
	long long ll = 0;
	char buf[8];
	char *p = buf;

	printf("int       vs const int : %d\n", __same_type(i, ci));
	printf("int       vs unsigned  : %d\n", __same_type(i, u));
	printf("long      vs long long : %d\n", __same_type(l, ll));
	printf("char[8]   vs char *    : %d\n", __same_type(buf, p));
	printf("char[8]   vs &buf[0]   : %d\n", __same_type(buf, &buf[0]));
	printf("char *    vs &buf[0]   : %d\n", __same_type(p, &buf[0]));
	printf("sizeof(long) = %zu, sizeof(long long) = %zu\n", sizeof(l), sizeof(ll));
	return 0;
}
