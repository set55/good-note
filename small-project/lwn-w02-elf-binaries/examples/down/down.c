#include <stdio.h>

static void callee(void)
{
	int y = 2;
	printf("callee 的 y     %p\n", (void *)&y);
}

int main(int argc, char **argv)
{
	int x = 1;
	printf("argv[0] 字串    %p\n", (void *)argv[0]);
	printf("argv[1] 那一格  %p\n", (void *)&argv[1]);
	printf("argv[0] 那一格  %p\n", (void *)&argv[0]);
	printf("argc 那一格     %p\n", (void *)((long *)argv - 1));
	printf("main 的 x       %p\n", (void *)&x);
	callee();
	return argc - 1;
}
