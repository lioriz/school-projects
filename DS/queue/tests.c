#include "Queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "mu_test.h"

void QueueFill(Queue* _queue, size_t _size)
{
	int i;
	for(i=0 ; i<_size ; ++i)
	{
		QueueInsert(_queue, i);
	}
}

UNIT(queue_create_normal)
	Queue* queue = NULL;
	ASSERT_THAT((queue = QueueCreate(5)) != NULL);
	ASSERT_THAT(queue->m_size == 5);
	ASSERT_THAT(queue->m_head == 0);
	ASSERT_THAT(queue->m_tail == 0);
	ASSERT_THAT(queue->m_nItems == 0);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_create_size_zero)
	Queue* queue = NULL;
	ASSERT_THAT( (queue = QueueCreate(0)) == NULL);
	QueueDestroy(queue);
END_UNIT

UNIT(queue_insert_normal_values)
	int i;
	Queue* queue = QueueCreate(5);
	for(i=0 ; i<5 ; ++i)
	{
		ASSERT_THAT(QueueInsert(queue, i) == ERR_OK);
		ASSERT_THAT(queue->items[queue->m_nItems] == i);	
	}
	QueueDestroy(queue);
END_UNIT

UNIT(queue_insert_overflow)
	int i;
	Queue* queue = QueueCreate(5);
	for(i=0 ; i<5 ; ++i)
	{
		ASSERT_THAT(QueueInsert(queue, i) == ERR_OK);
		ASSERT_THAT(queue->items[queue->m_nItems] == i);	
	}
	ASSERT_THAT(QueueInsert(queue, i) == ERR_OVERFLOW);
	QueueDestroy(queue);
END_UNIT



TEST_SUITE(framework test)
	TEST(queue_create_normal)
	TEST(queue_create_size_zero)	
	TEST(queue_insert_normal_values)
	TEST(queue_insert_overflow)
END_SUITE
