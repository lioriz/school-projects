#include "CharConversion.h"

#include <algorithm>

class ConvertFunc
{
public:
	ConvertFunc(char _from, char _to);
	void operator()(char& _c);
	
private:
	char	m_from;
	char	m_to;
};

ConvertFunc::ConvertFunc(char _from, char _to)
{
	m_from = _from;
	m_to = _to;
}

void ConvertFunc::operator()(char& _c)
{
	if( _c == m_from)
	{
		_c = m_to;
	}
}

//#################################################################################3


CharConversion::CharConversion(char _from, char _to)
{
	m_from = _from;
	m_to = _to;
}
std::string CharConversion::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (str.begin(), str.end(), ConvertFunc(m_from, m_to));

	return str;
}
	
