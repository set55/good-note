/* qualifier.c：把「指向 const 的指標」交給收 char * 的函式，gcc 會警告 */
#include <stdio.h>

static void upcase(char *s)	/* 會改字串：參數不是 const */
{
	for (; *s; s++)
		if (*s >= 'a' && *s <= 'z')
			*s -= 'a' - 'A';
}

static size_t count_a(const char *s)	/* 只讀：參數寫 const，呼叫者一看就知道不會被改 */
{
	size_t n = 0;

	for (; *s; s++)
		n += *s == 'a';
	return n;
}

int main(void)
{
	char buf[] = "banana";		/* 陣列：字串複製到堆疊上，可以改 */
	const char *name = buf;

	printf("%zu\n", count_a(buf));	/* char * 交給 const char *：OK，加上 const 不用轉型 */
	upcase(name);			/* const char * 交給 char *：警告 */
	printf("%s\n", buf);
	return 0;
}
