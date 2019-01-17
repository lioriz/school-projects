#include <algorithm>
#include <string>

#include "SmartHome.h"
#include "ConfigFileReader.h"
#include "Server.h"
#include "AgentFactory.h"

void RunFunc(IAgent* agent)
{
	agent->Run();
}

void StopFunc(IAgent* agent)
{
	agent->Stop();
}

SmartHome::~SmartHome()
{
	delete m_server;
}

bool SmartHome::Init(const std::string& file)
{
	std::string configLine;
	IAgent* agent;
	EventHandler handler;
	EventMessage message;
	
	m_server = new Server(&handler, &message);
	
	if(!m_server)
	{
		return false;
	}
	
	ConfigReader config(file);
	
	while(config.Read(configLine))
	{
		agent = AgentFactory::AgentCreate(configLine, m_server);
		
		if(agent)
		{
			m_agentContainer.push_back(agent);
		}
	}
	config.Close();
	
	return true;
}

bool SmartHome::Run()
{
	for_each(m_agentContainer.begin(), m_agentContainer.end(), RunFunc);
	
	return true;
}
bool SmartHome::Stop()
{
	for_each(m_agentContainer.begin(), m_agentContainer.end(), StopFunc);
	
	m_pool.Cancel();
	
	m_pool.Join();
	
	return true;
}



//	Server* m_server;
//	std::vector<IAgent*> m_agentContainer;
//	TreadPool m_pool;


