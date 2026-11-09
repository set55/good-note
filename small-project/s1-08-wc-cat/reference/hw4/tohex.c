#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 解析結果：0 是成功，其餘是錯誤種類，也是 errfmt[] 的索引 */
enum { OK, INVALID, RANGE, NOT_ONE_BYTE };

static const char *const errfmt[] = {
	[INVALID]      = "not a valid %s",
	[RANGE]        = "out of range for %s",
	[NOT_ONE_BYTE] = "%s needs exactly one byte",
};

/* 六種型別共用一塊記憶體：每個成員都從 &v 開始 */
union value {
	char c;
	short s;
	int i;
	long l;
	float f;
	double d;
};

static int parse_char(const char *s, union value *v)
{
	if (s[0] == '\0' || s[1] != '\0')
		return NOT_ONE_BYTE;
	v->c = s[0];
	return OK;
}

static int parse_integer(const char *s, long min, long max, long *out)
{
	char *end;
	long n;

	errno = 0;
	n = strtol(s, &end, 10);
	if (end == s || *end != '\0')
		return INVALID;
	if (errno == ERANGE || n < min || n > max)
		return RANGE;
	*out = n;
	return OK;
}

static int parse_short(const char *s, union value *v)
{
	long n;
	int err = parse_integer(s, SHRT_MIN, SHRT_MAX, &n);

	if (!err)
		v->s = n;
	return err;
}

static int parse_int(const char *s, union value *v)
{
	long n;
	int err = parse_integer(s, INT_MIN, INT_MAX, &n);

	if (!err)
		v->i = n;
	return err;
}

static int parse_long(const char *s, union value *v)
{
	return parse_integer(s, LONG_MIN, LONG_MAX, &v->l);
}

static int parse_float(const char *s, union value *v)
{
	char *end;

	errno = 0;
	v->f = strtof(s, &end);
	if (end == s || *end != '\0')
		return INVALID;
	return errno == ERANGE ? RANGE : OK;
}

static int parse_double(const char *s, union value *v)
{
	char *end;

	errno = 0;
	v->d = strtod(s, &end);
	if (end == s || *end != '\0')
		return INVALID;
	return errno == ERANGE ? RANGE : OK;
}

static const struct type {
	const char *name;
	size_t size;
	int (*parse)(const char *s, union value *v);
} types[] = {
	{ "char",   sizeof(char),   parse_char   },
	{ "short",  sizeof(short),  parse_short  },
	{ "int",    sizeof(int),    parse_int    },
	{ "long",   sizeof(long),   parse_long   },
	{ "float",  sizeof(float),  parse_float  },
	{ "double", sizeof(double), parse_double },
};

static const struct type *find_type(const char *name)
{
	for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++)
		if (strcmp(types[i].name, name) == 0)
			return &types[i];
	return NULL;
}

static void print_bytes(const void *addr, size_t n)
{
	const unsigned char *p = addr;
	size_t i;

	printf("  memory:");
	for (i = 0; i < n; i++)
		printf(" %02x", p[i]);
	printf("\n  value:  0x");
	for (i = n; i-- > 0; )
		printf("%02x", p[i]);
	putchar('\n');
}

int main(int argc, char *argv[])
{
	const struct type *t = argc >= 3 ? find_type(argv[1]) : NULL;
	int ret = 0;

	if (!t) {
		fputs("usage: tohex char|short|int|long|float|double VALUE...\n",
		      stderr);
		return 1;
	}

	for (int i = 2; i < argc; i++) {
		union value v;
		int err = t->parse(argv[i], &v);

		if (err) {
			fprintf(stderr, "tohex: '%s': ", argv[i]);
			fprintf(stderr, errfmt[err], t->name);
			fputc('\n', stderr);
			ret = 1;
			continue;
		}
		printf("%s %s (%zu bytes)\n", t->name, argv[i], t->size);
		print_bytes(&v, t->size);
	}
	return ret;
}
