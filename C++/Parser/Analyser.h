#ifndef _ANALYSER_H__
#define _ANALYSER_H__

class Analyser
{
	public:
		
		~Analyser() {}
		Analyser() {}
		
		virtual Analyse(const string& _line);
		
	private:
	
		Tokener m_tokener;
		string m_delimiter;
		//set<pair> m_type;
		//set<int> m_bracket;
		//map<string> m_definedWords;
		
}


#endif //_ANALYSER_H__
