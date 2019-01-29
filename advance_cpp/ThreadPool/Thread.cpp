#include <signal.h>
#include "Thread.h"
#include "Exception.h"


Thread::~Thread()
{
	if(!WasJoin)
	{
		Join();
	}
}

Thread::Thread(Runable& r): m_run(r)
{
	int res;
	
	res = pthread_create(&m_pid, NULL, Work, this);
	if(res)
	{
		throw ExeptionTread(res);
	} 
	
	WasJoin = false;
}

void* Thread::Work(void* p)
{
	Thread* pthis = (Thread*)p;
	
	return pthis->m_run.Run();
}

void Thread::Join()
{
	if(WasJoin)
	{
		throw ExeptionTread();
	}

	int res = pthread_join(m_pid, 0);
	if(res)
	{
		throw ExeptionTread(res);
	}
	
	WasJoin = true;
}

void Thread::Detach()
{
   int res = pthread_detach(m_pid);
   if(res)
	{
		throw ExeptionTread(res);
	}
}

void Thread::Kill()
{
	pthread_kill(m_pid, SIGKILL);
}

void Thread::Cancel()
{
   pthread_cancel(m_pid);
}


	
	
