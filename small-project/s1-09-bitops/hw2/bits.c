#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "usage: bits N...");
		return 2;
	}

	int ret = 0;

	for (int i = 1; i < argc; i++) {
		char *end;
		uint32_t u;
		long value = strtol(argv[i], &end, 10);
        int l = 39;
		char binary[l];
		int count_one = 0;
		int first_one = -1;
		
		uint32_t lowest = 0;

		if (argv[i] == end || *end != '\0' || value < 0 ||
		    value > UINT_MAX) {
			fprintf(stderr, "bits: '%s': not a valid unsigned int",
				argv[i]);
			ret = 1;
			continue;
		}
		memcpy(&u, &value, sizeof u);
		for (int j = 0; j < 32; j++) {
			l--;
			if ((l + 1) % 5 == 0) {
				binary[l] = '_';
				l--;
			}
			binary[l] = '0';
			if (((u >> j) & 1)) {
				binary[l] = '1';
				count_one++;
				if (first_one == -1)
					first_one = lowest = 1 << j;
			}
		}
		printf("%s %s ones=%d pow2=%s lowest=%d\n", argv[i], binary,
		       count_one, count_one == 1 ? "yes" : "no", lowest);
	}

	return ret;
}