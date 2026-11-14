#include <stdio.h>

#define TYPE(x) _Generic((x),				\
	unsigned char: "unsigned char",			\
	short: "short",					\
	int: "int",					\
	unsigned int: "unsigned int",			\
	long: "long",					\
	unsigned long: "unsigned long",			\
	float: "float",					\
	double: "double",				\
	default: "其他")

int main(void)
{
	unsigned char c = 0xF0;
	short s = 1;
	unsigned int u = 1;
	long l = 1;
	float f = 1.0f;

	printf("c            : %s\n", TYPE(c));
	printf("~c           : %s\n", TYPE(~c));
	printf("c + c        : %s\n", TYPE(c + c));
	printf("s * s        : %s\n", TYPE(s * s));
	printf("~u           : %s\n", TYPE(~u));
	printf("u + 1        : %s\n", TYPE(u + 1));
	printf("l << 1       : %s\n", TYPE(l << 1));
	printf("c + l        : %s\n", TYPE(c + l));
	printf("f + f        : %s\n", TYPE(f + f));
	printf("c = 5        : %s\n", TYPE(c = 5));
	printf("c++          : %s\n", TYPE(c++));
	return 0;
}
