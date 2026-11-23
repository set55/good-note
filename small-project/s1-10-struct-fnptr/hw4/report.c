#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

struct output_format {
	const char *name;
	void (*begin)(void);
	void (*end)(void);
	void (*item)(unsigned int n, const char *sep);
};

static int get_ones(unsigned int i)
{
	int counts = 0;

	for (; i; i >>= 1)
		counts += i & 1;
	return counts;
}

static int get_num(const char *num, unsigned int *np)
{
	char *end;
	long l = strtol(num, &end, 10);

	if (end == num || *end != '\0' || l < 0 || l > UINT_MAX) {
		fprintf(stderr, "report: '%s': not a valid unsigned int\n",
			num);
		return -1;
	}
	*np = l;
	return 0;
}

static void nop(void)
{
}

static void csv_begin(void)
{
	printf("n,hex,ones\n");
}

static void json_begin(void)
{
	printf("[");
}

static void json_end(void)
{
	printf("\n]\n");
}

static void text_item(unsigned int n, const char *sep)
{
	(void)sep;
	printf("%u: hex=0x%x ones=%d\n", n, n, get_ones(n));
}

static void csv_item(unsigned int n, const char *sep)
{
	(void)sep;
	printf("%u,0x%x,%d\n", n, n, get_ones(n));
}

static void json_item(unsigned int n, const char *sep)
{
	printf("%s\n  {\"n\": %u, \"hex\": \"0x%x\", \"ones\": %d}", sep, n, n,
	       get_ones(n));
}

static const struct output_format output_formats[] = {
	{ "text", nop, nop, text_item },
	{ "csv", csv_begin, nop, csv_item },
	{ "json", json_begin, json_end, json_item }
};

static const struct output_format *find_format(const char *format)
{
	for (size_t i = 0;
	     i < sizeof(output_formats) / sizeof(output_formats[0]); i++) {
		if (!strcmp(format, output_formats[i].name))
			return &output_formats[i];
	}
	return NULL;
}

static int report_one(const struct output_format *of, const char *num,
		      const char **sep)
{
	unsigned int n;

	if (get_num(num, &n) < 0)
		return 1;
	of->item(n, *sep);
	*sep = ",";
	return 0;
}

int main(int argc, char *argv[])
{
	if (argc < 3) {
		fprintf(stderr, "usage: report FORMAT N...\n");
		return 2;
	}

	const struct output_format *of = find_format(argv[1]);
	int ret = 0;
	const char *sep = "";

	if (of == NULL) {
		fprintf(stderr, "report: unknown format '%s'\n", argv[1]);
		return 2;
	}
	of->begin();
	for (int nc = 2; nc < argc; nc++) {
		ret |= report_one(of, argv[nc], &sep);
	}
	of->end();

	return ret;
}