#ifndef __CONVERTFACTORY_H__
#define __CONVERTFACTORY_H__

#include <string>

#include "ConversionI.h"

class ConvertionFactory
{
public:
	static ConversionI* GetConv(const std::string& _str);	
};

#endif //__CONVERTFACTORY_H__

