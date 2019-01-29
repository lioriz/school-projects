#ifndef __THREAD_H__
#define __THREAD_H__

#include <pthread.h>
#include <exception>

#include "Runable.h"
#include "Uncopible.h"

class ExeptionTread: public std::exception
{
public:
	ExeptionTread(int res = 0): m_res(res){
	}
	
	int GetRes() const {return m_res;}

private:
	int m_res;
	
};



class Thread: private Uncopible
{
public:
	~Thread();
	Thread(Runable& r);
	void Join();
	void Detach();
	void Kill();
	void Cancel();
	
private:
	pthread_t m_pid;
	Runable& m_run;
	bool WasJoin;
	
	
private:
	static void* Work(void* p); 
};	


#endif //__THREAD_H__
