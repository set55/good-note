#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

static int print_bits(const char *arg)
{
	char *end;
	uint32_t u;
	long value = strtol(arg, &end, 10);
	char binary[32 + 7 + 1];
	int count_one = 0;
	uint32_t lowest = 0;
	uint32_t mask = 1u << 31;
	char *p = binary;

	if (arg == end || *end != '\0' || value < 0 || value > UINT_MAX) {
		fprintf(stderr, "bits: '%s': not a valid unsigned int\n", arg);
		return 1;
	}
	u = (uint32_t)value;

	for (int j = 0; j < 32; j++) {
		if (j != 0 && j % 4 == 0)
			*p++ = '_';
		uint32_t m = mask >> j;
		if (m & u) {
			*p++ = '1';
			count_one++;
			lowest = m;
		} else {
			*p++ = '0';
		}
	}
	*p = '\0';

	printf("%s %s ones=%d pow2=%s lowest=%u\n", arg, binary, count_one,
	       count_one == 1 ? "yes" : "no", lowest);
	return 0;
}

int main(int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "usage: bits N...\n");
		return 2;
	}

	int ret = 0;

	for (int i = 1; i < argc; i++) {
		ret |= print_bits(argv[i]);
	}

	return ret;
}