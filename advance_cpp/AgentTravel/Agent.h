#ifndef __AGENT_H__
#define __AGENT_H__

#include "Role.h"
#include "Travalar.h"

class Agent: IRole
{
public:
	void AddTraveler(Travalar* trav);
	void Gole();
	
private:
	vector<Travalar*> m_trav;
};




#endif // __AGENT_H__

