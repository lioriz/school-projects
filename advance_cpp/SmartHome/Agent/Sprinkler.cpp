#include "Sprinkler.h"

#include <iostream> //debug

#include "IServer.h"

IAgent* Create()
{
	return Sprinkler::SCreate();
}

bool GetNextWord(size_t& begin, size_t& end, const std::string& configStr, std::string& word)
{
	if(end == std::string::npos)
	{
		return false;
	}
	
	end = configStr.find_first_of(".", begin);
	
	if(end == std::string::npos)
	{
		word = configStr.substr(begin);
	}
	
	word = configStr.substr(begin, end - begin);
	
	begin = end + 1;
	
	return true;
}

bool Sprinkler::Config(const std::string& configStr)
{
	EventKey key;
	std::string word;
	size_t begin = 0, end = 0;
	
	while(1)
	{
		if(!GetNextWord(begin, end, configStr, word))
		{
			break;
		}
		
		key.m_type = word;
		
		if(!GetNextWord(begin, end, configStr, word))
		{
			break;
		}
		
		key.m_floor = word;
		
		if(!GetNextWord(begin, end, configStr, word))
		{
			break;
		}
		
		key.m_room = word;
		
		if(m_server->Subscribe(this, key) == false)
		{
			return false;
		}
	}
	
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
	std::cout << "Sprinkler::Connect" << std::endl; //debug
		
	return true;
}

bool Sprinkler::HandleEvent(Event event)
{
	std::cout << "Sprinkler::HandleEvent" << std::endl; //debug
	std::cout << event.m_time << " " << event.m_data << " " << event.m_key.m_type << " " << event.m_key.m_floor << " " << event.m_key.m_room << std::endl; //debug
		
	return true;
}






