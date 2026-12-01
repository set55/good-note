#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	char path[12] = "/dev/";
	char line[16];
	const char *dev = argc > 1 ? argv[1] : "tty0";

	strncat(path, dev, sizeof(path) - strlen(path) - 1);
	printf("path = \"%s\" (strlen %zu)\n", path, strlen(path));

	snprintf(line, sizeof(line), "%s", path);
#ifdef BAD
	strcat(path, "ttyUSB0-long");
	strncat(path, dev, sizeof(path));
	sprintf(line, "device=%s", "ttyUSB0-long");
	printf(dev);
	gets(line);
#endif
	printf("line = \"%s\"\n", line);
	return 0;
}
