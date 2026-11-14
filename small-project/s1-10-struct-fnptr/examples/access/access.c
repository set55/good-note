/* access.c：編譯器怎麼存取 struct 的欄位——基底位址＋固定偏移 */
struct point {
	int x;
	int y;
};

struct rec {
	char tag;
	int id;
	int score;
};			/* 12 byte */

struct perm {
	unsigned int other : 3;
	unsigned int group : 3;
};

int get_y(struct point *p)
{
	return p->y;
}

int get_y_val(struct point p)
{
	return p.y;
}

int nth_score(struct rec *r, long i)
{
	return r[i].score;
}

void set_group(struct perm *p, unsigned int v)
{
	p->group = v;
}
