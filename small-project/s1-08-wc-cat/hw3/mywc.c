#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>

enum { LINES, WORDS, BYTES, NCOUNTS };

static void print_wc(const char *filename, long n[], int show[])
{
	int print_empty = 0;

	for (int i = 0; i < NCOUNTS; i++) {
		if (show[i]) {
			if (print_empty)
				putchar(' ');
			printf("%7ld", n[i]);
			print_empty = 1;
		}
	}
	if (filename != NULL)
		printf(" %s", filename);
	putchar('\n');
}

static int wc_count(const char *filename, long total[], int show[])
{
	int err = 0;
	int in_word = 0;
	int c;
	long n[NCOUNTS] = { 0 };
	FILE *fp = stdin;

	if (filename != NULL && strcmp(filename, "-") != 0)
		fp = fopen(filename, "r");
	if (fp == NULL) {
		err = errno;
		goto err_handle;
	}
	while ((c = fgetc(fp)) != EOF) {
		n[BYTES]++;
		if (c == '\n')
			n[LINES]++;
		if (isspace(c)) {
			in_word = 0;
		} else if (!in_word && isprint(c)) {
			in_word = 1;
			n[WORDS]++;
		}
	}
	if (ferror(fp))
		err = errno;
	if (fp != stdin)
		fclose(fp);
	if (err != 0)
		goto err_handle;
	print_wc(filename, n, show);
	for (int i = 0; i < NCOUNTS; i++)
		total[i] += n[i];
	return 0;

err_handle:
	fprintf(stderr, "mywc: %s: %s\n",
		filename ? filename : "standard input", strerror(err));
	return 1;
}

static int is_option(const char *arg)
{
	return arg[0] == '-' && arg[1] != '\0';
}

static int count_file(int argc, char *argv[], int show[])
{
	int file_count = 0;
	const char *option_letters = "lwc";

	for (int i = 1; i < argc; i++) {
		if (!is_option(argv[i])) {
			file_count++;
			continue;
		}

		for (char *p = argv[i] + 1; *p != '\0'; p++) {
			const char *pos = strchr(option_letters, *p);

			if (pos == NULL) {
				fprintf(stderr,
					"mywc: invalid option -- '%c'\n", *p);
				return -1;
			}
			show[pos - option_letters] = 1;
		}
	}

	if (!show[LINES] && !show[WORDS] && !show[BYTES]) {
		show[LINES] = 1;
		show[WORDS] = 1;
		show[BYTES] = 1;
	}
	return file_count;
}

int main(int argc, char *argv[])
{
	int ret = 0;
	long total[NCOUNTS] = { 0 };
	int show[NCOUNTS] = { 0 };
	int file_count = count_file(argc, argv, show);

	if (file_count == -1)
		return 1;
	if (file_count == 0)
		return wc_count(NULL, total, show);
	for (int i = 1; i < argc; i++) {
		if (is_option(argv[i]))
			continue;
		ret |= wc_count(argv[i], total, show);
	}
	if (file_count > 1)
		print_wc("total", total, show);
	return ret;
}