#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	char s[16] = "abcdefgh";

	(void)argv;
	if (argc > 1)
		memcpy(s + 2, s, 6);
	else
		memmove(s + 2, s, 6);
	printf("%s\n", s);
	return 0;
}
