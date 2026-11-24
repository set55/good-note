#include <stdio.h>
#include <stdlib.h>

struct node {
	int val;
	struct node *next;
};

/* 指標的指標：改的是呼叫者的那個指標變數 */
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

/* 版本一：要特判「刪的是第一個」 */
static void remove_special(struct node **headp, int val)
{
	struct node *prev = NULL;
	struct node *cur = *headp;

	while (cur && cur->val != val) {
		prev = cur;
		cur = cur->next;
	}
	if (!cur)
		return;
	if (!prev)
		*headp = cur->next;	/* 刪的是第一個 */
	else
		prev->next = cur->next;
	free(cur);
}

/* 版本二：pp 指向「指向目前節點的那個指標」，第一個節點不必特判 */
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

static void print(const char *tag, const struct node *n)
{
	printf("%-16s", tag);
	for (; n; n = n->next)
		printf(" %d", n->val);
	printf("\n");
}

static void free_all(struct node *n)
{
	while (n) {
		struct node *next = n->next;

		free(n);
		n = next;
	}
}

int main(void)
{
	struct node *head = NULL;

	for (int v = 5; v >= 1; v--)
		if (push_front(&head, v))
			return 1;
	print("start", head);
	remove_special(&head, 1);
	print("special del 1", head);
	remove_special(&head, 4);
	print("special del 4", head);
	remove_pp(&head, 2);
	print("pp del 2", head);
	remove_pp(&head, 5);
	print("pp del 5", head);
	remove_pp(&head, 9);
	print("pp del 9", head);
	free_all(head);
	return 0;
}
