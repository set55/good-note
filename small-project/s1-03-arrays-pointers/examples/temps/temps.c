/* temps.c */
#include <stdio.h>

double average(double t[6])
{
	size_t n = sizeof t / sizeof t[0];
	double sum = 0;

	for (size_t i = 0; i < n; i++)
		sum += t[i];
	return sum / n;
}

int main(void)
{
	double t[6] = {10, 20, 30, 40, 50, 60};

	printf("%zu %zu\n", sizeof t, sizeof t[0]);
	printf("%.1f\n", average(t));
	printf("%p %p %p\n", (void *)t, (void *)(t + 1), (void *)(&t + 1));
	return 0;
}
