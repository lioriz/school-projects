#include "WQ.h"

template<class T>
class Pre
{
public:
	Pre(std::queue<T>& q);
	bool operator()(void);	
private:
	std::queue<T>& m_queue;
};

template<class T>
Pre<T>::Pre(std::queue<T>& q): m_queue(q)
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

	try 
	{	
		m_queue.push(elemant);
		m_cond.SignalOne();		
		m_mutex.Unlock();
	}
	catch(...)
	{
		m_mutex.Unlock();
		throw;
	}
}

template<class T>
void WaitableQueue<T>::pop(T& ret)
{
	m_mutex.Lock();
	
	try
	{
		m_cond.Wait(m_mutex, Pre<T>(m_queue));
		ret = m_queue.front();
		m_queue.pop();
		m_mutex.Unlock();
	} 
	catch(...)
	{
		m_mutex.Unlock();
		throw;
	}
}

template<class T>
bool WaitableQueue<T>::IsEmpty()
{
	m_mutex.Lock();
	
	bool ret = m_queue.empty();
	
	m_mutex.Unlock();
	
	return ret;
}

template<class T>
size_t WaitableQueue<T>::Size()
{
	return m_queue.size();
}




