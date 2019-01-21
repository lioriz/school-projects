#include <iostream>
#include <unistd.h>

#define LINUX

#ifdef LINUX
#include "Lock.h"
Lock lock;
#else
std::cout<<"not good"<<std::endl;
#endif //LINUX

template<class T>
class SingleTon
{
public:
	static SingleTon* Instance();
	void foo(int num);
	T m_single;
	
private:
	static SingleTon* P;
	SingleTon();
};

template<class T>
SingleTon<T>* SingleTon<T>::P = 0;

template<class T>
SingleTon<T>::SingleTon()
{
}

template<class T>
SingleTon<T>* SingleTon<T>::Instance()
{
	lock.DoLock();
	
	if(!P)
	{
		P = new SingleTon<T>;
		std::cout<<"init"<<std::endl;
	}
	
	lock.DoUnlock();
}

template<class T>
void SingleTon<T>::foo(int num)
{
	std::cout<<num<<std::endl;
}

void* Func(void* a)
{
	SingleTon<int>* P = SingleTon<int>::Instance();
	
	for(int i = 0 ; i < 5 ; ++i)
	{
		P->foo(i);
		sleep(1);
	}
	return NULL;
}

int main()
{
	pthread_t thread[7];
	
	for(int i = 0 ; i < 7 ; i++)
	{
		pthread_create(&thread[i], NULL, Func, NULL);
	}


	for(int i = 0 ; i < 5 ; i++)
	{
		pthread_join(thread[i], NULL);
	}

	
	return 0;
}


