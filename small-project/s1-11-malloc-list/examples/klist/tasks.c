#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mylist.h"

struct task {
	int pid;
	char name[12];
	struct list_head all;		/* 掛在「全部的 task」串列上 */
	struct list_head run;		/* 掛在「可執行」串列上 */
};

static LIST_HEAD(all_tasks);
static LIST_HEAD(run_queue);

static struct task *task_new(int pid, const char *name)
{
	struct task *t = malloc(sizeof(*t));

	if (!t)
		return NULL;
	t->pid = pid;
	snprintf(t->name, sizeof(t->name), "%s", name);
	list_add_tail(&t->all, &all_tasks);
	INIT_LIST_HEAD(&t->run);
	return t;
}

int main(void)
{
	static const char *names[] = { "init", "sshd", "bash", "vim" };
	struct task *t, *n;

	printf("offsetof(all) = %zu, offsetof(run) = %zu, sizeof = %zu\n",
	       offsetof(struct task, all), offsetof(struct task, run),
	       sizeof(struct task));

	for (int i = 0; i < 4; i++)
		if (!task_new(i + 1, names[i]))
			return 1;

	/* pid 2、4 可執行 */
	list_for_each_entry(t, &all_tasks, all)
		if (t->pid % 2 == 0)
			list_add_tail(&t->run, &run_queue);

	t = list_entry(all_tasks.next, struct task, all);
	printf("第一個 task = %p，&t->all = %p，差 %td\n",
	       (void *)t, (void *)&t->all, (char *)&t->all - (char *)t);

	printf("all:");
	list_for_each_entry(t, &all_tasks, all)
		printf(" %d:%s", t->pid, t->name);
	printf("\nrun:");
	list_for_each_entry(t, &run_queue, run)
		printf(" %d:%s", t->pid, t->name);
	printf("\n");

	/* 全部釋放：邊走邊刪要用 _safe */
	list_for_each_entry_safe(t, n, &all_tasks, all) {
		list_del(&t->all);
		free(t);
	}
	printf("all 空了？%s\n", list_empty(&all_tasks) ? "是" : "不是");
	return 0;
}
