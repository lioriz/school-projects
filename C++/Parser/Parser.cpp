#include "Parser.h"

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
	
	m_analyser->Init();
	
	getline(m_file, line);
		
	while(m_file.good())
	{
		m_analyser->Analyse(line);
	
		getline(m_file, line);
	}
	
	m_analyser->AnalyseEnd();
	
	m_file.close();
}

//void Parser::Print()
//{
//	m_analyser->Print();
//}
