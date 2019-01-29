#include "Cond.h"

Cond::~Cond()
{
	pthread_cond_destroy(&m_cid);
}

Cond::Cond()
{
	int res = pthread_cond_init(&m_cid, 0);
	if(res)
	{
		throw ExeptionCond(res);
	}
}

void Cond::SignalOne()
{
	int res = pthread_cond_broadcast(&m_cid);
	if(res)
	{
		throw ExeptionCond(res);
	}
}
void Cond::SignalAll()
{
	int res = pthread_cond_signal(&m_cid);
	if(res)
	{
		throw ExeptionCond(res);
	} 
}
	
