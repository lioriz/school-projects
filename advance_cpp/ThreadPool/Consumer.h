#ifndef __CONSUMER_H__
#define __CONSUMER_H__

#include <vector>
#include "WQ.h"
#include "Runable.h"

template<class T>
class Consumer: Runable
{
public:
	Consumer(std::vector<T>&, WaitableQueue<T>& q, int nElements);
	void* Run();

private:
	WaitableQueue<T>& m_queue;
	std::vector<T>& m_vec;	
};

#include "Consumer.hpp"

#endif //__CONSUMER_H__
