#include <iostream>
#include "Tokenizer.h"

Tokenizer::Tokenizer(const std::string& _delimiter)
{
	m_delimiter = _delimiter;
	m_begin = 0;
	m_end = 0;
}
void Tokenizer::Init(const std::string& _str)
{
	m_str = _str;
	m_begin = 0;
	m_end = 0;
}

bool Tokenizer::GetToken(std::string& buff)
{
	m_begin = m_str.find_first_not_of(m_delimiter, m_end);
	m_end = m_str.find_first_of(m_delimiter, m_begin);
	
	if(m_begin == std::string::npos)
	{
		return false;
	}
	
	if(m_end == std::string::npos)
	{
		buff = m_str.substr(m_begin);
		return true;
	}
	
	buff = m_str.substr(m_begin, m_end - m_begin);
	
	return true;
}



//		string 			m_delimiter;
//		size_type		m_begin;
//		size_type		m_end;

