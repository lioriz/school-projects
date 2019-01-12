#ifndef __SERVER_H__
#define __SERVER_H__

#include "IServer.h"

class Server: public IServer
{
public:
	Server(EventHandler* handler);
	virtual bool Publish(Event event);
	virtual bool Subscribe(IAgent* agent, const EventKey& key);

private:
	EventHandler* m_handler;
};

#endif // __SERVER_H__
