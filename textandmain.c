#include"headfile.h"
void test(void)
{
	Snake Snake = { 0 };

	InitGame(&Snake);

	RunGame(&Snake);
}

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);

	setlocale(LC_ALL, "");
	srand((unsigned int)time(NULL));

	test();

	return 0;
}