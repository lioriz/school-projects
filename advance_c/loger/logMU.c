#include "log.h"
#include "mu_test.h"
#include <stdio.h>

#define MAXWORD 100

/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_tests)
	
	LogLevels level;
	char file[MAXWORD];

	
	GetPrams("config.txt", &level, file);
	ASSERT_THAT(level == LOG_ERROR);

	File_Open(file);

	printf("\n\n\n");
	ZLOG("MODULE", 0, "STR");
	printf("\n\n\n");

END_UNIT





TEST_SUITE(framework test)

	TEST(normal_tests)
	
END_SUITE

