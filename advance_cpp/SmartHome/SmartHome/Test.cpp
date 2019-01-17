#include <stdio.h>
#include <unistd.h>

#include "mu_test.h"
#include "ThreadPool.h" 

#include <iostream>

bool c;

void* Func(void* a)
{
	int* b = (int*)a;
	
	while(c)
	{
		std::cout << *b << std::endl;
		sleep(1);
	}
	
	return NULL;
}



UNIT(smart)
	
	int a = 5, b[] = {1,2,3,4,5};
	
	ThreadPool thread;
	
	c = true;
	
	for(int i = 0 ; i < 5 ; ++i)
	{
		thread.Run(Func, &(b[i]));
	}
	
	sleep(5);
	
	thread.Cancel();
	
//	c = false;
	
	thread.Join();
	
    ASSERT_THAT(a != 0);

END_UNIT

TEST_SUITE(start test)
	
	TEST(smart)

END_SUITE
