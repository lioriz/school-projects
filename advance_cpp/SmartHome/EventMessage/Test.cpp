#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream> //debug
#include "mu_test.h" 

#include "Event.h"
#include "EventMessage.h"

void* Func(void* m)
{
	Event send;
	EventMessage* message = (EventMessage*)m;

	send.SetData("a");
	send.SetTime("a");

	std::cout << "thread" << std::endl; //debug
	
	send.Print();//debug

	message->Send(send);
	
	//sleep(3);//debug
	
	return NULL;
}

UNIT( SendRec )
	
	Event send, receive;
	EventMessage message;

	ASSERT_THAT( message.Init("EventMessage.cpp", 'a') );

	send.SetData("a");
	send.SetTime("a");
	
	message.Send(send);
	message.Receive(receive);

    ASSERT_THAT( receive == send );

END_UNIT

UNIT( Thread )
	
	pthread_t thread;
	Event receive;
	EventMessage message;

	ASSERT_THAT( message.Init("EventMessage.cpp", 'a') );

	ASSERT_THAT( pthread_create(&thread, NULL, Func, &message) == 0);

	Event ref;
	ref.SetData("a");
	ref.SetTime("a");
	
	ASSERT_THAT( message.Receive(receive) );
	
	std::cout << "main" << std::endl; //debug
	ref.Print();//debug
	receive.Print();//debug
    
    ASSERT_THAT( ref == receive );

END_UNIT


TEST_SUITE(start test)
	
	TEST( SendRec )
	TEST( Thread )

END_SUITE
