#include <pthread.h>/*cond*/
#include <stdio.h>/*printf*/

#include "barrier.h"

#define MAGIC 0xddeeff7653
#define IS_VALID(B) ((B) != NULL || (B)->m_magic == MAGIC) 
/****************
GateWaitIn
*****************/

int GateWaitIn(Barrier* _barr)
{
    int iD = 0;

    pthread_mutex_lock(&(_barr->m_mutexBarr));

    iD = _barr->m_members++;


    while((iD / _barr->m_count) != _barr->m_groupToEnter)
    {
        pthread_cond_wait(&(_barr->m_cond), &(_barr->m_mutexBarr));
    }
   /* 
    printf("\nid is %d, group to enter is %d\n\n", iD, _barr->m_groupToEnter);
*/
    ++_barr->m_countIn;

    while(_barr->m_gateInIsFull && _barr->m_countIn < _barr->m_count)
    { 
        pthread_cond_wait(&(_barr->m_cond), &(_barr->m_mutexBarr));
    }

    _barr->m_gateInIsFull = 0;

    if(_barr->m_countIn == _barr->m_count)
    {
        pthread_cond_broadcast(&(_barr->m_cond));
    }

    --_barr->m_countIn;

    pthread_mutex_unlock(&(_barr->m_mutexBarr));

    return 0;
}

/****************
GateWaitOut
*****************/
int GateWaitOut(Barrier* _barr)
{
    pthread_mutex_lock(&(_barr->m_mutexBarr));

    ++_barr->m_countOut;

    while(_barr->m_outFlag && _barr->m_countOut < _barr->m_count)
    { 
        pthread_cond_wait(&(_barr->m_cond), &(_barr->m_mutexBarr));
    }

    if(_barr->m_countOut == _barr->m_count)
    {
        _barr->m_outFlag = 0;
        pthread_cond_broadcast(&(_barr->m_cond));
    }

    --_barr->m_countOut;

    if(_barr->m_countOut == 0)
    {
        _barr->m_outFlag = 1;
        _barr->m_gateInIsFull = 1;
        ++_barr->m_groupToEnter;
        pthread_cond_broadcast(&(_barr->m_cond));
    }

    pthread_mutex_unlock(&(_barr->m_mutexBarr));

    return 0;
}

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
    _brr->m_members = 0;
    _brr->m_countIn = 0;
    _brr->m_countOut = 0;
    _brr->m_groupToEnter = 0;
    _brr->m_gateInIsFull = 1;
    _brr->m_outFlag = 1;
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
void* Barrier_Wait(Barrier* _barr, void* _doSomeThing(void*), void* _context)
{
    void* returnValue;

    GateWaitIn(_barr);

    if(_doSomeThing)
    {
        returnValue = _doSomeThing(_context);
    }

    GateWaitOut(_barr);

    return returnValue;
}
