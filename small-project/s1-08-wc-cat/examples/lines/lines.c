#include <stdio.h>

/* 三種數行的規則，對同一個檔案各數一次 */
int main(int argc, char *argv[])
{
	for (int i = 1; i < argc; i++) {
		FILE *fp = fopen(argv[i], "r");
		if (!fp) {
			perror(argv[i]);
			continue;
		}
		long nl = 0, guess = 0, starts = 0;
		int c, prev = '\n';	/* 開頭當成「剛換完行」 */

		while ((c = getc(fp)) != EOF) {
			if (c == '\n')
				nl++;
			if (prev == '\n')	/* 這個 byte 是一行的開頭 */
				starts++;
			prev = c;
		}
		/* 作答的規則：讀到第一個 byte 就 +1，其他照樣每個 \n +1 */
		guess = nl + (ftell(fp) > 0);
		printf("%-11s wc=%ld  guess=%ld  starts=%ld\n", argv[i], nl, guess, starts);
		fclose(fp);
	}
	return 0;
}
