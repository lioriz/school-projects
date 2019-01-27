#include <stdio.h>

void swap(char* str, int i, int replace)
{
	char tmp = str[i];
	
	str[i] = str[replace];
	
	str[replace] = tmp;
}

void Per(char* str, int replace)
{
	int i;
	
	if(!str[replace])
	{
		printf("%s\n", str);
		return;
	}
	
	for(i = replace ; str[i] ; ++i)
	{
		swap(str, i, replace);
		
		Per(str, replace + 1);
		
		swap(str, i, replace);
	}
}

int main()
{
	char str[] = "123";
	
	Per(str, 0);
	
	return 0;	
}
