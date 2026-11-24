#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mylist.h"

#define MAX_ID		99999
#define NAME_MAX_LEN	15
#define MAX_ARGS	3

struct task {
	int id;
	char name[NAME_MAX_LEN + 1];
	struct list_head all;	/* 全部的 task，依加入順序 */
	struct list_head run;	/* 執行佇列；不在佇列時指回自己 */
};

static LIST_HEAD(all_tasks);
static LIST_HEAD(run_queue);

static struct task *find_task(int id)
{
	struct task *t;

	list_for_each_entry(t, &all_tasks, all)
		if (t->id == id)
			return t;
	return NULL;
}

/* 整個欄位都是數字、1～MAX_ID 才算；不合法回傳 -1 */
static int parse_id(const char *s)
{
	int id = 0;

	if (!*s || strlen(s) > 5)
		return -1;
	for (; *s; s++) {
		if (*s < '0' || *s > '9')
			return -1;
		id = id * 10 + (*s - '0');
	}
	return id >= 1 && id <= MAX_ID ? id : -1;
}

static int cmd_add(int id, const char *name)
{
	struct task *t;

	if (find_task(id)) {
		fprintf(stderr, "dup %d\n", id);
		return -1;
	}
	t = malloc(sizeof(*t));
	if (!t) {
		perror("malloc");
		exit(1);
	}
	t->id = id;
	strcpy(t->name, name);
	INIT_LIST_HEAD(&t->run);
	list_add_tail(&t->all, &all_tasks);
	return 0;
}

static int cmd_run(int id)
{
	struct task *t = find_task(id);

	if (!t) {
		fprintf(stderr, "no %d\n", id);
		return -1;
	}
	if (list_empty(&t->run))
		list_add_tail(&t->run, &run_queue);
	return 0;
}

static int cmd_del(int id)
{
	struct task *t = find_task(id);

	if (!t) {
		fprintf(stderr, "no %d\n", id);
		return -1;
	}
	list_del(&t->all);
	if (!list_empty(&t->run))
		list_del(&t->run);
	free(t);
	return 0;
}

static void cmd_next(void)
{
	struct task *t;

	if (list_empty(&run_queue)) {
		printf("idle\n");
		return;
	}
	t = list_entry(run_queue.next, struct task, run);
	printf("next %d %s\n", t->id, t->name);
	list_del(&t->run);
	list_add_tail(&t->run, &run_queue);
}

static void cmd_list(void)
{
	struct task *t;

	printf("all:");
	list_for_each_entry(t, &all_tasks, all)
		printf(" %d", t->id);
	printf("\nrun:");
	list_for_each_entry(t, &run_queue, run)
		printf(" %d", t->id);
	printf("\n");
}

/* 回傳 0 成功、-1 失敗（錯誤訊息已印） */
static int do_line(char *line)
{
	char copy[128];
	char *argv[MAX_ARGS + 1];
	int argc = 0, id = -1;
	char *tok;

	strcpy(copy, line);
	for (tok = strtok(line, " \t"); tok; tok = strtok(NULL, " \t")) {
		if (argc > MAX_ARGS)
			break;
		argv[argc++] = tok;
	}
	if (argc == 0)
		return 0;
	if (argc >= 2)
		id = parse_id(argv[1]);

	if (argc == 3 && !strcmp(argv[0], "add") && id > 0 &&
	    strlen(argv[2]) <= NAME_MAX_LEN)
		return cmd_add(id, argv[2]);
	if (argc == 2 && !strcmp(argv[0], "run") && id > 0)
		return cmd_run(id);
	if (argc == 2 && !strcmp(argv[0], "del") && id > 0)
		return cmd_del(id);
	if (argc == 1 && !strcmp(argv[0], "next")) {
		cmd_next();
		return 0;
	}
	if (argc == 1 && !strcmp(argv[0], "list")) {
		cmd_list();
		return 0;
	}
	fprintf(stderr, "bad: %s\n", copy);
	return -1;
}

static void free_all(void)
{
	struct task *t, *n;

	list_for_each_entry_safe(t, n, &all_tasks, all)
		free(t);
}

int main(void)
{
	char line[128];
	int status = 0;

	while (fgets(line, sizeof(line), stdin)) {
		line[strcspn(line, "\n")] = '\0';
		if (do_line(line))
			status = 1;
	}
	free_all();
	return status;
}
