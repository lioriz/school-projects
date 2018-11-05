#include "Queue.h"
#include <stdio.h>
#include <stdlib.h>
#define MAGIC 83464398
#define IS_INVALID(V) ((V) == NULL || (V)->m_magic != MAGIC)

struct Queue
{
    void**    m_items;
    size_t  m_size;
    size_t  m_head;    /* Index of head */
    size_t  m_tail;    /* Index of tail */
    size_t  m_nItems;
    int     m_magic;
};


Queue* QueueCreate(size_t _size)
{
	Queue* queue = malloc(sizeof(Queue));
	if(!queue || _size == 0)
	{	
		return NULL;
	}
	
	queue->m_items = malloc((_size) * sizeof(void*));
	if(!queue->m_items)
	{	
		free(queue);
		return NULL;
	}
	queue->m_size = _size;
	queue->m_head = 0;
	queue->m_tail = 0;
	queue->m_nItems = 0;
	queue->m_magic = MAGIC;
	return queue;
}
void   QueueDestroy(Queue *_queue)
{
	if(!IS_INVALID(_queue))
	{
		_queue->m_magic = 0;
		free(_queue->m_items);
		free(_queue);
	}
}
ADTErr QueueInsert(Queue *_queue, void*  _item)
{
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_queue->m_nItems == _queue->m_size)
	{
		return ERR_OVERFLOW;
	} 
	_queue->m_items[_queue->m_tail] = _item;
	_queue->m_tail = (_queue->m_tail + 1) % (_queue->m_size); 
	++ _queue->m_nItems;
	return ERR_OK;
}

ADTErr QueueRemove(Queue *_queue, void** _item)
{
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_queue->m_nItems == 0)
	{
		return ERR_UNDERFLOW;
	}
	
	*_item = _queue->m_items[_queue->m_head];
	_queue->m_head = (_queue->m_head + 1) % (_queue->m_size);
	-- _queue->m_nItems;
	
	return ERR_OK;	
}

int    QueueIsEmpty(const Queue *_queue)
{
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}
	return (_queue->m_nItems) ? 0 : 1;
}
/*
void   QueuePrint(const Queue *_queue)
{
	size_t i, j=1;
	printf("the size is %lu, the number of items is %lu, the head is in index %lu, the tail is in index %lu.\n", _queue->m_size, _queue->m_nItems, _queue->m_head, _queue->m_tail);
	for(i=_queue->m_head ; i < _queue->m_tail ; ++i)
	{
		printf("item %lu, in index %lu is %d.\n", j, i, _queue->m_items[i]);
		++ j;
	}
}
*/
  
