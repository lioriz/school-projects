#include <iostream>

#include "AgentConfig.h"

#define IS_STR_VALID(STR) if(STR == ""){return false;}

bool AgentConfig::Init(const std::string& str, int count)
{
	switch(count)
	{
		case 0:
			IS_STR_VALID(str);
			m_id = str;
			break;
			
		case 1:
			IS_STR_VALID(str);
			m_room = str;
			break;
			
		case 2:
			IS_STR_VALID(str);
			m_floor = str;
			break;
			
		case 3:
			IS_STR_VALID(str);
			m_type = str;
			break;
			
		case 4:
			m_log = str;
			break;
			
		case 5:
			m_configData = str;
			break;
		
		default:
			return false;
	}
	
	return true;
}
	
void AgentConfig::Print()
{
	std::cout << m_id << std::endl;
	std::cout << m_room << std::endl;
	std::cout << m_floor << std::endl;
	std::cout << m_type << std::endl;
	std::cout << m_log << std::endl;
	std::cout << m_configData << std::endl;
}





