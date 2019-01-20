#include <iostream>

int i;

#define NUM ++i; std::cout<<i<<": ";  

template<class T>
class AutoPtr
{
public:
	AutoPtr(T* ptr = 0);
	~AutoPtr();
	AutoPtr(const AutoPtr<T>& ptr);
	AutoPtr& operator=(AutoPtr<T>& ptr);
	T& operator*();
	const T & operator*() const;
	T* operator->();
	const T* operator->() const;
	void foo();

private:
	T* m_ptr;
};


template<class T>
AutoPtr<T>::AutoPtr(T* ptr)
{
	std::cout<<"inside constructor\n";
	m_ptr = ptr;
}

template<class T>
AutoPtr<T>::~AutoPtr()
{
	std::cout<<"inside destructor\n";
	if(m_ptr)
	{
		delete m_ptr;
	}	
}

template<class T>
AutoPtr<T>::AutoPtr(const AutoPtr<T>& ptr)
{
	std::cout<<"In Copy Ctor\n";
	
	m_ptr = ptr.m_ptr;
	AutoPtr<T>& temp = const_cast<AutoPtr<T>&>(ptr);
	temp.m_ptr = 0;
}

template<class T>
AutoPtr<T>& AutoPtr<T>::operator=(AutoPtr<T>& ptr)
{
	std::cout<<"inside operator=\n";
	if(m_ptr != ptr.m_ptr)
	{
		if(m_ptr)
		{
			delete m_ptr;
		}
		
		m_ptr = ptr.m_ptr;
		
		ptr.m_ptr = 0;
	}
	
	return *this;
}

template<class T>
T& AutoPtr<T>::operator*()
{
	std::cout<<"inside operator*\n";
	return *m_ptr;
}



template<class T>
const T& AutoPtr<T>::operator*() const
{
	std::cout<<"inside const operator*\n";
	return *m_ptr;
}

template<class T>
T* AutoPtr<T>::operator->()
{
	std::cout<<"inside operator->\n";
	return m_ptr;
}

template<class T>
const T* AutoPtr<T>::operator->() const
{
	std::cout<<"inside const operator->\n";
	return m_ptr;
}

template <class T>
void AutoPtr<T>::foo()
{
	*m_ptr = 0;
}

int main()
{
	i = 0;
	NUM; AutoPtr<int> ptr1 = new int(25);
	NUM; const AutoPtr<int> ptr2 = ptr1;
	NUM; AutoPtr<int> ptr3;
	NUM; AutoPtr<int> ptr4 = new int(25);
	NUM; ptr3 = ptr4;
	NUM; *ptr3 = 7;
	NUM; const int a = *ptr3;
	NUM; const int b = *ptr2;
	/*
	*/
	
	return 0;
}











