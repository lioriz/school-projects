#ifndef __PARSER_H__
#define __PARSER_H__

#include <fstream>

#include "Exception.h"
#include "Analyser.h"

class Parser
{
	public:
	
		typedef enum
		{
			PARSER_SUCCESS,
			PARSER_OPEN_ERR,
			PARSER_CLOSE_ERR
			
		} ParserErr;
	
		virtual ~Parser() {}
		Parser(Analyser* _analyser) {m_analyser = _analyser;}
		
		virtual void Run(const string& _name);
		
	private:
	
		ifstream 	m_file;
		Analyser* 	m_analyser;
		
		Parser(const Parser& _parser);
		Parser& operator=(const Parser& _parser);
};


#endif // __PARSER_H__
