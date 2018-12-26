#ifndef __TOKENIZER_H__
#define __TOKENIZER_H__

class Tokenizer
{
	public:
		
		virtual ~Tokenizer() {}
		Tokenizer(const string& _delimiter) {m_delimiter = _delimiter;}
		
		virtual string GetToken() const; 
		
	private:
	
		string 			m_delimiter;
		size_type		m_begin;
		size_type		m_end;

};


#endif // __TOKENIZER_H__

