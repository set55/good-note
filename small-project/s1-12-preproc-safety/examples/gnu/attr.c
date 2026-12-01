#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

__attribute__((format(printf, 1, 2)))
static void log_msg(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}

__attribute__((noreturn))
static void die(const char *why)
{
	fprintf(stderr, "fatal: %s\n", why);
	exit(1);
}

__attribute__((warn_unused_result))
static int reserve(int n)
{
	return n > 100 ? -1 : 0;
}

static int pick(int x)
{
	if (x > 0)
		return x;
	die("x must be positive");
}

int main(void)
{
	int __attribute__((unused)) debug_level = 3;
	long big = 5;

	log_msg("big = %d\n", big);
	reserve(200);
	return pick(1) - 1;
}
