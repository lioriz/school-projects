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
	SourceI* GetSource(SourceFactory::SourceType _type, const std::string& _str) const;	
};

#endif //__SOURCEFACTORY_H__

