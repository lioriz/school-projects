#include "log.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000

/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_test_1)
	
	ASSERT_THAT(LogInit("config.txt") == LOG_SUCCESS);

	ZLOG("MODULE", 1, "STR %d %c", 1, 'a');

	LogClose();

END_UNIT

UNIT(normal_test_2)
	
	ASSERT_THAT(LogInit("config.txt") == LOG_SUCCESS);

	ZLOG("MODULE", 2, "STR %d %c", 2, 'b');

	LogClose();

END_UNIT

UNIT(normal_test_3)
	
	ASSERT_THAT(LogInit("config.txt") == LOG_SUCCESS);

	ZLOG("MODULE", 3, "STR %d %c", 3, 'c');

	LogClose();

END_UNIT

UNIT(normal_test_4)
	
	ASSERT_THAT(LogInit("config.txt") == LOG_SUCCESS);

	ZLOG("MODULE", 4, "STR %d %c", 4, 'd');

	LogClose();

END_UNIT




TEST_SUITE(\nlog file test\n)

	TEST(normal_test_1)
	TEST(normal_test_2)
	TEST(normal_test_3)
	TEST(normal_test_4)
	
END_SUITE

