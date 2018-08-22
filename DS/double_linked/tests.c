#include "doubleLink.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "mu_test.h"


int ListFill(List* _list, size_t _size)
{
	int i;
	for(i=0 ; i<_size ; ++i)
	{
		ASSERT_THAT(ListPushHead(_list, i) == ERR_OK);	
	}
	return 0;
}

UNIT(list_create_normal)
	List* list = NULL;
	ASSERT_THAT( (list = ListCreate()) != NULL);
	ListDestroy(list);
END_UNIT

UNIT(list_push_head_normal_values)
	List* list = ListCreate();
	ListFill(list, 10);
	ListDestroy(list);
END_UNIT

UNIT(list_push_head_NULL_vector)
	List* list = NULL;
	ASSERT_THAT(ListPushHead(list, 2) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(list_push_head_after_destroy)
	List* list = ListCreate();
	ListDestroy(list);
	ASSERT_THAT(ListPushHead(list, 2) == ERR_NOT_INITIALIZED);
END_UNIT
/*
UNIT(queue_remove_normal)
	int i, arr[5] = {0};
	Queue* queue = QueueCreate(5);
	QueueFill(queue, 5);
	for(i=0 ; i<5 ; ++i)
	{
		ASSERT_THAT(QueueRemove(queue, &arr[i]) == ERR_OK);
	}
	QueueDestroy(queue);
END_UNIT

UNIT(queue_remove_NULL_vector)
	int a;
	Queue* queue = QueueCreate(5);
	queue = NULL;
	ASSERT_THAT(QueueRemove(queue, &a) == ERR_NOT_INITIALIZED);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_check_values)
	int i, arr[5] = {0};
	Queue* queue = QueueCreate(5);
	QueueFill(queue, 5);
	for(i=0 ; i<5 ; ++i)
	{
		ASSERT_THAT(QueueRemove(queue, &arr[i]) == ERR_OK);
		ASSERT_THAT(arr[i] == i);
	}
	QueueDestroy(queue);
END_UNIT

UNIT(queue_is_empty)
	int i, arr[5] = {0};
	Queue* queue = QueueCreate(5);
	QueueFill(queue, 5);
	for(i=0 ; i<5 ; ++i)
	{
		ASSERT_THAT(QueueRemove(queue, &arr[i]) == ERR_OK);
		ASSERT_THAT(arr[i] == i);
	}
	ASSERT_THAT(QueueIsEmpty(queue) == 1);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_is_empty_NULL_vector)
	Queue* queue = QueueCreate(5);
	queue = NULL;
	ASSERT_THAT(QueueIsEmpty(queue) == ERR_NOT_INITIALIZED);
	QueueDestroy(queue);
END_UNIT
*/
TEST_SUITE(framework test)
	TEST(list_create_normal)
	TEST(list_push_head_normal_values)
	TEST(list_push_head_NULL_vector)	
	TEST(list_push_head_after_destroy)
	IGNORE_TEST(queue_remove_normal)
	IGNORE_TEST(queue_remove_NULL_vector)
	IGNORE_TEST(queue_check_values)
	IGNORE_TEST(queue_is_empty)
	IGNORE_TEST(queue_is_empty_NULL_vector)
END_SUITE
