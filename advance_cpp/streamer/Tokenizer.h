#ifndef __TOKENIZER_H__
#define __TOKENIZER_H__

#include <string> 


class Tokenizer
{
	public:
		Tokenizer(const std::string& _delimiter);
		void Init(const std::string& _str);
		bool GetToken(std::string& buff); 
		
	private:
	
		std::string 				m_delimiter;
		std::string					m_str;
		std::string::size_type		m_begin;
		std::string::size_type		m_end;

};


#endif // __TOKENIZER_H__

