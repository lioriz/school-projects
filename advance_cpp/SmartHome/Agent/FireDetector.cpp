#include "FireDetector.h"


#include <iostream> //debug

#include "IServer.h"

extern "C"

IAgent* Create()
{
	return FireDetector::FCreate();
}

IAgent* FireDetector::FCreate()
{
	return new FireDetector;
}

void FireDetector::Destroy()
{
	delete this;
}

bool FireDetector::Init(const AgentConfig& config, IServer* server)
{
	std::cout << "FireDetector::Init" << std::endl;
	
	return true;
}

bool FireDetector::Connect()
{
	std::cout << "FireDetector::Connect" << std::endl;
		
	return true;
}

bool FireDetector::HandleEvent(Event event)
{
	std::cout << "FireDetector::HandleEvent" << std::endl;
		
	return true;
}
