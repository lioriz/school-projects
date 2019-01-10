#ifndef __ISERVER_H__
#define __ISERVER_H__

#include "Event.h"

class IAgent;

class IServer
{
public:
	virtual ~IServer() {}
	virtual bool Publish(Event event) = 0;
	virtual bool Subscribe(IAgent* agent, const EventKey& key) = 0;
};

#endif // __ISERVER_H__
