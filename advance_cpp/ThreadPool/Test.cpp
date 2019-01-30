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
	
	VectorFill(a, 10000);
	
	Producer<int> p(a, wq);
	Consumer<int> c(b, wq, 10000);
	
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
	
	VectorFill(a, 2000);
	
	Producer<int> pr1(a, wq);
	Consumer<int> co1(b, wq, 1000);
	Consumer<int> co2(c, wq, 1000);

	Thread t1(pr1), t2(co1), t3(co2);
	
	t1.Join();
	t2.Join();
	t3.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(ThreeVectorComp(a, b, c, 1000));
	

END_UNIT

UNIT(THREETHREADTWOPRO)
	
	std::vector<int> a, b, c;
	WaitableQueue<int> wq;
	
	VectorFill(a, 1000);
	VectorFill(b, 1000);
	
	Producer<int> pr1(a, wq);
	Producer<int> pr2(b, wq);
	Consumer<int> co1(c, wq, 2000);

	Thread t1(pr1), t2(pr2), t3(co1);
	
	t1.Join();
	t2.Join();
	t3.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(ThreeVectorCompTwoPro(a, b, c, 1000));
	

END_UNIT



UNIT(MULTITHREAD)
	
	std::vector<int> a, b, c, d;
	WaitableQueue<int> wq;
	int size = 10000000;
	VectorFill(a, size);
	VectorFill2(b, size);
	
	Producer<int> pr1(a, wq);
	Producer<int> pr2(b, wq);
	Consumer<int> co1(c, wq, size);
	Consumer<int> co2(d, wq, size);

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








