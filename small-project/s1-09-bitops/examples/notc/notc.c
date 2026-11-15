/* notc.c：~ 和 + 一樣，先把 unsigned char 整數提升成 int 再算 */
int not_uc(unsigned char c)
{
	return ~c;
}

int add_uc(unsigned char a, unsigned char b)
{
	return a + b;
}
