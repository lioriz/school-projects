#include "Sprinkler.h"

#include <iostream> //debug

#include "IServer.h"

IAgent* Create()
{
	return Sprinkler::SCreate();
}

bool Sprinkler::Config(const std::string& configStr)
{
	return true;
}
	

// to init the config line must be "type.floor.room.type.floor.room..."
bool Sprinkler::Init(const AgentConfig& config, IServer* server)
{
	std::cout << "Sprinkler::Init" << std::endl; //debug
	
	m_iD = config.m_id;
	m_type = config.m_type;
	m_room = config.m_room;
	m_floor = config.m_floor;
	m_log = config.m_log;
	m_server = server;	
	
	return Config(config.m_configData);
}

IAgent* Sprinkler::SCreate()
{
	return new Sprinkler;
}

void Sprinkler::Destroy()
{
	delete this;
}


bool Sprinkler::Connect()
{
	std::cout << "Sprinkler::Connect" << std::endl;
		
	return true;
}

bool Sprinkler::HandleEvent(Event event)
{
	std::cout << "Sprinkler::HandleEvent" << std::endl;
		
	return true;
}
