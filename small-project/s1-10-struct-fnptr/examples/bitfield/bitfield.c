/* bitfield.c：位元欄位——讓編譯器替你做第 9 課的位移與遮罩 */
#include <stdio.h>
#include <string.h>

struct perm {
	unsigned int other : 3;	/* 最低 3 位（gcc 在 x86-64 從低位開始放） */
	unsigned int group : 3;
	unsigned int owner : 3;
	unsigned int special : 3;	/* setuid、setgid、sticky */
	unsigned int type  : 4;
};

int main(void)
{
	struct perm p = { 0 };
	unsigned int raw;

	p.owner = 7;		/* rwx */
	p.group = 5;		/* r-x */
	p.other = 4;		/* r-- */
	p.special = 0;
	p.type = 8;		/* 一般檔案：0100000 >> 12 */
	memcpy(&raw, &p, sizeof(raw));
	printf("sizeof(struct perm) = %zu\n", sizeof(struct perm));
	printf("raw = 0%o (0x%x)\n", raw, raw);

	p.other = 9;		/* 9 放不進 3 個位元 */
	printf("other = %u\n", p.other);
	return 0;
}
