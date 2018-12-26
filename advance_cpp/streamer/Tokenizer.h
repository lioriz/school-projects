#ifndef __TOKENIZER_H__
#define __TOKENIZER_H__

#include <string> 


class Tokenizer
{
	public:
		virtual ~Tokenizer();
		Tokenizer(const std::string& _delimiter);
		
		virtual std::string GetToken(); 
		
	private:
	
		std::string 				m_delimiter;
		std::string::size_type		m_begin;
		std::string::size_type		m_end;

};


#endif // __TOKENIZER_H__

