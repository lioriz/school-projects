#ifndef __UPPER_H__
#define __UPPER_H__

#include "ConversionI.h"

class Upper: public ConversionI
{
public:
	virtual std::string Convert(const std::string& _str);
};

#endif // __UPPER_H__
