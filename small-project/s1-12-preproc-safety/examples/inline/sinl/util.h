#ifndef UTIL_H
#define UTIL_H

static inline int clamp(int x, int lo, int hi)
{
	if (x < lo)
		return lo;
	if (x > hi)
		return hi;
	return x;
}

#endif
