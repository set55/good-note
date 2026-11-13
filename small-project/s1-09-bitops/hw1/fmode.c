#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>

static const struct {
	unsigned int special;
	char with_x;
	char without_x;
} group[] = {
	{ S_ISUID, 's', 'S' },
	{ S_ISGID, 's', 'S' },
	{ S_ISVTX, 't', 'T' },
};

static const char types[16] = {
	[S_IFREG >> 12] = '-',	[S_IFDIR >> 12] = 'd', [S_IFLNK >> 12] = 'l',
	[S_IFCHR >> 12] = 'c',	[S_IFBLK >> 12] = 'b', [S_IFIFO >> 12] = 'p',
	[S_IFSOCK >> 12] = 's',
};

static int print_mode(const char *arg)
{
	char *end;
	char lslformat[11];
	long mode = strtol(arg, &end, 8);
	char *p = lslformat;
	char t;

	if (*end != '\0' || end == arg || mode < 0 || mode > 0177777) {
		fprintf(stderr, "fmode: '%s': not a valid mode\n", arg);
		return 1;
	}
	t = types[(mode & S_IFMT) >> 12];
	*p++ = t ? t : '?';
	for (size_t i = 0; i < sizeof(group) / sizeof(group[0]); i++) {
		long have_x = mode & (S_IXUSR >> 3 * i);
		*p++ = (mode & (S_IRUSR >> 3 * i)) ? 'r' : '-';
		*p++ = (mode & (S_IWUSR >> 3 * i)) ? 'w' : '-';
		if (mode & group[i].special) {
			*p++ = have_x ? group[i].with_x : group[i].without_x;
		} else {
			*p++ = have_x ? 'x' : '-';
		}
	}
	*p = '\0';
	printf("%s %s\n", arg, lslformat);
	return 0;
}

int main(int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "usage: fmode MODE...\n");
		return 2;
	}

	int ret = 0;

	for (int i = 1; i < argc; i++) {
		ret |= print_mode(argv[i]);
	}

	return ret;
}