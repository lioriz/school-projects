#ifndef __PRODUCER_H__
#define __PRODUCER_H__

#include <vector>
#include "WQ.h"
#include "Runable.h"

template<class T>
class Producer: public Runable
{
public:
	Producer(const std::vector<T>& v, WaitableQueue<T>& q);
	void* Run();

private:
	WaitableQueue<T>& m_queue;
	std::vector<T> m_vec;	
};

#include "Producer.hpp"

#endif //__PRODUCER_H__


