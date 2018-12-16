#ifndef _ANALYSER_H__
#define _ANALYSER_H__

#include <set>
#include <iostream>

#include "Tokener.h"
#include "ErrorMessage.h"

class Analyser
{
	public:
		
		virtual ~Analyser() {}
		Analyser();
		
		void virtual Analyse(const string& _line);
		void virtual AnalyseEnd();
		
		void Init();
		
//		void Print() const;
		
	private:
	
		typedef enum
		{
			CURLY,
			SQUAR,
			ROUND,
			NUM_BRACKETS
		}Brackets;
		
		static string 			m_delimiter;
		static set<string> 		m_operators;
		static set<string> 		m_keyWord;
		static set<string> 		m_types;
		
		static void OperatorInit();
		static void KeyWordInit();
		static void TypeInit();
		
		Tokener 					m_tokener;
		string						m_tok;
		
		ErrorMessage				m_error;
		
		bool						m_firstWord;
		bool 						m_wasType;
		static bool					m_wasInit;
		
		size_t 						m_addOperator;
		size_t 						m_subOperator;
		size_t 						m_nLine;
		int							m_nIf;
		int							m_brackets[NUM_BRACKETS];
		
		set<string>					m_variables;
		
		void VariableInsert();
		void WordAnalyse();
		void AfterAdd();
		void AfterSub();
		void BracketsFunc();
		void IfElseFunc();
};

#endif //_ANALYSER_H__

