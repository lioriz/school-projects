#ifndef __DESTFACTORY_H__
#define __DESTFACTORY_H__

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
	DestinationI* GetDest(DestFactory::DestType _type, const char* _str) const;	
};


#endif //__DESTFACTORY_H__

