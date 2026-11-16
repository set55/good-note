/* sb_fence.c：跟 sb.c 一樣，只在兩個「先寫」後面各加一道記憶體屏障，
 * 等自己的寫入讓別的核心看得到，才去讀對方的 */
#include <pthread.h>
#include <stdio.h>

#define ROUNDS 1000000

volatile int x, y, r1, r2;
volatile int go1, go2, done1, done2;

static void *t1(void *arg)
{
	(void)arg;
	for (int i = 1; i <= ROUNDS; i++) {
		while (go1 != i)
			;		/* 等 main 叫我開始第 i 回合 */
		x = 1;			/* 先寫 x */
		__atomic_thread_fence(__ATOMIC_SEQ_CST);	/* 屏障 */
		r1 = y;			/* 再讀 y */
		done1 = i;
	}
	return NULL;
}

static void *t2(void *arg)
{
	(void)arg;
	for (int i = 1; i <= ROUNDS; i++) {
		while (go2 != i)
			;
		y = 1;			/* 先寫 y */
		__atomic_thread_fence(__ATOMIC_SEQ_CST);	/* 屏障 */
		r2 = x;			/* 再讀 x */
		done2 = i;
	}
	return NULL;
}

int main(void)
{
	pthread_t a, b;
	int both_zero = 0;

	pthread_create(&a, NULL, t1, NULL);
	pthread_create(&b, NULL, t2, NULL);
	for (int i = 1; i <= ROUNDS; i++) {
		x = 0;
		y = 0;
		go1 = i;		/* 兩個執行緒同時開始 */
		go2 = i;
		while (done1 != i || done2 != i)
			;		/* 等兩邊都做完 */
		if (r1 == 0 && r2 == 0)
			both_zero++;
	}
	pthread_join(a, NULL);
	pthread_join(b, NULL);
	printf("%d 回合裡，r1 和 r2 同時是 0 的有 %d 次\n", ROUNDS, both_zero);
	return 0;
}
