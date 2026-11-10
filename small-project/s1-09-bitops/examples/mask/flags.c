/* flags.c：用遮罩設定、清除、切換、測試旗標 */
#include <stdio.h>

#define BIT(n)	(1u << (n))

#define F_READ	BIT(0)		/* 0x1 */
#define F_WRITE	BIT(1)		/* 0x2 */
#define F_EXEC	BIT(2)		/* 0x4 */

static void show(const char *what, unsigned int f)
{
	printf("%-20s flags = 0x%x  read=%d write=%d exec=%d\n", what, f,
	       !!(f & F_READ), !!(f & F_WRITE), !!(f & F_EXEC));
}

int main(void)
{
	unsigned int flags = 0;

	show("一開始", flags);
	flags |= F_READ | F_WRITE;
	show("設定 READ、WRITE", flags);
	flags &= ~F_WRITE;
	show("清除 WRITE", flags);
	flags ^= F_EXEC;
	show("切換 EXEC", flags);
	flags ^= F_EXEC;
	show("再切換 EXEC", flags);
	flags |= F_EXEC;
	printf("flags & F_EXEC = %u，!!(flags & F_EXEC) = %d\n",
	       flags & F_EXEC, !!(flags & F_EXEC));
	printf("~F_WRITE = 0x%x\n", ~F_WRITE);
	return 0;
}
