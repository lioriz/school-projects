#include "Thread.h"
#include "Exception.h"

Thread::Thread(Runable& r): m_run(r)
{
	int res;
	
	res = pthread_create(&m_pid, NULL, Work, this);
	if(res != 0)
	{
		throw Exception_t<int>(res, __FILE__, __LINE__, "CTOR, pthread_ctrate");
	} 
}

void* Thread::Work(void* p)
{
	Thread* pthis = (Thread*)p;
	
	return pthis->m_run.Run();
}


