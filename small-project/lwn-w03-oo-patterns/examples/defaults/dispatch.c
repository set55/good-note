/* LWN 導讀第 3 週：呼叫端檢查 NULL 與不檢查，編出來差什麼（只編譯、不連結） */
#include <errno.h>

struct node;

struct node_ops {
	int (*create)(struct node *n, const char *name);
};

struct node {
	const char *name;
	const struct node_ops *ops;
};

int call_checked(struct node *n, const char *name)
{
	if (!n->ops->create)
		return -EACCES;
	return n->ops->create(n, name);
}

int call_plain(struct node *n, const char *name)
{
	return n->ops->create(n, name);
}
