/* wipe.c：用完的密碼要清掉；-O2 會把最後那個 memset 刪掉，explicit_bzero 不會 */
#include <stdio.h>
#include <string.h>

int check_memset(const char *input)
{
	char pw[32];
	int ok;

	snprintf(pw, sizeof(pw), "%s", "hunter2");	/* 假裝從檔案讀到密碼 */
	ok = strcmp(input, pw) == 0;
	memset(pw, 0, sizeof(pw));	/* 想清掉堆疊上的密碼 */
	return ok;
}

int check_explicit(const char *input)
{
	char pw[32];
	int ok;

	snprintf(pw, sizeof(pw), "%s", "hunter2");
	ok = strcmp(input, pw) == 0;
	explicit_bzero(pw, sizeof(pw));	/* 保證不會被最佳化掉 */
	return ok;
}

int main(int argc, char *argv[])
{
	const char *in = argc > 1 ? argv[1] : "";

	printf("%d %d\n", check_memset(in), check_explicit(in));
	return 0;
}
