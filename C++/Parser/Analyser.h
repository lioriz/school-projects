#ifndef _ANALYSER_H__
#define _ANALYSER_H__

#include <vector>
#include <string>

#include "Tokener.h"

class Analyser
{
	public:
		
		virtual ~Analyser() {}
		virtual Analyser();
		
		virtual Analyse(const string& _line);
		
		void Print() const;
		
	private:
	
		string m_delimiter;
		Tokener m_tokener;
		vector<string> m_tokens;
		//set<pair> m_type;
		//set<int> m_bracket;
		//map<string> m_keyWords;
		
}


#endif //_ANALYSER_H__
