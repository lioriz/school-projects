#ifndef __LOCK_H__
#define __LOCK_H__

#include <pthread.h>

class Lock
{
public:
	Lock();
	~Lock();
	void DoLock();
	void DoUnlock();
	
private:
	pthread_mutex_t m_lock;
};

#endif //__LOCK_H__
