#ifndef __WORDCONVERTION_H__
#define __WORDCONVERTION_H__

#include <ConversionI.h>

class WordConversion: ConversionI
{
public:
	virtual WordConversion(const string& _from, const string& _to);
	virtual string Convert(const &string _str);
	
private:
	string	m_from;
	string	m_to;
};

#endif // __WORDCONVERTION_H__
