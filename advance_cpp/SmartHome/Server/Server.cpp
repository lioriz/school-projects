#include "Server.h"

#include <iostream> //debug

bool Server::Publish( Event event )
{
	return true; 
}

bool Server::Subscribe( IAgent* agent, const EventKey& key )
{
	std::cout << key.m_type << " " << key.m_floor << " " << key.m_room << std::endl;  //debug
	return true;
}
