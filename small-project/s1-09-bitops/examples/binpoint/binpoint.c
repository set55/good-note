/* binpoint.c：%a 用十六進位印出浮點數正規化後的「1.xxx × 2^指數」 */
#include <math.h>
#include <stdio.h>

int main(void)
{
	float vals[] = { 9.0f, 1.125f, 2.5f, 0.1f };

	for (size_t i = 0; i < sizeof vals / sizeof vals[0]; i++)
		printf("%-11.9g %a\n", vals[i], vals[i]);
	printf("ldexpf(1.125f, 3) = %g\n", ldexpf(1.125f, 3));
	return 0;
}
