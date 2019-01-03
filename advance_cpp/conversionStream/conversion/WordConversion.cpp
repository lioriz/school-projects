#include "WordConversion.h"
#include <algorithm>
#include <iostream>

class Replace
{
public:
	Replace(const std::string& _from,const std::string& _to, std::string& _str);
	void operator()(char _c);
	
private:
	std::string m_from;
	std::string m_to;
	std::string& m_str;
	size_t m_index;	
};

Replace::Replace(const std::string& _from,const std::string& _to, std::string& _str): 
m_str(_str)
{
	m_from = (_from == "") ? " " : _from;
	m_to = (_to == "") ? " " : _to;
	m_index = 0;
}

void Replace::operator()(char _c)
{
	if(m_index == m_str.size())
	{
		return;
	}
	
	if(m_str.compare(m_index, m_from.size(), m_from) == 0)
	{
		m_str.replace(m_index, m_from.size(), m_to);
		
		m_index += m_to.size() - 1;
		
		return;
	}

	++m_index;
}

//#################################################################################3

WordConversion::WordConversion(const std::string& _from, const std::string& _to)
{
	m_from = _from;
	m_to = _to;
}
	
std::string WordConversion::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (str.begin(), str.end(), Replace(m_from, m_to, str));

	return str;
}

	
//	string	m_from;
//	string	m_to;
