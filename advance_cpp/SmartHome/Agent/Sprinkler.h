#ifndef __SPRINKLER_H__
#define __SPRINKLER_H__

#include "ABCAgent.h"


class Sprinkler: public ABCAgent
{
public:
	virtual void f() {}
	virtual void Destroy();
	virtual bool Connect();
	virtual bool HandleEvent(Event event);
	virtual bool Init(const AgentConfig& config, IServer* server);

	static IAgent* SCreate();
};

extern "C"

IAgent* Create();

#endif // __SPRINKLER_H__
