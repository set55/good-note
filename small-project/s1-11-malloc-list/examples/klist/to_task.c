#include "mylist.h"

struct task {
	int pid;
	char name[12];
	struct list_head all;
	struct list_head run;
};

struct task *from_all(struct list_head *p)
{
	return container_of(p, struct task, all);
}

struct task *from_run(struct list_head *p)
{
	return container_of(p, struct task, run);
}
