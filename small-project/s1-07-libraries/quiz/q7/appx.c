/* app.c */
#include <stdio.h>

int verbose = 3;
int get_verbose(void);
int get_verbose2(void);

int main(void)
{
    printf("get_verbose() = %d\n", get_verbose());
    printf("get_verbose2() = %d\n", get_verbose2());
    return 0;
}
