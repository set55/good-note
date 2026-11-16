#include <stdio.h>
#include <string.h>
#include <elf.h>

/* 從 argv 往上（往高位址）走，把新程式一開始堆疊上的東西依序印出來 */

static const char *at_name(unsigned long type)
{
	switch (type) {
	case AT_NULL: return "AT_NULL";
	case AT_PHDR: return "AT_PHDR";
	case AT_PHENT: return "AT_PHENT";
	case AT_PHNUM: return "AT_PHNUM";
	case AT_PAGESZ: return "AT_PAGESZ";
	case AT_BASE: return "AT_BASE";
	case AT_FLAGS: return "AT_FLAGS";
	case AT_ENTRY: return "AT_ENTRY";
	case AT_UID: return "AT_UID";
	case AT_EUID: return "AT_EUID";
	case AT_GID: return "AT_GID";
	case AT_EGID: return "AT_EGID";
	case AT_PLATFORM: return "AT_PLATFORM";
	case AT_HWCAP: return "AT_HWCAP";
	case AT_CLKTCK: return "AT_CLKTCK";
	case AT_SECURE: return "AT_SECURE";
	case AT_RANDOM: return "AT_RANDOM";
	case AT_HWCAP2: return "AT_HWCAP2";
	case AT_EXECFN: return "AT_EXECFN";
	case AT_SYSINFO_EHDR: return "AT_SYSINFO_EHDR";
	case AT_MINSIGSTKSZ: return "AT_MINSIGSTKSZ";
	case 27: return "AT_RSEQ_FEATURE_SIZE";
	case 28: return "AT_RSEQ_ALIGN";
	case 29: return "AT_HWCAP3";
	case 30: return "AT_HWCAP4";
	default: return "?";
	}
}

int main(int argc, char *argv[], char *envp[])
{
	unsigned long *sp = (unsigned long *)argv - 1;	/* argc 就在 argv 陣列的正下方 */
	char **p;
	unsigned long *aux;

	printf("%p: argc = %lu\n", (void *)sp, *sp);
	for (p = argv; *p; p++)
		printf("%p: argv[%td] = %p \"%s\"\n", (void *)p, p - argv, (void *)*p, *p);
	printf("%p: argv[%td] = NULL\n", (void *)p, p - argv);
	for (p = envp; *p; p++)
		printf("%p: envp[%td] = %p \"%s\"\n", (void *)p, p - envp, (void *)*p, *p);
	printf("%p: envp[%td] = NULL\n", (void *)p, p - envp);

	for (aux = (unsigned long *)(p + 1); ; aux += 2) {
		printf("%p: %-20s (%2lu) = 0x%lx", (void *)aux, at_name(aux[0]), aux[0], aux[1]);
		if (aux[0] == AT_PLATFORM || aux[0] == AT_EXECFN)
			printf(" -> \"%s\"", (char *)aux[1]);
		if (aux[0] == AT_RANDOM)
			printf(" -> 16 個隨機 byte");
		putchar('\n');
		if (aux[0] == AT_NULL)
			break;
	}
	(void)argc;
	return 0;
}
