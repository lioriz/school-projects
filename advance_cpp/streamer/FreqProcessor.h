#ifndef __FREQ_PROCESSOR_H__
#define __FREQ_PROCESSOR_H__

#include <string>
#include <map> 

#include "Tokenizer.h"

class FreqProcessor
{
	public:
		virtual ~FreqProcessor();
		FreqProcessor(const Tokenizer& _token);
		
		virtual void Process(const std::string& _str);
		virtual void Clean();
		virtual void printBest(int _num) const;
		
	private:
		
		const Tokenizer&						m_tok;
		std::map<std::string, int> 		m_words;
};


#endif // __FREQ_PROCESSOR_H__

