#include <string>

#include "SmartHome.h"
#include "ConfigFileReader.h"
#include "Server.h"
#include "AgentFactory.h"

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
	return true;
}
bool SmartHome::Stop()
{
	return true;
}



//	Server* m_server;



