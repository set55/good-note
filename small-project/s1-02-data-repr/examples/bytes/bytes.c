#include <stdio.h>

int main(void)
{
	unsigned int x = 0x0a0b0c0d;
	unsigned char *b = (unsigned char *)&x;
	FILE *f = fopen("x.bin", "wb");

	printf("b[1] = 0x%02x, b[3] = 0x%02x\n", b[1], b[3]);
	fwrite(&x, sizeof(x), 1, f);
	fclose(f);
	return 0;
}
