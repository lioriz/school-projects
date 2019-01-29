#ifndef __COND_H__
#define __COND_H__

#include <iostream> //#######################################
#include <pthread.h>

#include "Uncopible.h"
#include "Mutex.h"

class ExeptionCond: public std::exception
{
public:
	ExeptionCond(int res = 0): m_res(res){
	}
	
	int GetRes() const {return m_res;}

private:
	int m_res;
	
};

class Cond: public Uncopible
{
public:
	~Cond();
	Cond();
	template<class T>
	void Wait(Mutex& m, T pre);
	void SignalOne();
	void SignalAll();
	
private:
	pthread_cond_t m_cid;
};

template<class T>
void Cond::Wait(Mutex& m, T pre)
{
	while(pre())
	{
		std::cout << "COND" << std::endl;//#######################################
		int res = pthread_cond_wait(&m_cid, m.GetHandle());
		if(res)
		{
			throw ExeptionCond(res);
		} 
	}
}


#endif //__COND_H__
