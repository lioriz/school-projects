#include "parser.h"

	
//		typedef enum
//		{
//			PARSER_SUCCESS,
//			PARSER_OPEN_ERR,
//			PARSER_CLOSE_ERR
//			
//		} ParserErr;
	
void Parser::Run()
{
	//Tokener = tok;
	string line;
	
	m_file.open(m_name.c_str());
	if(m_file.bad())
	{
		cout << "bad" << endl;
	}
	
	if(m_file.good())
	{
		cout << "good" << endl;
	}
	
	//if(m_file == )
	//{
	//	throw Exception<Parser::ParserErr>Exception_t(PARSER_OPEN_ERR, __FILE__, __LINE__, "Open file fail");
	//}
	while(m_file.good())
	{

		getline(m_file, line);
		cout << line << endl;
		cout << "line" << endl;
		
		
	}
	
	cout << line << endl;
	cout << "eof" << endl;
	
	m_file.close();
}
		
	
//		ofstream 	m_file;
//		string 		m_name;
