#ifndef __THREADPOOL_H_
#define __THREADPOOL_H_

#include <pthread.h>
#include <vector>

//	int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(*start_routine) (void *), void *arg);
//	int pthread_join(pthread_t thread, void **retval);
//	int pthread_cancel(pthread_t thread);

class ThreadPool
{
public:
	bool Run(void *(*start_routine)(void *), void *arg);
	void Cancel();
	void Join();

private:
	std::vector<pthread_t> m_thread;
};

#endif //__THREADPOOL_H_
