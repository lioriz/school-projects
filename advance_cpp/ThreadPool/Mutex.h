#ifndef __MUTEX_H__
#define __MUTEX_H__

#include <pthread.h>

class Mutex
{
public:
	Mutex();
	~Mutex();
	Lock();
	Unlock();

private:
	pthread_mutex_t m_mid;	
};

#endif //__MUTEX_H__
