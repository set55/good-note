#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void secret(void)
{
	puts("secret() 被呼叫了：程式沒有任何地方呼叫它");
	exit(0);
}

static void greet(void)
{
	char name[16];
	ssize_t n;

	n = read(STDIN_FILENO, name, 64);
	printf("讀了 %zd byte\n", n);
}

int main(void)
{
	greet();
	puts("正常結束");
	return 0;
}
