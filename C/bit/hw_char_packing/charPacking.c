#include <stdio.h>
#include <string.h>
#include "charPacking.h"

const INT_BIT = (sizeof(int) * __CHAR_BIT__);
const half = __CHAR_BIT__ / 2;



 union Charecter charecter;

struct BitChar {
			unsigned char m_odd : 4;
			unsigned char m_even : 4;
			};

union Charecter {
			BitChar m_bits;
			char 	m_num;
			};

/***************
pack
***************/
int pack(char* _str)
{
	int length, i = 0, j;
	if(_str == NULL)
	{
		return 0;
	}
	length = strlen(_str);
	_str[0] -= 'a';
	(_str[0]) <<= half;
	for(i = 1 ; _str[i] != '\0' ; ++ i)
	{
		if(!(i & 1))
		{
			_str[i] -= 'a';
			(_str[i]) <<= half;
			_str[i >> 1] |= _str[i];
			_str[i] <<= __CHAR_BIT__;
		}
		else
		{
			_str[i] -= 'a';
			_str[i >> 1] |= _str[i];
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
	for(i = 0 ; _str[i] != '\0' ; ++ i)
	{
		if(!(i & 1))
		{
			_str[i] -= 'a';
			charecter.m_bits.m_even = _str[i];
			
		}
		else
		{
			_str[i] -= 'a';
			charecter.m_bits.m_odd = _str[i];
		}
		if(i & 1)
		{
			_str[i >> 1] = charecter.m_num;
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
/***************
BitsAdd
***************/
unsigned char BitsAdd(unsigned char _a, unsigned char _b)
{
	unsigned char e = 0, bit = 1,c = 0;
	int i;
	for(i == 0 ; i< __CHAR_BIT__ ; ++ i)
	{
		c |= (((_a & bit) ^ (_b & bit)) ^ e);
		if((_a & _b & bit) | (_a & e & bit) | (_b & e & bit))
		{
			e = bit << 1;
		}
		bit <<= 1;
	}
	return c;
}






