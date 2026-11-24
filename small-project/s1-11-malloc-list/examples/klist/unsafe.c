#include <stdio.h>
#include <stdlib.h>
#include "mylist.h"

struct item {
	int val;
	struct list_head node;
};

int main(void)
{
	LIST_HEAD(head);
	struct item *it;

	for (int i = 1; i <= 3; i++) {
		it = malloc(sizeof(*it));
		if (!it)
			return 1;
		it->val = i;
		list_add_tail(&it->node, &head);
	}

	/* 錯：沒有用 _safe，free 之後 for 的第三段還要讀 it->node.next */
	list_for_each_entry(it, &head, node) {
		printf("free %d\n", it->val);
		free(it);
	}
	return 0;
}
