#ifndef __SMARTHOME_H__
#define __SMARTHOME_H__

#include <vector>

#include "ThreadPool.h"
#include "IAgent.h"

class Server;
class string;

class SmartHome
{
public:
	~SmartHome();
	bool Init(const std::string& file);
	bool Run();
	bool Stop();
	
private:
	Server* m_server;
	std::vector<IAgent*> m_agentContainer;
	ThreadPool m_pool;
};

#endif // __SMARTHOME_H__



