#ifndef __SPRINKLER_H__
#define __SPRINKLER_H__

#include "ABCAgent.h"


class Sprinkler: public ABCAgent
{
public:
	virtual void Destroy();
	virtual bool Run();
	virtual void Stop();
	virtual bool HandleEvent(Event event);
	virtual bool Init(const AgentConfig& config, IServer* server);// to init the config line must be "type.floor.room.type.floor.room..."

	static IAgent* SCreate();
	
private:
	bool Config(const std::string& configStr);

};

extern "C"

IAgent* Create();

#endif // __SPRINKLER_H__
