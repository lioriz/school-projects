#include "Tokener.h"

void Tokener::TokenerStart(const string& _line)
{
	m_line = _line;
	
	m_startPos = 0; 
	m_endPos = 0;
}


const string& Tokener::TokenerNextWord()
{
	m_endPos = m_line.find_first_of(m_delimiter, m_startPos);
	
	if(m_endPos == string::npos)
	{
		if(m_startPos != string::npos)
		{
			m_token = m_line.substr(m_startPos, m_line.size());
			
			m_startPos = string::npos;

			return m_token;
		}
		m_token = "";		
				
		return m_token;
	}
	
	if(m_startPos == m_endPos)
	{
		m_token = m_line.substr(m_startPos, 1);
		
		++m_startPos; 
	}
	else
	{
		m_token = m_line.substr(m_startPos, m_endPos - m_startPos);
		
		m_startPos = m_endPos;
	}
	
	return m_token;
}
	
	
	
	
	
