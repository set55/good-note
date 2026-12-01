#include <stddef.h>
#include <stdio.h>

/* 從 Linux 7.0 摘出（GPL-2.0）：include/linux/build_bug.h、compiler_types.h、container_of.h */
#define static_assert(expr, ...) __static_assert(expr, ##__VA_ARGS__, #expr)
#define __static_assert(expr, msg, ...) _Static_assert(expr, msg)
#define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))

#define container_of(ptr, type, member) ({				\
	void *__mptr = (void *)(ptr);					\
	static_assert(__same_type(*(ptr), ((type *)0)->member) ||	\
		      __same_type(*(ptr), void),			\
		      "pointer type mismatch in container_of()");	\
	((type *)(__mptr - offsetof(type, member))); })

struct list_head {
	struct list_head *next, *prev;
};

struct task {
	int pid;
	char name[12];
	struct list_head all;
};

struct hdr {
	char tag;
	int len;
};

static_assert(sizeof(struct list_head) == 16);
#ifdef BAD_SIZE
static_assert(sizeof(struct hdr) == 5);
#endif

int main(void)
{
	struct task t = { .pid = 42, .name = "init" };
	struct list_head *p = &t.all;
	struct task *back = container_of(p, struct task, all);

#ifdef BAD_MEMBER
	back = container_of(p, struct task, pid);
#endif
	printf("pid = %d, name = %s\n", back->pid, back->name);
	return 0;
}
