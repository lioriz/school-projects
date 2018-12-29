#ifndef __LOWER_H__
#define __LOWER_H__

#include "ConversionI.h"

class Lower: public ConversionI
{
public:
	virtual std::string Convert(const std::string& _str);
};

#endif // __LOWER_H__
