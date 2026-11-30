#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	char *const args[] = { "zero", "one", "two", NULL };
	char *const env[] = { "ENVVAR1=1", "ENVVAR2=2", NULL };

	if (argc != 2) {
		fprintf(stderr, "usage: %s <program>\n", argv[0]);
		return 2;
	}
	execve(argv[1], args, env);
	perror("execve");	/* execve 只有失敗才會回來 */
	return 1;
}
