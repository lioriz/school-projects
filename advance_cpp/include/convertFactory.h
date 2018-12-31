#ifndef __CONVERTFACTORY_H__
#define __CONVERTFACTORY_H__

#include <string>

#include "destFactory.h"
#include "ScreanDest.h"
#include "FileDest.h"

#include "ConversionI.h"

class ConvertionFactory
{
public:
	typedef enum
	{
		WORD_CONVERTION,
		CHAR_ADVANCE,
		CHAR_CONVERSION,
		LOWER,
		UPPER
	}ConvertType;	
	
public:
	ConversionI* GetConv(ConvertionFactory::ConvertType _type, const std::string& _str) const;	
};

#endif //__CONVERTFACTORY_H__

