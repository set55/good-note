/* app.c：用 libdyn.so 的變數和函式，用 -fno-pie 編，看 COPY 與 JUMP_SLOT */
#include <stdio.h>

extern int shared_var;
void hello(void);

int main(void)
{
	hello();
	printf("%d\n", shared_var);
	return 0;
}
