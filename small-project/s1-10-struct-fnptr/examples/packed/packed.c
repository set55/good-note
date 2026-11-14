/* packed.c：尾巴的 padding 是為了陣列；packed 拿掉 padding 的代價 */
#include <stdio.h>
#include <stddef.h>

struct tail {
	int i;
	char c;
};

struct tight {
	int i;
	char c;
} __attribute__((packed));

int main(void)
{
	struct tail t[2];
	struct tight p[2];

	printf("sizeof(struct tail)  = %zu, _Alignof = %zu\n",
	       sizeof(struct tail), _Alignof(struct tail));
	printf("sizeof(struct tight) = %zu, _Alignof = %zu\n",
	       sizeof(struct tight), _Alignof(struct tight));
	printf("&t[0].i = %p, &t[1].i = %p\n", (void *)&t[0].i, (void *)&t[1].i);
	printf("&p[0].i = %p, &p[1].i = %p\n", (void *)&p[0].i, (void *)&p[1].i);

	int *ip = &p[1].i;	/* 取 packed 欄位的位址：gcc 會警告 */
	*ip = 7;
	printf("p[1].i = %d\n", p[1].i);
	return 0;
}
