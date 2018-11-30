#include <string.h>	/*strcpy*/
#include <stdio.h>/*sprintf*/

#include <iostream>/*print*/

using namespace std;

#include "BigNumber.h"

#define INITIAL_CAPACITY 32
#define MAX_INT 32

int BigNumber::s_capacity = INITIAL_CAPACITY;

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
int String_t::CloseTwoPower(int _num)
{
	for(_num += (_num % 2) ; !IsPowerTwo(_num) ; _num += 2)
	{}

	return _num;
}

/********************
CreateFrom char*
*********************/
int BigNumber::CreateFrom(const char* _num, bool _new)
{
	if (NULL == _num)
	{
		if(_new)
		{
			m_bigNum = new char[m_myCapacity];
		}
		
		strcpy(m_bigNum, "0");

		m_len = 2;
        
        return 1;
	}
	
	m_len = strlen(_num) + 1;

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

			if(NULL == m_string)
			{
				return 0;
			}
		}
	}

	strcpy(m_bigNum, _num);
	
	return 1;
}


/********************
Default Constructor
*********************/
String_t::BigNumber()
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
