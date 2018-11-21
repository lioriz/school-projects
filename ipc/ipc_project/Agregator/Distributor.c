#include <stdlib.h>

#include "Distributor.h"
#include "log.h"
#define MAGIC 0xffddeeca763

#define IS_INVALID(D) (((D) == NULL) || (D)->m_magic != MAGIC)

struct Distributor
{
    size_t      m_magic;
    Message*    m_message;
    long        m_chanel;
    SubDM*      m_subDM;
    OpDM*       m_opDM;
};

/************
Distributor_Create
************/
Distributor* Distributor_Create(Message* _message, long _chanel, SubDM* _subDM, OpDM* _opDM)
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

    dist->m_message = _message;
    dist->m_chanel  = _chanel;
    dist->m_subDM   = _subDM;
    dist->m_opDM    = _opDM;
    dist->m_magic   = MAGIC;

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
    Msgbuf 

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_distributor))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Invalid distributor.", getpid());
        return -1;
    }

    while(1)
    {
        status = Message_Receive(_distributor->m_message, _distributor->m_chanel,) 
    }

/*TODO
    Add stop condition 
*/
}
