#include <stdio.h>

int strlenI(char* _string)
{
	int length;
	
	for(length = 0 ; _string[length] != \0 ; ++length);
	
	return length;
}

int strlenR(char* _string)
{
	int length;
	
	if(*_string = \0)
	{
		return 0;
	}
	
	length += strlenR(_string + 1);
		
	return length;
}


