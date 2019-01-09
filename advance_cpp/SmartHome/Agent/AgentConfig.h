#ifndef __AGENTCONFIG_H__
#define __AGENTCONFIG_H__

#include <string>
#include <iostream> //debug


struct AgentConfig
{
public:
	std::string   m_id;
	std::string   m_room;
	std::string   m_floor;
	std::string   m_type;
	std::string   m_log;
	std::string   m_configData;

public:
	bool Init(const std::string& str, int count);
	void Print();
}; 

#endif //__AGENTCONFIG_H__
