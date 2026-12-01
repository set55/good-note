#include <stdio.h>
#include "util.h"

int a_value(void);

int main(void)
{
	printf("%d %d\n", clamp(-5, 0, 100), a_value());
	return 0;
}
