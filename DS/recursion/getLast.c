#include <stdio.h>



char getLast(const char* _last)
{
	if(*(_last + 1) == '\0')
	{
		return *_last;
	}
	return getLast(_last + 1); 
}

int main()
{
	char a, arr[] = "lior izrael";
	a = getLast(arr);
	printf("%c\n", a);
	return 0;
}
