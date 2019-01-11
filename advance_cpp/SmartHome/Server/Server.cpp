#include "Server.h"

#include <iostream> //debug

bool Server::Publish( Event event )
{
	return true; 
}

bool Server::Subscribe( IAgent* agent, const EventKey& key )
{
	std::cout << key.GetType() << " " << key.GetFloor() << " " << key.GetRoom() << std::endl;  //debug
	return true;
}
