#include <stdio.h>
#include <inttypes.h> /* PRIx32、PRIx64（它會自動 include <stdint.h>） */
#include <stdint.h> /* uint32_t、uint64_t（已經有 inttypes.h 時可以不寫，但寫出來比較清楚） */
#include <string.h> /* memcpy */
int main()
{
	float f = 16777216;
	uint32_t u;
	memcpy(&u, &f, sizeof u); /* 原樣複製 4 個 byte，不做數值轉換 */
	printf("0x%08" PRIx32 "\n", u);


    unsigned int i = 16777216;
    printf("16777215: 0x%x\n", i - 1);
    printf("16777216: 0x%x\n", i);
    printf("16777217: 0x%x\n", i + 1);
    printf("16777217: 0x%x\n", i + 2);
	return 0;
}