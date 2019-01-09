#ifndef __FREQ_PROCESSOR_H__
#define __FREQ_PROCESSOR_H__

#include <string>
#include <map> 

#include "Processor.h"
#include "Tokenizer.h"

class FreqProcessor: public Processor
{
	public:
		FreqProcessor(Tokenizer& _token);
		
		virtual void Process(const std::string& _str);
		virtual void printBest(int _num) const;
		
	private:
		
		Tokenizer&				m_tok;
		std::map<std::string, int> 		m_words;
};


#endif // __FREQ_PROCESSOR_H__

