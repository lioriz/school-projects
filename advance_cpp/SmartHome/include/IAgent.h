#ifndef __IAGENT_H__
#define __IAGENT_H__

#include "Event.h"

struct AgentConfig;
class IServer;

class IAgent
{
public:
	virtual ~IAgent() {}
	virtual void Destroy() = 0;
	virtual bool Init(const AgentConfig& config, IServer* server) = 0;
	virtual bool Run() = 0;
	virtual void Stop() = 0;
	virtual bool HandleEvent(Event event) = 0;

	static IAgent* Create();
};

#endif // __IAGENT_H__
