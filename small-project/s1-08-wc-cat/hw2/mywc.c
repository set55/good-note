#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>

static int wc_count(const char *filename, long *lines, long *words, long *bytes)
{
	int err = 0;
	int in_word = 0;
	int c;
	long byte_count = 0;
	long line_count = 0;
	long word_count = 0;
	FILE *fp = stdin;

	if (filename != NULL && strcmp(filename, "-") != 0)
		fp = fopen(filename, "r");
	if (fp == NULL) {
		err = errno;
		goto err_handle;
	}

	while ((c = fgetc(fp)) != EOF) {
		byte_count++;
		if (c == '\n')
			line_count++;
		if (isspace(c) || !isprint(c)) {
			in_word = 0;
		} else if (!in_word) {
			in_word = 1;
			word_count++;
		}
	}

	if (ferror(fp))
		err = errno;
	if (fp != stdin)
		fclose(fp);
	if (err != 0)
		goto err_handle;

	printf("%7ld %7ld %7ld", line_count, word_count, byte_count);
	if (filename != NULL)
		printf(" %s", filename);
	putchar('\n');

	*lines += line_count;
	*words += word_count;
	*bytes += byte_count;

	return 0;

err_handle:
	fprintf(stderr, "mywc: %s: %s\n",
		filename ? filename : "standard input", strerror(err));
	return 1;
}

int main(int argc, char *argv[])
{
	int return_val = 0;
	long total_lines = 0;
	long total_words = 0;
	long total_bytes = 0;

	if (argc == 1)
		return wc_count(NULL, &total_lines, &total_words, &total_bytes);

	for (int i = 1; i < argc; i++)
		return_val |= wc_count(argv[i], &total_lines, &total_words,
				       &total_bytes);

	if (argc > 2)
		printf("%7ld %7ld %7ld total\n", total_lines, total_words,
		       total_bytes);

	return return_val;
}