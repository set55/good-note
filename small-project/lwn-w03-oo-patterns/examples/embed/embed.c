/* LWN 導讀第 3 週：函式指標直接放在物件裡 vs 共用一張操作表 */
#include <stdio.h>

struct obj;

struct obj_ops {
	int (*open)(struct obj *);
	int (*close)(struct obj *);
	int (*read)(struct obj *);
	int (*write)(struct obj *);
	int (*flush)(struct obj *);
	int (*poll)(struct obj *);
};

struct obj_embedded {            /* 六個函式指標直接放在每個物件裡 */
	long state;
	int (*open)(struct obj *);
	int (*close)(struct obj *);
	int (*read)(struct obj *);
	int (*write)(struct obj *);
	int (*flush)(struct obj *);
	int (*poll)(struct obj *);
};

struct obj_vtable {              /* 每個物件只放一個指向操作表的指標 */
	long state;
	const struct obj_ops *ops;
};

int main(void)
{
	const long n = 1000000;      /* 假設有一百萬個物件 */

	printf("sizeof(struct obj_ops)      = %zu\n", sizeof(struct obj_ops));
	printf("sizeof(struct obj_embedded) = %zu\n", sizeof(struct obj_embedded));
	printf("sizeof(struct obj_vtable)   = %zu\n", sizeof(struct obj_vtable));
	printf("%ld 個 embedded：%ld byte\n", n, n * (long)sizeof(struct obj_embedded));
	printf("%ld 個 vtable  ：%ld byte（＋一張表 %zu byte）\n",
	       n, n * (long)sizeof(struct obj_vtable), sizeof(struct obj_ops));
	return 0;
}
