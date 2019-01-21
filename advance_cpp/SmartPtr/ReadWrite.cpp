#include <iostream>

int i;

#define NUM ++i; std::cout<<"\n"<<i<<": ";  

template<class T>
class RefCount
{
public:
	~RefCount();
	RefCount(T* ptr = 0);
	unsigned long Increase();
	unsigned long Decrease();
	T& operator*();
	const T & operator*() const;
	T* operator->();
	const T* operator->() const;
	RefCount(const RefCount<T>& ptr);
	
private:
	T* m_ptr;
	unsigned long m_count;

private:
	RefCount operator=(const RefCount<T>& ptr);
};

template<class T>
RefCount<T>::RefCount(const RefCount<T>& ptr)
{
	std::cout<<"inside RC copy CTOR\n";
	T* tmp = new T(ptr.m_ptr);
	m_ptr = tmp;
	m_count = 1;	
}

template<class T>
RefCount<T>::~RefCount()
{
	if(m_ptr)
	{
		std::cout<<*m_ptr<<" inside RC DTOR\n";
		delete m_ptr;
	}
	else
	{
		std::cout<<"inside RC DTOR, no element\n";
	}
}

template<class T>
RefCount<T>::RefCount(T* ptr)
{
	std::cout<<"inside RC CTOR\n";
	m_ptr = ptr;
	m_count = 1;
}

template<class T>
unsigned long RefCount<T>::Increase()
{
	if(m_ptr)
	{
		std::cout<<*m_ptr<<" inside RC Increase\n";
	}
	else
	{
		std::cout<<"inside RC Increase, no element\n";
	}
	return ++m_count;
}


template<class T>
unsigned long RefCount<T>::Decrease()
{
	if(m_ptr)
	{
		std::cout<<*m_ptr<<" inside RC Decrease\n";
	}
	else
	{
		std::cout<<"inside RC Decrease, no element\n";
	}
	return --m_count;
}

template<class T>
T& RefCount<T>::operator*()
{
	std::cout<<"inside RC operator*\n";
	
	
	return *m_ptr;
}

template<class T>
const T& RefCount<T>::operator*() const
{
	std::cout<<"inside RC const operator*\n";
	return *m_ptr;
}

template<class T>
T* RefCount<T>::operator->()
{
	std::cout<<"inside RC operator->\n";
	return m_ptr;
}

template<class T>
const T* RefCount<T>::operator->() const
{
	std::cout<<"inside RC const operator->\n";
	return m_ptr;
}


template<class T>
class SharedPtr
{
public:
	SharedPtr(T* ptr = 0);
	~SharedPtr();
	SharedPtr(const SharedPtr<T>& ptr);
	SharedPtr& operator=(SharedPtr<T>& ptr);
	T& operator*();
	const T & operator*() const;
	T* operator->();
	const T* operator->() const;

private:
	RefCount<T>* m_refCount;
};


template<class T>
SharedPtr<T>::SharedPtr(T* ptr)
{
	std::cout<<"inside CTOR\n";
	m_refCount = new RefCount<T>(ptr);
}

template<class T>
SharedPtr<T>::~SharedPtr()
{
	std::cout<<"inside DTOR\n";
	if(m_refCount->Decrease() == 0)
	{
		delete m_refCount;
	}	
}

template<class T>
SharedPtr<T>::SharedPtr(const SharedPtr<T>& ptr)
{
	std::cout<<"In Copy CTOR\n";
	m_refCount = ptr.m_refCount;
	
	m_refCount->Increase();
}

template<class T>
SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<T>& ptr)
{
	std::cout<<"inside operator=\n";
	
	if(m_refCount)
	{
		if(m_refCount->Decrease() == 0)
		{
			delete m_refCount;
		}
	}
	
	m_refCount = ptr.m_refCount;
	
	m_refCount->Increase();
	
	return *this;
}

template<class T>
T& SharedPtr<T>::operator*()
{
	std::cout<<"inside operator*\n";
	if(m_refCount->Decrease())
	{
		m_refCount = new RefCount<T>(m_refCount->operator->()); 	
	}
	else
	{
		m_refCount->Increase();
	}
	return m_refCount->operator*();
}



template<class T>
const T& SharedPtr<T>::operator*() const
{
	std::cout<<"inside const operator*\n";
	return m_refCount->operator*();
}

template<class T>
T* SharedPtr<T>::operator->()
{
	std::cout<<"inside operator->\n";
	return m_refCount.operator->();
}

template<class T>
const T* SharedPtr<T>::operator->() const
{
	std::cout<<"inside const operator->\n";
	return m_refCount.operator->();
}

void swap(SharedPtr<int>& a, SharedPtr<int>& b)
{
	int tmp = *a;
	*a = *b;
	*b = tmp;
}

int main()
{
	i = 0;
	NUM; SharedPtr<int> ptr1 = new int(1);
	NUM; const SharedPtr<int> ptr2 = ptr1;
	NUM; SharedPtr<int> ptr3;
	NUM; SharedPtr<int> ptr4 = new int(2);
	NUM; ptr3 = ptr4;
	NUM; *ptr3 = 7;
	NUM; const int a = *ptr3;
	NUM; const int b = *ptr2;
	NUM; SharedPtr<int> c = new int(100);
	NUM; SharedPtr<int> d = new int(200);
	NUM; swap(c, d);
	NUM;std::cout<<*c<<" "<<*d<<std::endl;
	NUM;
	
	return 0;
	/*
	*/
}











