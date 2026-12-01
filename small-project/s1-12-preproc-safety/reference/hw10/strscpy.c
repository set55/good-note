#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#define MAX_SIZE	16

static ssize_t my_strscpy(char *dst, const char *src, size_t size)
{
	size_t i;

	if (size == 0)
		return -E2BIG;

	for (i = 0; i < size - 1 && src[i]; i++)
		dst[i] = src[i];
	dst[i] = '\0';

	return src[i] ? -E2BIG : (ssize_t)i;
}

int main(int argc, char **argv)
{
	char dst[MAX_SIZE];
	unsigned long size;
	char *end;
	ssize_t ret;

	if (argc != 3)
		goto usage;
	errno = 0;
	size = strtoul(argv[1], &end, 10);
	if (errno || end == argv[1] || *end || size > MAX_SIZE)
		goto usage;

	memset(dst, '#', sizeof(dst));
	ret = my_strscpy(dst, argv[2], size);

	printf("ret=%zd dst=", ret);
	for (unsigned long i = 0; i < size; i++)
		printf("%s%02x", i ? " " : "", (unsigned char)dst[i]);
	putchar('\n');
	return 0;

usage:
	fprintf(stderr, "usage: %s <size 0-%d> <src>\n", argv[0], MAX_SIZE);
	return 1;
}
