#ifndef __BARRIER_H__
#define __BARRIER_H__

typedef struct
{
    pthread_cond_t  m_cond;
    pthread_mutex_t m_mutexBarr;
    size_t          m_magic;
    unsigned        m_members;
    unsigned        m_count;
    unsigned        m_countIn;
    unsigned        m_countOut;
    unsigned        m_groupToEnter;
    char            m_gateInIsFull;
    char            m_outFlag;
}Barrier;

int Barrier_Init(Barrier* _brr, const Barrier* _attr, unsigned _count);
int Barrier_Destroy(Barrier* _brr);
void* Barrier_Wait(Barrier* _brr, void* _doSomeThing(void*), void* _context);

#endif /*__BARRIER_H__*/