#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *dup_upper(const char *s)
{
	size_t n = strlen(s);
	char *p = malloc(n + 1);

	if (!p)
		return NULL;
	for (size_t i = 0; i <= n; i++)
		p[i] = (s[i] >= 'a' && s[i] <= 'z') ? s[i] - 32 : s[i];
	return p;
}

int main(void)
{
	char *a = dup_upper("hello");
	char *b = dup_upper("world");

	printf("%s %s\n", a, b);
	free(a);			/* 忘了 free(b) */
	return 0;
}
