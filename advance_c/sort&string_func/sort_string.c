#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ADTDefs.h"
#include "generic_sort.h"
#include "string_functions.h"
/*
display _n
display _elemSize
display iLeft
display iRight
display iPiv
*/

static void swap(void* _a, void* _b, size_t _size)
{
	void *tmp;
	
	tmp = malloc(_size);
	
	memcpy(tmp, _a, 	_size);
	memcpy(_a, 	_b, 	_size);
	memcpy(_b, 	tmp, 	_size);
		
	free(tmp);
}
/**************
sort
**************/
int Sort(void* _elements, size_t _n, size_t _elemSize, int(*_less)(const void*, const void*))
{
	int iLeft, iRight, iPiv;/*iLeft -> index that point on the elements on the left side, iPiv -> index that point on the pivot on the right side*/
	char *elemTmp;
	
	if(NULL == _elements)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	if(_n < 2) 
	{
		/*stop condition when the length of the array is one*/
		return 0;
	}
	
	elemTmp = _elements;
	iPiv   = _n * _elemSize - _elemSize;
	iRight = _n * _elemSize - 2 * _elemSize; 
	iLeft  = 0; 
	/*break the loop when the indexes are equal or less*/
	while(iLeft <= iRight)
	{
		/*if the element pointed by iLeft is smaller or equal to the pivot advance iLeft*/
		if(_less(elemTmp + iLeft, elemTmp + iPiv) >= 0)
		{
			iLeft += _elemSize;
			continue;
		}
		/*if the element pointed by iRight is bigger then the pivot advance iLeft*/
		if((_less(elemTmp + iRight, elemTmp + iPiv)) < 0)
		{
			iRight -= _elemSize;
			continue;
		}
		
		swap(&elemTmp[iLeft], &elemTmp[iRight], _elemSize);
		iLeft  += _elemSize;
		iRight -= _elemSize;
	}
	
	if((_less(elemTmp + iLeft, elemTmp + iPiv)) < 0)
	{
		swap(&elemTmp[iLeft], &elemTmp[iPiv], _elemSize);

		iPiv = iLeft;
	}
	/*quick sort for the left side*/
	Sort(elemTmp, 			 		 iPiv / _elemSize, 					_elemSize, _less);
	/*quick sort for the right side*/
	Sort(elemTmp + iPiv + _elemSize, _n - iPiv / _elemSize - 1, _elemSize, _less);
	
	return 0;
}
/**************
StrLen
**************/
size_t StrLen(const char* _str)
{
	size_t length;
	
	for(length = 0 ; _str[length] != '\0' ; ++length);
	
	return length;
}

size_t StrLenRec(const char* _str)
{
	if(*_str == '\0')
	{
		return 0;
	}
	
	return 1 + strlenR(_str + 1);
}
/**************
StrCompare
**************/
int StrCompare(const char* _s1, const char* _s2);
int StrComapreRec(const char* _s1, const char* _s2);



/**************
StrCopy
**************/

char* StrCopy(char* _destination, const char* _source)
{
	while((*(_destination++) = *(_source++)) != NULL)
	{}/*loop inside the while condition*/
}

char* StrCopyRec(char* _destination, const char* _source)
{
	*_destination = *_source;

	if(*_source == '\0')
	{
		return;
	}

	strcpyR(_string1 + 1, _string2 + 1);
}
/**************
StrNCopy
**************/
char* StrNCopy(char* _destination, const char* _source, size_t _num)
{
	while((*(_destination++) = *(_source++)) != '\0')
	{
		 if(--_num == 0)
		 {
		 	_destination = '\0';
		 	break;
		 }
		 
	}
}
char* StrNCopyRec(char* _destination, const char* _source, size_t _num);









