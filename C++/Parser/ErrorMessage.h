#ifndef __ERROR_MESSAGE_H__
#define __ERROR_MESSAGE_H__

#include <string>
#include <vector>
#include <iostream>

using namespace std;

typedef unsigned long size_t; 

class ErrorMessage
{
	public:
		
		typedef enum
		{
			NOT_DEFINED,
			MULTIPLE_TYPE,
			MULTIPLE_OPERATOR,
			MULTIPLE_DECLERATION,
			ILLEGAL_VARIABLE_NAME,
			NO_MAIN,
			CURLY_BRACKETS,
			SQUAR_BRACKETS,
			ROUND_BRACKETS,
			ELSE_IF,
			NUM_ERRORS
		}ErrorType;
		
		virtual ~ErrorMessage() {}
		ErrorMessage() {}
		
		virtual void Message(size_t _line, const string& _var, ErrorType _eType) const;
		
		static void InitMessage();
		
	private:
	
		static vector<string> m_errorDescription;
		
		ErrorMessage(const ErrorMessage& _error);
		ErrorMessage& operator=(const ErrorMessage& _error);
};




		
#endif //__ERROR_MESSAGE_H__		
		
