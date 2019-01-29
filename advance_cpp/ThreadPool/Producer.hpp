#include <algorithm>
#include <iostream> //#######################################


template<class T>
class ProFunc
{
public:
	ProFunc(WaitableQueue<T>& q);
	void operator()(const T& element);
private:
	WaitableQueue<T>& m_queue;
};

template<class T>
ProFunc<T>::ProFunc(WaitableQueue<T>& q)
: m_queue(q)
{
}

template<class T>
void ProFunc<T>::operator()(const T& element)
{
	m_queue.Push(element);
	std::cout << element << std::endl;//#######################################
}

template<class T>
Producer<T>::Producer(const std::vector<T>& v, WaitableQueue<T>& q)
: m_queue(q)
, m_vec(v)
{	
}

template<class T>
void* Producer<T>::Run()
{
	std::cout << "foreach" << std::endl;//#######################################
	for_each(m_vec.begin(), m_vec.end(), ProFunc<T>(m_queue));
	return 0;
}

