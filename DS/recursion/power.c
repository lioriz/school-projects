#include <stdio.h>

int power(int _n, int _pow)
{
	if(_pow == 0)
	{
		return 1;
	}
	return power(_n, _pow-1) * _n;
}

int main()
{
	int num, pow;
	printf("enter number and power.\n");
	scanf("%d", &num);
	scanf("%d", &pow);
	num = power(num, pow);
	printf("%d\n", num);
	return 0;
}
