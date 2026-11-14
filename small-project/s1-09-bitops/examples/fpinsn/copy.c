struct regs {
	long a, b, c, d;
};

void clear(struct regs *r)
{
	struct regs zero = { 0 };

	*r = zero;
}
