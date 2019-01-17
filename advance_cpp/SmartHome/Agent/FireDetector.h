#ifndef __FIREDETECTOR_H__
#define __FIREDETECTOR_H__

#include "ABCAgent.h"

class IServer;

class FireDetector: public ABCAgent
{
public:
	virtual void Destroy();
	virtual bool Init(const AgentConfig& config, IServer* server);
	virtual bool Run();
	virtual void Stop();
	virtual bool HandleEvent(Event event);

	static IAgent* FCreate();

private:
	IServer* m_server;
	bool m_run;
};

extern "C"

IAgent* Create();

#endif // __FIREDETECTOR_H__
