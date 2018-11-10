#ifndef __BARRIER_H__
#define __BARRIER_H__

typedef struct
{
    pthread_cond_t  m_cond;
    pthread_mutex_t m_mutexBarr;
    size_t          m_magic;
    unsigned        m_count;
    unsigned        m_wait;
}Barrier;

int Barrier_Init(Barrier* _brr, const Barrier* _attr, unsigned _count);
int Barrier_Destroy(Barrier* _brr);
int Barrier_Wait(Barrier* _brr);

#endif /*__BARRIER_H__*/