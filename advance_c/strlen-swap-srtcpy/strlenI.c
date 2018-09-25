#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

int strlenI(char* _string)
{
	int length;
	
	for(length = 0 ; _string[length] != '\0' ; ++length);
	
	return length;
}

int strlenR(char* _string)
{
	if(*_string == '\0')
	{
		return 0;
	}
	
	return 1 + strlenR(_string + 1);
}

void strcpyI(char* _string1, const char* _string2)
{
	do
	{
		*(_string1++) = *(_string2++);
	}while(*_string2 != '\0');
}

void strcpyR(char* _string1, const char* _string2)
{
	*_string1 = *_string2;

	if(*_string2 == '\0')
	{
		return;
	}

	strcpyR(_string1 + 1, _string2 + 1);
}



void swap(void* _a, void* _b, size_t _size)
{
	void *tmp;
	
	tmp = malloc(_size);
	
	memcpy(tmp, _a, 	_size);
	memcpy(_a, 	_b, 	_size);
	memcpy(_b, 	tmp, 	_size);
		
	free(tmp);
}

int main()
{
	char string[10] = "123456", string1[10] = "test", string2[10] = "is pass";
	int lenI, lenR;
	char a = 1, b = 2;
	
	lenI = strlenI(string);
	lenR = strlenR(string);
	
	printf("The string is: %s  the length by iteration is %d, the length by recurtion is %d\n", string, lenI, lenR);
	
	printf("string1: %s, string2: %s\n", string1, string2);
	
	strcpyR(string1, string2);
	
	printf("string1: %s\n", string1);
	
	printf("a = %d, b = %d\n", a, b);
	
	swap(&a, &b, sizeof(a));
	
	printf("a = %d, b = %d\n", a, b);
	
	 
	
	
	return 0;
}
