#include <stdio.h>

#define SHOW(expr)	printf(#expr " = %d\n", (expr))
#define STR(x)		#x
#define XSTR(x)		STR(x)
#define LIMIT		64

#define DEFINE_COUNTER(name)				\
	static int name##_count;			\
	static void name##_inc(void)			\
	{						\
		name##_count++;				\
	}

DEFINE_COUNTER(rx)
DEFINE_COUNTER(tx)

int main(void)
{
	int a = 6, b = 7;

	SHOW(a * b);
	SHOW(a + b * 2);
	printf("%s %s\n", STR(LIMIT), XSTR(LIMIT));

	rx_inc();
	rx_inc();
	tx_inc();
	printf("rx = %d, tx = %d\n", rx_count, tx_count);
	return 0;
}
