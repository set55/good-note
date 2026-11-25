#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

static void print_heap_map(void)
{
	char line[256];
	FILE *fp = fopen("/proc/self/maps", "r");

	if (fp == NULL) {
		perror("/proc/self/maps");
		return;
	}
	while (fgets(line, sizeof(line), fp))
		if (strstr(line, "[heap]"))
			fputs(line, stdout);
	fclose(fp);
}

int main(void)
{
	char *a = malloc(10);
	char *b = malloc(10);
	char *c = malloc(100);

	printf("a = %p\nb = %p\nc = %p\n", (void *)a, (void *)b, (void *)c);
	printf("b - a = %td, c - b = %td\n", b - a, c - b);
	printf("usable: a = %zu, c = %zu\n",
	       malloc_usable_size(a), malloc_usable_size(c));
	printf("a 前面 8 byte = %#zx\n", ((size_t *)a)[-1]);
	printf("c 前面 8 byte = %#zx\n", ((size_t *)c)[-1]);
	print_heap_map();

	free(a);
	free(b);
	free(c);
	free(NULL);
	return 0;
}
