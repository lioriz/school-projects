#include <stdlib.h>
#include <string.h>

#include "Distributor.h"
#include "log.h"

#define MAGIC 0xffddeeca763
#define NUM_OF_ITERATION 1000

#define IS_INVALID(D) (((D) == NULL) || (D)->m_magic != MAGIC)

struct Distributor
{
    size_t      m_magic;
    long        m_chanel;       /*Message chanel to get cdr messages from reader*/
    SubDM*      m_subDM;        /*Subscriber Data Manager*/
    OpDM*       m_opDM;         /*Operator Data Manager*/
    int         m_messageId;    /*Message id*/
};

/************
Distributor_Create
************/
Distributor* Distributor_Create(int _messageId, long _chanel, SubDM* _subDM, OpDM* _opDM)
{
    Distributor* dist;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    dist = (Distributor*)malloc(sizeof(Distributor));

    if(NULL == dist)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Distributor allocation fail.", getpid());
        return NULL;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Distributor allocation.", getpid());

    dist->m_messageId   = _messageId;
    dist->m_chanel      = _chanel;
    dist->m_subDM       = _subDM;
    dist->m_opDM        = _opDM;
    dist->m_magic       = MAGIC;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return dist;
}

/************
Distributor_Destroy
************/
void Distributor_Destroy(Distributor* _distributor)
{
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_distributor))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Invalid distributor.", getpid());
        return;
    }

    _distributor->m_magic = 0;

    free(_distributor);

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
}

/************
Distributor_Distribute
************/
int Distributor_Distribute(Distributor* _distributor)
{
    int status;
    Msgbuf receive;
    void* data;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_distributor))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Invalid distributor.", getpid());
        return -1;
    }

    while(1)
    {
        status = Message_Receive(_distributor->m_messageId, _distributor->m_chanel, &receive, 0);

        if(0 == status)
        {
            ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Distributor Receive message.", getpid());
            
            data = malloc(receive.m_size);

            memcpy(data, receive.m_context, receive.m_size);

            SubDM_Upsert(_distributor->m_subDM, data);
            /*OpDM_Upsert(_distributor->m_subDM, data);*/

            ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Data upsert.", getpid());
        } 
        else
        {
            ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Distributor Receive message fail.", getpid());
        }
    }
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());

    return 0;
}
