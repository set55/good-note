/* devread.c：操作表——同一段程式碼，換一張函式指標表就換了「裝置」 */
#include <stdio.h>
#include <string.h>

struct dev_ops {
	const char *name;
	size_t (*read)(unsigned char *buf, size_t n);
};

static size_t zero_read(unsigned char *buf, size_t n)	/* 像 /dev/zero */
{
	memset(buf, 0, n);
	return n;
}

static size_t count_read(unsigned char *buf, size_t n)	/* 每次接著上次的數 */
{
	static unsigned char next;

	for (size_t i = 0; i < n; i++)
		buf[i] = next++;
	return n;
}

static size_t null_read(unsigned char *buf, size_t n)	/* 像 /dev/null：讀到的永遠是 EOF */
{
	(void)buf;
	(void)n;
	return 0;
}

static const struct dev_ops devices[] = {
	{ .name = "zero",  .read = zero_read },
	{ .name = "count", .read = count_read },
	{ .name = "null",  .read = null_read },
};

static const struct dev_ops *find_dev(const char *name)
{
	for (size_t i = 0; i < sizeof(devices) / sizeof(devices[0]); i++)
		if (strcmp(devices[i].name, name) == 0)
			return &devices[i];
	return NULL;
}

int main(int argc, char *argv[])
{
	const struct dev_ops *dev;
	unsigned char buf[8];

	if (argc != 2) {
		fprintf(stderr, "usage: devread DEVICE\n");
		return 2;
	}
	dev = find_dev(argv[1]);
	if (!dev) {
		fprintf(stderr, "devread: no such device '%s'\n", argv[1]);
		return 1;
	}
	for (int round = 0; round < 2; round++) {	/* 讀兩次，每次最多 8 byte */
		size_t got = dev->read(buf, sizeof(buf));

		printf("%s: read %zu:", dev->name, got);
		for (size_t i = 0; i < got; i++)
			printf(" %02x", buf[i]);
		putchar('\n');
	}
	return 0;
}
