#ifndef __CONVERTIONI_H__
#define __CONVERTIONI_H__

#include <string>

class ConversionI
{
public:
	virtual ~ConversionI() = 0;
	virtual std::string Convert(const std::string& _str) = 0;
};

#endif // __CONVERTIONI_H__
