#ifndef __AGENTFACTORY_H__
#define __AGENTFACTORY_H__

#include <string>

class IAgent;
class IServer;

class AgentFactory
{
public:
	//config line: id|room|floor|type|log|config
	static IAgent* AgentCreate(const std::string& config, IServer* serverv);
};

#endif // __AGENTFACTORY_H__
