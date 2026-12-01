#include <stdio.h>
#include <string.h>

int main(void)
{
	char d[8];
	int n;
	size_t m;

	n = snprintf(d, sizeof(d), "%s-%d", "eth", 12);
	printf("snprintf: %d \"%s\"\n", n, d);
	n = snprintf(d, sizeof(d), "%s-%d", "wlan", 12345);
	printf("snprintf: %d \"%s\"\n", n, d);

	m = strlcpy(d, "lo", sizeof(d));
	printf("strlcpy:  %zu \"%s\"\n", m, d);
	m = strlcpy(d, "kernel-dev", sizeof(d));
	printf("strlcpy:  %zu \"%s\"\n", m, d);
	return 0;
}
