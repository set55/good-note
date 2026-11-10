/* perm.c：從檔案模式取出「誰、能做什麼」三組位元 */
#include <stdio.h>

static void print_rwx(unsigned int mode)
{
	static const char letters[] = "rwx";

	/* 三組由左到右：擁有者（位移 6）、群組（3）、其他人（0） */
	for (int shift = 6; shift >= 0; shift -= 3) {
		unsigned int three = (mode >> shift) & 07;

		for (int i = 0; i < 3; i++)
			putchar(three & (04 >> i) ? letters[i] : '-');
	}
}

int main(void)
{
	unsigned int modes[] = { 0100644, 0100755, 040700, 0100600 };

	for (int i = 0; i < 4; i++) {
		unsigned int m = modes[i];

		printf("mode = 0%06o  類型位元 = 0%06o  權限 = 0%03o  ",
		       m, m & 0170000, m & 0777);
		print_rwx(m);
		putchar('\n');
	}
	return 0;
}
