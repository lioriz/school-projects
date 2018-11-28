#include <string.h>	/*strcpy*/
#include <iostream>/*print*/

using namespace std;

#include "string_t.h"

/********************
CreateFrom
*********************/
char* String_t::CreateFrom( const char* _string)
{
	if (NULL == _string)
	{
	    char* str = new char[1];
        if(NULL == str)
        {
            return NULL;
        }   
		
        strcpy(str, "");
        
        return str;
	}
	
	char* str = new char[strlen(_string) + 1];
    if(NULL == str)
    {
        return NULL;
    }

	strcpy(str, _string);
	
	return str;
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
	m_string = CreateFrom("");
}

/********************
Constructor from string
*********************/
String_t::String_t(const char* _string)
{
	m_string = CreateFrom(_string);
}

/********************
Copy Constructor
*********************/
String_t::String_t(const String_t & _string_t )
{
	m_string = CreateFrom(_string_t.m_string);
}

/********************
GetLength
*********************/
int String_t::GetLength() const
{
	return strlen(m_string);
}

/********************
SetString
*********************/
int String_t::SetString(const char* _string)
{
	delete[] m_string;
	m_string = CreateFrom(_string);
	
	return 0;
}

/********************
GetString
*********************/
const char* String_t::GetString() const
{
	return m_string;
}

/********************
StringCompare
*********************/
int String_t::StringCompare(const String_t& _s) const
{
	int res;
    
    res = strcmp(m_string, _s.m_string);
	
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
operator =
*********************/
String_t& String_t::operator=(const String_t& _s)
{
    if(this != &_s)
    {
        delete[] m_string;
        m_string = CreateFrom(_s.m_string);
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
    char str[1024];

	_is >> str;

	_s.SetString(str);

    return _is;
}

/********************
Upper
*********************/
void String_t::Upper()
{
	int i;
	for(i = 0 ; m_string[i] ; ++i)
	{
		if(m_string[i] >= 'a' && m_string[i] <= 'z')
		{
			m_string[i] += ('A' - 'a');
		}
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
		if(m_string[i] >= 'A' && m_string[i] <= 'Z')
		{
			m_string[i] -= ('A' - 'a');
		}
	}
}

/********************
Append
*********************/
const char* String_t::Append(const char* str)
{
	if(NULL == str)
	{
		return NULL;
	}
	
	char* pre = new char[strlen(m_string) + strlen(str) + 1];

	if(NULL == pre)
	{
		return NULL;
	}

	strcpy(pre, m_string);
	delete m_string;
	m_string = strcat(pre, str);

	return m_string;
}

/********************
Append
*********************/
String_t& String_t::Append(const String_t& str)
{
	char* pre = new char[strlen(m_string) + strlen(str.m_string) + 1];

	if(NULL == pre)
	{
		return *this;
	}

	strcpy(pre, m_string);
	delete m_string;
	m_string = strcat(pre, str.m_string);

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
	
	char* app = new char[strlen(m_string) + strlen(str) + 1];

	if(NULL == app)
	{
		return NULL;
	}

	strcpy(app, str);
	strcat(app, m_string);
	delete m_string;

	m_string = app; 

	return m_string;
}

/********************
Prepend
*********************/
String_t& String_t::Prepend(const String_t& str)
{
	char* app = new char[strlen(m_string) + strlen(str.m_string) + 1];

	if(NULL == app)
	{
		return *this;
	}

	strcpy(app, str.m_string);
	strcat(app, m_string);
	delete m_string;

	m_string = app; 

	return *this;
}

/********************
operator <
*********************/
bool String_t::operator<(const String_t& _s)
{
	int comp;

	comp = strcmp(m_string, _s.m_string);

	return (comp < 0) ? 1 : 0;
}

/********************
operator <=
*********************/
bool String_t::operator<=(const String_t& _s)
{
	int comp;

	comp = strcmp(m_string, _s.m_string);

	return (comp <= 0) ? 1 : 0;
}

/********************
operator >
*********************/
bool String_t::operator>(const String_t& _s)
{
	int comp;

	comp = strcmp(m_string, _s.m_string);

	return (comp > 0) ? 1 : 0;
}

/********************
operator >=
*********************/
bool String_t::operator>=(const String_t& _s)
{
	int comp;

	comp = strcmp(m_string, _s.m_string);

	return (comp >= 0) ? 1 : 0;
}

/********************
operator ==
*********************/
bool String_t::operator==(const String_t& _s)
{
	int comp;

	comp = strcmp(m_string, _s.m_string);

	return (!comp) ? 1 : 0;
}

/********************
operator !=
*********************/
bool String_t::operator!=(const String_t& _s)
{
	int comp;

	comp = strcmp(m_string, _s.m_string);

	return (comp) ? 1 : 0;
}

/********************
MemFunc
*********************/
int String_t::MemFunc(const String_t& _str)
{
	char* stat;

	stat = strstr(m_string, _str.m_string);

	return (stat) ? 1 : 0;
}

int String_t::MemFunc(const char* _str)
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
operator !=
*********************/
char String_t::operator[](size_t _i)
{
	int len = strlen(m_string);

	if(len < _i)
	{
		return 0;
	}

	return m_string[_i];
}