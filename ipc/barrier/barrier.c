#include <pthread.h>/*cond*/

#include "barrier.h"

#define MAGIC 0xddeeff7653
#define IS_VALID(B) ((B) != NULL || (B)->m_magic == MAGIC) 

/****************
Barrier_Init
*****************/
int Barrier_Init(Barrier* _brr, const Barrier* _attr, unsigned _count)
{
    int status = 0;

    if(_attr == NULL)
    {
        status = pthread_cond_init(&(_brr->m_cond), NULL);

        if(status != 0)
        {
            return status;
        }
        
        status = pthread_mutex_init(&(_brr->m_mutexBarr), NULL);

        if(status != 0)
        {
            return status;
        }
    }
    else
    {
        status = pthread_cond_init(&(_brr->m_cond), NULL);

        if(status != 0)
        {
            return status;
        }
        
        status = pthread_mutex_init(&(_brr->m_mutexBarr), NULL);

        if(status != 0)
        {
            return status;
        }
    }

    _brr->m_count = _count;
    _brr->m_wait = 0;
    _brr->m_magic = MAGIC;

    return status;
}

/****************
Barrier_Destroy
*****************/
int Barrier_Destroy(Barrier* _barr)
{
    int status = 0;

    status = pthread_cond_destroy(&(_barr->m_cond));

    if(status != 0)
    {
        return status;
    }

    status = pthread_mutex_destroy(&(_barr->m_mutexBarr));

    if(status != 0)
    {
        return status;
    }

    _barr->m_magic = 0;

    return status;
}

/****************
Barrier_Wait
*****************/
int Barrier_Wait(Barrier* _barr)
{
    int status = 0;
    
    if(!IS_VALID(_barr)) 
    {
        return -1;
    }

    status = pthread_mutex_lock(&(_barr->m_mutexBarr));

    if(status != 0)
    {
        return status;
    }

    ++_barr->m_wait;

    pthread_cond_broadcast(&(_barr->m_cond));

    while(_barr->m_wait % _barr->m_count)
    {
        pthread_cond_wait(&(_barr->m_cond), &(_barr->m_mutexBarr));
    }

    pthread_mutex_unlock(&(_barr->m_mutexBarr));

    return status;
}
