/* indirect.c：透過函式指標呼叫，組語是 call／jmp 到暫存器或記憶體裡的位址 */
int apply(int (*f)(int, int), int a, int b)
{
	return f(a, b);
}

struct ops {
	int (*open)(void);
	int (*read)(char *buf, int n);
};

struct dev {
	const char *name;
	const struct ops *ops;
};

int dev_read(struct dev *d, char *buf, int n)
{
	return d->ops->read(buf, n);
}
