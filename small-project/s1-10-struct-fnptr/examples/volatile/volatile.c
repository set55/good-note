/* volatile.c：volatile 叫編譯器每一次讀寫都真的去碰記憶體 */
int flag;
volatile int vflag;

int reg;
volatile int vreg;

void wait_flag(void)
{
	while (!flag)
		;		/* 等別人把 flag 設成 1 */
}

void wait_vflag(void)
{
	while (!vflag)
		;
}

void poke(void)
{
	reg = 1;
	reg = 2;
}

void vpoke(void)
{
	vreg = 1;
	vreg = 2;
}
