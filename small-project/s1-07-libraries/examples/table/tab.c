int table[4] = { 1, 2, 3, 4 };

int sum4(void)
{
	int s = 0;

	for (int i = 0; i < 4; i++)
		s = s + table[i];
	return s;
}
