#include <iostream> //#######################################


template<class T>
Consumer<T>::Consumer(std::vector<T>& v, WaitableQueue<T>& q, size_t nElements)
: m_queue(q)
, m_vec(v)
, m_nElements(nElements)
{
}

template<class T>
void* Consumer<T>::Run()
{
	for(size_t i = 0 ; i < m_nElements ; ++i)
	{
		std::cout << i << "i" << std::endl;//#######################################
		T ret = m_queue.pop();
		m_vec.push_back(ret);	
	}
	
	return 0;
}

