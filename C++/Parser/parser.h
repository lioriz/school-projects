#ifndef __PARSER_H__
#define __PARSER_H__

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#include "Exception.h"

class Parser
{
	public:
	
		typedef enum
		{
			PARSER_SUCCESS,
			PARSER_OPEN_ERR,
			PARSER_CLOSE_ERR
			
		} ParserErr;
	
		~Parser() {}
		Parser(const string& _name = "") {m_name = _name;}
		
		void SetName(const string& _name) {m_name = _name;}
		void Run();
		
	private:
	
		ifstream 	m_file;
		string 		m_name;

};


#endif // __PARSER_H__
