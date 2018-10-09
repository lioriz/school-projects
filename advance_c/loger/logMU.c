#include "log.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000

/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_tests)
	
	ASSERT_THAT(LogInit("config.txt") == LOG_SUCCESS);

	ZLOG("MODULE", 1, "STR");
	ZLOG("MODULE", 2, "STR");
	ZLOG("MODULE", 3, "STR");
	ZLOG("MODULE", 4, "STR");
	

	LogClose();


	
	
	


END_UNIT





TEST_SUITE(\nlog file test\n)

	TEST(normal_tests)
	
END_SUITE

