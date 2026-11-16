/* lostinc.c：兩個執行緒各把 volatile 的 vcount 加 1,000,000 次，結果卻不到 2,000,000 */
#include <pthread.h>
#include <stdio.h>

#define N 1000000

volatile int vcount;

static void *worker(void *arg)
{
	(void)arg;
	for (int i = 0; i < N; i++)
		vcount++;	/* 讀、加 1、寫回：三步 */
	return NULL;
}

int main(void)
{
	pthread_t t1, t2;

	pthread_create(&t1, NULL, worker, NULL);
	pthread_create(&t2, NULL, worker, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	printf("vcount = %d（應該是 %d）\n", vcount, 2 * N);
	return 0;
}
