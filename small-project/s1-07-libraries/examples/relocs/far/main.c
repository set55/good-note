/* main.c：讀 after，它離程式碼超過 2 GiB */
extern int after;

int main(void)
{
	return after;
}
