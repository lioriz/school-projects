#ifndef __DESTINATIONI_H__
#define __DESTINATIONI_H__

#include <string>

class DestinationI
{
public:
	virtual ~DestinationI() = 0;
	virtual void Write(const &string _str) = 0;
};

#endif // __DESTINATION_H__
