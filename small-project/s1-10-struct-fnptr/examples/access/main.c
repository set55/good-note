/* main.c：呼叫 access.c 的 set_group，看那個 byte 前後的值 */
#include <stdio.h>
#include <string.h>

struct perm {
	unsigned int other : 3;
	unsigned int group : 3;
};

void set_group(struct perm *p, unsigned int v);

int main(void)
{
	struct perm p = { .other = 5, .group = 2 };
	unsigned char b;

	memcpy(&b, &p, 1);
	printf("before: byte = 0x%02x\n", b);
	set_group(&p, 14);	/* 14 = 1110₂，放不進 3 位 */
	memcpy(&b, &p, 1);
	printf("after:  byte = 0x%02x, other = %u, group = %u\n", b, p.other, p.group);
	return 0;
}
