#ifndef __MUTEX_H__
#define __MUTEX_H__

#include "Uncopible.h"

#include <pthread.h>
#include <exception>

class ExeptionMutex: public std::exception
{
public:
	ExeptionMutex(int res = 0): m_res(res){
	}
	
	int GetRes() const {return m_res;}

private:
	int m_res;
	
};


class Mutex: private Uncopible
{
friend class Cond;

public:
	~Mutex();
	Mutex();
	void Lock();
	void Unlock();

private:
	pthread_mutex_t* GetHandle(){
		return &m_mid;
	}

private:
	pthread_mutex_t m_mid;	
};

#endif //__MUTEX_H__
