/* LWN 導讀第 3 週：NULL 當預設 vs 明寫預設（_DEFAULTS 巨集） */
#include <stdio.h>
#include <errno.h>

struct node;

struct node_ops {
	int (*create)(struct node *n, const char *name);
	int (*show)(struct node *n);
};

struct node {
	const char *name;
	const struct node_ops *ops;
};

/* ---- 寫法一：NULL 代表「沒有」，呼叫端要檢查 ---- */
static int vfs_style_create(struct node *n, const char *name)
{
	if (!n->ops->create)              /* 中間層替驅動決定「沒有就回錯」 */
		return -EACCES;
	return n->ops->create(n, name);
}

/* ---- 寫法二：明寫預設，呼叫端不必檢查 ---- */
static int default_create(struct node *n, const char *name)
{
	(void)n; (void)name;
	return -EACCES;
}

static int default_show(struct node *n)
{
	printf("  [default show] %s\n", n->name);
	return 0;
}

#define NODE_OPS_DEFAULTS \
	.create = default_create, \
	.show   = default_show

static int dir_create(struct node *n, const char *name)
{
	printf("  [dir create] %s/%s\n", n->name, name);
	return 0;
}

static const struct node_ops file_null_ops = { 0 };      /* 全部 NULL */

static const struct node_ops file_ops = {
	NODE_OPS_DEFAULTS,                                  /* 全部用預設 */
};

static const struct node_ops dir_ops = {
	NODE_OPS_DEFAULTS,
	.create = dir_create,                               /* 後寫的蓋掉前面的 */
};

static int plain_create(struct node *n, const char *name)
{
	return n->ops->create(n, name);   /* 不檢查 NULL：ops 保證每格都有值 */
}

int main(void)
{
	struct node f0 = { "f0", &file_null_ops };
	struct node f  = { "f",  &file_ops };
	struct node d  = { "d",  &dir_ops };

	printf("寫法一 f0 create -> %d\n", vfs_style_create(&f0, "x"));
	printf("寫法二 f  create -> %d\n", plain_create(&f, "x"));
	printf("寫法二 d  create -> %d\n", plain_create(&d, "x"));
	printf("d.ops->show 是 default_show？%s\n",
	       d.ops->show == default_show ? "是" : "否");
	d.ops->show(&d);
	return 0;
}
