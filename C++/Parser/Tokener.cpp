#include "Tokener.h"

const string Tokener::TokenerStart(const string& _line)
{
	m_line = _line;
	
	return TokenerNextWord();
}


const string Tokener::TokenerNextWord()
{
	string token;
	 
	m_startPos = m_line.find_first_of(m_delimiter, m_endPos);
	
	if(m_startPos == string::npos)
	{
		return NULL;
	}
	
	m_endPos =   m_line.find_first_of(m_delimiter, m_startPos);

	token = m_line.substr(m_startPos, m_endPos - m_startPos);
	
	return token;
}
	
	
	
	
	
