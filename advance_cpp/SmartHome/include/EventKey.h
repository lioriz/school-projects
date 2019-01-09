#ifndef __EVENTKEY_H__
#define __EVENTKEY_H__

#include <string>

class EventKey
{
public:
	EventKey();
	EventKey(const EventKey& event);
	EventKey operator=(const EventKey& event);
	bool operator<(const EventKey& event);
	
public:
    std::string  m_type;
    std::string  m_floor;
    std::string  m_room;
};

#endif // __EVENTKEY_H__
