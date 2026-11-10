/* fmode.c：把八進位的檔案模式印成 ls -l 的 10 個字元（參考解答） */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define S_TYPE_MASK	0170000

/* 檔案類型：類型位元的值 → ls 印的字元 */
static const struct {
	unsigned int bits;
	char letter;
} types[] = {
	{ 0100000, '-' }, { 0040000, 'd' }, { 0120000, 'l' }, { 0020000, 'c' },
	{ 0060000, 'b' }, { 0010000, 'p' }, { 0140000, 's' },
};

/* 三組權限：讀寫執行位元的位移量，與這一組的特殊位元及它的兩種寫法 */
static const struct {
	int shift;
	unsigned int special;
	char with_x, without_x;
} groups[] = {
	{ 6, 04000, 's', 'S' },		/* 擁有者 + setuid */
	{ 3, 02000, 's', 'S' },		/* 群組 + setgid */
	{ 0, 01000, 't', 'T' },		/* 其他人 + sticky */
};

static char type_letter(unsigned int mode)
{
	for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++)
		if ((mode & S_TYPE_MASK) == types[i].bits)
			return types[i].letter;
	return '?';
}

static void mode_string(unsigned int mode, char out[11])
{
	char *p = out;

	*p++ = type_letter(mode);
	for (size_t i = 0; i < sizeof(groups) / sizeof(groups[0]); i++) {
		unsigned int rwx = (mode >> groups[i].shift) & 07;
		int x = rwx & 01;

		*p++ = rwx & 04 ? 'r' : '-';
		*p++ = rwx & 02 ? 'w' : '-';
		if (mode & groups[i].special)
			*p++ = x ? groups[i].with_x : groups[i].without_x;
		else
			*p++ = x ? 'x' : '-';
	}
	*p = '\0';
}

static int parse_mode(const char *s, unsigned int *mode)
{
	char *end;
	long v;

	errno = 0;
	v = strtol(s, &end, 8);
	if (end == s || *end != '\0' || errno == ERANGE || v < 0 || v > 0177777)
		return -1;
	*mode = v;
	return 0;
}

int main(int argc, char *argv[])
{
	int ret = 0;

	if (argc < 2) {
		fprintf(stderr, "usage: fmode MODE...\n");
		return 2;
	}
	for (int i = 1; i < argc; i++) {
		unsigned int mode;
		char str[11];

		if (parse_mode(argv[i], &mode)) {
			fprintf(stderr, "fmode: '%s': not a valid mode\n", argv[i]);
			ret = 1;
			continue;
		}
		mode_string(mode, str);
		printf("%s %s\n", argv[i], str);
	}
	return ret;
}
