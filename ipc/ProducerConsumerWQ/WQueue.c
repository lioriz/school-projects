#include <stdio.h>/*perror*/
#include <stdlib.h>/*malloc*/
#include <semaphore.h>/*sem_init*/
#include <pthread.h>/*mutex*/

#include "Queue.h"

#define MAGIC 0xdeadbeef01
#define IS_INVALID(V) ((V) == NULL || (V)->m_magic != MAGIC)


typedef enum
{
    EMPTY_SEM = 0,
    FULL_SEM,
    SEM_NUM
}Sem;

struct Queue
{
    size_t	m_magic;
    void**	m_items;
    size_t  m_size;
    size_t  m_head;    /* Index of head */
    size_t  m_tail;    /* Index of tail */
    size_t  m_nItems;
    sem_t	m_semaphore[SEM_NUM];
	pthread_mutex_t m_mutex;
};


/***************
SemaphoreCreate
****************/
int SemaphoreCreate(sem_t* _sem, size_t _sizeOfQueue)
{
    int status = 0;
	
	status = sem_init(&_sem[EMPTY_SEM], 0, _sizeOfQueue);
	if(status != 0)
    {
        perror("sem_init");
        return 0;
    }

	status = sem_init(&_sem[FULL_SEM], 0, 0);

    if(status != 0)
    {
        perror("sem_init");
        return 0;
    }

    return 1;
}

/***************
SemaphoreDestroy
****************/
int SemaphoreDestroy(sem_t* _sem)
{
    if(sem_destroy(&_sem[EMPTY_SEM]) != 0)
    {
        perror("sem_destroy");
        return 0;
    }

    if(sem_destroy(&_sem[FULL_SEM]) != 0)
    {
        perror("sem_destroy");
        return 0;
    }

    return 1;
}

/***************
QueueCreate
****************/
Queue* QueueCreate(size_t _size)
{
	Queue* queue = NULL;
	pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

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
	
	if(!SemaphoreCreate(queue->m_semaphore, _size))
	{
		free(queue->m_items);
		free(queue);
		return NULL;
	}

	queue->m_size = _size;
	queue->m_head = 0;
	queue->m_tail = 0;
	queue->m_nItems = 0;
	queue->m_mutex = mutex; 
	queue->m_magic = MAGIC;
	return queue;
}

/***************
QueueDestroy
****************/
void   QueueDestroy(Queue *_queue, DeleteFunc _delete)
{
	if(!IS_INVALID(_queue))
	{
		QueueForEach(_queue, _delete);

		SemaphoreDestroy(_queue->m_semaphore);
	    pthread_mutex_destroy(&(_queue->m_mutex));

		free(_queue->m_items);
		_queue->m_magic = 0;
		
		free(_queue);
	}
}

/***************
QueueInsert
****************/
ADTErr QueueInsert(Queue *_queue, void*  _item)
{
	int status = 0;
	
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}

	status = sem_wait(&(_queue->m_semaphore[EMPTY_SEM]));

	if(status != 0)
	{
		perror("sem_wait");
		return ERR_IPC_FAIL;
	}

	status = pthread_mutex_lock(&(_queue->m_mutex));    

	if(status != 0)
	{
		perror("pthread_mutex_lock");
		return ERR_IPC_FAIL;
	}

	_queue->m_items[_queue->m_tail] = _item;
	_queue->m_tail = (_queue->m_tail + 1) % (_queue->m_size); 
	++ _queue->m_nItems;
	
	status = pthread_mutex_unlock(&(_queue->m_mutex));    

	if(status != 0)
	{
		perror("pthread_mutex_unlock");
		return ERR_IPC_FAIL;
	}

	status = sem_post(&(_queue->m_semaphore[FULL_SEM]));

	if(status != 0)
	{
		perror("sem_post");
		return ERR_IPC_FAIL;
	}
	
	return ERR_OK;
}

/***************
QueueRemove
****************/
ADTErr QueueRemove(Queue *_queue, void** _item)
{
	int status = 0;
	
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}
	
	status = sem_wait(&(_queue->m_semaphore[FULL_SEM]));

	if(status != 0)
	{
		perror("sem_wait");
		return ERR_IPC_FAIL;
	}

	status = pthread_mutex_lock(&(_queue->m_mutex));    

	if(status != 0)
	{
		perror("pthread_mutex_lock");
		return ERR_IPC_FAIL;
	}
	
	*_item = _queue->m_items[_queue->m_head];
	_queue->m_head = (_queue->m_head + 1) % (_queue->m_size);
	-- _queue->m_nItems;
	
	status = pthread_mutex_unlock(&(_queue->m_mutex));    

	if(status != 0)
	{
		perror("pthread_mutex_unlock");
		return ERR_IPC_FAIL;
	}

	status = sem_post(&(_queue->m_semaphore[EMPTY_SEM]));

	if(status != 0)
	{
		perror("sem_post");
		return ERR_IPC_FAIL;
	}

	return ERR_OK;	
}

/***************
QueueIsEmpty
****************/
int QueueIsEmpty(const Queue *_queue)
{
	if(IS_INVALID(_queue))
	{
		return ERR_NOT_INITIALIZED;
	}

	return (_queue->m_nItems) ? 0 : 1;
}

/***************
QueueForEach
****************/
void QueueForEach(const Queue *_queue, ActionFunc _action)
{
	size_t i;
	for(i=_queue->m_head ; i < _queue->m_tail ; ++i)
	{
		_action(_queue->m_items[i]);
	}
}

  
