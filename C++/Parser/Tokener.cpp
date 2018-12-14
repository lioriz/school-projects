#include "Tokener.h"

const string& Tokener::TokenerStart(const string& _line)
{
	m_line = _line;
	
	return TokenerNextWord();
}


const string& Tokener::TokenerNextWord()
{
	m_startPos = m_line.find_first_not_of(m_delimiter, m_endPos);
	m_endPos =   m_line.find_first_of(m_delimiter, m_startPos);
	
	if(m_startPos == string::npos)
	{
		return NULL;
	}
	
	return m_line.substr(m_startPos, m_endPos - m_startPos);
}
	
	
	
	
	
