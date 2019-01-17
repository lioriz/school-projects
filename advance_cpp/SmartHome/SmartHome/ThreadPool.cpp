#include <algorithm>

#include "ThreadPool.h"

void JoinFunc(pthread_t thread)
{
	pthread_join(thread, NULL);
}

void CancelFunc(pthread_t thread)
{
	pthread_cancel(thread);
}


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
	
	for_each(m_thread.begin(), m_thread.end(), CancelFunc);
}

void ThreadPool::Join()
{
	std::vector<pthread_t>::iterator it;
	
	for_each(m_thread.begin(), m_thread.end(), JoinFunc);
}
