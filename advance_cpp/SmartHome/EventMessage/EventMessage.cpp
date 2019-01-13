#include "EventMessage.h"

EventMessage::EventMessage();
bool EventMessage::Send(const Event& event);
bool EventMessage::Receive(Event& event);
	
//	int m_msid;
//	TheTime m_time;

