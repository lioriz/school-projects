#ifndef __TCONTAINER_H__
#define __TCONTAINER_H__

#include <stddef.h>
#include <typeinfo>
#include <vector>
#include <list>

using namespace std;

// #include "preb.h"

template <class T, class TC> 
class tContainer_t
{

	typedef typename TC::iterator iter_t;
	typedef bool (*UnaryPredicate)(T& _preb);
    
    public:

        ~tContainer_t() {}
        tContainer_t() {}
        
        bool Empty() const;
        size_t Size() const;
        void PushBack(const T& _element);
        const T& Begin() const;
        const T& End() const;
		const T* Find(UnaryPredicate pred) const;         
    	const T* Remove(const T& _element);
    	void RemoveAll();
    	bool RemoveNDelete(const T& _element);
    	void RemoveNDeleteAll();
    	
    	T* operator[](size_t _n);
    	const T* operator[](size_t _n) const;    
    	
    	void Print(); 

    private:

        TC container;
        
        tContainer_t(tContainer_t& _conteiner);

};

template <class T, class TC> 
bool tContainer_t<T,TC>::Empty() const
{
	return container.empty();
}


template <class T, class TC>
size_t tContainer_t<T,TC>::Size() const
{
	return container.size();
}

template <class T, class TC>
void tContainer_t<T,TC>::PushBack(const T& _element)
{
	container.push_back((T*)&_element);
}

template <class T, class TC>
const T& tContainer_t<T,TC>::Begin() const
{
	return **(container.begin()); 
}

template <class T, class TC>
const T& tContainer_t<T,TC>::End() const
{
	return **(--container.end()); 
}


template <class T, class TC>
const T* tContainer_t<T,TC>::Find(UnaryPredicate pred) const
{
	iter_t it;
	
	it = find_if(container.begin(), container.end(), pred);
	
	if(it == container.end())
	{
		return NULL;
	}
	
	return *it;
}
         
template <class T, class TC>
const T* tContainer_t<T,TC>::Remove(const T& _element)
{
	iter_t it;
	T* ret;
	
	for(it = container.begin() ; it != container.end() ; ++it)
	{
		if(**it == _element)
		{
			ret = *it;
			container.erase(it);
			
			return ret;
		}
	}
	
	return NULL;
}

template <class T, class TC>
void tContainer_t<T,TC>::RemoveAll()
{
	iter_t it;
	
	for(it = container.begin() ; it != container.end() ;)
	{
		container.erase(it);
	}
}


template <class T, class TC>
bool tContainer_t<T,TC>::RemoveNDelete(const T& _element)
{
	iter_t it;
	T* ret;
	
	for(it = container.begin() ; it != container.end() ; ++it)
	{
		if(**it == _element)
		{
			ret = *it;
			container.erase(it);
			
			delete[] ret;
			
			return true;
		}
	}
	
	return false;
}



template <class T, class TC>
void tContainer_t<T,TC>::RemoveNDeleteAll()
{
	iter_t it;
	
	for(it = container.begin() ; it != container.end() ;)
	{
			delete[] *it;
			container.erase(it);
	}
}


template <class T, class TC>
T* tContainer_t<T,TC>::operator[](size_t _n)
{
	iter_t it;
	T* elementPtr;
	
	if(container.empty())
	{
		return NULL;
	}
	
	if(typeid(container) == typeid(vector<T*>))
	{
		elementPtr = container[_n];
		
		return elementPtr;
	}

	if(typeid(container) == typeid(list<T*>))
	{
		size_t i = 0;
		for(it = container.begin() ; it != container.end() ; ++it)
		{
			if(_n == i++)
			{
				return *it;
			}
		}
	}
	
	return NULL;
}


template <class T, class TC>
const T* tContainer_t<T,TC>::operator[](size_t _n) const
{
	iter_t it;
	T* elementPtr;
	
	if(container.empty())
	{
		return NULL;
	}
	
	if(typeid(container) == typeid(vector<T*>))
	{
		elementPtr = container[_n];
		
		return elementPtr;
	}

	if(typeid(container) == typeid(list<T*>))
	{
		size_t i = 0;
		for(it = container.begin() ; it != container.end() ; ++it)
		{
			if(_n == i++)
			{
				return *it;
			}
		}
	}
	
	return NULL;
}

template <class T, class TC>
void tContainer_t<T,TC>::Print()
{
	iter_t it;
	
	if(container.empty())
	{
		return;
	}
	
	for(it  = container.begin() ; it != container.end() ; ++it)
	{
		cout << **it << " ";
	}
	
	cout << endl;
}





#endif /*__TCONTAINER_H__*/
