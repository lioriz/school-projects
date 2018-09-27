#include <stdio.h>

#include "list.h"
#include "mu_test.h"
#include "list_itr.h"

#define NUM_OF_TESTS 100

int ArrInit(int* _arr)
{
	int i;
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		_arr[i] = i;
	}
	
	return PASS;
}

int ListHeadFill(List* list, int* arr)
{
	int i;
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PushHead(list, &arr[i]) == LIST_SUCCESS);
	}
	
	return PASS;
}

/***********************************************/
/***************
create
***************/
UNIT(list_create_normal)
	
	List* list;
	Node*  node;
	int i, arr[NUM_OF_TESTS], *item;
	
	ASSERT_THAT((list = List_Create()) != NULL);
	
	ASSERT_THAT(ArrInit(arr) == PASS);
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PushHead(list, &arr[i]) == LIST_SUCCESS);
	}
	
	node = ListItr_Begin(list);
	item = ListItr_Get(node);
	ASSERT_THAT(*item == 99);
	
	node = ListItr_End(list);
	item = ListItr_Get(node);
	ASSERT_THAT(*item == 0);
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PopHead(list, (void**)&item) == LIST_SUCCESS);
	}
	
	ASSERT_THAT(List_PopHead(list, (void**)&item) == LIST_UNDERFLOW_ERROR);
	
	
	
END_UNIT

TEST_SUITE(framework test)
	
	TEST(list_create_normal)

END_SUITE
