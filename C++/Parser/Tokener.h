#ifndef _TOKENER_H__
#define _TOKENER_H___

#include <string>

using namespace std;

class Tokener
{
	public:
		
		virtual ~Tokener() {}
		Tokener(const string& _delimiter) {m_delimiter = _delimiter;}
		virtual void TokenerStart(const string& _line);
		virtual const string& TokenerNextWord();
	
	private:
	
		string m_delimiter;
		string m_line;
		string m_token;
		string::size_type m_startPos;
		string::size_type m_endPos;
		
		Tokener(const Tokener& _tokener);
		Tokener& operator=(const Tokener& _tokener);
};

#endif //_TOKENER_H__
