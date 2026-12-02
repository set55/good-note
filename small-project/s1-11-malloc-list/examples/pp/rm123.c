/* rm123.c：自我測驗 3-2 用；head 是指標變數，串列 1 2 3，沒有頭節點 */
#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

static int push_front(struct node **headp, int val)
{
	struct node *n = malloc(sizeof(*n));

	if (!n)
		return -1;
	n->val = val;
	n->next = *headp;
	*headp = n;
	return 0;
}

static void remove_pp(struct node **headp, int val)
{
	struct node **pp = headp;

	while (*pp && (*pp)->val != val)
		pp = &(*pp)->next;
	if (*pp) {
		struct node *victim = *pp;

		*pp = victim->next;
		free(victim);
	}
}

int main(void)
{
	struct node *head = NULL;	/* 指標變數，不是頭節點 */

	for (int v = 3; v >= 1; v--)	/* 串成 head → 1 → 2 → 3 → NULL */
		if (push_front(&head, v))
			return 1;

	remove_pp(&head, 1);		/* 3-2 的第二問改成 remove_pp(&head, 3) */

	for (struct node *n = head; n; n = n->next)
		printf("%d ", n->val);
	printf("\n");
	while (head) {
		struct node *next = head->next;

		free(head);
		head = next;
	}
	return 0;
}
