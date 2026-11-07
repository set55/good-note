/* cmp.c：洞後面還有別的位元組時，加數就不是 -4 */
extern int counter;

int is_five(void)
{
	return counter == 5;
}
