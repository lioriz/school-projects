#include "doubleLink.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "mu_test.h"
/*#define ARR_SIZE(arr) (sizeof(arr) / sizeof(arr[0])*/
int CheckVector( int* _arr1, int* _arr2, int _size)
{
	int i;
	for(i = 0 ; i < _size ; ++i)
	{
		ASSERT_THAT(_arr1[i] != _arr2[i]);
	
	}
	return 0;
}
/*side_function*/
int ListFillHead(List* _list, size_t _size)
{
	int i;
	for(i=0 ; i<_size ; ++i)
	{
		ASSERT_THAT(ListPushHead(_list, i) == ERR_OK);	
	}
	return 0;
}

int ListFillTail(List* _list, size_t _size)
{
	int i;
	for(i=0 ; i<_size ; ++i)
	{
		ASSERT_THAT(ListPushfTail(_list, i) == ERR_OK);	
	}
	return 0;
}
/*create*/
UNIT(list_create_normal)
	List* list = NULL;
	ASSERT_THAT( (list = ListCreate()) != NULL);
	ListDestroy(list);
END_UNIT
/*head_push*/
UNIT(list_push_head_normal_values)
	List* list = ListCreate();
	ListFillHead(list, 10);
	ListDestroy(list);
END_UNIT

UNIT(list_push_head_NULL_list)
	List* list = NULL;
	ASSERT_THAT(ListPushHead(list, 2) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_push_head_after_destroy)
	List* list = ListCreate();
	ListDestroy(list);
	ASSERT_THAT(ListPushHead(list, 2) == ERR_NOT_INITIALIZED);
END_UNIT
/*tail_push*/
UNIT(list_push_tail_normal_values)
	List* list = ListCreate();
	ListFillTail(list, 1);
	ListDestroy(list);
END_UNIT

UNIT(list_push_tail_NULL_vector)
	List* list = NULL;
	ASSERT_THAT(ListPushfTail(list, 2) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_push_tail_after_destroy)
	List* list = ListCreate();
	ListDestroy(list);
	ASSERT_THAT(ListPushfTail(list, 2) == ERR_NOT_INITIALIZED);
END_UNIT
/*haed_pop*/
UNIT(list_head_pop_normal)
	int i, arr[10] = {0};
	List* list = ListCreate();
	ListFillHead(list, 10);
	for(i=0 ; i<10 ; ++i)
	{
		ASSERT_THAT(ListPopTail(list, &arr[i]) == ERR_OK);
	}
	ListDestroy(list);;
END_UNIT

UNIT(list_head_pop_null_list)
	int a;
	List* list = NULL;
	ASSERT_THAT(ListPopHead(list, &a) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_head_pop_null_pointer)
	List* list = ListCreate();
	int* a = NULL;
	ASSERT_THAT(ListPopHead(list, a) == ERR_NOT_INITIALIZED);
	ListDestroy(list);
END_UNIT

UNIT(list_head_pop_after_destroy)
	List* list = ListCreate();
	int a;
	ListDestroy(list);
	ASSERT_THAT(ListPopHead(list, &a) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_head_pop_check_values)
	int i, arr[10] = {0};
	List* list = ListCreate();
	ListFillTail(list, 10);
	for(i=0 ; i<10 ; ++i)
	{
		ASSERT_THAT(ListPopHead(list, &arr[i]) == ERR_OK);
		ASSERT_THAT(arr[i] == i);
	}
	ListDestroy(list);
END_UNIT
/*tail_pop*/
UNIT(list_tail_pop_normal)
	int i, arr[10] = {0};
	List* list = ListCreate();
	ListFillTail(list, 10);
	for(i=0 ; i<10 ; ++i)
	{
		ASSERT_THAT(ListPopTail(list, &arr[i]) == ERR_OK);
	}
	ListDestroy(list);;
END_UNIT

UNIT(list_tail_pop_null_list)
	int a;
	List* list = NULL;
	ASSERT_THAT(ListPopTail(list, &a) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_tail_pop_null_pointer)
	List* list = ListCreate();
	int* a = NULL;
	ASSERT_THAT(ListPopTail(list, a) == ERR_NOT_INITIALIZED);
	ListDestroy(list);
END_UNIT

UNIT(list_tail_pop_after_destroy)
	List* list = ListCreate();
	int a;
	ListDestroy(list);
	ASSERT_THAT(ListPopTail(list, &a) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_tail_pop_check_values)
	int i, arr[10] = {0};
	List* list = ListCreate();
	ListFillHead(list, 10);
	for(i=0 ; i<10 ; ++i)
	{
		ASSERT_THAT(ListPopTail(list, &arr[i]) == ERR_OK);
		ASSERT_THAT(arr[i] == i);
	}
	ListDestroy(list);
END_UNIT
/*count_items*/
UNIT(list_count_items)
	List* list = ListCreate();
	ListFillHead(list, 10);
	ASSERT_THAT(ListCountItems(list) == 10);
	ListDestroy(list);
END_UNIT

UNIT(list_count_items_null_list)
	List* list = NULL;
	ASSERT_THAT(ListCountItems(list) == 0);
END_UNIT

TEST_SUITE(framework test)
	TEST(list_create_normal)
	TEST(list_push_head_normal_values)
	TEST(list_push_head_NULL_list)	
	TEST(list_push_head_after_destroy)
	TEST(list_push_tail_normal_values)
	TEST(list_push_tail_NULL_vector)
	TEST(list_push_tail_after_destroy)
	TEST(list_head_pop_normal)
	TEST(list_head_pop_null_list)
	TEST(list_head_pop_null_pointer)
	TEST(list_head_pop_after_destroy)
	TEST(list_head_pop_check_values)
	TEST(list_tail_pop_normal)
	TEST(list_tail_pop_null_list)
	TEST(list_tail_pop_null_pointer)
	TEST(list_tail_pop_after_destroy)
	TEST(list_tail_pop_check_values)
	TEST(list_count_items)
	TEST(list_count_items_null_list)
	
	
END_SUITE
