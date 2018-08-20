#include <stdio.h>
#include <string.h>

int ArrSum(int* _arr, int _size)
{
	if(_size == 0)
	{
		return 0;
	}
	return _arr[_size-1] + ArrSum(_arr, _size-1);
}

int main()
{
	int sum;
	int arr[4];
	sum = ArrSum(arr, 0);
	printf("%d\n",sum);
	return 0;
}
