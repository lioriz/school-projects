#include <stdio.h>

#include "list.h"
#include "mu_test.h"
#include "list_itr.h"

#define NUM_OF_TESTS 100

int ArrInit1(int* _arr, int _size)
{
	int i;
	
	for(i = 0 ; i < _size ; ++i)	
	{
		_arr[i] = i;
	}
	
	return PASS;
}

int ArrInit2(int* _arr, int _size)
{
	int i;
	
	for(i = 0 ; i < _size ; ++i)	
	{
		_arr[i] = i * 7;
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
		ASSERT_THAT(List_PopHead(_list, (void**)&item) == LIST_SUCCESS);
	}
	
	return PASS;
}

int ListTailRemove(List* _list, int _num)
{
	int i, *item;
	
	for(i = 0 ; i < _num ; ++i)	
	{
		ASSERT_THAT(List_PopTail(_list, (void**)&item) == LIST_SUCCESS);
	}
	
	return PASS;
}
/***********************************************/
/***************
null_test
***************/
UNIT(null_test)
	
	List* list;
	int *item;
	ListItr a;
	
	list = List_Create();
	
	ASSERT_THAT(List_PushHead(NULL, item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PushHead(list, NULL) == LIST_NULL_ELEMENT_ERROR);
	
	ASSERT_THAT(List_PushTail(NULL, item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PushTail(list, NULL) == LIST_NULL_ELEMENT_ERROR);
	
	ASSERT_THAT(List_PopHead(NULL, (void**)&item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PopHead(list, NULL) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_PopTail(NULL, (void**)&item) == LIST_UNINITIALIZED_ERROR);
	ASSERT_THAT(List_PopTail(list, NULL) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_Size(NULL) == 0);
	
	a = ListItr_Begin(list);
	
	ASSERT_THAT(ListItr_Begin(NULL) == NULL);
	
	ASSERT_THAT(ListItr_End(NULL) == NULL);
	
	ASSERT_THAT(ListItr_Equals(a, NULL) == 0);
	ASSERT_THAT(ListItr_Equals(NULL, a) == 0);
	
	ASSERT_THAT(ListItr_Next(NULL) == NULL);
	
	ASSERT_THAT(ListItr_Prev(NULL) == NULL);
	
	ASSERT_THAT(ListItr_Get(NULL) == NULL);
	
	ASSERT_THAT(ListItr_Set(NULL, item) == NULL);
	ASSERT_THAT(ListItr_Set(a, NULL) == NULL);
	
	ASSERT_THAT(ListItr_InsertBefore(NULL, item) == NULL);
	ASSERT_THAT(ListItr_InsertBefore(a, NULL) == NULL);
	
	ASSERT_THAT(ListItr_Remove(NULL) == NULL);
	
	List_Destroy(&list, NULL);

END_UNIT

/***************
action_after_destroy
***************/
UNIT(action_after_destroy)
	
	List* list;
	int *item, arr[NUM_OF_TESTS];

	
	list = List_Create();
	
	ListHeadFill(list, arr, NUM_OF_TESTS);
	
	List_Destroy(&list, NULL);
	
	ASSERT_THAT(List_PushHead(list, item) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_PushTail(list, item) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_PopHead(list, (void**)&item) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_PopTail(list, (void**)&item) == LIST_UNINITIALIZED_ERROR);
	
	ASSERT_THAT(List_Size(list) == 0);

END_UNIT

/***************
create_pushHead_popHead
***************/
UNIT(create_pushHead_popHead)
	
	List* list;
	int i, arr[NUM_OF_TESTS], *item;
	
	ASSERT_THAT((list = List_Create()) != NULL);
	
	ASSERT_THAT(ArrInit1(arr, NUM_OF_TESTS) == PASS);
	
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
	
	List_Destroy(&list, NULL);
	
END_UNIT

/***************
create_pushTail_popTail
***************/
UNIT(create_pushTail_popTail)
	
	List* list;
	int i, arr[NUM_OF_TESTS], *item;
	
	ASSERT_THAT((list = List_Create()) != NULL);
	
	ASSERT_THAT(ArrInit1(arr, NUM_OF_TESTS) == PASS);
	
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
	
	List_Destroy(&list, NULL);
	
END_UNIT

UNIT(size_check)

	List* list;
	int arr[NUM_OF_TESTS];
	
	ASSERT_THAT((list = List_Create()) != NULL);
	
	ASSERT_THAT(ArrInit1(arr, NUM_OF_TESTS) == PASS);
	
	ASSERT_THAT(ListHeadFill(list, arr, NUM_OF_TESTS) == PASS);
	
	ASSERT_THAT(List_Size(list) == NUM_OF_TESTS);
	
	ASSERT_THAT(ListHeadRemove(list, 10) == PASS);
	
	ASSERT_THAT(List_Size(list) == NUM_OF_TESTS - 10);
	
	ASSERT_THAT(ListHeadRemove(list, 10) == PASS);
	
	ASSERT_THAT(List_Size(list) == NUM_OF_TESTS - 20);
	
	ASSERT_THAT(ListHeadFill(list, arr, 5) == PASS);
	
	ASSERT_THAT(List_Size(list) == NUM_OF_TESTS - 15);
	
	List_Destroy(&list, NULL);

END_UNIT

UNIT(begin_end_equals)
	
	List* list;
	ListItr itr_bg = NULL, itr_end = NULL;
	
	list = List_Create();
	
	ASSERT_THAT(ListItr_Equals(itr_bg, itr_end) == 0);
	
	itr_bg = ListItr_Begin(list);
	ASSERT_THAT(ListItr_Equals(itr_bg, itr_end) == 0);
	
	itr_end = ListItr_End(list);
	ASSERT_THAT(ListItr_Equals(itr_bg, itr_end) == 1);
	
	List_Destroy(&list, NULL);
	
END_UNIT

UNIT(next_prev)
	
	int i, arr[10];
	List* list;
	ListItr itr_bg = NULL, itr_end = NULL;
	
	list = List_Create();
	
	ArrInit1(arr, 10);
	
	ListHeadFill(list, arr, 10);
	
	itr_bg = ListItr_Begin(list);
	
	itr_end = ListItr_End(list);
	
	for(i = 0 ; i < 4 ; ++i)
	{
		itr_bg = ListItr_Next(itr_bg);
	} 
	
	for(i = 0 ; i < 6 ; ++i)
	{
		itr_end = ListItr_Prev(itr_end);
	} 
	
	ASSERT_THAT(ListItr_Equals(itr_bg, itr_end) == 1);
	
	List_Destroy(&list, NULL);
	
END_UNIT

UNIT(get)

	int arr[10], *item;
	List* list;
	ListItr itr;
	
	list = List_Create();
	
	ArrInit1(arr, 10);
	
 	ListHeadFill(list, arr, 10);
	
	itr = ListItr_Begin(list);
	item = ListItr_Get(itr);
	ASSERT_THAT(*item == 9);
	
	itr = ListItr_End(list);
	itr = ListItr_Prev(itr);
	item = ListItr_Get(itr);
	ASSERT_THAT(*item == 0);
	
	List_Destroy(&list, NULL);

END_UNIT

UNIT(set)

	int i, arr1[NUM_OF_TESTS], arr2[NUM_OF_TESTS], *item;
	List* list;
	ListItr itr;
	
	list = List_Create();
	
	ArrInit1(arr1, NUM_OF_TESTS);
	ArrInit2(arr2, NUM_OF_TESTS);
	
 	ListHeadFill(list, arr1, NUM_OF_TESTS);
	
	itr = ListItr_Begin(list);
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)
	{
		ListItr_Set(itr, &arr2[i]);
		itr = ListItr_Next(itr);
	}
	
	itr = ListItr_Begin(list);
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)	
	{
		item = ListItr_Get(itr);
		ASSERT_THAT(*item == (i * 7));
		itr = ListItr_Next(itr);
	}
	
	List_Destroy(&list, NULL);

END_UNIT

UNIT(insert_removr)

	int i, arr[NUM_OF_TESTS], *item;
	List* list;
	ListItr itr;
	
	list = List_Create();
	
	ArrInit1(arr, NUM_OF_TESTS);
	
	itr = ListItr_End(list);
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)
	{
		ListItr_InsertBefore(itr, &arr[i]);
		itr = ListItr_Prev(itr);
	}
	
	for(i = 0 ; i < NUM_OF_TESTS ; ++i)
	{
		itr = ListItr_Begin(list);
		item = ListItr_Remove(itr);
		ASSERT_THAT(*item == NUM_OF_TESTS - 1 - i);
	}
	
	
	List_Destroy(&list, NULL);

END_UNIT



TEST_SUITE(framework test)
	
	TEST(null_test)
	TEST(action_after_destroy)
	TEST(create_pushHead_popHead)
	TEST(create_pushTail_popTail)
	TEST(size_check)
	TEST(begin_end_equals)
	TEST(next_prev)
	TEST(get)
	TEST(set)
	TEST(insert_removr)

END_SUITE
