/* null_member.c：((struct task *)0)->member 放進 sizeof／typeof 只取型別，不會去讀位址 0 */
#include <stdio.h>

struct list_head {
	struct list_head *next, *prev;
};

struct task {
	int pid;
	char name[12];
	struct list_head all;
	struct list_head run;
};

int main(void)
{
	printf("%zu %zu\n", sizeof(((struct task *)0)->name),
	       sizeof(((struct task *)0)->all));
	printf("%d\n", __builtin_types_compatible_p(typeof(((struct task *)0)->all),
						    struct list_head));
	printf("%d\n", __builtin_types_compatible_p(typeof(((struct task *)0)->pid),
						    struct list_head));
	return 0;
}
