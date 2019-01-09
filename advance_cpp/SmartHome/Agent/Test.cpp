#include <stdio.h>

#include "mu_test.h" 

#include "AgentFactory.h"
#include "IAgent.h"
#include "ABCAgent.h"
#include "Server.h"


UNIT(Agent)
	
	Server server;

    IAgent* agent1 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	
	IAgent* agent2 = AgentFactory::AgentCreate("id|room|floor|FireDetector|log|config", &server);

    ASSERT_THAT(agent1 != 0);
    
    agent1->Connect();
    agent2->Connect();

END_UNIT

TEST_SUITE(start test)
	
	TEST(Agent)

END_SUITE
