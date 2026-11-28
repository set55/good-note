/* arrow_dot.c：(&all_tasks)->next 和 all_tasks.next 讀的是不是同一格 */
struct list_head {
	struct list_head *next, *prev;
};

struct list_head all_tasks;

struct list_head *by_arrow(void)
{
	return (&all_tasks)->next;
}

struct list_head *by_dot(void)
{
	return all_tasks.next;
}
