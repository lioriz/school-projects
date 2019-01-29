#include <stdio.h>

#include <iostream> //#######################################

#include "WQ.h"
#include "Producer.h"
#include "Consumer.h"
#include "mu_test.h"
#include "Thread.h"

void VectorFill(std::vector<int>& v, int num)
{
	for(int i ; i < num ; ++i)
	{
		v.push_back(i);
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
	std::vector<int>::iterator it1 = v1.begin(), it2 = v2.begin(), it3 = v3.begin(), it4 = v4.begin();
	int len1 = len, len2 = len;
	
	for(int i = 0 ; i < len * 2 ; ++i)
	{
		if(len1 && *it1 == *it3)
		{
			--len1;
			++it1;
			++it3;
		}
		else if(len1 && *it1 == *it4)
		{
			--len1;
			++it1;
			++it4;
		}
		else if(len2 && *it2 == *it3)
		{
			--len2;
			++it2;
			++it3;
		}
		else if(len2 && *it2 == *it4)
		{
			--len2;
			++it2;
			++it4;
		}
		else
		{
			return false;
		}
	}
	
	return true;
}


UNIT(THREAD)
	
	std::vector<int> a, b;
	WaitableQueue<int> wq;
	
	VectorFill(a, 10);
	
	Producer<int> p(a, wq);
	Consumer<int> c(b, wq, 10);
	
	Thread t1(p), t2(c);
	
	t1.Join();
	t2.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(a == b);
	ASSERT_THAT(VectorComp(a, b));
	

END_UNIT

UNIT(MULTITHREAD)
	
	std::vector<int> a, b, c, d;
	WaitableQueue<int> wq;
	
	VectorFill(a, 10);
	VectorFill(b, 10);
	
	Producer<int> pr1(a, wq);
	Producer<int> pr2(b, wq);
	Consumer<int> co1(c, wq, 10);
	Consumer<int> co2(d, wq, 10);
	
			std::cout << a.size() << std::endl;//#######################################
			std::cout << b.size() << std::endl;//#######################################
	ASSERT_THAT(a.size() == 10);
	ASSERT_THAT(b.size() == 10);
	
	Thread t1(pr1), t2(pr2), t3(co1), t4(co2);
	
	t1.Join();
	t2.Join();
	t3.Join();
	t4.Join();
	
	ASSERT_THAT(wq.Size() == 0);
	ASSERT_THAT(a == b);
	ASSERT_THAT(MultiVectorComp(a, b, c, d, 10));
	

END_UNIT

TEST_SUITE(start test)
	
	TEST(THREAD)
	TEST(MULTITHREAD)

END_SUITE








