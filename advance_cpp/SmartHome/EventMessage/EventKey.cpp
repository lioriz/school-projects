#include "EventKey.h"
#include <iostream>

EventKey::EventKey(const std::string& type, const std::string& floor, const std::string& room)
{
	m_type = type;
	m_floor = floor;
	m_room = room;
}

bool EventKey::operator<(const EventKey& event)  const
{
	if(m_type != event.m_type)
	{
		return m_type < event.m_type;
	}	
	
	if(m_floor != event.m_floor)
	{
		return m_floor < event.m_floor;
	}	
	
	if(m_room != event.m_room)
	{
		return m_room < event.m_room;
	}	
	
	return false;
}

bool EventKey::operator==(const EventKey& event) const
{
	if(m_type  != event.m_type  ||
	   m_floor != event.m_floor ||
	   m_room  != event.m_room    )
	{
		return false;
	}	
	
	return true;
}

bool EventKey::operator!=(const EventKey& event) const
{
	if(m_type  != event.m_type  ||
	   m_floor != event.m_floor ||
	   m_room  != event.m_room    )
	{
		return true;
	}	
	
	return false;
}

void EventKey::Print()
{
	std::cout << m_type << " " << m_floor << " " << m_room << std::endl;
}
