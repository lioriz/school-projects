#ifndef __EVENTKEY_H__
#define __EVENTKEY_H__

#include <string>

class EventKey
{
public:
	bool operator<(const EventKey& event) const;
	bool operator==(const EventKey& event);
	
public:
    std::string  m_type;
    std::string  m_floor;
    std::string  m_room;
};

#endif // __EVENTKEY_H__
