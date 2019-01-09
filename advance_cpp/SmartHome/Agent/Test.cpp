#include <stdio.h>

#include "mu_test.h" 

#include "AgentFactory.h"
#include "IAgent.h"
#include "ABCAgent.h"



UNIT(Agent)

    IAgent* agent = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config");

    ASSERT_THAT(agent != 0);
    
    agent->Connect();

END_UNIT

TEST_SUITE(start test)
	
	TEST(Agent)

END_SUITE
