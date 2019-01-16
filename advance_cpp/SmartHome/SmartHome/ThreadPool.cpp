#include "ThreadPool.h"

//	int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(*start_routine) (void *), void *arg);
//	int pthread_join(pthread_t thread, void **retval);
//	int pthread_cancel(pthread_t thread);

bool ThreadPool::Run(void *(*start_routine)(void *), void *arg)
{
	pthread_t thread;
	
	if(pthread_create(&thread, NULL, start_routine, arg))
	{
		return false; 
	}
	
	m_thread.push_back(thread);
	
	return true;
}

void ThreadPool::Cancel()
{
	std::vector<pthread_t>::iterator it;
	
	for(it = m_thread.begin() ; it != m_thread.end() ; ++it)
	{
		pthread_cancel(*it);
	}
}

void ThreadPool::Join()
{
	std::vector<pthread_t>::iterator it;
	
	for(it = m_thread.begin() ; it != m_thread.end() ; ++it)
	{
		pthread_join(*it, NULL);
	}
}

//	std::vector<pthread_t> m_thread
