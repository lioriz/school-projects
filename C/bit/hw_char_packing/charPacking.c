#include <stdio.h>
#include <string.h>
#include "charPacking.h"

const INT_BIT = (sizeof(int) * __CHAR_BIT__);
const half = __CHAR_BIT__ / 2;

void BitPrintChar(unsigned char _num);

struct BitChar {
				unsigned char m_odd : half;
				unsigned char m_even : half;
				};

union char {
			BitChar m_bits;
			char 	m_num;
			};

/***************
pack
***************/
int pack(char* _str)
{
	int length, i = 0;
	if(_str == NULL)
	{
		return 0;
	}
	length = strlen(_str);
	_str[0] -= 'a';
	(_str[0]) <<= half;
	for(i = 1 ; _str[i] != '\0' ; ++ i)
	{
		if(!(i % 2))
		{
			_str[i] -= 'a';
			(_str[i]) <<= half;
			_str[i / 2] |= _str[i];
			_str[i] <<= __CHAR_BIT__;
		}
		else
		{
			_str[i] -= 'a';
			_str[i / 2] |= _str[i];
			_str[i] <<= __CHAR_BIT__;
		}
	}
	return length;
}
/***************
packStruct
***************/
int packStruct(char* _str)
{
	int length, i = 0;
	if(_str == NULL)
	{
		return 0;
	}
	length = strlen(_str);
	_str[0] -= 'a';
	(_str[0]) <<= half;
	for(i = 1 ; _str[i] != '\0' ; ++ i)
	{
		if(!(i % 2))
		{
			_str[i] -= 'a';
			(_str[i]) <<= half;
			_str[i / 2] |= _str[i];
			_str[i] <<= __CHAR_BIT__;
		}
		else
		{
			_str[i] -= 'a';
			_str[i / 2] |= _str[i];
			_str[i] <<= __CHAR_BIT__;
		}
	}
	return length;
}

/***************
BitPrint
***************/
void BitPrint(char* _str, int _len)
{
	int i;
	for(i = 0 ; i < (_len/2 + _len%2) ; ++ i)
	{
		BitPrintChar(_str[i]);
	}
}
/***************
BitPrintChar
***************/
void BitPrintChar(unsigned char _num)
{
	int i;
	char s_byte[__CHAR_BIT__ + 1];
	s_byte[__CHAR_BIT__] = '\0';
	for(i = 0 ; i < __CHAR_BIT__ ; ++i)
	{
		s_byte[__CHAR_BIT__-1-i] = _num % 2 + '0';
		_num /= 2;
	}
	printf("%s\n", s_byte);
}

