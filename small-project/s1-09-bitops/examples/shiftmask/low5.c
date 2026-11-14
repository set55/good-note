#include <stdio.h>

/* noinline：不讓 gcc 把函式展開、在編譯時就算好結果，位移一定由 CPU 在執行時做 */
__attribute__((noinline)) unsigned int ushl(unsigned int x, int n)
{
	return x << n;
}

__attribute__((noinline)) unsigned long ushl64(unsigned long x, int n)
{
	return x << n;
}

int main(void)
{
	int ns[] = { 1, 31, 32, 33, 35, 64, 65 };

	for (size_t i = 0; i < sizeof(ns) / sizeof(ns[0]); i++) {
		int n = ns[i];

		printf("n = %2d  n & 31 = %2d  ushl(1, n) = 0x%08x\n",
		       n, n & 31, ushl(1, n));
	}
	for (size_t i = 0; i < sizeof(ns) / sizeof(ns[0]); i++) {
		int n = ns[i];

		printf("n = %2d  n & 63 = %2d  ushl64(1, n) = 0x%016lx\n",
		       n, n & 63, ushl64(1, n));
	}
	return 0;
}
