#include "Queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "mu_test.h"

int QueueFill(Queue* _queue, size_t _size)
{
	int i;
	for(i=0 ; i<_size ; ++i)
	{
		ASSERT_THAT(QueueInsert(_queue, i) == ERR_OK);	
	}
	return 0;
}

UNIT(queue_create_normal)
	Queue* queue = NULL;
	ASSERT_THAT((queue = QueueCreate(5)) != NULL);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_create_size_zero)
	Queue* queue = NULL;
	ASSERT_THAT( (queue = QueueCreate(0)) == NULL);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_insert_normal_values)
	Queue* queue = QueueCreate(5);
	QueueFill(queue, 5);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_insert_NULL_vector)
	Queue* queue = QueueCreate(5);
	queue = NULL;
	ASSERT_THAT(QueueInsert(queue, 2) == ERR_NOT_INITIALIZED);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_insert_overflow)
	Queue* queue = QueueCreate(5);
	QueueFill(queue, 5);
	ASSERT_THAT(QueueInsert(queue, 2) == ERR_OVERFLOW);
	QueueDestroy(queue);
END_UNIT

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

TEST_SUITE(framework test)
	TEST(queue_create_normal)
	TEST(queue_create_size_zero)
	TEST(queue_insert_NULL_vector)	
	TEST(queue_insert_normal_values)
	TEST(queue_insert_overflow)
	TEST(queue_remove_normal)
	TEST(queue_remove_NULL_vector)
	TEST(queue_check_values)
	TEST(queue_is_empty)
	TEST(queue_is_empty_NULL_vector)
END_SUITE
