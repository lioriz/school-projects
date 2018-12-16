#include "Analyser.h"

//**********************
//Constractor
//**********************
Analyser()
{
	m_delimiter = " ()	{}[]<>=+-*&;"
}

//**********************
//Analyse
//**********************
virtual Analyser::Analyse(const string& _line)
{
	vector<string>::iterator it = m_tokens.begin();
	string token;
	
	token = m_tokener.TokenerStart(_line);
	
	
	while(token.c_str)s
	{
		m_tokens.insert(it, token);
		
		token = m_tokener.TokenerNextWord();
	}
}

void Analyser::Print() const
{
	for(vector<string>::iterator it = m_tokens.begin() ; it != m_tokens.end() ; ++it)
	{
		cout << *it << endl;
	} 
}
