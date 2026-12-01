/* readin.c：同一份 stdin，用 7 種方法讀，印出每次讀到什麼 */
#define _GNU_SOURCE		/* 讓 getline 的宣告出現（glibc） */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void show(const char *buf, size_t n)	/* 把讀到的 n 個 byte 印成 "a\n" 的樣子 */
{
	putchar('"');
	for (size_t i = 0; i < n; i++) {
		if (buf[i] == '\n')
			fputs("\\n", stdout);
		else
			putchar(buf[i]);
	}
	putchar('"');
}

static void by_getchar(void)
{
	int c;		/* 一定是 int：要裝 256 種 byte 再加 EOF */

	while ((c = getchar()) != EOF) {
		char ch = (char)c;

		show(&ch, 1);
		putchar(' ');
	}
	putchar('\n');
}

static void by_fgets(void)
{
	char line[4];	/* 故意很小：一行太長會分好幾次讀 */

	while (fgets(line, sizeof(line), stdin) != NULL) {
		show(line, strlen(line));
		putchar(' ');
	}
	putchar('\n');
}

static void by_getline(void)
{
	char *line = NULL;	/* 交給 getline 用 malloc 配置、不夠就 realloc */
	size_t cap = 0;
	ssize_t n;

	while ((n = getline(&line, &cap, stdin)) != -1) {
		show(line, (size_t)n);
		printf("(n=%zd cap=%zu) ", n, cap);
	}
	putchar('\n');
	free(line);
}

static void by_scanf(void)
{
	int x;
	int r;

	while ((r = scanf("%d", &x)) == 1)
		printf("%d ", x);
	printf("(最後回傳 %d)\n", r);
}

static void by_fread(void)
{
	char buf[3];
	size_t n;

	while ((n = fread(buf, 1, sizeof(buf), stdin)) > 0) {
		show(buf, n);
		printf("(n=%zu) ", n);
	}
	putchar('\n');
}

static void by_read(void)
{
	char buf[3];
	ssize_t n;

	while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0) {
		show(buf, (size_t)n);
		printf("(n=%zd) ", n);
	}
	printf("(最後回傳 %zd)\n", n);
}

static void by_ungetc(void)
{
	int c = getchar();

	printf("先讀到 '%c'，放回去；", c);
	ungetc(c, stdin);
	printf("再讀一次是 '%c'\n", getchar());
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "用法：%s getchar|fgets|getline|scanf|fread|read|ungetc\n", argv[0]);
		return 2;
	}
	if (strcmp(argv[1], "getchar") == 0)
		by_getchar();
	else if (strcmp(argv[1], "fgets") == 0)
		by_fgets();
	else if (strcmp(argv[1], "getline") == 0)
		by_getline();
	else if (strcmp(argv[1], "scanf") == 0)
		by_scanf();
	else if (strcmp(argv[1], "fread") == 0)
		by_fread();
	else if (strcmp(argv[1], "read") == 0)
		by_read();
	else if (strcmp(argv[1], "ungetc") == 0)
		by_ungetc();
	else
		return 2;
	return 0;
}
