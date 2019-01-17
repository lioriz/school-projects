#include <stdio.h>
#include <unistd.h>
#include <iostream>
#include <pthread.h>

#include "mu_test.h" 

#include "AgentFactory.h"
#include "IAgent.h"
#include "ABCAgent.h"
#include "Server.h"

void* Func(void* a)
{
	IAgent* agent = (IAgent*)a;  
	
	agent->Run();
	
	return NULL;
}


UNIT(Agent)
	
	EventHandler handler; 
	EventMessage mesage;
	pthread_t thread1, thread2;
	
	ASSERT_THAT(mesage.Init("Test.cpp", 'a'));

	std::cout << getpid() << std::endl;
	
	Server* server = new Server(&handler, &mesage);

    IAgent* agent1 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|FireDetector.floor.room", server);
	
	IAgent* agent2 = AgentFactory::AgentCreate("id|room|floor|FireDetector|log|config", server);

    ASSERT_THAT(agent1 != 0);
    ASSERT_THAT(agent2 != 0);
    
    pthread_create(&thread1, NULL, Func, agent1);
    pthread_create(&thread2, NULL, Func, agent2);
    
    ASSERT_THAT(server->Listen());
    
    sleep(30);
    
    agent1->Destroy();
    agent2->Destroy();

END_UNIT

TEST_SUITE(start test)
	
	TEST(Agent)

END_SUITE
