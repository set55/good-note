#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>

static void print_wc(const char *filename, long lwb[], int lwc[])
{
	int print_empty = 0;
	int all_print = 1;
	for (int i = 0; i < 3; i++) {
		if (print_empty) {
			putchar(' ');
			print_empty = 0;
		}
		if (lwc[i]) {
			printf("%7ld", lwb[i]);
			print_empty = 1;
			all_print = 0;
		}
	}

	if (all_print) {
		printf("%7ld %7ld %7ld", lwb[0], lwb[1], lwb[2]);
	}
	if (filename != NULL)
		printf(" %s", filename);
	putchar('\n');
}

static int wc_count(const char *filename, long lwb_count[], int lwc[])
{
	int err = 0;
	int in_word = 0;
	int c;
	long file_lwb_count[3] = { 0 };
	FILE *fp = stdin;

	if (filename != NULL && strcmp(filename, "-") != 0)
		fp = fopen(filename, "r");
	if (fp == NULL) {
		err = errno;
		goto err_handle;
	}

	while ((c = fgetc(fp)) != EOF) {
		file_lwb_count[2]++;
		if (c == '\n')
			file_lwb_count[0]++;
		if (isspace(c)) {
			in_word = 0;
		} else if (!in_word && isprint(c)) {
			in_word = 1;
			file_lwb_count[1]++;
		}
	}

	if (ferror(fp))
		err = errno;
	if (fp != stdin)
		fclose(fp);
	if (err != 0)
		goto err_handle;

	print_wc(filename, file_lwb_count, lwc);

	lwb_count[0] += file_lwb_count[0];
	lwb_count[1] += file_lwb_count[1];
	lwb_count[2] += file_lwb_count[2];

	return 0;

err_handle:
	fprintf(stderr, "mywc: %s: %s\n",
		filename ? filename : "standard input", strerror(err));
	return 1;
}

static void check_option(int argc, char *argv[], int lwc[])
{
	for (int i = 1; i < argc; i++) {
		for (int j = 0; argv[i][j] != '\0'; j++) {
			if (j == 0 && argv[i][0] != '-')
				break;
			if (argv[i][j] == 'l')
				lwc[0] = 1;
			if (argv[i][j] == 'w')
				lwc[1] = 1;
			if (argv[i][j] == 'c')
				lwc[2] = 1;
		}
	}
}

int main(int argc, char *argv[])
{
	int return_val = 0;
	long total_lwb_count[3] = { 0 };
	int lwc[3] = { 0 };

	if (argc == 1)
		return wc_count(NULL, total_lwb_count, lwc);

	check_option(argc, argv, lwc);

	for (int i = 1; i < argc; i++)
		return_val |= wc_count(argv[i], total_lwb_count, lwc);

	if (argc > 2)
		print_wc("total", total_lwb_count, lwc);

	return return_val;
}