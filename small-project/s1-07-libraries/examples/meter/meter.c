int calls = 0;
int level = 0;

void bump(int v)
{
	calls = calls + 1;
	level = level + v;
}
