/* mix.c：union 的成員大小可以不一樣——全部從偏移 0 開始，大小是最大的成員補到對齊 */
#include <stdio.h>
#include <stddef.h>

union mix { char c; int i; double d; char s[13]; };

int main(void)
{
	union mix m;
	m.i = 0x41424344;
	printf("sizeof c=%zu i=%zu d=%zu s=%zu union=%zu align=%zu\n",
	       sizeof m.c, sizeof m.i, sizeof m.d, sizeof m.s, sizeof m, _Alignof(union mix));
	printf("offsets %zu %zu %zu %zu\n", offsetof(union mix,c), offsetof(union mix,i), offsetof(union mix,d), offsetof(union mix,s));
	printf("m.c = 0x%x\n", m.c);
	return 0;
}
