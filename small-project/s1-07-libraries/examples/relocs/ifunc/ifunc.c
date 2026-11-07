/* ifunc.c：GNU ifunc，執行時才決定 fast() 用哪個版本，看 R_X86_64_IRELATIVE */
#include <stdio.h>

static int fast_v1(void) { return 1; }
static int fast_v2(void) { return 2; }

/* 解析函式（resolver）：ld.so 載入時呼叫它，回傳值就是 fast 的位址 */
static int (*resolve_fast(void))(void)
{
	return fast_v2;
}

int fast(void) __attribute__((ifunc("resolve_fast")));

int main(void)
{
	printf("fast() = %d\n", fast());
	return 0;
}
