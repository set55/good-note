#include <stdio.h>

static int count(FILE *fp)
{
	int c, n = 0;

	while ((c = getc(fp)) != EOF)
		n++;
	return n;
}

int main(int argc, char *argv[])
{
	FILE *fp;

	if (argc < 2) {
		printf("%d -\n", count(stdin));
		return 0;
	}
	fp = fopen(argv[1], "r");
	if (fp == NULL) {
		perror(argv[1]);
		return 1;
	}
	printf("%d %s\n", count(fp), argv[1]);
	fclose(fp);
	return 0;
}
