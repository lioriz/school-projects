#include <stdio.h>

int IsPalindrom(char* _arr, int _size)
{
	if(_size <= 1)
	{
		return 1;
	}
	if(*_arr != *(_arr + (_size - 1)))
	{
		return -1;
	}
	return IsPalindrom(_arr + 1, _size - 2);
}


int main()
{
	int check;
	char arr[] = "abh";
	check = IsPalindrom(arr, 3);
	printf("%d\n", check);
	return 0;
}
