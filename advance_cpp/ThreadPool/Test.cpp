#include <stdio.h>

#include <iostream>

#include "WQ.h"
#include "Producer.h"
#include "Consumer.h"
#include "mu_test.h"
#include "Thread.h"

void VectorFill(std::vector<int>& v, int num)
{
	for(int i = 0 ; i < num ; ++i)
	{
		int j = 1;
		v.push_back(j);
		j += 2;
	}
}

void VectorFill2(std::vector<int>& v, int num)
{
	for(int i = 0 ; i < num ; ++i)
	{
		int j = 0;
		v.push_back(j);
		j += 2;
	}
}


bool VectorComp(std::vector<int>& v1, std::vector<int>& v2)
{
	std::vector<int>::iterator it1, it2;
	for(it1 = v1.begin(), it2 = v2.begin() ; it1 != v1.end() && it2 != v2.end() ; ++it1, ++it2)
	{
		if(*it1 != *it2)
		{
			return false;
		}
	}
	
	return true;
}

bool MultiVectorComp(std::vector<int>& v1, std::vector<int>& v2, std::vector<int>& v3, std::vector<int>& v4, int len)
{
	std::vector<int>::iterator it1 = v1.begin();
	std::vector<int>::iterator it2 = v2.begin();
	std::vector<int>::iterator it3 = v3.begin();
	std::vector<int>::iterator it4 = v4.begin();
	
	for(int i = 0 ; i < len * 2 ; ++i)
	{
		if(it1 != v1.end() && 
		   it3 != v3.end() && 
		   *it1 == *it3)
		{
			++it1;
			++it3;
		}
		else if(it1 != v1.end() && 
			    it4 != v4.end() && 
			    *it1 == *it4)
		{
			++it1;
			++it4;
		}
		else if(it2 != v2.end() && 
		  	    it3 != v3.end() && 
		  	    *it2 == *it3)
		{
			++it2;
			++it3;
		}
		else if(it2 != v2.end() && 
			    it4 != v4.end() && 
			    *it2 == *it4)
		{
			++it2;
			++it4;
		}
		else
		{
			std::cout << "i " << i << " it1 " << *it1 << " it2 " << *it2 << " it3 " << *it3 << " it4 " << *it4 << std::endl;
			return false;
		}
	}
	
	return true;
}


bool ThreeVectorComp(std::vector<int>& v1, std::vector<int>& v2, std::vector<int>& v3, int len)
{
	std::vector<int>::iterator it1 = v1.begin(), it2 = v2.begin(), it3 = v3.begin();
	
	for(int i = 0 ; i < len * 2 ; ++i)
	{
		if(it2 != v2.end() && *it1 == *it2)
		{
			++it1;
			++it2;
		}
		else if(it3 != v3.end() && *it1 == *it3)
		{
			++it1;
			++it3;
		}
		else
		{
			std::cout << " it1 " << *it1 << " it2 " << *it2 << " it3 " << *it3 << std::endl;
			return false;
		}
	}
	
	return true;
}

bool ThreeVectorCompTwoPro(std::vector<int>& v1, std::vector<int>& v2, std::vector<int>& v3, int len)
{
	std::vector<int>::iterator it1 = v1.begin(), it2 = v2.begin(), it3 = v3.begin();
	
	for(int i = 0 ; i < len * 2 ; ++i)
	{
		if(it1 != v1.end() && *it1 == *it3)
		{
			++it1;
			++it3;
		}
		else if(it2 != v2.end() && *it2 == *it3)
		{
			++it2;
			++it3;
		}
		else
		{
			std::cout << " it1 " << *it1 << " it2 " << *it2 << " it3 " << *it3 << std::endl;
			return false;
		}
	}
	
	return true;
}


UNIT(THREAD)
	
	std::vector<int> a, b;
	WaitableQueue<int> wq;
	int size = 1000000;
	
	VectorFill(a, size);
	
	shared_ptr<Producer<int> > p (new Producer<int>(a, wq));
	shared_ptr<Consumer<int> > c (new Consumer<int>(b, wq, size));
	
	Thread t1(p), t2(c);
	
	t1.Join();
	t2.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(a == b);
	ASSERT_THAT(VectorComp(a, b));
	

END_UNIT



UNIT(THREETHREAD)
	
	std::vector<int> a, b, c;
	WaitableQueue<int> wq;
	int size = 1000000;
	
	VectorFill(a, size * 2);
	
	shared_ptr<Producer<int> > pr1 (new Producer<int>(a, wq));
	shared_ptr<Consumer<int> > co1 (new Consumer<int>(b, wq, size));
	shared_ptr<Consumer<int> > co2 (new Consumer<int>(c, wq, size));
	
	Thread t1(pr1), t2(co1), t3(co2);
	
	t1.Join();
	t2.Join();
	t3.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(ThreeVectorComp(a, b, c, size));
	

END_UNIT

UNIT(THREETHREADTWOPRO)
	
	std::vector<int> a, b, c;
	WaitableQueue<int> wq;
	int size = 1000000;
	
	VectorFill(a, size);
	VectorFill(b, size);
	
	shared_ptr<Producer<int> > pr1 (new Producer<int>(a, wq));
	shared_ptr<Producer<int> > pr2 (new Producer<int>(b, wq));
	shared_ptr<Consumer<int> > co1 (new Consumer<int>(c, wq, size * 2));
	
	Thread t1(pr1), t2(pr2), t3(co1);
	
	t1.Join();
	t2.Join();
	t3.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(ThreeVectorCompTwoPro(a, b, c, size));
	

END_UNIT



UNIT(MULTITHREAD)
	
	std::vector<int> a, b, c, d;
	WaitableQueue<int> wq;
	int size = 1000000;
	
	VectorFill(a, size);
	VectorFill2(b, size);
	
	shared_ptr<Producer<int> > pr1 (new Producer<int>(a, wq));
	shared_ptr<Producer<int> > pr2 (new Producer<int>(b, wq));
	shared_ptr<Consumer<int> > co1 (new Consumer<int>(c, wq, size));
	shared_ptr<Consumer<int> > co2 (new Consumer<int>(d, wq, size));
	
	Thread t1(pr1), t2(pr2), t3(co1), t4(co2);
	
	t1.Join();
	t2.Join();
	t3.Join();
	t4.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(MultiVectorComp(a, b, c, d, size));

END_UNIT

TEST_SUITE(start test)
	
	TEST(THREAD)
	TEST(THREETHREAD)
	TEST(THREETHREADTWOPRO)
	TEST(MULTITHREAD)

END_SUITE








