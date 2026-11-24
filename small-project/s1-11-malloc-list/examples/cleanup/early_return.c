#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSZ 4096

/* 錯誤版：每個錯誤都直接 return，前面拿到的資源沒還 */
static int copy_file(const char *src, const char *dst)
{
	int in, out;
	char *buf;
	ssize_t n;

	in = open(src, O_RDONLY);
	if (in < 0) {
		perror(src);
		return -1;
	}
	buf = malloc(BUFSZ);
	if (!buf) {
		perror("malloc");
		return -1;		/* 漏了 close(in) */
	}
	out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out < 0) {
		perror(dst);
		return -1;		/* 漏了 free(buf)、close(in) */
	}
	while ((n = read(in, buf, BUFSZ)) > 0)
		if (write(out, buf, n) != n)
			return -1;	/* 漏了三樣 */
	close(out);
	free(buf);
	close(in);
	return n < 0 ? -1 : 0;
}

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "usage: %s src dst\n", argv[0]);
		return 2;
	}
	return copy_file(argv[1], argv[2]) ? 1 : 0;
}
