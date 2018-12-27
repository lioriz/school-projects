#ifndef __SCREANDEST_H__
#define __SCREANDEST_H__

#include "DestinationI.h"

class ScreanDest: DestinationI
{
public:
	virtual void Write(const &string _str) = 0;
};

#endif // __SCREANDEST_H__
