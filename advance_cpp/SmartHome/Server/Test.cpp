#include <stdio.h>

#include "mu_test.h" 

#include "EventHandler.h"
#include "EventMessage.h"
#include "Server.h"
#include "IAgent.h"
#include "AgentFactory.h"

void EventInit(Event& event, const std::string& time, const std::string& data, const EventKey& key)
{
	event.SetTime(time);
	event.SetData(data);
	event.SetKey(key);
}

UNIT( eventhandler )
	
	EventHandler handl;
	EventMessage mesage;
	Server server( &handl, &mesage );
	
	IAgent* ag1 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	IAgent* ag2 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	IAgent* ag3 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	IAgent* ag4 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);

	EventKey key1("1", "2", "3"), key2("2", "2", "3"), key3("3", "2", "3"), key4("1", "2", "3"), key5;

	handl.Add(ag1, key1);
	handl.Add(ag2, key2);
	handl.Add(ag3, key3);
	handl.Add(ag4, key4);
	
	Event event1, event2, event3, event4, event5;
	
	EventInit(event1, "time1", "data1", key1);
	EventInit(event2, "time2", "data2", key2);
	EventInit(event3, "time3", "data3", key3);
	EventInit(event4, "time4", "data4", key4);
	EventInit(event5, "time5", "data5", key5);
	
	
   ASSERT_THAT( handl.PublishEvent(event1) );
   ASSERT_THAT( handl.PublishEvent(event2) );
   ASSERT_THAT( handl.PublishEvent(event3) );
   ASSERT_THAT( handl.PublishEvent(event4) );
   ASSERT_THAT( !handl.PublishEvent(event5) );

	ag1->Destroy();
	ag2->Destroy();
	ag3->Destroy();
	ag4->Destroy();

END_UNIT

UNIT( server )

	EventMessage mesage;
	EventHandler handl;
	Server server( &handl, &mesage );
	
	IAgent* ag1 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	IAgent* ag2 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	IAgent* ag3 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);
	IAgent* ag4 = AgentFactory::AgentCreate("id|room|floor|Sprinkler|log|config", &server);

	EventKey key1("1", "2", "3"), key2("2", "2", "3"), key3("3", "2", "3"), key4("1", "2", "3"), key5;

	ASSERT_THAT( server.Subscribe( ag1, key1 ) );
	ASSERT_THAT( server.Subscribe( ag2, key2 ) );
	ASSERT_THAT( server.Subscribe( ag3, key3 ) );
	ASSERT_THAT( server.Subscribe( ag4, key4 ) );

	Event event1, event2, event3, event4, event5;
	
	EventInit(event1, "time1", "data1", key1);
	EventInit(event2, "time2", "data2", key2);
	EventInit(event3, "time3", "data3", key3);
	EventInit(event4, "time4", "data4", key4);
	EventInit(event5, "time5", "data5", key5);
	
	
   ASSERT_THAT( handl.PublishEvent(event1) );
   ASSERT_THAT( handl.PublishEvent(event2) );
   ASSERT_THAT( handl.PublishEvent(event3) );
   ASSERT_THAT( handl.PublishEvent(event4) );
   ASSERT_THAT( !handl.PublishEvent(event5) );
	
	ag1->Destroy();
	ag2->Destroy();
	ag3->Destroy();
	ag4->Destroy();

END_UNIT


TEST_SUITE(start test)
	
	TEST( eventhandler )
	TEST( server )


END_SUITE
