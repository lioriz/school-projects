#include <stdio.h>
#include "generic_queue.h"
#include "mu_test.h"

int PrintInt(void* _item, void* _context)
{
    int* item = _item;

    printf("%d\n", *item);

    return 1;
}

UNIT(queue_create)
    Queue *q = QueueCreate();
    ASSERT_THAT( q != NULL );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_insert_null_queue)
    int i;
    ASSERT_THAT( QueueInsert(NULL, &i) == QUEUE_NOT_INITIALIZED_ERR );
END_UNIT

UNIT(queue_insert_normal)
    int i = 45;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &i) == QUEUE_SUCCESS );
    QueueDestroy(&q, NULL);
END_UNIT


UNIT(queue_remove_null_queue)
    int *i;
    ASSERT_THAT( QueueRemove(NULL, (void**)&i) == QUEUE_NOT_INITIALIZED_ERR );
END_UNIT

UNIT(queue_remove_null_item)
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueRemove(q, NULL) == QUEUE_NOT_INITIALIZED_ERR );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_remove_normal)
    int item[] = { 45, 12 };
    int *i;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &item[0]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueInsert(q, &item[1]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS && *i == item[0] );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_remove_underflow)
    int item;
    int *i;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &item) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_UNDERFLOW_ERR );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_is_empty_normal)
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueIsEmpty(q) == 1 );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_is_empty_one_item)
    int item = 45;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &item) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueIsEmpty(q) == 0 );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_is_empty_after_remove)
    int item = 45;
    int *i;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &item) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueIsEmpty(q) == 1 );
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_full_remove_one_add_one)
    int item[] = { 45, 23, 2 };
    int *i;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &item[0]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueInsert(q, &item[1]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS && *i == item[0] ); /*45*/
    ASSERT_THAT( QueueInsert(q, &item[2]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS && *i == item[1] ); /*23*/
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS && i == &item[2] ); /*2*/
    QueueDestroy(&q, NULL);
END_UNIT

UNIT(queue_print_after_insert_and_remove)
    int item[] = { 1, 9, 2, 78, 23 };
    int *i;
    Queue *q = QueueCreate();
    ASSERT_THAT( QueueInsert(q, &item[0]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueInsert(q, &item[1]) == QUEUE_SUCCESS );
    QueueForEach(q, PrintInt, NULL);
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueInsert(q, &item[2]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueRemove(q, (void**)&i) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueInsert(q, &item[3]) == QUEUE_SUCCESS );
    ASSERT_THAT( QueueInsert(q, &item[4]) == QUEUE_SUCCESS );
    QueueForEach(q, PrintInt, NULL);
    QueueDestroy(&q, NULL);
END_UNIT

TEST_SUITE(Generic Queue Tester)
	TEST(queue_create)
    TEST(queue_insert_null_queue)
    TEST(queue_insert_normal)
    TEST(queue_remove_null_item)
    TEST(queue_remove_normal)
    TEST(queue_remove_underflow)
    TEST(queue_is_empty_normal)
    TEST(queue_is_empty_one_item)
    TEST(queue_is_empty_after_remove)
    TEST(queue_full_remove_one_add_one)
    TEST(queue_print_after_insert_and_remove)
END_SUITE
