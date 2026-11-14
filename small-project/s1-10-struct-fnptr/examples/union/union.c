/* union.c：所有成員從同一個位址開始，大小是最大的成員 */
#include <stdio.h>
#include <stdint.h>

union word {
	uint32_t u;
	float f;
	unsigned char b[4];
};

/* 有標籤的 union（tagged union）：另外記「現在放的是哪一種」 */
enum kind { K_INT, K_FLOAT };

struct value {
	enum kind kind;
	union {
		int i;
		float f;
	};		/* C11 的匿名 union：直接寫 v.i、v.f */
};

static void print_value(const struct value *v)
{
	switch (v->kind) {
	case K_INT:
		printf("int %d\n", v->i);
		break;
	case K_FLOAT:
		printf("float %g\n", v->f);
		break;
	}
}

int main(void)
{
	union word w;

	printf("sizeof(union word) = %zu\n", sizeof(union word));
	printf("&w.u = %p, &w.f = %p, &w.b = %p\n",
	       (void *)&w.u, (void *)&w.f, (void *)&w.b);

	w.f = 9.0f;
	printf("f = %g, u = 0x%08x, b = %02x %02x %02x %02x\n",
	       w.f, w.u, w.b[0], w.b[1], w.b[2], w.b[3]);

	w.u = 0x41424344;
	printf("u = 0x%08x, b = %c%c%c%c\n", w.u, w.b[0], w.b[1], w.b[2], w.b[3]);

	struct value a = { .kind = K_INT, .i = 42 };
	struct value b = { .kind = K_FLOAT, .f = 2.5f };

	print_value(&a);
	print_value(&b);
	printf("sizeof(struct value) = %zu\n", sizeof(struct value));
	return 0;
}
