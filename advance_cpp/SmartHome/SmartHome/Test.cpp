#include <stdio.h>

#include "mu_test.h" 

#include <pthread.h>
#include <iostream>



UNIT(smart)
	
	int a = 5;
    ASSERT_THAT(a != 0);

END_UNIT

TEST_SUITE(start test)
	
	TEST(smart)

END_SUITE
