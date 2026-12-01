#include <stdio.h>

#define TYPE_NAME(x) _Generic((x),		\
	char:		"char",			\
	short:		"short",		\
	int:		"int",			\
	unsigned int:	"unsigned int",		\
	long:		"long",			\
	double:		"double",		\
	default:	"其他")

int main(void)
{
	char c = 'A';
	short s = 2;
	const int ci = 7;
	int k = 0;

	printf("c       -> %s\n", TYPE_NAME(c));
	printf("c + 1   -> %s\n", TYPE_NAME(c + 1));
	printf("'A'     -> %s\n", TYPE_NAME('A'));
	printf("s       -> %s\n", TYPE_NAME(s));
	printf("ci      -> %s\n", TYPE_NAME(ci));
	printf("1u      -> %s\n", TYPE_NAME(1u));
	printf("2.0f    -> %s\n", TYPE_NAME(2.0f));
	printf("k++     -> %s, k = %d\n", TYPE_NAME(k++), k);
	return 0;
}
