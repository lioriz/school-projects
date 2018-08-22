#include "Queue.h"
#include <stdio.h>
#include <stdlib.h>
#define MAGIC 2371439
#define IS_INVALID(V) ((V) == NULL || (V)->m_magic != MAGIC)



struct Queue
{
    Node* m_head;
    Node* m_tail;
    int   m_magic;
};

struct Node
{
    int m_item;
    Node* m_next;
};

/******************/
/**NodeCreate**/
/******************/
Node* NodeCreate(int _item)
{
	Node* node_tmp = NULL;
	node_tmp = malloc(sizeof(Node));
	if(node_tmp == NULL )
	{
		return NULL;
	}
	node_tmp->m_item = _item;
	node_tmp->m_next = NULL;
	return node_tmp;
}
/******************/
/**QueueClean**/
/******************/
void QueueClean(Node* _head)
{
	if(_head == NULL)
	{
		return;
	}
	QueueClean(_head->m_next);
	free(_head);
}
/******************/
/**ListInsertByKeyRec**/
/******************/
Node* ListInsertByKeyRec(Node* _head, int _item, Node* _n)
{
	if(_head == NULL)
	{
		return _n;
	}
	if(_head->m_next->m_item > _item)
	{
		_n->m_next = _head;
		return _n;
	}
	return _head->m_next = ListInsertByKeyRec(_head->m_next, _item, _n);
}


/****************/
/**QueueCreate**/
/****************/
Queue* QueueCreate()
{
	Queue* queue = malloc(sizeof(Queue));
	if(!queue)
	{	
		return NULL;
	}
	queue->m_head = NULL;
	queue->m_tail = NULL;
	queue->m_magic = MAGIC;
	return queue;
}
/****************/
/**QueueDestroy**/
/****************/
void   QueueDestroy(Queue *_queue)
{
	if(!IS_INVALID(_queue))
	{
		QueueClean(_queue->m_head);
		_queue->m_magic = 0;
		free(_queue);
	}
}
/****************/
/**QueueInsert**/
/****************/
ADTErr QueueInsert(Queue *_queue, int  _item)
{
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_queue->m_head != NULL)
	{
		_queue->m_tail->m_next = NodeCreate(_item);
		if(_queue->m_tail->m_next == NULL)
		{
			return ERR_ALLOCATION_FAILED;
		}
		_queue->m_tail = _queue->m_tail->m_next;
	}
	else 
	{
		_queue->m_head = NodeCreate(_item);
		if(_queue->m_head == NULL)
		{
			return ERR_ALLOCATION_FAILED;
		}
		_queue->m_tail = _queue->m_head;
	}
	return ERR_OK;
}
/****************/
/**QueueRemove**/
/****************/
ADTErr QueueRemove(Queue *_queue, int *_item)
{
	Node* node_tmp = NULL;
	if(IS_INVALID(_queue) || _item == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_queue->m_head == NULL)
	{
		return ERR_UNDERFLOW;
	}
	*_item = _queue->m_head->m_item;
	if(_queue->m_head == _queue->m_tail)
	{
		free(_queue->m_head);
		_queue->m_head = NULL;
		_queue->m_tail = NULL;
		return ERR_OK;
	}
	node_tmp = _queue->m_head;
	_queue->m_head = _queue->m_head->m_next;
	free(node_tmp);
	return ERR_OK;	
}
/****************/
/**QueueIsEmpty**/
/****************/
/*int    QueueIsEmpty(const Queue *_queue)
{
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}
	return (_queue->m_nItems) ? 1 : 0;
}*/
/****************/
/**QueuePrint**/
/****************/
/*void   QueuePrint(const Queue *_queue)
{
	size_t i, j=1;
	printf("the size is %lu, the number of items is %lu, the head is in index %lu, the tail is in index %lu.\n", _queue->m_size, _queue->m_nItems, _queue->m_head, _queue->m_tail);
	for(i=_queue->m_head ; i < _queue->m_tail ; ++i)
	{
		printf("item %lu, in index %lu is %d.\n", j, i, _queue->m_items[i]);
		++ j;
	}
}*/

  
