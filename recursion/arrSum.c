#include <stdio.h>
#include <string.h>

int ArrSum(int* _arr, int _size)
{
	if(_size == 0)
	{
		return 0;
	}
	return *_arr + ArrSum(_arr + 1, _size-1);
}

int main()
{
	int sum;
	int arr[] = {1,2,3};
	sum = ArrSum(arr, 3);
	printf("%d\n",sum);
	return 0;
}
