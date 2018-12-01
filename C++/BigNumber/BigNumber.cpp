#include <string.h>	/*strcpy*/
#include <stdio.h>/*sprintf*/

#include <iostream>/*print*/

using namespace std;

#include "BigNumber.h"

#define INITIAL_CAPACITY 32
#define MAX_INT 32
#define MAX_NUM 1024
#define BASE 10

int BigNumber::s_capacity = INITIAL_CAPACITY;


/********************
IsPowerTwo
*********************/
int RemoveZero(char* _num)
{
	int zeroCounter = 0, start = 0;

	while(_num[zeroCounter] &&  _num[zeroCounter] == '0')
	{
		zeroCounter++;
	}

	if(!_num[zeroCounter])
	{
		strcpy(_num, "0");
	}
	else if(zeroCounter != start)
	{
		while(_num[zeroCounter])
		{
			_num[start] = _num[zeroCounter];

			++start;
			++zeroCounter;
		}

		_num[start] = _num[zeroCounter];
	}
	else
	{
		return 0;
	}

	return 1;
}

/********************
IsPowerTwo
*********************/
int IsPowerTwo(int _num)
{
	while(_num /= 2)
	{
		if(_num % 2 && _num != 1)
		{
			return 0;
		}
	}

	return 1;
}

/********************
CloseTwoPower
*********************/
int BigNumber::CloseTwoPower(int _num)
{
	for(_num += (_num % 2) ; !IsPowerTwo(_num) ; _num += 2)
	{}

	return _num;
}

/********************
NumCheck
*********************/
int NumCheck(char* _num)
{
	int len;
	
	if(!isdigit(_num[0]) && _num[0] !='-')
	{
		return 0;
	}

	for(len = 1 ; _num[len] ; ++len)
	{
		if(!isdigit(_num[len]))
		{
			return 0;
		}
	}

	return len;
}

/********************
CreateFrom char*
*********************/
int BigNumber::CreateFrom(const char* _num, bool _new)
{
	char tmpNum[MAX_NUM];
	int newLen;

	strcpy(tmpNum, _num);

	if(NULL == _num || (m_len = NumCheck((char*)_num)) == 0)
	{
		if(_new)
		{
			m_bigNum = new char[m_myCapacity];
		}
		
		strcpy(m_bigNum, "0");

		m_len = 1;
        
        return 1;
	}
	
	newLen = RemoveZero(tmpNum);

	if(newLen)
	{
		m_len = strlen(tmpNum);
	}

	if(m_len > m_myCapacity)
	{
		m_myCapacity = CloseTwoPower(m_len);

		if(!_new)
		{
	        delete[] m_bigNum;
		}
	
		m_bigNum = new char[m_myCapacity];
		
		if(NULL == m_bigNum)
		{
			return 0;
		}
	}
	else
	{
		if(_new)
		{
			m_bigNum = new char[m_myCapacity];

			if(NULL == m_bigNum)
			{
				return 0;
			}
		}
	}

	strcpy(m_bigNum, tmpNum);
	
	return 1;
}


/********************
Default Constructor
*********************/
BigNumber::BigNumber()
{
	m_myCapacity = s_capacity;
		
	CreateFrom("0", 1);
}

/********************
Constructor from string
*********************/
BigNumber::BigNumber(char* _num)
{
	m_myCapacity = s_capacity;
		
	CreateFrom(_num, 1);
}

/********************
Constructor from int
*********************/
BigNumber::BigNumber(int _num)
{
    char tmpNum[MAX_INT];

	m_myCapacity = s_capacity;

    sprintf(tmpNum, "%d", _num);
		
	CreateFrom(tmpNum, 1);
}

/********************
Copy Constructor
*********************/
BigNumber::BigNumber(const BigNumber& _num)
{
	m_myCapacity = s_capacity;
		
	CreateFrom(_num.m_bigNum, 1);
}

/********************
SetNum
*********************/
int BigNumber::SetNum(const char* _num)
{
	CreateFrom(_num, 0);
	
	return 0;
}

/********************
Plus
*********************/
BigNumber& BigNumber::Plus(const BigNumber& _b) const
{
	bool carry = 0;

	int aIndex = m_len - 1, bIndex = _b.m_len - 1;
	int sumIndex = (m_len > _b.m_len) ? m_len + 1 : _b.m_len + 1;
	int aNum, bNum, sumNum; 
	char *a = m_bigNum, *b = _b.m_bigNum, sum[MAX_NUM];

	sum[sumIndex] = '\0';

	--sumIndex;

	while(aIndex >= 0 && bIndex >= 0)
	{
		aNum = a[aIndex] - '0';
		bNum = b[bIndex] - '0';

		sumNum = aNum + bNum + carry;

		sum[sumIndex] = sumNum % BASE + '0'; 

		carry = sumNum / BASE;

		--aIndex;
		--bIndex;
		--sumIndex; 
	}

	if(aIndex >= 0)
	{
		while(aIndex >= 0)
		{
			aNum = a[aIndex] - '0';

			sumNum = aNum + carry;

			sum[sumIndex] = sumNum % BASE + '0'; 

			carry = sumNum / BASE;

			--aIndex;
			--sumIndex;
		}
	}
	else if(bIndex >= 0)
	{
		while(bIndex >= 0)
		{
			bNum = b[bIndex] - '0';

			sumNum = bNum + carry;

			sum[sumIndex] = sumNum % BASE + '0'; 

			carry = sumNum / BASE;

			--bIndex;
			--sumIndex;
		}
	}

	while(sumIndex >= 0)
	{
		sum[sumIndex] = carry + '0';

		carry = 0;

		--sumIndex; 
	}

	RemoveZero(sum);

	BigNumber* bigNumSum = new BigNumber(sum);

	return *bigNumSum;

}
/********************
Minus
*********************/
BigNumber& BigNumber::Minus(const BigNumber& _b) const
{
	int aIndex = m_len - 1, bIndex = _b.m_len - 1, minIndex;
	int subIndex = (m_len > _b.m_len) ? m_len : _b.m_len;
	int aNum, bNum, subNum; 
	char a[MAX_NUM], *b = _b.m_bigNum, sub[MAX_NUM];

	strcpy(a, m_bigNum);

	sub[subIndex] = '\0';

	--subIndex;

	while(aIndex >= 0 && bIndex >= 0)
	{
		aNum = a[aIndex] - '0';
		bNum = b[bIndex] - '0';

		subNum = aNum - bNum;

		if(subNum < 0)
		{
			minIndex = aIndex - 1;

			while(minIndex >= 0)
			{
				if(a[minIndex] > '0')
				{
					--a[minIndex];
					
					for(++minIndex ; minIndex < aIndex ; ++minIndex)
					{
						a[minIndex] = '9';
					}
				}
				
				--minIndex;
			}

			subNum += BASE;
		}

		sub[subIndex] = subNum + '0'; 

		--aIndex;
		--bIndex;
		--subIndex; 
	}

	if(aIndex >= 0)
	{
		while(aIndex >= 0)
		{
			sub[subIndex] = a[aIndex]; 

			--aIndex;
			--subIndex;
		}
	}
	else if(bIndex >= 0)
	{
		while(bIndex >= 0)
		{
			sub[subIndex] = b[bIndex]; 

			--bIndex;
			--subIndex;
		}
	}

	RemoveZero(sub);

	BigNumber* bigNumSub = new BigNumber(sub);

	return *bigNumSub;

}
/********************
operator+
*********************/
BigNumber& BigNumber::operator+(const BigNumber& _num)const
{
	char a = m_bigNum[0], b = _num.m_bigNum[0];

	if(a == '-'  || b == '-')
	{
		BigNumber* bigNumSumFail = new BigNumber(0);

		return *bigNumSumFail;	
	}

	BigNumber& sum = Plus(_num);

	return sum;
}

/********************
operator -
*********************/
BigNumber& BigNumber::operator-(const BigNumber& _num)const
{
	char a = m_bigNum[0], b = _num.m_bigNum[0];

	if(a == '-'  || b == '-' || *this < _num)
	{
		BigNumber* bigNumSumFail = new BigNumber(0);

		return *bigNumSumFail;	
	}

	BigNumber& sum = Minus(_num);

	return sum;
}
/********************
operator = BigNumber
*********************/
BigNumber& BigNumber::operator=(const BigNumber& _num)
{
    if(this != &_num)
    {
        CreateFrom(_num.m_bigNum, 0);
    }

    return *this;
}
/********************
operator = int
*********************/
BigNumber& BigNumber::operator=(int _num)
{
	char tmpNum[MAX_INT];

	sprintf(tmpNum, "%d", _num); 
	
	CreateFrom(tmpNum, 0);

    return *this;
}

/********************
operator >
*********************/
bool BigNumber::operator>(const BigNumber& _num) const
{
	char a = m_bigNum[0], b = _num.m_bigNum[0];

	if((a == '-' && b == '-'))
	{
		if(m_len > _num.m_len)
		{
			return 0;
		}

		if(m_len < _num.m_len)
		{
			return 1;
		}	

		if(strcmp(m_bigNum, _num.m_bigNum) < 0)
		{
			return 1;
		}
		
		return 0;
	}

	if((a != '-'  && b != '-'))
	{
		if(m_len > _num.m_len)
		{
			return 1;
		}

		if(m_len < _num.m_len)
		{
			return 0;
		}	

		if(strcmp(m_bigNum, _num.m_bigNum) > 0)
		{
			return 1;
		}
		
		return 0;	
	}

	return 0;
}

/********************
operator <
*********************/
bool BigNumber::operator<(const BigNumber& _num) const
{
	char a = m_bigNum[0], b = _num.m_bigNum[0];

	if((a == '-' && b == '-'))
	{
		if(m_len > _num.m_len)
		{
			return 1;
		}

		if(m_len < _num.m_len)
		{
			return 0;
		}	

		if(strcmp(m_bigNum, _num.m_bigNum) > 0)
		{
			return 1;
		}
		
		return 0;
	}

	if((a != '-'  && b != '-'))
	{
		if(m_len > _num.m_len)
		{
			return 0;
		}

		if(m_len < _num.m_len)
		{
			return 1;
		}	

		if(strcmp(m_bigNum, _num.m_bigNum) < 0)
		{
			return 1;
		}
		
		return 0;	
	}

	return 0;
}


/********************
operator ==
*********************/
bool BigNumber::operator==(const BigNumber& _num) const
{
	int comp;

	comp = strcmp(m_bigNum, _num.m_bigNum);

	return (!comp) ? 1 : 0;
}


/********************
operator !=
*********************/
bool BigNumber::operator!=(const BigNumber& _num) const
{
	int comp;

	comp = strcmp(m_bigNum, _num.m_bigNum);

	return (comp) ? 1 : 0;
}


/********************
operator <<
*********************/
ostream&operator<<(ostream& _os, const BigNumber& _num)
{
	_os << _num.GetNum();

    return _os;
}


/********************
operator >>
*********************/
istream& operator>>(istream& _is, BigNumber& _num)
{
    char tmpNum[MAX_NUM];

	_is >> tmpNum;

	_num.SetNum(tmpNum);

    return _is;
}
