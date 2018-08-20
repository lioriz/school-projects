#include <stdio.h>

void star(int _n)
{
	if(_n == 0)
	{
		return;
	}
	printf("*");
	star(_n-1);
}

void triangle(int _n)
{
	if(_n == 0)
	{
		return;
	}
	triangle(_n - 1);
	star(_n);
	printf("\n");
}

int main()
{
	triangle(7);
	return 0;
}
