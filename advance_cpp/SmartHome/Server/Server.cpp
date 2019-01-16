#include "Server.h"

Server::Server(EventHandler* handler, EventMessage* mesage)
{
	m_handler = handler;
	m_message = mesage;
}

bool Server::Publish( Event event )
{
	return m_handler->PublishEvent(event);
}

bool Server::Subscribe( IAgent* agent, const EventKey& key )
{
	return m_handler->Add( agent, key );
}

bool Server::Listen()
{
	return true; 
}
