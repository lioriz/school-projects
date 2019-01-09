#include "Sprinkler.h"

#include <iostream> //debug

#include "IServer.h"

IAgent* Create()
{
	return Sprinkler::SCreate();
}


bool Sprinkler::Init(const AgentConfig& config, IServer* server)
{
	std::cout << "Sprinkler::Init" << std::endl;
	
	return true;
}

extern "C" IAgent* Sprinkler::SCreate()
{
	Sprinkler* spr = new Sprinkler;
	
	return spr;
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
