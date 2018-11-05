#include <stdio.h>
#include <stdlib.h>
#include "generic_queue.h"
#include "list.h"
/*#include "list_functions.h"*/
/*#include "list_itr.h"*/

#define MAGIC 0xceefbeef
#define IS_INVALID(_queue) ((_queue) == NULL || (_queue)->m_magic != MAGIC)

struct Queue
{
  size_t m_magic;   
  List* m_items;
};

/********************************************
*                  CREATE                   *
********************************************/

Queue* QueueCreate()
{
	Queue* myQueue = NULL;
	
	myQueue = (Queue*)malloc(sizeof(Queue));
	if(myQueue == NULL)
	{
		return NULL;
	}
	
	myQueue->m_items = List_Create();
	if(NULL == myQueue->m_items)
	{
		free(myQueue);
		return NULL;
	}
	
	myQueue->m_magic=MAGIC;
	return myQueue;
}

/********************************************
*                 DESTROY                   *
********************************************/

void QueueDestroy(Queue **_queue, void (*_elementDestroy)(void* _item))
{
	if(NULL == _queue || IS_INVALID(*_queue) || NULL == (*_queue)->m_items)
	{
		return;
	}
	
	(*_queue)->m_magic = 0xffffffff;
	List_Destroy(&((*_queue)->m_items),_elementDestroy);
	free(*_queue);
	*_queue = NULL;
}

/********************************************
*                  INSERT                   *
********************************************/

Queue_Result QueueInsert(Queue *_queue, void*  _item)
{
	List_Result res;
	
	if(IS_INVALID(_queue) || NULL == _item)
	{
		return QUEUE_NOT_INITIALIZED_ERR;
	}
	
	res = List_PushTail(_queue->m_items, _item);
	if(res == LIST_ALLOCATION_ERROR)
	{
		return QUEUE_ALLOCATION_ERR;
	}
	
    if(res == LIST_UNINITIALIZED_ERROR)
    {
    	return QUEUE_NOT_INITIALIZED_ERR;
    }
    
	return QUEUE_SUCCESS;
}

/********************************************
*                  REMOVE                   *
********************************************/

Queue_Result QueueRemove(Queue *_queue, void* *_item)
{
  	List_Result res;
  	
	if(IS_INVALID(_queue) || NULL == _item)
	{
		return QUEUE_NOT_INITIALIZED_ERR;
	}
	
	res = List_PopHead(_queue->m_items, _item);
	if(res == LIST_UNINITIALIZED_ERROR)
	{
		return QUEUE_NOT_INITIALIZED_ERR;
	}
	
	if(res == LIST_UNDERFLOW_ERROR)
	{
		return QUEUE_UNDERFLOW_ERR;
	}
	return QUEUE_SUCCESS;
}

/********************************************
*                 ISEMPTY                   *
********************************************/

int QueueIsEmpty(const Queue *_queue)
{
	if(IS_INVALID(_queue) || NULL == _queue->m_items)
	{
		return 0;
	}
	
	return (ListItr_Begin(_queue->m_items) == ListItr_End(_queue->m_items));
}

/********************************************
*                 FOREACH                   *
********************************************/

void* QueueForEach(Queue *_queue, ListActionFunction _action, void* _context)
{
	if(IS_INVALID(_queue) || NULL == _queue->m_items || NULL == _action)
	{
		return NULL;
	}
	
	return ListItr_ForEach(ListItr_Begin(_queue->m_items), ListItr_End(_queue->m_items), _action, _context);
}





