int total = 0;
static int seen = 0;
extern int limit;

int add(int n)
{
	static int calls = 0;

	calls = calls + 1;
	seen = seen + 1;
	total = total + n;
	return total > limit;
}
