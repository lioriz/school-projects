#include <errno.h>

#include "Mutex.h"

Mutex::~Mutex()
{
	int res = pthread_mutex_destroy(&m_mid);
	
	if(res == EBUSY)
	{
		Unlock();
	}
}
Mutex::Mutex()
{
	int res = pthread_mutex_init(&m_mid, 0);
	if(res)
	{
		throw ExeptionMutex(res);
	}
}


void Mutex::Lock()
{
	int res = pthread_mutex_lock(&m_mid);
	if(res)
	{
		throw ExeptionMutex(res);
	}
}
void Mutex::Unlock()
{
	int res = pthread_mutex_unlock(&m_mid); 
	if(res)
	{
		throw ExeptionMutex(res);
	}
}

