#ifndef __FREQ_PROCESSOR_H__
#define __FREQ_PROCESSOR_H__

class FreqProcessor
{
	public:
		
		virtual ~FreqProcessor();
		Processor(const Tokenizer& _token);
		
		virtual void Process(const string& _str);
		virtual void Clean();
		virtual void printBest(int _num) const;
		
	private:
		
		Tokenizer				m_tok;
		map<string, int> 		m_words;
		multimap<int, string> 	m_sortWords;
};


#endif // __FREQ_PROCESSOR_H__

