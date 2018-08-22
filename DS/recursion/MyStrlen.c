#include <stdio.h>

int MyStrlen(char* _str)
{
	if(*_str == '\0')
	{
		return 0;
	}
	return MyStrlen(_str + 1) + 1;
}

int main()
{
	int num;
	char arr[] = "lior 1234";
	printf("%d\n", num = MyStrlen(arr));
	return 0;	
}

