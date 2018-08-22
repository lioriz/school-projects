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
	star(_n);
	printf("\n");
	triangle(_n - 1);
}

int main()
{
	triangle(7);
	return 0;
}
