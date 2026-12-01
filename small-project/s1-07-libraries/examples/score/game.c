#include <stdio.h>

int score = 100;

void add(int n);
int get_score(void);

int main(void)
{
	add(5);
	add(5);
	printf("%d %d\n", score, get_score());
	return 0;
}
