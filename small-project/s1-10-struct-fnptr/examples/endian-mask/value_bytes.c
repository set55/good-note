/* value_bytes.c：對值做遮罩 vs 透過指標一格一格看記憶體 */
#include <stdio.h>

int main(void)
{
	unsigned int v = 0x12345678;
	unsigned char *b = (unsigned char *)&v;

	printf("v & 0xff        = 0x%x\n", v & 0xff);
	printf("(v >> 24) & 0xff = 0x%x\n", (v >> 24) & 0xff);
	printf("bytes in memory: %02x %02x %02x %02x\n", b[0], b[1], b[2], b[3]);
	return 0;
}
