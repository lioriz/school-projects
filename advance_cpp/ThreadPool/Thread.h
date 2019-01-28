#ifndef __THREAD_H__
#define __THREAD_H__

#include <pthread.h>

#include "Runable.h"

class Thread
{
public:
	Thread(Runable& r);
	
private:
	pthread_t m_pid;
	Runable& m_run;
	
private:
	static void* Work(void* p); 
};	


#endif //__THREAD_H__
