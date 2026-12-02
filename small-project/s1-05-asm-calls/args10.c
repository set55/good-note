/* args10.c：10 個 char 參數 */
int sum10(char a, char b, char c, char d, char e,
	  char f, char g, char h, char i, char j)
{
	return a + b + c + d + e + f + g + h + i + j;
}

int call10(void)
{
	int r = sum10(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
	return r * 2;
}
