#include <stdlib.h>
#include<pthread.h>

#include "mutex.h"

#define NUM_OF_MUTEX 30
#define MAGIC 0xdddaaabb

#define IS_INVALID(M) ((M) == NULL || (M)->m_magic != MAGIC)


struct Mutex
{
    pthread_mutex_t*    m_mutex;            /*array of mutex*/
    size_t              m_magic;             /*magic number*/
    int                 m_membersForMutex;  /*number of members for mutex*/
};


/*************
Mutex_Create
*************/
Mutex* Mutex_Create(size_t _capacity)
{
    Mutex* mutex = NULL;
    int i = 0, j = 0, status = 0;

    if(0 == _capacity)
    {
        return NULL;
    }

    mutex = (Mutex*)malloc(sizeof(Mutex));

    if(NULL == mutex)
    {
        return NULL;
    }

    mutex->m_mutex = (pthread_mutex_t*)malloc(NUM_OF_MUTEX * sizeof(pthread_mutex_t));
    
    if(NULL == mutex->m_mutex)
    {
        free(mutex);
        return NULL;
    }

    for(i = 0 ; i < NUM_OF_MUTEX ; ++i)
    {
        status = pthread_mutex_init(&(mutex->m_mutex[i]), NULL);

        if(status != 0)
        {
            for(j = i ; j >= 0 ; --j)
            {
                pthread_mutex_destroy(&(mutex->m_mutex[j]));
            }

            free(mutex->m_mutex);
            free(mutex);
            return NULL;
        }
    }

    if(_capacity < NUM_OF_MUTEX)
    {
        mutex->m_membersForMutex =  1;    
    }
    else
    {
        mutex->m_membersForMutex = _capacity / NUM_OF_MUTEX;

        if(_capacity % NUM_OF_MUTEX)
        {
            ++mutex->m_membersForMutex;
        }
    }
    
    mutex->m_magic = MAGIC;

    return mutex;
}

/*************
Mutex_Destroy
*************/
void Mutex_Destroy(Mutex* _mutex)
{
    int i = 0;

    if(IS_INVALID(_mutex))
    {
        return;
    }

    for(i = 0 ; i < NUM_OF_MUTEX ; ++i)
    {   
        pthread_mutex_destroy(&(_mutex->m_mutex[i]));
    }

    _mutex->m_magic = 0;

    free(_mutex->m_mutex);
    free(_mutex);
}

/*************
Mutex_Lock
*************/
int Mutex_Lock(Mutex* _mutex, size_t _index)
{
    int status = 0, mutexIndex = 0;

    if(IS_INVALID(_mutex))
    {
        return -1;
    }

    mutexIndex = _index / _mutex->m_membersForMutex;

    status = pthread_mutex_lock(&(_mutex->m_mutex[mutexIndex]));

    return status;
}

/*************
Mutex_Unlock
*************/
int Mutex_Unlock(Mutex* _mutex, size_t _index)
{
    int status = 0, mutexIndex = 0;

    if(IS_INVALID(_mutex))
    {
        return -1;
    }

    mutexIndex = _index / _mutex->m_membersForMutex;

    status = pthread_mutex_unlock(&(_mutex->m_mutex[mutexIndex]));

    return status;
}
