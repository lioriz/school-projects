#include <stdio.h>

#include "mu_test.h" 

#include "EventHandler.h"
#include "Server.h"


UNIT( server )
	
	int a = 7;

    ASSERT_THAT( a = 7 );

END_UNIT

TEST_SUITE(start test)
	
	TEST( server )

END_SUITE
