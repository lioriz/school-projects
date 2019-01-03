#ifndef __DESTFACTORY_H__
#define __DESTFACTORY_H__

#include <string>
#include "DestinationI.h"

class DestFactory
{
public:
	typedef enum
	{
		FILE_DEST,
		SCREAN_DEST
	}DestType;	
	
public:
	static  DestinationI* GetDest(DestFactory::DestType _type, const std::string& _str);	
};


#endif //__DESTFACTORY_H__

