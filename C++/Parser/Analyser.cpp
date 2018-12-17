#include "Analyser.h"
#include <ctype.h>




//********************
//static members
//********************
bool Analyser::m_wasInit = false;
string Analyser::m_delimiter = " ()\t\n\r\v\f{}[]<>=+-*&;";
set<string> Analyser::m_operators;
set<string> Analyser::m_keyWord;
set<string> Analyser::m_types;

void Analyser::OperatorInit()
{
	string oper[] = {"+", "-", "=", "*", "&", "<", ">", "{", "}", "(", ")", "[", "]"};
	
	for(int i = 0 ; i < 13 ; ++i)
	{
		m_operators.insert(oper[i]);
	}
}

void Analyser::KeyWordInit()
{
	string key[] = {"if", "else", "for" , "while", "class", "private", "public", "protected", "main", "const", "virtual"};
	
	for(int i = 0 ; i < 11 ; ++i)
	{
		m_keyWord.insert(key[i]);
	}
}

void Analyser::TypeInit()
{
	string type[] = {"char", "short", "int", "long", "float", "double", "void"};
	
	for(int i = 0 ; i < 7 ; ++i)
	{
		m_types.insert(type[i]);
	}
}




//**********************
//Constractor
//**********************
Analyser::Analyser(): m_tokener(m_delimiter) 
{}

//**********************
//Init
//**********************
void Analyser::Init()
{
	m_addOperator 	= 0;
	m_subOperator 	= 0;
	m_nLine 		= 0;
	m_nIf 			= 0;
	m_firstWord 	= true;
	m_wasType 		= false;
	
	for(int i = 0 ; i < NUM_BRACKETS ; ++i)
	{
		m_brackets[i] = 0;
	}
	
	m_variables.clear();
	
	if(!m_wasInit)
	{
		OperatorInit();
		KeyWordInit();
		TypeInit();
		
		ErrorMessage::InitMessage();
		
		m_wasInit = true;
	}
}

//**********************
//VariableInsert
//**********************
void Analyser::VariableInsert()
{
	if(m_operators.find(m_tok) != m_operators.end() || m_keyWord.find(m_tok) != m_keyWord.end() || isdigit(m_tok[0]))
	{
		m_error.Message(m_nLine, m_tok, ErrorMessage::ILLEGAL_VARIABLE_NAME);
		return;
	}
	
	if(m_types.find(m_tok) != m_types.end())
	{
		m_error.Message(m_nLine, m_tok, ErrorMessage::MULTIPLE_TYPE);
		return;
	}
	
	pair<set<string>::iterator,bool> varPair;
	
	varPair = m_variables.insert(m_tok);
	
	if (varPair.second == false)
	{
		m_error.Message(m_nLine, m_tok, ErrorMessage::MULTIPLE_DECLERATION);
	}
	
	return;
	
}

//**********************
//IsNumber
//**********************
bool IsNumber(const string& _tok)
{
	for(size_t i = 0 ; i < _tok.size() ; ++i)
	{
		if(!isdigit(_tok[i]))
		{
			return 0;
		}
	}
	
	return true;
}

//**********************
//WordAnalyse
//**********************
void Analyser::WordAnalyse()
{
	if(m_tok == "+")
	{
		++m_addOperator;
	}
	
	if(m_tok == "-")
	{
		++m_subOperator;
		return;
	}
	
	if(m_tok == "{" || m_tok == "}" || m_tok == "[" || m_tok == "]" || m_tok == "(" || m_tok == ")")
	{
		BracketsFunc();
		return;
	}
	
	if(m_tok == "if" || m_tok == "else")
	{
		IfElseFunc();
		return;
	}
	
	if(m_operators.find(m_tok) != m_operators.end() || m_keyWord.find(m_tok) != m_keyWord.end())
	{
		return;
	}
	
	if(m_types.find(m_tok) != m_types.end())
	{
		m_wasType = true;
		return;
	}
	
	if(IsNumber(m_tok))
	{
		return;
	} 
	
	if(m_variables.find(m_tok) == m_variables.end())
	{
		m_error.Message(m_nLine, m_tok, ErrorMessage::NOT_DEFINED);
		return;
	}
	
	return;
}

//**********************
//AfterAdd
//**********************
void Analyser::AfterAdd()
{
	if(m_tok == "+")
	{
		++m_addOperator;
		
		if(m_addOperator > 2)
		{
			m_error.Message(m_nLine, m_tok, ErrorMessage::MULTIPLE_OPERATOR);
			
			m_addOperator = 0;
		}
		return;
	}
	m_addOperator = 0;
	
	WordAnalyse();
}

//**********************
//AfterSub
//**********************
void Analyser::AfterSub()
{
	if(m_tok == "-")
	{
		++m_subOperator;
		
		if(m_subOperator > 2)
		{
			m_error.Message(m_nLine, m_tok, ErrorMessage::MULTIPLE_OPERATOR);
			
			m_subOperator = 0;
		}
		return;
	}
	m_subOperator = 0;
	
	WordAnalyse();
}

//**********************
//BracketsFunc
//**********************
void Analyser::BracketsFunc()
{
	if(m_tok == "{")
	{
		++m_brackets[CURLY];
		return;
	}
	
	if(m_tok == "}")
	{
		--m_brackets[CURLY];
		if(m_brackets[CURLY] < 0)
		{
			m_error.Message(m_nLine, m_tok, ErrorMessage::CURLY_BRACKETS);
			m_brackets[CURLY] = 0;
		}
		return;
	}
	
	if(m_tok == "[")
	{
		++m_brackets[SQUAR];
		return;
	}
	
	if(m_tok == "]")
	{
		--m_brackets[SQUAR];
		if(m_brackets[SQUAR] < 0)
		{
			m_error.Message(m_nLine, m_tok, ErrorMessage::SQUAR_BRACKETS);
			m_brackets[SQUAR] = 0;
		}
		return;
	}
	
	if(m_tok == "(")
	{
		++m_brackets[ROUND];
		return;
	}
	
	if(m_tok == ")")
	{
		--m_brackets[ROUND];
		if(m_brackets[ROUND] < 0)
		{
			m_error.Message(m_nLine, m_tok, ErrorMessage::ROUND_BRACKETS);
			m_brackets[ROUND] = 0;
		}
		return;
	}
}

//**********************
//IfElseFunc
//**********************
void Analyser::IfElseFunc()
{
	if(m_tok == "if")
	{
		++m_nIf;
		return;
	}
	
	if(m_tok == "else")
	{
		--m_nIf;
		if(m_nIf < 0)
		{
			m_error.Message(m_nLine, "", ErrorMessage::ELSE_IF);
			m_nIf = 0;
		}
	}
}

//**********************
//Analyse
//**********************
void Analyser::Analyse(const string& _line)
{
	++m_nLine;
	
	m_tokener.TokenerStart(_line);
	
	m_tok = m_tokener.TokenerNextWord();
	
	while(m_tok != "")
	{
		
		if(m_tok == " " || m_tok == "\t" || m_tok == "\n" || m_tok == "\r" || m_tok == "\f" || m_tok == "\v")
		{}
		else if(m_firstWord)
		{
			if(m_tok != "main")
			{
				m_error.Message(m_nLine, m_tok, ErrorMessage::NO_MAIN);
				
				WordAnalyse();
			}
			
			m_firstWord = false;
		}
		else if(m_wasType)
		{
			VariableInsert();
			
			m_wasType = false;
		}
		else if(m_addOperator)
		{
			AfterAdd();
		}
		else if(m_subOperator)
		{
			AfterSub();
		}
		else
		{
			WordAnalyse();
		}
		
		m_tok = m_tokener.TokenerNextWord();
	}
}

void Analyser::AnalyseEnd()
{
	if(m_brackets[CURLY])
	{
		cout << "Error - " << m_brackets[CURLY] << " '{' are not closed" << endl; 
	}
	
	if(m_brackets[SQUAR])
	{
		cout << "Error - " << m_brackets[SQUAR] << " '[' are not closed" << endl;
	}
	
	if(m_brackets[ROUND])
	{
		cout << "Error - " << m_brackets[ROUND] << " '(' are not closed" << endl;
	}
	
}
















