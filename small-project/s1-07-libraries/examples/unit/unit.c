#include "unit.h"

const double km_per_mile = 1.609;

double miles_to_km(double miles)
{
	if (miles > MAX_MILES)
		miles = MAX_MILES;
	return miles * km_per_mile;
}
