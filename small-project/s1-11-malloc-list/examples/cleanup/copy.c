#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSZ 4096

/* 把 src 複製到 dst；成功回傳 0，失敗回傳 -1 */
static int copy_file(const char *src, const char *dst)
{
	int ret = -1;
	int in, out;
	char *buf;
	ssize_t n;

	in = open(src, O_RDONLY);
	if (in < 0) {
		perror(src);
		goto out;
	}
	buf = malloc(BUFSZ);
	if (!buf) {
		perror("malloc");
		goto out_close_in;
	}
	out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out < 0) {
		perror(dst);
		goto out_free;
	}
	while ((n = read(in, buf, BUFSZ)) > 0) {
		if (write(out, buf, n) != n) {
			perror("write");
			goto out_close_out;
		}
	}
	if (n < 0) {
		perror("read");
		goto out_close_out;
	}
	ret = 0;

out_close_out:
	close(out);
out_free:
	free(buf);
out_close_in:
	close(in);
out:
	return ret;
}

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "usage: %s src dst\n", argv[0]);
		return 2;
	}
	return copy_file(argv[1], argv[2]) ? 1 : 0;
}
