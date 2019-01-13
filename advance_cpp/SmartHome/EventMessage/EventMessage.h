#ifndef __EVENTMESSAGE_H__
#define __EVENTMESSAGE_H__

#include "TheTime.h"

class EventMessage
{
public:
	EventMessage();
	bool Send(const Event& event);
	bool Receive(Event& event);
	
private:
	int m_msid;
	TheTime m_time;
};

#endif // __EVENTMESSAGE_H__
