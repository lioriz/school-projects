#ifndef __WORDCONVERTION_H__
#define __WORDCONVERTION_H__

#include "ConversionI.h"

class WordConversion: public ConversionI
{
public:
	WordConversion(const std::string& _from, const std::string& _to);
	virtual std::string Convert(const std::string& _str);
	
private:
	std::string	m_from;
	std::string	m_to;
};

#endif // __WORDCONVERTION_H__
