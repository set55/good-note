#include <stdio.h>

struct Format {
    char *keyname;
    void (*handler)(unsigned int *data);
};

int check_format(char *format)
{
    
}

int main(int argc, char *argv[])
{
	if (argc < 3) {
		fprintf(stderr, "usage: report FORMAT N...");
		return 2;
	}

	return 0;
}