/* report.c：參考解答（第 10 課作業 4）——輸出格式是一張函式指標表 */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct format {
	const char *name;
	void (*begin)(void);
	void (*item)(unsigned int n, unsigned int ones, int first);
	void (*end)(void);
};

static void nop(void)
{
}

static void text_item(unsigned int n, unsigned int ones, int first)
{
	(void)first;
	printf("%u: hex=0x%x ones=%u\n", n, n, ones);
}

static void csv_begin(void)
{
	puts("n,hex,ones");
}

static void csv_item(unsigned int n, unsigned int ones, int first)
{
	(void)first;
	printf("%u,0x%x,%u\n", n, n, ones);
}

static void json_begin(void)
{
	putchar('[');
}

static void json_item(unsigned int n, unsigned int ones, int first)
{
	printf("%s\n  {\"n\": %u, \"hex\": \"0x%x\", \"ones\": %u}",
	       first ? "" : ",", n, n, ones);
}

static void json_end(void)
{
	puts("\n]");
}

static const struct format formats[] = {
	{ "text", nop,        text_item, nop },
	{ "csv",  csv_begin,  csv_item,  nop },
	{ "json", json_begin, json_item, json_end },
};

static const struct format *find_format(const char *name)
{
	for (size_t i = 0; i < sizeof(formats) / sizeof(formats[0]); i++)
		if (strcmp(formats[i].name, name) == 0)
			return &formats[i];
	return NULL;
}

static unsigned int popcount(unsigned int x)
{
	unsigned int ones = 0;

	for (; x; x &= x - 1)
		ones++;
	return ones;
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

/* 處理一個參數：成功就印一筆並清掉 *first，失敗回傳 1 */
static int report_one(const struct format *fmt, const char *arg, int *first)
{
	unsigned int n;

	if (parse_uint(arg, &n) < 0) {
		fprintf(stderr, "report: '%s': not a valid unsigned int\n", arg);
		return 1;
	}
	fmt->item(n, popcount(n), *first);
	*first = 0;
	return 0;
}

int main(int argc, char *argv[])
{
	const struct format *fmt;
	int status = 0;
	int first = 1;

	if (argc < 3) {
		fprintf(stderr, "usage: report FORMAT N...\n");
		return 2;
	}
	fmt = find_format(argv[1]);
	if (!fmt) {
		fprintf(stderr, "report: unknown format '%s'\n", argv[1]);
		return 2;
	}

	fmt->begin();
	for (int i = 2; i < argc; i++)
		status |= report_one(fmt, argv[i], &first);
	fmt->end();
	return status;
}
