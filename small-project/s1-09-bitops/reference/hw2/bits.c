/* bits.c：印出一個 unsigned int 的位元、1 的個數、是不是 2 的冪、最低的 1（參考解答） */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static void print_binary(unsigned int x)
{
	for (int i = 31; i >= 0; i--) {
		putchar((x >> i) & 1 ? '1' : '0');
		if (i % 4 == 0 && i != 0)
			putchar('_');
	}
}

static int count_ones(unsigned int x)
{
	int n = 0;

	for (; x; x &= x - 1)	/* 每圈清掉最低的 1 */
		n++;
	return n;
}

static int parse_uint(const char *s, unsigned int *out)
{
	char *end;
	long v;

	errno = 0;
	v = strtol(s, &end, 10);
	if (end == s || *end != '\0' || errno == ERANGE || v < 0 || v > UINT_MAX)
		return -1;
	*out = v;
	return 0;
}

int main(int argc, char *argv[])
{
	int ret = 0;

	if (argc < 2) {
		fprintf(stderr, "usage: bits N...\n");
		return 2;
	}
	for (int i = 1; i < argc; i++) {
		unsigned int x;

		if (parse_uint(argv[i], &x)) {
			fprintf(stderr, "bits: '%s': not a valid unsigned int\n", argv[i]);
			ret = 1;
			continue;
		}
		printf("%s ", argv[i]);
		print_binary(x);
		printf(" ones=%d pow2=%s lowest=%u\n", count_ones(x),
		       x && !(x & (x - 1)) ? "yes" : "no", x & -x);
	}
	return ret;
}
