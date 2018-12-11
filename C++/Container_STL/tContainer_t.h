#ifndef __TCONTAINER_H__
#define __TCONTAINER_H__

#include <stddef.h>
#include <typeinfo>
#include <algorithm>
#include <vector>
#include <list>

using namespace std;

#include "preb.h"

#ifndef TEMPLATE_TEMPLATE

template <class T, class TC> 
class tContainer_t
{

	typedef TC cont;
	typedef typename cont::iterator iter_t;
	typedef typename cont::const_iterator constIter_t;

#define CONT 

#else

template <class T, template <class s, class alloc = allocator<s> > class TC> 
class tContainer_t
{

	typedef TC<T*, allocator<T> > cont;
	typedef typename cont::iterator iter_t;
	typedef typename cont::const_iterator constIter_t;

#define CONT template <class s, class alloc = allocator<s> > 

#endif /*TEMPLATE_TEMPLATE*/
 
    
    public:

        ~tContainer_t() {}
        tContainer_t() {}
        
        bool Empty() const;
        size_t Size() const;
        void PushBack(T* _element);
        T* Begin() const;
        T* End() const;
		T* Find(const T& _element) const;         
    	T* Remove(const T& _element);
    	void RemoveAll();
    	bool RemoveNDelete(const T& _element);
    	void RemoveNDeleteAll();
    	
    	T* operator[](size_t _n);
    	const T* operator[](size_t _n) const;    
    	
    	void Print() const; 

    private:

        cont container;
        
        tContainer_t(const tContainer_t& _conteiner);
		tContainer_t& operator=(const tContainer_t& _cont);    
    	
};

template <class T, CONT class TC> 
bool tContainer_t<T,TC>::Empty() const
{
	return container.empty();
}


template <class T, CONT class TC>
size_t tContainer_t<T,TC>::Size() const
{
	return container.size();
}

template <class T, CONT class TC>
void tContainer_t<T,TC>::PushBack(T* _element)
{
	container.push_back(_element);
}

template <class T, CONT class TC>
T* tContainer_t<T,TC>::Begin() const
{
	return *(container.begin()); 
}

template <class T, CONT class TC>
T* tContainer_t<T,TC>::End() const
{
	return *(--container.end()); 
}


template <class T, CONT class TC>
T* tContainer_t<T,TC>::Find(const T& _element) const
{
	constIter_t it = find_if(container.begin(), container.end(), Pred<T>(_element));
	
	if(it == container.end())
	{
		return NULL;
	}
	
	return *it;
}
         
template <class T, CONT class TC>
T* tContainer_t<T,TC>::Remove(const T& _element)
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

template <class T, CONT class TC>
void tContainer_t<T,TC>::RemoveAll()
{
	container.erase(container.begin(), container.end());
}


template <class T, CONT class TC>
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
			
			delete ret;
			
			return true;
		}
	}
	
	return false;
}



template <class T, CONT class TC>
void tContainer_t<T,TC>::RemoveNDeleteAll()
{
	container.clear();
}


template <class T, CONT class TC>
T* tContainer_t<T,TC>::operator[](size_t _n)
{
	iter_t it;
	T* elementPtr;
	
	if(container.empty())
	{
		return NULL;
	}
	
	if ( typeid( container ) == typeid( vector <T*> 			   ) || 
		 typeid( container ) == typeid( vector <T*, allocator<T> > ) )
	{
		elementPtr = (*((vector<T*>*)&container))[_n];
		
		return elementPtr;
	}

	if(typeid(container) == typeid( list<T*> 				) ||
	   typeid(container) == typeid( list<T*, allocator<T> > ) )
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


template <class T, CONT class TC>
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
		elementPtr = (*((vector<T*>*)&container))[_n];
		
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

template <class T, CONT class TC>
void tContainer_t<T,TC>::Print() const
{
	constIter_t it;
	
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
