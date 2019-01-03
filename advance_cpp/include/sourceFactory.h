#ifndef __SOURCEFACTORY_H__
#define __SOURCEFACTORY_H__

#include <string>

#include "SourceI.h"

class SourceFactory
{
public:
	typedef enum
	{
		FILE_SUORCE,
		KEY_SOURCE
	}SourceType;	
	
public:
	static SourceI* GetSource(SourceFactory::SourceType _type, const std::string& _str);	
};

#endif //__SOURCEFACTORY_H__

