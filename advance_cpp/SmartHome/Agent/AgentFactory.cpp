#include <iostream> //debug	
#include <dlfcn.h>
#include <stdio.h>

#include "AgentFactory.h"
#include "ABCAgent.h"

typedef IAgent* (*create)();

bool AgentConfigFill(const std::string& config, AgentConfig& agConfig)
{
	size_t begin = 0, end = 0;
	int count = 0;
	std::string configStr;

  	while(end != std::string::npos)
	{
		end = config.find_first_of("|", begin + 1);
		
		if(end == std::string::npos)
		{
			configStr = config.substr(begin);
			
		}
		else
		{
			configStr = config.substr(begin, end - begin);
		}
		
		if(agConfig.Init(configStr, count) == false)
		{
			return false;
		}
		
		begin = end + 1;
		
		++count;
	}
	
	return true;
}

//config line: id|room|floor|type|log|config
IAgent* AgentFactory::AgentCreate(const std::string& config, IServer* server)
{
	AgentConfig agConfig;
	create createFunc;
	void* handle;
	
	if(!server || AgentConfigFill(config, agConfig) == false)
	{
		return 0;
	}
	
	std::string typePath = agConfig.m_type;
	
	typePath.insert(0, "../LIB/lib");
	typePath += ".so";
	
	handle = dlopen(typePath.c_str(), RTLD_LAZY);
	*(void **) (&createFunc) = dlsym(handle, "Create");
	
	if(!createFunc)
	{
		perror("dlsym");
		typePath = dlerror();
		std::cout << typePath << std::endl;
		return 0;
	}

	IAgent* agent = createFunc();
	
	agent->Init(agConfig, server);
	
	return agent;
}








