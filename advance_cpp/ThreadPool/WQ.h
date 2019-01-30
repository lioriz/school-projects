#ifndef __WQ_H__
#define __WQ_H__

#include <queue> 

#include "Uncopible.h"
#include "Mutex.h"
#include "Cond.h" 

template<class T>
class WaitableQueue: Uncopible
{
public:
	void Push(const T& elemant);
	void pop(T& ret);
	size_t Size();
	bool IsEmpty();
	
private:
	Mutex m_mutex;
	Cond m_cond;
	std::queue<T> m_queue;	
};

#include "WQ.hpp"

#endif //__WQ_H__
