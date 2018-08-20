#include <stdio.h>

void swap(char* a, char* b)
{
	char tmp = *b;
	*b = *a;
	*a = tmp;
}


void Revers(char* _arr, int _size)
{
	if(_size <= 1)
	{
		return;
	}
	swap(_arr, _arr + (_size - 1));
	Revers(_arr + 1, _size - 2);
	return;
}

/*void Revers_2.0(char* _arr)
{
	int i;
	char tmp = *arr
	for(i = 0 ; arr[i] != '\0 ; i++)
	{
		arr[i] = arr[i+1];
	}
	arr[i] = tmp;
	return
}*/
int main()
{
	char arr[] = "lior lior";
	printf("%s\n", arr);
	Revers(arr, 9);
	printf("%s\n", arr);
	return 0;
}
