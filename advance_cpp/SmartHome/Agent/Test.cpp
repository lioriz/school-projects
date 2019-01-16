#include <stdio.h>

#include "mu_test.h" 

#include "AgentFactory.h"
#include "IAgent.h"
#include "ABCAgent.h"
#include "Server.h"


UNIT(Agent)
	
	EventHandler handler; 
	EventMessage mesage;
	
	Server server (&handler, &mesage);

    IAgent* agent1 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|a.1.2.b.2.3", &server);
	
	IAgent* agent2 = AgentFactory::AgentCreate("id|room|floor|FireDetector|log|config", &server);

    ASSERT_THAT(agent1 != 0);
    ASSERT_THAT(agent2 != 0);
    
    ASSERT_THAT(agent1->Connect());
    ASSERT_THAT(agent2->Connect());
    
    agent1->Destroy();
    agent2->Destroy();

END_UNIT

TEST_SUITE(start test)
	
	TEST(Agent)

END_SUITE
