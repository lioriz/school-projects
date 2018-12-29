#ifndef __SCREANDEST_H__
#define __SCREANDEST_H__

#include "DestinationI.h"

class ScreanDest: public DestinationI
{
public:
	virtual void Write(const std::string&  _str);
};

#endif // __SCREANDEST_H__
