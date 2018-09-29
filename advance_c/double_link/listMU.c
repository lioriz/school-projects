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

int ListHeadFill(List* _list, int* _arr, int _size)
{
	int i;
	
	for(i = 0 ; i < _size ; ++i)	
	{
		ASSERT_THAT(List_PushHead(_list, &_arr[i]) == LIST_SUCCESS);
	}
	
	return PASS;
}

int ListTailFill(List* _list, int* _arr, int _size)
{
	int i;
	
	for(i = 0 ; i < _size ; ++i)	
	{
		ASSERT_THAT(List_PushTail(_list, &_arr[i]) == LIST_SUCCESS);
	}
	
	return PASS;
}

int ListHeadRemove(List* _list, int _num)
{
	int i, *item;
	
	for(i = 0 ; i < _num ; ++i)	
	{
		ASSERT_THAT(List_PopHead(list, &item) == LIST_SUCCESS);
	}
	
	return PASS;
}

int ListTailRemove(List* _list, int _num)
{
	int i, *item;
	
	for(i = 0 ; i < _num ; ++i)	
	{
		ASSERT_THAT(List_PopTail(list, &item) == LIST_SUCCESS);
	}
	
	return PASS;
}
/***********************************************/
/***************
null_test
***************/
UNIT(null_test)
	
	List* list;
	int *item, arr[NUM_OF_TESTS];
	
	ASSERT_THAT(List_Result List_PushHead(NULL, item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_Result List_PushHead(list, NULL) == LIST_NULL_ELEMENT_ERROR);
	
	ASSERT_THAT(List_Result List_PushTail(NULL, item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_Result List_PushTail(list, NULL) == LIST_NULL_ELEMENT_ERROR);
	
	ASSERT_THAT(List_PopHead(NULL, *item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PopHead(list, NULL) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_PopTail(NULL, *item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PopTail(list, NULL) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_Size(NULL) == 0);

END_UNIT

/***************
action_after_destroy
***************/
UNIT(action_after_destroy)
	
	List* list;
	int* item;

	
	list = List_Create();
	
	ListFill(list, arr, NUM_OF_TESTS)
	
	List_Destroy(list, NULL);
	
	ASSERT_THAT(List_Result List_PushHead(NULL, item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_Result List_PushHead(list, NULL) == LIST_NULL_ELEMENT_ERROR);
	
	ASSERT_THAT(List_Result List_PushTail(NULL, item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_Result List_PushTail(list, NULL) == LIST_NULL_ELEMENT_ERROR);
	
	ASSERT_THAT(List_PopHead(NULL, *item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PopHead(list, NULL) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_PopTail(NULL, *item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PopTail(list, NULL) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_Size(NULL) == 0);

END_UNIT

/***************
create_pushHead_popHead
***************/
UNIT(create_pushHead_popHead)
	
	List* list;
	int i, arr[NUM_OF_TESTS], *item;
	
	ASSERT_THAT((list = List_Create()) != NULL);
	
	ASSERT_THAT(ArrInit(arr) == PASS);
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PushHead(list, &arr[i]) == LIST_SUCCESS);
	}
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PopHead(list, (void**)&item) == LIST_SUCCESS);
		ASSERT_THAT(*item == NUM_OF_TESTS - 1 - i);
	}
	
	ASSERT_THAT(List_PopHead(list, (void**)&item) == LIST_UNDERFLOW_ERROR);
	
	List_Destroy(**list, NULL);
	
END_UNIT

/***************
create_pushTail_popTail
***************/
UNIT(create_pushTail_popTail)
	
	List* list;
	ListItr  itr;
	int i, arr[NUM_OF_TESTS], *item;
	
	ASSERT_THAT((list = List_Create()) != NULL);
	
	ASSERT_THAT(ArrInit(arr) == PASS);
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PushTail(list, &arr[i]) == LIST_SUCCESS);
	}
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		ASSERT_THAT(List_PopTail(list, (void**)&item) == LIST_SUCCESS);
		ASSERT_THAT(*item == NUM_OF_TESTS - 1 - i);
	}
	
	ASSERT_THAT(List_PopHead(list, (void**)&item) == LIST_UNDERFLOW_ERROR);
	
	List_Destroy(**list, NULL);
	
END_UNIT




TEST_SUITE(framework test)
	
	TEST(null_test)
	TEST(action_after_destroy)
	TEST(create_pushHead_popHead)
	TEST(create_pushTail_popTail)
	
	
	

END_SUITE
