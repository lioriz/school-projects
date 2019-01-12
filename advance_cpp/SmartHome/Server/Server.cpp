#include "Server.h"

#include <iostream> //debug
Server::Server(EventHandler* handler);
{
	m_handler = handler;
}

bool Server::Publish( Event event )
{
	return m_handler->PublishEvent(event);
}

bool Server::Subscribe( IAgent* agent, const EventKey& key )
{
	std::cout << key.GetType() << " " << key.GetFloor() << " " << key.GetRoom() << std::endl;  //debug
	
	return Add( agent, key );
}
