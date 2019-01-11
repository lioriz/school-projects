#ifndef __EVENTHANDLER_H__
#define __EVENTHANDLER_H__

#include <map>
#include <vector>

#include "Event.h"

class IAgent;

class EventHandler
{
public:
	bool PublishEvent( const Event& event );
	bool Add( IAgent* agent, const EventKey& key );
//	bool Remove( IAgent* agent );
	
private:
	std::map<EventKey, std::vector<IAgent*> >	m_eventMap;
//	EventLogger						m_lokker;
};

#endif // __EVENTHANDLER_H__
