/* die.c：用不同的方式結束，看 shell 的 $? 是多少 */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	const char *how = argc > 1 ? argv[1] : "";
	volatile int zero = 0;
	int *volatile p = NULL;

	if (!strcmp(how, "ret3"))
		return 3;			/* 自己決定的結束狀態 */
	if (!strcmp(how, "ret300"))
		return 300;			/* 只留最低 1 byte */
	if (!strcmp(how, "abort"))
		abort();			/* SIGABRT */
	if (!strcmp(how, "segv"))
		return *p;			/* 讀位址 0：SIGSEGV */
	if (!strcmp(how, "fpe"))
		return 100 / zero;		/* 整數除以 0：SIGFPE */
	if (!strcmp(how, "pause")) {
		/* 非互動 shell 的背景程式會忽略 SIGINT，這裡改回預設動作 */
		signal(SIGINT, SIG_DFL);
		pause();			/* 停著，等別人送訊號來 */
	}
	return 0;
}
