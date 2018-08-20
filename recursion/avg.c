#include <stdio.h>
#include <string.h>

/*double ArrSum(double* _arr, int _size)
{
	if(_size == 1)
	{
		return *_arr;
	}
	return (*_arr + avg(_arr + 1, _size-1))*(_size-1)/_size;
}*/

double avg(double* _arr, int _size)
{
	if(_size == 0)
	{
		return 0;
	}
	return (*_arr + avg(_arr + 1, _size-1))*(_size-1)/_size;
}

int main()
{
	double avgr, arr[]={1, 2, 3, 4};
	avgr = avg(arr, 4);
	printf("%.2f\n", avgr);
	return 0;
}
