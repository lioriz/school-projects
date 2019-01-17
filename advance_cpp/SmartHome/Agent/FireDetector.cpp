#include "FireDetector.h"

#include <unistd.h>
#include <signal.h>
#include <iostream> //debug

#include "TheTime.h"
#include "IServer.h"

TheTime theTime;
EventKey key;
Event event;

volatile bool got_usr2;

void sigusr2_handler(int sig)
{
    std::string time;
    
    theTime.GetTime(time);
    
    event.SetTime(time);
    
    got_usr2 = true;
}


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
	std::cout << "FireDetector::Init" << std::endl; //debug
	
	theTime.SetTime();
	
	m_server = server;
	
	key.SetType(config.m_type);
	key.SetFloor(config.m_floor);
	key.SetRoom(config.m_room);
	
	event.SetKey(key);
	event.SetData("Fire!!!!!!! Runnnnn!!!!!!!");
	
	m_run = true;
	
	got_usr2 = false;
	
	return true;
}

bool FireDetector::Run()
{
	struct sigaction sa;
	
	sa.sa_handler = sigusr2_handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    
    if (sigaction(SIGUSR2, &sa, NULL) == -1) 
    {
        perror("sigaction");
        return false;
    }
	
	while(m_run)
	{
		sleep(1);
		if(got_usr2)
		{
			m_server->Publish(event);
			
			got_usr2 = false;
		}
	}
	
	return true;
}

bool FireDetector::HandleEvent(Event event)
{
	std::cout << "FireDetector::HandleEvent" << std::endl; //debug
		
	return true;
}

void FireDetector::Stop()
{
	m_run = false;
}




