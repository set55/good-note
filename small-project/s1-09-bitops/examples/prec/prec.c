/* prec.c：& 的優先順序比 == 低 */
#include <stdio.h>

#define F_EXEC	(1u << 2)

int main(void)
{
	unsigned int flags = F_EXEC;	/* EXEC 有設 */

	if (flags & F_EXEC == 0)	/* 本意：EXEC 沒設 */
		printf("寫法一：判定 EXEC 沒設\n");
	else
		printf("寫法一：判定 EXEC 有設\n");

	if ((flags & F_EXEC) == 0)
		printf("寫法二：判定 EXEC 沒設\n");
	else
		printf("寫法二：判定 EXEC 有設\n");

	flags = 0;			/* 這次 EXEC 沒設 */
	if (flags & F_EXEC == 0)
		printf("寫法一：判定 EXEC 沒設\n");
	else
		printf("寫法一：判定 EXEC 有設\n");
	return 0;
}
