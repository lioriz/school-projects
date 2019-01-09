#ifndef __ISERVER.H_H__
#define __ISERVER.H_H__

#include "Event.h"

class IAgent;

class IServer
{
public:
	virtual ~IServer() {};
	virtual bool Publish(Event event) = 0;
	virtual bool Subscribe(IAgent* agent, EventKey key) = 0;
}

#endif // __ISERVER.H_H__
