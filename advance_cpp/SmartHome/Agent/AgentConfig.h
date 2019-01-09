#ifndef __AGENTCONFIG_H__
#define __AGENTCONFIG_H__

#include <string>
#include <iostream> //debug


struct AgentConfig
{
	std::string   m_id;
	std::string   m_room;
	std::string   m_floor;
	std::string   m_type;
	std::string   m_log;
	std::string   m_configData;
	
	void Init(const std::string& str, int count){
		switch(count)
		{
			case 0:
				m_id = str;
				
			case 1:
				m_room = str;
				
			case 2:
				m_floor = str;
				
			case 3:
				m_type = str;
				
			case 4:
				m_log = str;
				
			case 5:
				m_configData = str;
		}
	}
	
	void Print()
	{
		std::cout << m_id << std::endl;
		std::cout << m_room << std::endl;
		std::cout << m_floor << std::endl;
		std::cout << m_type << std::endl;
		std::cout << m_log << std::endl;
		std::cout << m_configData << std::endl;
	}
}; 

#endif //__AGENTCONFIG_H__
