/* poke.c：硬改 const 操作表裡的函式指標，看會不會被擋 */
#include <stdio.h>

static int real_read(void) { return 1; }
static int evil_read(void) { return 666; }

struct ops {
	int (*read)(void);
};

static const struct ops table = { .read = real_read };

int main(void)
{
	struct ops *p = (struct ops *)&table;	/* 硬拿掉 const */

	printf("table at %p\n", (void *)&table);
	p->read = evil_read;			/* 模擬越界寫入改函式指標 */
	printf("read() = %d\n", table.read());
	return 0;
}
