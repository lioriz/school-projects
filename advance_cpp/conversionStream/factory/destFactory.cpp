#include "destFactory.h"
#include "ScreanDest.h"
#include "FileDest.h"

DestinationI* DestFactory::GetDest(DestFactory::DestType _type, const char* _str) const
{
	DestinationI* dest;
	
	switch(_type)
	{
		case DestFactory::FILE_DEST:
			dest = new FileDest(_str);
			break;	
	
		case DestFactory::SCREAN_DEST:
			dest = new ScreanDest;
			break;
			
		default:
			dest = new ScreanDest;
			break;
	}
	
	return dest;
}
