#include <stdio.h>

int Fibonachy(_n)
{
	int fibNum_1 = 0,fibNum_2 = 1 , i, tmp;
	if(_n <= 1)
	{
		return _n;
	}
	for(i=_n ; i > 1 ; --i)
	{
		tmp = fibNum_1 + fibNum_2;
		fibNum_1 = fibNum_2;
		fibNum_2 = tmp;
	}
	return fibNum_2;
}

int FibonachyRec(_n)
{
	if(_n <= 1)
	{
		return _n;
	}
	return FibonachyRec(_n-1)+FibonachyRec(_n-2);
}

int main()
{
	int num;
	num = Fibonachy(1);
	printf("Fibonachy %d\n", num);
	num = FibonachyRec(1);
	printf("FibonachyRec %d\n", num);
	return 0;
}
