#include <iostream> //debug	
#include <dlfcn.h>
#include <stdio.h>

#include "AgentFactory.h"
#include "ABCAgent.h"

typedef IAgent* (*create)();

//config line: id|room|floor|type|log|config
IAgent* AgentFactory::AgentCreate(const std::string& config)
{
	size_t begin = 0, end = 0;
	int count = 0;
	AgentConfig agConfig;
	std::string configStr;
	create createFunc;
	void* handle;
	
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
		
		agConfig.Init(configStr, count);
		
		begin = end + 1;
		
		++count;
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
	
	return agent;
}








