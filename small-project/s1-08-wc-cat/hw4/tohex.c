#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <limits.h>

enum err_index { SUCCESS, ERR_FORMAT_INVALID, ERR_OUTRANGE, ERR_CHAR_INVALID };

union u {
	char c;
	short s;
	int i;
	long l;
	float f;
	double d;
};

struct rule {
	const char *name;
	size_t size;
	int (*parse)(union u *u, char *val);
};

static const char *const err_msg[] = {
	[ERR_FORMAT_INVALID] = "tohex: '%s': not a valid %s\n",
	[ERR_OUTRANGE] = "tohex: '%s': out of range for %s\n",
	[ERR_CHAR_INVALID] = "tohex: '%s': %s needs exactly one byte\n"
};

static void print_err(int err_code, char *origin_value, const char *name)
{
	fprintf(stderr, err_msg[err_code], origin_value, name);
}

static void print_bytes(size_t byte_length, const void *addr)
{
	const unsigned char *p = addr;
	printf("(%zu bytes)\n", byte_length);
	printf("  memory:");
	for (size_t i = 0; i < byte_length; i++)
		printf(" %02x", p[i]);
	printf("\n  value:  0x");
	for (size_t i = byte_length; i-- > 0;)
		printf("%02x", p[i]);
	putchar('\n');
}

static int parse_char(union u *out, char *val)
{
	if (val[0] == '\0' || val[1] != '\0')
		return ERR_CHAR_INVALID;
	out->c = val[0];
	return SUCCESS;
}

static int parse_decimal(long *re, char *val, long max, long min)
{
	char *end;
	long temp;

	errno = 0;
	temp = strtol(val, &end, 10);
	if (val == end || *end != '\0')
		return ERR_FORMAT_INVALID;
	if (temp > max || temp < min || errno == ERANGE)
		return ERR_OUTRANGE;
	*re = temp;
	return SUCCESS;
}

static int parse_short(union u *out, char *val)
{
	long temp;
	int ret = parse_decimal(&temp, val, SHRT_MAX, SHRT_MIN);

	if (!ret)
		out->s = temp;
	return ret;
}

static int parse_int(union u *out, char *val)
{
	long temp;
	int ret = parse_decimal(&temp, val, INT_MAX, INT_MIN);

	if (!ret)
		out->i = temp;
	return ret;
}

static int parse_long(union u *out, char *val)
{
	long temp;
	int ret = parse_decimal(&temp, val, LONG_MAX, LONG_MIN);

	if (!ret)
		out->l = temp;
	return ret;
}

static int parse_float(union u *out, char *val)
{
	char *end;
	float result;

	errno = 0;
	result = strtof(val, &end);
	if (val == end || *end != '\0')
		return ERR_FORMAT_INVALID;
	if (errno == ERANGE)
		return ERR_OUTRANGE;
	out->f = result;
	return 0;
}

static int parse_double(union u *out, char *val)
{
	char *end;
	double result;

	errno = 0;
	result = strtod(val, &end);
	if (val == end || *end != '\0')
		return ERR_FORMAT_INVALID;
	if (errno == ERANGE)
		return ERR_OUTRANGE;
	out->d = result;
	return 0;
}

static const struct rule rules[] = {
	{ "char", sizeof(char), parse_char },
	{ "short", sizeof(short), parse_short },
	{ "int", sizeof(int), parse_int },
	{ "long", sizeof(long), parse_long },
	{ "float", sizeof(float), parse_float },
	{ "double", sizeof(double), parse_double },
};

static int to_hex(const struct rule *r, int argc, char *argv[])
{
	int ret = 0;

	for (int i = 2; i < argc; i++) {
		union u temp;
		int temp_ret = r->parse(&temp, argv[i]);

		if (temp_ret) {
			ret = 1;
			print_err(temp_ret, argv[i], r->name);
			continue;
		}
		printf("%s %s ",r->name, argv[i]);
		print_bytes(r->size, &temp);
	}
	return ret;
}

static const struct rule *find_rule(char *c_type)
{
	for (size_t i = 0; i < (sizeof rules / sizeof rules[0]); i++) {
		if (!strcmp(c_type, rules[i].name))
			return &rules[i];
	}
	return NULL;
}

int main(int argc, char *argv[])
{
	const struct rule *r = argc < 3 ? NULL : find_rule(argv[1]);

	if (r == NULL) {
		fprintf(stderr,
			"usage: tohex char|short|int|long|float|double VALUE...\n");
		return 1;
	}
	return to_hex(r, argc, argv);
}