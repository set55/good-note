/* use.c：沒有宣告，把 tick 當成函式呼叫 */
#include <stdio.h>

int main(void)
{
    printf("start\n");
    fflush(stdout);
    long r = tick();
    printf("%ld\n", r);
    return 0;
}
