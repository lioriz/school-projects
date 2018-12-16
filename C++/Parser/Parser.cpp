#include "parser.h"

//**************************
//Parser Run
//**************************
void Parser::Run(const string& _name)
{
	string line;
	
	m_file.open(_name.c_str());
	if(m_file.bad())
	{
		throw Exception_t<Parser::ParserErr>(PARSER_OPEN_ERR, __FILE__, __LINE__, "Open file fail");
		
	}
	
	while(m_file.good())
	{

		getline(m_file, line);
		m_analyser->Analyse(line);
	}
	
	cout << "eof" << endl;
	
	m_file.close();
}

void Parser::Print()
{
	m_analyser.Print();
}
