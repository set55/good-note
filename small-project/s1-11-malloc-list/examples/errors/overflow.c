#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
	const char *src = "hello";
	char *p = malloc(strlen(src));	/* 少算了結尾的 '\0' */

	if (!p)
		return 1;
	strcpy(p, src);
	printf("%s\n", p);
	free(p);
	return 0;
}
