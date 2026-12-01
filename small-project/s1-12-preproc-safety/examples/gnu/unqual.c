#include <stdio.h>

/* 從 Linux 7.0 include/linux/compiler_types.h 摘出（GPL-2.0） */
#define __scalar_type_to_expr_cases(type)				\
		unsigned type:	(unsigned type)0,			\
		signed type:	(signed type)0

#define __unqual_scalar_typeof(x) typeof(				\
		_Generic((x),						\
			 char:	(char)0,				\
			 __scalar_type_to_expr_cases(char),		\
			 __scalar_type_to_expr_cases(short),		\
			 __scalar_type_to_expr_cases(int),		\
			 __scalar_type_to_expr_cases(long),		\
			 __scalar_type_to_expr_cases(long long),	\
			 default: (x)))

int twice_keep(const volatile int *p)
{
	typeof(*p) v = *p;		/* v 是 const volatile int */

	return v + v;
}

int twice_unqual(const volatile int *p)
{
	__unqual_scalar_typeof(*p) v = *p;	/* v 是 int */

	return v + v;
}

int main(void)
{
	const volatile int flag = 5;
	__unqual_scalar_typeof(flag) copy = flag;

	copy++;
#ifdef BAD
	typeof(flag) bad = flag;

	bad++;
#endif
	printf("%d %d %d\n", copy, twice_keep(&flag), twice_unqual(&flag));
	return 0;
}
