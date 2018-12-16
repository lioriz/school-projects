#include "ErrorMessage.h"


vector<string> ErrorMessage::m_errorDescription;

void ErrorMessage::InitMessage()
{
	string description[] = {"is not defined",
							"multiple type declaration",
							"no operator +++ or ---",
							"variable is alrady declared",
							"illegal variable name",
							"no main",
							" without {",
							" without [",
							" without (",
							"'{' not closed",
							"'[' not closed",
							"'(' not closed",
							"else with no if"
						  };
  
	for(int i = 0 ; i < NUM_ERRORS ; ++i)
	{
		m_errorDescription.push_back(description[i]);
	}
							  
		
}
									
									
void ErrorMessage::Message(size_t _line, const string& _var, ErrorType _eType) const
{
	cout << "Line " << _line << " error " << _var << " " << m_errorDescription[_eType] << endl;
}
