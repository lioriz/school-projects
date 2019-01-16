#ifndef __EVENTMESSAGE_H__
#define __EVENTMESSAGE_H__

#include <string>

#include "Event.h"

class EventMessage
{
public:
	bool Init(const std::string& path, int id);
	bool Send(const Event& event);
	bool Receive(Event& event);
	
private:
	int m_msid;
};

#endif // __EVENTMESSAGE_H__
