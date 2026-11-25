/* main.c */
#include <stdio.h>

const char *foo_version(void);

int main(void)
{
	printf("%s\n", foo_version());
	return 0;
}
