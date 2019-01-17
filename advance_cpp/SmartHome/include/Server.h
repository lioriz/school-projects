#ifndef __SERVER_H__
#define __SERVER_H__

#include "IServer.h"
#include "EventHandler.h"
#include "EventMessage.h"

class Server: public IServer
{
public:
	Server(EventHandler* handler, EventMessage* mesage);
	virtual bool Publish(Event event);
	virtual bool Subscribe(IAgent* agent, const EventKey& key);
	bool Listen();
	void Stop();

private:
	EventHandler* 	m_handler;
	EventMessage* 	m_message;
	bool m_run;
};

#endif // __SERVER_H__
