#include "Lock.h"

Lock::Lock()
{
	pthread_mutex_init(&m_lock, NULL);
}

Lock::~Lock()
{
	pthread_mutex_destroy(&m_lock);
}

void Lock::DoLock()
{
	pthread_mutex_lock(&m_lock);
}

void Lock::DoUnlock()
{
	pthread_mutex_unlock(&m_lock); 
}




