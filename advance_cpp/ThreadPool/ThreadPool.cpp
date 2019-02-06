#include "ThreadPool.h"

class ThreadRun: public Runable
{
public:
	ThreadRun(WaitableQueue<shared_ptr<Runable> >& q);
	void* Run();
	
private:
	WaitableQueue<shared_ptr<Runable> >& m_queue;
	bool m_run;
};

ThreadRun::ThreadRun(WaitableQueue<shared_ptr<Runable> >& q)
: m_queue(q)
, m_run(true)
{
}

void* ThreadRun::Run()
{
	shared_ptr<Runable> run; 
	
	while(m_run)
	{
		m_queue.pop(run);
		if(!run)
		{
			break;
		}
		run->Run();
	}
	
	return 0;
}

ThreadPool::ThreadPool(size_t nThreads)
{
	for(size_t i = 0 ; i < nThreads ; ++i)
	{
		shared_ptr<Runable> run(new ThreadRun(m_queue));
		shared_ptr<Thread> ptr(new Thread(run));
		m_vRun.push_back(ptr);
	}
}

void ThreadPool::Submit(shared_ptr<Runable> r)
{
	m_queue.Push(r);
}
/*
	ThreadPool();
	void AddThreads(size_t nThreads);
	void RemoveThreads(size_t nThreads);

private:
	std::vector<shared_ptr<Thread> > 	m_vRun;
	WaitableQueue<shared_ptr<Runable> > m_queue;

};
*/

