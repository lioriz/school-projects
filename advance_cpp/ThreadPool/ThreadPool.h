#ifndef __THREAADPOOOL_H__
#define __THREAADPOOOL_H__

#include <tr1/memory>

#include "Uncopible.h"
#include "Runable.h"
#include "Thread.h"
#include "WQ.h"

using std::tr1::shared_ptr;

class ThreadPool: public Uncopible
{
public:
	ThreadPool();
	ThreadPool(size_t nThreads);
	void Submit(shared_ptr<Runable> r);
	void AddThreads(size_t nThreads);
	void RemoveThreads(size_t nThreads);

private:
	std::vector<shared_ptr<Thread> > 	m_vRun;
	WaitableQueue<shared_ptr<Runable> > m_queue;

};

#endif //__THREAADPOOOL_H__
