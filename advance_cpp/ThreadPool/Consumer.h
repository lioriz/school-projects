#ifndef __CONSUMER_H__
#define __CONSUMER_H__

#include <vector>
#include "WQ.h"
#include "Runable.h"

template<class T>
class Consumer: public Runable
{
public:
	Consumer(std::vector<T>& v, WaitableQueue<T>& q, size_t nElements);
	void* Run();

private:
	WaitableQueue<T>& m_queue;
	std::vector<T>& m_vec;
	size_t m_nElements;	
};

#include "Consumer.hpp"

#endif //__CONSUMER_H__
