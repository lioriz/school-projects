#include <stdio.h>
#include <stdlib.h>
#include "bit.h"


const INT_BIT = (sizeof(int) * __CHAR_BIT__);

struct BitMap
{
	int* m_bits;
	unsigned int m_NOF;
};


/***********
BitPrint
************/
void BitPrint(int _num)
{
	int i;
	char s_byte[33];
	s_byte[32] = '\0';
	for(i = 0 ; i < 32 ; ++i)
	{
		s_byte[31-i] = _num % 2 + '0';
		_num /= 2;
	}
	printf("%s\n", s_byte);
}
/***********
BitMapCreate
************/
BitMap* BitMapCreate(unsigned int _m_NOF)
{
	BitMap* bm;
	bm = malloc(sizeof(BitMap));
	if(bm == NULL)
	{
		return NULL;
	}
	bm->m_bits = malloc(sizeof(int)*_m_NOF/__CHAR_BIT__);
	if(bm->m_bits == NULL)
	{
		free(bm);
		return NULL;
	}
	bm->m_NOF = _m_NOF;
	return bm;
}
/***********
BitMapDestroy
************/
void BitMapDestroy(BitMap* _bitMap)
{
	if(_bitMap)
	{
		if(_bitMap->m_bits)
		{
			free(_bitMap->m_bits);
		}
		free(_bitMap);
	}
}
/***********
BitOn
************/
int BitOn(BitMap* _bitMap, unsigned int _bn)
{
	int i, bit = 1, shift;
	if(_bitMap == NULL || _bn >= _bitMap->m_NOF)
	{
		return 0;
	}
	i = _bn / INT_BIT;
	shift = (int)_bn - i * INT_BIT;
	bit <<= shift;
	_bitMap->m_bits[i] |= bit;
	BitPrint(_bitMap->m_bits[i]);
	return 1;
}
/***********
BitOff
************/
int BitOff(BitMap* _bitMap, unsigned int _bn)
{
	int i, bit = 1, shift;
	if(_bitMap == NULL || _bn >= _bitMap->m_NOF)
	{
		return 0;
	}
	i = _bn / INT_BIT;
	shift = (int)_bn - i * INT_BIT;
	bit <<= shift;
	bit =~ bit;
	_bitMap->m_bits[i] &= bit;
	BitPrint(_bitMap->m_bits[i]);
	return 1;
}
/***********
IsBitOn
************/
int IsBitOn(BitMap* _bitMap, unsigned int _bn)
{
	int i, bit = 1, shift;
	if(_bitMap == NULL || _bn >= _bitMap->m_NOF)
	{
		return -1;
	}
	i = _bn / INT_BIT;
	shift = (int)_bn - i * INT_BIT;
	bit *= _bitMap->m_bits[i];
	return bit ? 1 : 0;
}




