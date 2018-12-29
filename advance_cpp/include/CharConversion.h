#ifndef __CHARCONVERTION_H__
#define __CHARCONVERTION_H__

#include "ConversionI.h"

class CharConversion: public ConversionI
{
public:
	CharConversion(char _from, char _to);
	virtual std::string Convert(const std::string& _str);
	
private:
	char	m_from;
	char	m_to;
};

#endif // __CHARCONVERTION_H__
