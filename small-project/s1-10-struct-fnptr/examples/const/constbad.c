/* constbad.c：const 擋的是「透過這個名字寫」——四種宣告各擋什麼 */
int main(void)
{
	int a = 1, b = 2;

	const int *p1 = &a;		/* 指向 const int 的指標：*p1 不能改，p1 能改 */
	int *const p2 = &a;		/* const 指標：p2 不能改，*p2 能改 */
	const int *const p3 = &a;	/* 兩個都不能改 */
	int const *p4 = &a;		/* 跟 p1 一樣：const 寫在 int 前後都可以 */

	p1 = &b;	/* OK */
	*p1 = 10;	/* 第 12 行：錯 */
	*p2 = 10;	/* OK */
	p2 = &b;	/* 第 14 行：錯 */
	*p3 = 10;	/* 第 15 行：錯 */
	p3 = &b;	/* 第 16 行：錯 */
	*p4 = 10;	/* 第 17 行：錯 */
	a = 10;		/* OK：a 本身不是 const */
	return 0;
}
