#include <stdio.h>

const INT_BIT = (sizeof(int) * __CHAR_BIT__);
/***************
Invers
***************/
int Invers(int _num)
{
	int i, invers = 1, bit = 1;
	for(i = 0 ; i < INT_BIT - 1 ; ++ i)
	{
		invers |= (bit <<= 1);
	}
	return _num ^= invers;
}
/***************
RotRight
***************/
int RotRight(int _num, int _shift)
{
	int i, rot = 1, bit = 1;
	for(i = 0 ; i < _shift - 1 ; ++ i)
	{
		rot |= (bit <<= 1);
	}
	rot &= _num;
	rot <<= (INT_BIT - _shift);
	_num >>= _shift;
	return _num |= rot;
}
/***************
BitPrint
***************/
void BitPrint(unsigned int _num)
{
	int i;
	char s_byte[INT_BIT + 1];
	s_byte[INT_BIT] = '\0';
	for(i = 0 ; i < INT_BIT ; ++i)
	{
		s_byte[INT_BIT-1-i] = _num % 2 + '0';
		_num /= 2;
	}
	printf("%s\n", s_byte);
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
SetBits
***************/
char SetBits(unsigned char _x, int _p, int _n, unsigned char _y)
{
	int i; 
	char ones = 1, bit = 1, set;
	if (_n > 8 || _p > 8 || _p < _n)
	{
		return _x;
	}
	for(i = 0 ; i < _n - 1 ; ++ i)
	{
		ones |= (bit <<= 1);
	}
	set = ones & _y;
	set <<= (_p - _n);
	ones <<= (_p - _n);
	ones =~ ones;
	_x &= ones;
	return _x |= set;
}
/***************
IJSet
***************/
int IJSet(unsigned int _w, char _i, char _j, char _value)
{
	int index; 
	char change = 1, bit = 1;
	if(_i > _j || _i < 0 || _j > __CHAR_BIT__)
	{
		return _w;
	}
	for(index = 0 ; index < (_j - _i) ; ++ index)
	{
		change |= (bit <<= 1);
	}
	change <<= _i-1;
	if(_value)
	{
		_w |= change;
	}
	else
	{
		change =~ change;
		_w &= change;
	}
	return _w;
}

/***************
main
***************/
int main()
{
	int i, bit = 1;
	BitPrint(7);
	BitPrint(Invers(7));
	printf("\n\n");
	BitPrint(1567835);
	BitPrint(RotRight(1567835, 4));
	printf("\n\n");
	BitPrintChar(170);
	BitPrintChar(SetBits(170, 6, 3, 167));
	printf("\n\n");
	BitPrintChar(255);
	BitPrintChar(IJSet(255, 2, 3, 0));
		
	return 0;
}
