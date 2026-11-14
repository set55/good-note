#include <math.h>
#include <stdio.h>

int main(void)
{
	float xs[] = { 1.0f, 2.0f, 1024.0f, 8388608.0f, 16777216.0f, 33554432.0f };

	for (size_t i = 0; i < sizeof(xs) / sizeof(xs[0]); i++) {
		float x = xs[i];
		float next = nextafterf(x, INFINITY);

		printf("%12.1f 的下一個 float = %.10g，間距 = %.10g\n",
		       x, next, next - x);
	}
	return 0;
}
