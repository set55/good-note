#include <stdio.h>
#include "unit.h"

int main(void)
{
	printf("%d %.5f %.1f\n", MAX_MILES, km_per_mile, miles_to_km(600));
	return 0;
}
