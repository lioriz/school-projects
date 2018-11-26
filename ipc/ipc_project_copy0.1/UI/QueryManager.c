#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <pthread.h>
#include <string.h>

#include "QueryManager.h"
#include "log.h"
#include "Message.h"
#include "ThreadVector.h"


#define MAGIC 0xffdd3eca63
#define NUM_OF_THREAD 5

#define IS_INVALID(Q) (((Q) == NULL) || (Q)->m_magic != MAGIC)


struct QueryM
{
    size_t      m_magic;
    int         m_msqid;
    SubDM*      m_subDM;
    ThreadV*    m_threadV;
};

typedef enum
{
    GET_SUB     = 'G',
    GET_ALL     = 'A',
    PAUSE       = 'P',
    RESUME      = 'R',
    SHUTDOWN    = 'S',
    EXIT        = 'X'
}Request;

typedef struct 
{
    char        m_searchKey[16];
    char        m_fileName[128];
    pthread_t*  m_thread;
    QueryM*     m_queryM;
    Msgbuf      m_msgOut;
}Context;



/******************
GetSubThread
*******************/
void* GetSubThread(void* _context)
{
    Context* context = (Context*)_context;
    int stat;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());

    context->m_msgOut.m_size = sprintf(context->m_msgOut.m_context, "Query \"Get Subscriber\" start");
    Message_Send(context->m_queryM->m_msqid, &(context->m_msgOut), 0);

    stat = SubDM_GetSubscriber(context->m_queryM->m_subDM, context->m_searchKey, context->m_fileName);

    if(0 == stat)
    {
        context->m_msgOut.m_size = sprintf(context->m_msgOut.m_context, "Query \"Get Subscriber\" done");
    }
    else
    {
        context->m_msgOut.m_size = sprintf(context->m_msgOut.m_context, "Query \"Get Subscriber\" Fail");
    }

    Message_Send(context->m_queryM->m_msqid, &(context->m_msgOut), 0);

    ThreadV_Stop(context->m_queryM->m_threadV, context->m_thread);
    
    free(context);

    ZLOG("UI", LOG_TRACE, "Proccess %ld, End.", getpid());

    return NULL;
}




/******************
GetSubFunc
*******************/
int GetSubFunc(QueryM* _queryM, Msgbuf _msgIn, long _UIChanel)
{
    Context* context;
    char *buff, *str;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());

    context = (Context*)malloc(sizeof(Context));

    str = _msgIn.m_context;

    ++str;

    buff = strtok (str, ",");
    strcpy(context->m_searchKey, buff);

    buff = strtok (NULL, ",");
    strcpy(context->m_fileName, buff);
    
    ThreadV_Start(_queryM->m_threadV, &(context->m_thread));

    context->m_queryM = _queryM;

    context->m_msgOut.m_chanel = _UIChanel;

    pthread_create(context->m_thread, NULL, GetSubThread, context);

    ZLOG("UI", LOG_TRACE, "Proccess %ld, End.", getpid());

    return 0;

}



/******************
GetAllSubThread
*******************/
void* GetAllSubThread(void* _context)
{
    Context* context = (Context*)_context;
    int stat;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    context->m_msgOut.m_size = sprintf(context->m_msgOut.m_context, "Query \"Get All Subscribers\" start");
    Message_Send(context->m_queryM->m_msqid, &(context->m_msgOut), 0);

    stat = SubDM_GetSubscriber(context->m_queryM->m_subDM, context->m_searchKey, context->m_fileName);

    if(0 == stat)
    {
        context->m_msgOut.m_size = sprintf(context->m_msgOut.m_context, "Query \"Get All Subscribers\" done");
    }
    else
    {
        context->m_msgOut.m_size = sprintf(context->m_msgOut.m_context, "Query \"Get All Subscribers\" Fail");
    }

    Message_Send(context->m_queryM->m_msqid, &(context->m_msgOut), 0);

    ThreadV_Stop(context->m_queryM->m_threadV, context->m_thread);
    
    free(context);

    ZLOG("UI", LOG_TRACE, "Proccess %ld, End.", getpid());

    return NULL;
}




/******************
GetAllSubFunc
*******************/
int GetAllSubFunc(QueryM* _queryM, Msgbuf _msgIn, long _UIChanel)
{
    Context* context;
    char* str;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());

    context = (Context*)malloc(sizeof(Context));

    str = _msgIn.m_context;

    ++str;

    strcpy(context->m_fileName, str);
    
    ThreadV_Start(_queryM->m_threadV, &(context->m_thread));

    context->m_queryM = _queryM;

    context->m_msgOut.m_chanel = _UIChanel;

    pthread_create(context->m_thread, NULL, GetSubThread, context);

    ZLOG("UI", LOG_TRACE, "Proccess %ld, End.", getpid());


    return 0;

}





/********************************************************************************************************************************/
/******************
QueryM_Create
*******************/
QueryM* QueryM_Create(int _msqid, SubDM* _subDM)
{
    QueryM *query;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if (NULL == _subDM || _msqid < 1)
    {
        ZLOG("UI", LOG_ERROR, "Proccess %ld, Uninitialize arguments.", getpid());
        return NULL;
    }

    query = (QueryM *)malloc(sizeof(QueryM));
    if (NULL == query)
    {
        ZLOG("UI", LOG_ERROR, "Proccess %ld, Query allocation fail.", getpid());
        return NULL;
    }

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Query allocation.", getpid());

    query->m_threadV = ThreadV_Create(NUM_OF_THREAD);
    if (NULL == query->m_threadV)
    {
        ZLOG("UI", LOG_ERROR, "Proccess %ld, ThreadV_Create fail.", getpid());
        return NULL;
    }
    query->m_subDM = _subDM;
    query->m_msqid = _msqid;
    query->m_magic = MAGIC;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, End.", getpid());

    return query;
}
/******************
QueryM_Destroy
*******************/
void QueryM_Destroy(QueryM *_queryM)
{
    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if (IS_INVALID(_queryM))
    {
        ZLOG("UI", LOG_ERROR, "Proccess %ld, Uninitialize arguments.", getpid());
        return;
    }

    ThreadV_Destroy(_queryM->m_threadV);
    _queryM->m_magic = 0;

    free(_queryM);

    ZLOG("UI", LOG_TRACE, "Proccess %ld, End.", getpid());

}

/******************
QueryM_Run
*******************/
int QueryM_Run(QueryM *_queryM, long _queryChanel, long _UIChanel)
{
    Msgbuf msgIn;
    int stat;

    ZLOG("UI", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if (IS_INVALID(_queryM))
    {
        ZLOG("UI", LOG_ERROR, "Proccess %ld, Uninitialize arguments.", getpid());
        return -1;
    }

    while (1)
    {
        stat = Message_Receive(_queryM->m_msqid, _queryChanel, &msgIn, 0);
        if (-1 == stat)
        {
            ZLOG("UI", LOG_ERROR, "Proccess %ld, Message_Receive fail.", getpid());
            continue;
        }
        else
        {
            ZLOG("UI", LOG_TRACE, "Proccess %ld, Message_Receive.", getpid());
        }

        switch(msgIn.m_context[0])
        {
            case GET_SUB:
                GetSubFunc(_queryM, msgIn, _UIChanel);
                break;
            case GET_ALL:
                GetAllSubFunc(_queryM, msgIn, _UIChanel);
                break;
            default:
                return -1;
        }
    }

    return 0;
}

