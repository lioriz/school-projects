#include <string.h>	/*strcpy*/

#include <iostream>/*print*/

using namespace std;

#include "string_t.h"

#define INITIAL_CAPACITY 32
#define MAX_STRING 1024

int String_t::s_capacity = INITIAL_CAPACITY;
bool String_t::s_caseSenFlag = 1;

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
CreateFrom
*********************/
int String_t::CreateFrom(const char* _string, bool _new)
{
	if (NULL == _string)
	{
		if(_new)
		{
			m_string = new char[m_myCapacity];
		}
		
		strcpy(m_string, "");

		m_len = 1;
        
        return 1;
	}
	
	m_len = strlen(_string) + 1;

	if(m_len > m_myCapacity)
	{
		m_myCapacity = CloseTwoPower(m_len);

		if(!_new)
		{
	        delete[] m_string;
		}
	
		m_string = new char[m_myCapacity];
		
		if(NULL == m_string)
		{
			return 0;
		}
	}
	else
	{
		if(_new)
		{
			m_string = new char[m_myCapacity];
		}

		if(NULL == m_string)
		{
			return 0;
		}
	}

	strcpy(m_string, _string);
	
	return 1;
}

/********************
Destructor
*********************/
String_t::~String_t()
{
	delete[] m_string;
}

/********************
Default Constructor
*********************/
String_t::String_t()
{
	m_myCapacity = s_capacity;
		
	CreateFrom("", 1);
}

/********************
Constructor from string
*********************/
String_t::String_t(const char* _string)
{
	m_myCapacity = s_capacity;
		
	CreateFrom(_string, 1);
}

/********************
Copy Constructor
*********************/
String_t::String_t(const String_t & _string_t )
{ 
	m_myCapacity = s_capacity;
		
	CreateFrom(_string_t.m_string, 1);
}

/********************
SetString
*********************/
int String_t::SetString(const char* _string)
{
	CreateFrom(_string, 0);
	
	return 0;
}

/********************
StringCompare
*********************/
int String_t::StringCompare(const String_t& _s) const
{
	int res;

	if(!s_caseSenFlag)
	{
		res = strcasecmp(m_string, _s.m_string);
	}
    else
	{
    	res = strcmp(m_string, _s.m_string);
	}

	return  res > 0 ? 2 : res < 0 ? 1 : 0; 
}

/********************
PrintString
*********************/
void String_t::PrintString() const
{
	cout << m_string << endl;
}


/********************
Upper
*********************/
void String_t::Upper()
{
	int i;
	for(i = 0 ; m_string[i] ; ++i)
	{
		m_string[i] = toupper(m_string[i]);
	}
}

/********************
Lower
*********************/
void String_t::Lower()
{
	int i;
	for(i = 0 ; m_string[i] ; ++i)
	{
		m_string[i] = tolower(m_string[i]);
	}
}

/********************
Operator += (Append)
*********************/
const char* String_t::operator+=(const char* str)
{
	if(NULL == str)
	{
		return NULL;
	}
	
	int len = m_len + strlen(str) + 1;

	if(len > m_myCapacity)
	{
		len = CloseTwoPower(len);
		
		char* app = new char[len];
		
		if(NULL == app)
		{
			return NULL;
		}
		
		m_myCapacity = len;
		strcpy(app, m_string);
		
		delete m_string;
		m_string = app;
	}

	strcat(m_string, str);

	return m_string;
}

/********************
Operator += (Append)
*********************/
String_t& String_t::operator+=(const String_t& str)
{
	int len = m_len + strlen(str.m_string) + 1;

	if(len > m_myCapacity)
	{
		len = CloseTwoPower(len);
		
		char* app = new char[len];
		
		if(NULL == app)
		{
			return *this;
		}
		
		m_myCapacity = len;
		strcpy(app, m_string);
		
		delete m_string;
		m_string = app;
	}

	strcat(m_string, str.m_string);

	return *this;
}

/********************
Prepend
*********************/
const char* String_t::Prepend(const char* str)
{
	if(NULL == str)
	{
		return NULL;
	}

	char pre[MAX_STRING];
	int len = m_len + strlen(str) + 1;

	if(len > m_myCapacity)
	{
		len = CloseTwoPower(len);
		
		char* tmp = new char[len];
		
		if(NULL == tmp)
		{
			return NULL;
		}
		
		m_myCapacity = len;
		strcpy(tmp, m_string);
		
		delete m_string;
		m_string = tmp;
	}

	strcpy(pre, str);
	strcat(pre, m_string);

	strcpy(m_string, pre); 

	return m_string;
}

/********************
Prepend
*********************/
String_t& String_t::Prepend(const String_t& str)
{
	char pre[MAX_STRING];
	int len = m_len + strlen(str.m_string) + 1;

	if(len > m_myCapacity)
	{
		len = CloseTwoPower(len);
		
		char* tmp = new char[len];
		
		if(NULL == tmp)
		{
			return *this;
		}
		
		m_myCapacity = len;
		strcpy(tmp, m_string);
		
		delete m_string;
		m_string = tmp;
	}

	strcpy(pre, str.m_string);
	strcat(pre, m_string);

	strcpy(m_string, pre); 

	return *this;
}

/********************
operator <
*********************/
bool String_t::operator<(const String_t& _s) const
{
	int comp;

	if(!s_caseSenFlag)
	{
		comp = strcasecmp(m_string, _s.m_string);
	}
	else
	{
		comp = strcmp(m_string, _s.m_string);
	}

	return (comp < 0) ? 1 : 0;
}

/********************
operator <=
*********************/
bool String_t::operator<=(const String_t& _s) const
{
	int comp;

	if(!s_caseSenFlag)
	{
		comp = strcasecmp(m_string, _s.m_string);
	}
	else
	{
		comp = strcmp(m_string, _s.m_string);
	}

	return (comp <= 0) ? 1 : 0;
}

/********************
operator >
*********************/
bool String_t::operator>(const String_t& _s) const
{
	int comp;

	if(!s_caseSenFlag)
	{
		comp = strcasecmp(m_string, _s.m_string);
	}
	else
	{
		comp = strcmp(m_string, _s.m_string);
	}

	return (comp > 0) ? 1 : 0;
}

/********************
operator >=
*********************/
bool String_t::operator>=(const String_t& _s) const
{
	int comp;

	if(!s_caseSenFlag)
	{
		comp = strcasecmp(m_string, _s.m_string);
	}
	else
	{
		comp = strcmp(m_string, _s.m_string);
	}

	return (comp >= 0) ? 1 : 0;
}

/********************
operator ==
*********************/
bool String_t::operator==(const String_t& _s) const
{
	int comp;

	if(!s_caseSenFlag)
	{
		comp = strcasecmp(m_string, _s.m_string);
	}
	else
	{
		comp = strcmp(m_string, _s.m_string);
	}

	return (!comp) ? 1 : 0;
}

/********************
operator !=
*********************/
bool String_t::operator!=(const String_t& _s) const
{
	int comp;

	if(!s_caseSenFlag)
	{
		comp = strcasecmp(m_string, _s.m_string);
	}
	else
	{
		comp = strcmp(m_string, _s.m_string);
	}

	return (comp) ? 1 : 0;
}

/********************
MemFunc
*********************/
int String_t::MemFunc(const String_t& _str) const
{
	char* stat;

	stat = strstr(m_string, _str.m_string);

	return (stat) ? 1 : 0;
}

int String_t::MemFunc(const char* _str) const
{
	if(NULL == _str)
	{
		return 0;
	}

	char* stat;

	stat = strstr(m_string, _str);

	return (stat) ? 1 : 0;
}


/********************
FirstOccurrence
*********************/
int String_t::FirstOccurrence(int _c) const
{
	char *pch;
  	
	pch = strchr(m_string, _c);
	
	if(pch == NULL)
	{
		return -1;
	}

	return pch - m_string;
}

/********************
LastOccurrence
*********************/
int String_t::LastOccurrence(int _c) const
{
	char *pch;
  	    
	pch = strrchr(m_string, _c);
	
	if(pch == NULL)
	{
		return -1;
	}

	return pch - m_string;
}
/**********************************************************************************************
OPERATORS
**********************************************************************************************/

/********************
operator =
*********************/
String_t& String_t::operator=(const String_t& _s)
{
    if(this != &_s)
    {
        CreateFrom(_s.m_string, 0);
    }

    return *this;
}

/********************
operator <<
*********************/
ostream& operator<<(ostream& _os, const String_t& _s)
{

    _os << _s.GetString();

    return _os;
}

/********************
operator >>
*********************/
istream& operator>>(istream& _is, String_t& _s) 
{
    char str[MAX_STRING];

	_is >> str;

	_s.SetString(str);

    return _is;
}

/********************
operator []
*********************/
char String_t::operator[](size_t _i) const
{
	size_t len = m_len;

	if(len < _i)
	{
		return 0;
	}

	return m_string[_i];
}

char& String_t::operator[](size_t _i)
{
	return m_string[_i];
}

/********************
operator ()
*********************/
String_t& String_t::operator()(int _start, unsigned int _len) const
{
	if(_start > m_len)
	{
		String_t* returnFail = new String_t(); 
		
		return *returnFail;
	}

	char str[MAX_STRING]; 

	strncpy(str, m_string + _start, _len);

	str[_len] = '\0';

	String_t* string = new String_t(str);

	cout << "FuncTest " << *string << endl;

	return *string;
}