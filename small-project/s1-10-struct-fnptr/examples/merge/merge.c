/* merge.c：同樣的讀寫，一般變數會被合併，volatile 不會 */
int x;
volatile int vx;

int read_twice(void)
{
	return x + x;		/* 讀 x 兩次 */
}

int vread_twice(void)
{
	return vx + vx;		/* 讀 vx 兩次 */
}

void add_twice(void)
{
	x += 1;
	x += 1;
}

void vadd_twice(void)
{
	vx += 1;
	vx += 1;
}
