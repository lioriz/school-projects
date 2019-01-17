#include <iostream> //debug

#include "Server.h"

Server::Server(EventHandler* handler, EventMessage* mesage)
{
	m_handler = handler;
	m_message = mesage;
	m_run = true;
}

bool Server::Publish( Event event )
{
	return m_message->Send(event);
}

bool Server::Subscribe( IAgent* agent, const EventKey& key )
{
	return m_handler->Add( agent, key );
}

void Server::Stop()
{
	m_run = false;
}

bool Server::Listen()
{
//	std::cout << retval << "LISTEN START" << std::endl;

	Event event;
	
	while(m_run)
	{
		std::cout << "LISTEN" << std::endl;

		if(m_message->Receive(event))
		{
			m_handler->PublishEvent(event);
			std::cout << "GOOD" << std::endl;
		}
	}
	
	return true; 
}

//	EventHandler* 	m_handler;
//	EventMessage* 	m_message;

//	bool Send(const Event& event);
//	bool Receive(Event& event);
