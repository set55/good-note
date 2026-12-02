/* bufio.c：fwrite 先寫進緩衝區；什麼時候才真的呼叫 write */
#include <stdio.h>
#include <string.h>

int main(void)
{
	static char big[10000];
	FILE *f = fopen("buf.bin", "wb");

	if (!f)
		return 1;
	memset(big, 'x', sizeof(big));
	fwrite("abcd", 1, 4, f);	/* ① 小的兩次 */
	fwrite("efgh", 1, 4, f);
	fflush(f);			/* ② 手動清 */
	fwrite("ijkl", 1, 4, f);	/* ③ 小的一次，接著一大塊 */
	fwrite(big, 1, sizeof(big), f);
	fwrite("mnop", 1, 4, f);	/* ④ 留在緩衝區，等 fclose */
	fclose(f);
	return 0;
}
