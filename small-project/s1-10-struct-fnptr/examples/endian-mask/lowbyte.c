/* lowbyte.c：對值做遮罩 vs 讀最低位址的那個 byte */
unsigned int low_by_mask(unsigned int *p)
{
	return *p & 0xff;		/* 對值做遮罩 */
}

unsigned int low_by_addr(unsigned int *p)
{
	return *(unsigned char *)p;	/* 讀最低位址的那個 byte */
}
