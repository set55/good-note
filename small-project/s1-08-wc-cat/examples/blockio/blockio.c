/* blockio.c：fread／fwrite 的回傳值是「元素個數」；最後不滿一個元素；寫錯方向；struct 連 padding 一起寫 */
#include <errno.h>
#include <stdio.h>
#include <string.h>

struct rec {
	char tag;
	int val;
};

static void dump(const char *path)
{
	FILE *f = fopen(path, "rb");
	int c;

	if (!f)
		return;
	printf("  %s 的內容：", path);
	while ((c = getc(f)) != EOF)
		printf(" %02x", c);
	printf("\n");
	fclose(f);
}

int main(void)
{
	const char *s = "0123456789";
	char buf[24];
	size_t r;
	FILE *f;

	/* ① 同樣寫 10 個 byte，回傳值的單位不同 */
	f = fopen("ten.bin", "wb");
	if (!f)
		return 1;
	printf("① fwrite(s, 1, 10) = %zu\n", fwrite(s, 1, 10, f));
	printf("① fwrite(s, 10, 1) = %zu\n", fwrite(s, 10, 1, f));
	fclose(f);

	/* ② 檔案 20 byte，一個元素 8 byte、要 3 個（24 byte）：只回 2 */
	f = fopen("ten.bin", "rb");
	if (!f)
		return 1;
	memset(buf, '.', sizeof(buf));
	r = fread(buf, 8, 3, f);
	printf("② fread(buf, 8, 3) = %zu，feof = %d，ferror = %d，buf = %.24s\n",
	       r, feof(f) != 0, ferror(f) != 0, buf);
	fclose(f);

	/* ③ 寫錯方向：對 "rb" 的 FILE * 寫、對 "wb" 的讀 */
	f = fopen("ten.bin", "rb");
	if (!f)
		return 1;
	errno = 0;
	r = fwrite(s, 1, 10, f);
	printf("③ 對 \"rb\" 寫：fwrite = %zu，ferror = %d，errno = %s\n",
	       r, ferror(f) != 0, strerror(errno));
	fclose(f);
	f = fopen("out.bin", "wb");
	if (!f)
		return 1;
	errno = 0;
	r = fread(buf, 1, 10, f);
	printf("③ 對 \"wb\" 讀：fread = %zu，ferror = %d，errno = %s\n",
	       r, ferror(f) != 0, strerror(errno));
	fclose(f);

	/* ④ 整個 struct 寫出去：padding 也一起寫 */
	struct rec in, out;

	memset(&out, 0xaa, sizeof(out));	/* 先把 padding 填成 0xaa，看得出來 */
	out.tag = 'A';
	out.val = 0;
	f = fopen("rec.bin", "wb");
	if (!f)
		return 1;
	printf("④ sizeof(struct rec) = %zu，fwrite = %zu\n", sizeof(out),
	       fwrite(&out, sizeof(out), 1, f));
	fclose(f);
	dump("rec.bin");
	f = fopen("rec.bin", "rb");
	if (!f)
		return 1;
	r = fread(&in, sizeof(in), 1, f);
	printf("④ 讀回來：fread = %zu，tag = %c，val = %d\n", r, in.tag, in.val);
	fclose(f);
	return 0;
}
