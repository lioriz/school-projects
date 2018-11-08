#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */


#include <stdio.h>/*perror*/
#include <stdlib.h>/*malloc*/
#include <semaphore.h>/*sem_init*/
#include <pthread.h>/*mutex*/
#include <time.h>/*timespec*/

#include "Queue.h"

#define MAGIC 0xdeadbeef01
#define IS_INVALID(V) ((V) == NULL || (V)->m_magic != MAGIC)
#define SEC 1000000000

typedef enum
{
    INSERT_COND = 0,
    REMOVE_COND,
    COND_NUM
}Cond;


struct Queue
{
    size_t	m_magic;
    void**	m_items;
    size_t  m_size;
    size_t  m_head;    /* Index of head */
    size_t  m_tail;    /* Index of tail */
	size_t  m_nItems;
    size_t m_waitCount;
	pthread_cond_t	m_cond[COND_NUM];
	pthread_mutex_t m_mutex;
};

/***************
QueueCreate
****************/
Queue* QueueCreate(size_t _size)
{
	Queue* queue = NULL;

	if(_size == 0)
	{	
		return NULL;
	}

	queue = malloc(sizeof(Queue));

	if(!queue)
	{	
		return NULL;
	}
	
	queue->m_items = malloc((_size) * sizeof(void*));
	if(!queue->m_items)
	{	
		free(queue);
		return NULL;
	}
	
	pthread_cond_init(&(queue->m_cond[INSERT_COND]), NULL);
	pthread_cond_init(&(queue->m_cond[REMOVE_COND]), NULL);

	pthread_mutex_init(&(queue->m_mutex),NULL);

	queue->m_size = _size;
	queue->m_head = 0;
	queue->m_tail = 0;
	queue->m_nItems = 0;
	queue->m_waitCount = 0;
	queue->m_magic = MAGIC;
	return queue;
}

/***************
QueueDestroy
****************/
void   QueueDestroy(Queue *_queue, DeleteFunc _delete)
{
	void* item;
	int status = 0;

	if(IS_INVALID(_queue))
	{
		return;
	}

	status = pthread_mutex_lock(&(_queue->m_mutex));

	if(status != 0)
	{
		perror("pthread_mutex_lock Destroy");
	}

	_queue->m_magic = 0;

	pthread_cond_broadcast(&(_queue->m_cond[REMOVE_COND]));
	pthread_cond_broadcast(&(_queue->m_cond[INSERT_COND]));
	
	while(_queue->m_waitCount > 0)
	{
		pthread_cond_wait(&(_queue->m_cond[REMOVE_COND]), &(_queue->m_mutex));
	}

	while(_delete && _queue->m_nItems)
	{
		item = _queue->m_items[_queue->m_head];
		_queue->m_head = (_queue->m_head + 1) % (_queue->m_size);
		-- _queue->m_nItems;
		_delete(item);
	}

	pthread_mutex_unlock(&(_queue->m_mutex));

	pthread_cond_destroy(&(_queue->m_cond[INSERT_COND]));
	pthread_cond_destroy(&(_queue->m_cond[REMOVE_COND]));

	pthread_mutex_destroy(&(_queue->m_mutex));

	free(_queue->m_items);
	
	free(_queue);
}

/***************
QueueInsert
****************/
ADTErr QueueInsert(Queue *_queue, void*  _item)
{
	int status = 0;
	struct timespec nano;

	nano.tv_sec = 0;
	nano.tv_nsec = SEC / 2;

	if(IS_INVALID(_queue) || _item == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	status = pthread_mutex_lock(&(_queue->m_mutex));

	if(status != 0)
	{
		perror("pthread_mutex_lock Insert");
		return ERR_IPC_FAIL;
	}

	++ _queue->m_waitCount;    

	while(!IS_INVALID(_queue) && _queue->m_nItems == _queue->m_size)
	{
		pthread_cond_timedwait(&(_queue->m_cond[INSERT_COND]), &(_queue->m_mutex), &nano);
	}

	-- _queue->m_waitCount;
	
	if(_queue->m_magic != MAGIC)
	{
		pthread_mutex_unlock(&(_queue->m_mutex));
		pthread_cond_signal(&(_queue->m_cond[REMOVE_COND]));
		
		return ERR_NOT_INITIALIZED;
	}

	_queue->m_items[_queue->m_tail] = _item;
	_queue->m_tail = (_queue->m_tail + 1) % (_queue->m_size); 
	++ _queue->m_nItems;
	
	pthread_mutex_unlock(&(_queue->m_mutex)); 

	pthread_cond_signal(&(_queue->m_cond[REMOVE_COND]));   
	
	return ERR_OK;
}

/***************
QueueRemove
****************/
ADTErr QueueRemove(Queue *_queue, void** _item)
{
	int status = 0;
	struct timespec nano;
	
	nano.tv_sec = 0;
	nano.tv_nsec = SEC / 2;

	if(IS_INVALID(_queue) || _item == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}	
	
	status = pthread_mutex_lock(&(_queue->m_mutex));    

	if(status != 0)
	{
		perror("pthread_mutex_lock Remove");
		return ERR_IPC_FAIL;
	}

	++ _queue->m_waitCount;

	while(!IS_INVALID(_queue) && _queue->m_nItems == 0)
	{
		pthread_cond_timedwait(&(_queue->m_cond[REMOVE_COND]), &(_queue->m_mutex), &nano);
	}

	-- _queue->m_waitCount;

	if(_queue->m_magic != MAGIC)
	{
		pthread_mutex_unlock(&(_queue->m_mutex));
		pthread_cond_signal(&(_queue->m_cond[REMOVE_COND]));
		
		return ERR_NOT_INITIALIZED;
	}
	
	*_item = _queue->m_items[_queue->m_head];
	_queue->m_head = (_queue->m_head + 1) % (_queue->m_size);
	-- _queue->m_nItems;
	
	pthread_mutex_unlock(&(_queue->m_mutex));   

	pthread_cond_signal(&(_queue->m_cond[INSERT_COND])); 

	return ERR_OK;	
}

/***************
QueueIsEmpty
****************/
int QueueIsEmpty(const Queue *_queue)
{
	if(IS_INVALID(_queue))
	{
		return 1;
	}

	return (_queue->m_nItems) ? 0 : 1;
}



  
