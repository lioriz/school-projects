#include "Event.h"
#include <iostream>


void Event::Print()
{
	m_key.Print();
	std::cout << m_time << " " << m_data << std::endl;
}

bool Event::operator==(const Event& event) const
{
	{
	if(m_data  != event.m_data  ||
	   m_time  != event.m_time ||
	   m_key   != event.m_key    )
	{
		return false;
	}	
	
	return true;
}
}
