#include <algorithm>

#include "EventHandler.h"
#include "IAgent.h"

class Push
{
public:
	Push( const Event& event );
	void operator()( IAgent* agent );
	
private:
	Event m_event;
}; 

Push::Push( const Event& event ) 
{
	m_event = event;
}

void Push::operator()( IAgent* agent )
{
	agent->HandleEvent( m_event );
}


//################################################################

bool EventHandler::PublishEvent( const Event& event )
{
	std::map<EventKey, std::vector<IAgent*> >::iterator it;
	
	it = m_eventMap.find( event.GetKey() );
  	
  	if( it == m_eventMap.end() )
  	{
		return false;
  	}
	
	for_each( it->second.begin(), it->second.end(), Push( event ));
	
	return true;
}

bool EventHandler::Add( IAgent* agent, const EventKey& key )
{
	m_eventMap[key].push_back(agent);
	
	return true;
}

//bool Remove( IAgent* agent )
		
