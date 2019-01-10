#ifndef __EVENT_H__
#define __EVENT_H__

#include "EventKey.h"
#include <string>

class Event
{
public:
    std::string     m_time;
    std::string     m_data;
	EventKey    	m_key;
};

#endif // __EVENT_H__
