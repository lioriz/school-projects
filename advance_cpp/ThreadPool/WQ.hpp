#include "WQ.h"

template<class T>
class Pre
{
public:
	Pre(std::queue<T> q);
	bool operator()(void);	
private:
	std::queue<T>& m_queue;
};

template<class T>
Pre<T>::Pre(std::queue<T> q): m_queue(q)
{
}

template<class T>
bool Pre<T>::operator()(void)
{
	return m_queue.empty();
}


template<class T>
void WaitableQueue<T>::Push(const T& elemant)
{
	
	m_mutex.Lock();

	try {	
		m_queue.push(elemant);		
		m_mutex.Unlock();
	catch(...){
		m_mutex.Unlock();
		throw;
	}
}

template<class T>
T WaitableQueue<T>::pop()
{
	try{
		m_mutex.Lock();
	} catch(...){
		
	}
	
	m_cond.Wait(m_mutex, Pre<T>(m_queue));
	
	T ret = m_queue.front();
	m_queue.pop();
	
	try{
		m_mutex.Unlock();
	} catch(...){
		
	}
}
