#include "ScreanDest.h"
#include "FileDest.h"
#include "destFactory.h"

DestinationI* DestFactory::GetDest(DestFactory::DestType _type, const std::string& _str) const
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
