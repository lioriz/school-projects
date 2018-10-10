#include "log.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000

/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_tests)
	
	ASSERT_THAT(LogInit("config.txt") == LOG_SUCCESS);

	ZLOG("MODULE", 1, "STR %d %c", 1, 'a');
	ZLOG("MODULE", 2, "STR %d %c", 2, 'b');
	ZLOG("MODULE", 3, "STR %d %c", 3, 'c');
	ZLOG("MODULE", 4, "STR %d %c", 4, 'd');
	

	LogClose();


	
	
	


END_UNIT





TEST_SUITE(\nlog file test\n)

	TEST(normal_tests)
	
END_SUITE

