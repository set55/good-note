#include <stdio.h>
#include <stdlib.h>

char symbols[3] = { 'x', 'w', 'r' };

int main(int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "usage: fmode MODE...\n");
		return 2;
	}

	int ret = 0;

	for (int i = 1; i < argc; i++) {
		char *end;
		char lslformat[10];
		long mode = strtol(argv[i], &end, 8);

		if (*end != '\0' || end == argv[i] || mode < 0 ||
		    mode > 0177777) {
			ret = 1;
			fprintf(stderr, "fmode: '%s': not a valid mode\n",
				argv[i]);
			continue;
		}
		for (int j = 0; j < 9; j++)
			lslformat[9 - j] = (mode >> j) & 1 ? symbols[j % 3] :
							     '-';
		mode = mode >> 9;
		for (int j = 0; j < 3; j++) {
			if ((mode >> j) & 1) {
				char ch_s = 's';
				char ch_S = 'S';
				if (j == 0) {
					ch_s = 't';
					ch_S = 'T';
				}
				lslformat[9 - 3 * j] =
					lslformat[9 - 3 * j] == 'x' ? ch_s :
								      ch_S;
			}
		}
		long file_type = mode >> 3;
		if (file_type == 010)
			lslformat[0] = '-';
		else if (file_type == 004)
			lslformat[0] = 'd';
		else if (file_type == 012)
			lslformat[0] = 'l';
		else if (file_type == 002)
			lslformat[0] = 'c';
		else if (file_type == 006)
			lslformat[0] = 'b';
		else if (file_type == 001)
			lslformat[0] = 'p';
		else if (file_type == 014)
			lslformat[0] = 's';
		else
			lslformat[0] = '?';

		printf("%s %s\n", argv[i], lslformat);
	}

	return ret;
}