/* vaopt.c：C23 的 __VA_OPT__（只看前處理結果：gcc -E -P vaopt.c） */
#include <stdio.h>

#define LOG3(fmt, ...)	printf("[log] " fmt __VA_OPT__(,) __VA_ARGS__)
#define T(x, ...)	[x __VA_OPT__(has:) __VA_ARGS__]

int main(void)
{
	int n = 3;

	LOG3("n = %d\n", n);
	LOG3("start\n");
	return 0;
}

/* 下面兩個不是 C，只給 gcc -E 看展開結果 */
#ifdef SHOW_T
T(a, 1, 2)
T(a)
#endif
