#ifndef __ABCAGENT_H__
#define __ABCAGENT_H__

#include <string>
#include "AgentConfig.h"
#include "IAgent.h"

class ABCAgent: public IAgent
{
protected:
	std::string 	m_iD;
	std::string 	m_type;
	std::string		m_room;
	std::string		m_floor;
	std::string		m_log;
	IServer*		m_server;	
};


#endif // __ABCAGENT_H__
