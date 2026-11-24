#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

int main(void)
{
	struct node *n = malloc(sizeof(*n));

	if (!n)
		return 1;
	n->val = 42;
	n->next = NULL;
	free(n);
	printf("val = %d\n", n->val);	/* free 之後還在用 */
	return 0;
}
