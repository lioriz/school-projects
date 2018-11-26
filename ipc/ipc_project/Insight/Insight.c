#include <stdlib.h>/*sprintf*/
#include <string.h>/*strtok*/
#include <stdlib.h>/*malloc*/
#include <unistd.h>/*getpid*/
#include <sys/types.h>/*ftok*/
#include <sys/ipc.h>/*ftok*/
#include <pthread.h>/*thread*/

       
#include "Insight.h"
#include "log.h"
#include "UI.h"
#include "Trigger.h"
#include "Distributor.h"
#include "SubDataManager.h"
#include "QueryManager.h"

#define MAGIC 0xffdde67eaa

#define FILE_NAME           "InsightMain.c"
#define TRIGGER_PROJECT_ID  1
#define CONFIG_FILE         "./TriggerConfigFile.txt"
#define NUM_OF_USERS        30
#define NUM_OF_AGG          4


#define IS_INVALID(I) (((I) == NULL) || (I)->m_magic != MAGIC)

static long s_UIChanelSend      = 1;
static long s_UIChanelReceive   = 2;
static long s_readerDistChanel  = 3;

struct Insight
{
    size_t          m_magic;
    Message*        m_messageUI;        /*Message for UI communication*/
    Message*        m_messageTrigger;   /*Message for Reader-Aggregator communication*/
    Trigger*        m_trigger;          /*Trigger*/
    SubDM*          m_subDM;            /*Subscriber data manager*/
}; 



typedef struct
{
    int         m_msqid;
    SubDM*      m_subDM;
    long        m_queryChanel;
    long        m_UIChanel;
    pthread_t*  m_thread;
} QueryContext;

typedef struct
{
    int         m_msqid;
    SubDM*      m_subDM;
    long        m_chanel;
} AggContext;


void* TriggerThread(void* _trigger)
{
    Trigger* trigger = (Trigger*)_trigger;

    Trigger_Run(trigger);

    return NULL;
}

void* AggreratorTread(void* _aggContext)
{
    AggContext* aggContext = (AggContext*)_aggContext;
    Distributor* dist;

    dist = Distributor_Create(aggContext->m_msqid, aggContext->m_chanel, aggContext->m_subDM, NULL);

    Distributor_Distribute(dist);

    Distributor_Destroy(dist);

    return NULL;
}

/****************
QueryThread
*****************/
void* QueryThread(void* _context)
{
    QueryContext* context = (QueryContext*)_context; 
    QueryM* queryM;
    
    queryM = QueryM_Create(context->m_msqid, context->m_subDM);

    QueryM_Run(queryM, context->m_queryChanel, context->m_UIChanel);
    
    QueryM_Destroy(queryM);

    free(context);

    return NULL;
}

/****************
QueryRunFunc
*****************/
int QueryRunFunc(int _msqid, SubDM* _subDM, long _queryChanel, long _UIChanel, pthread_t* _thread)
{
    QueryContext* context;

    context = (QueryContext*)malloc(sizeof(QueryContext));

    context->m_msqid = _msqid;
    context->m_subDM = _subDM;
    context->m_queryChanel = _queryChanel;
    context->m_UIChanel = _UIChanel;
    
    pthread_create(_thread, NULL, QueryThread, context);

    return 0;
}

/****************
FreeInsight
*****************/
void FreeInsight(Insight* _insight)
{
    if(_insight->m_messageUI)
    {
        Message_Destroy(_insight->m_messageUI);
    }
    if(_insight->m_messageTrigger)
    {
        Message_Destroy(_insight->m_messageTrigger);
    }
    if(_insight->m_trigger)
    {
        Trigger_Destroy(_insight->m_trigger);
    }
    if(_insight->m_subDM)
    {
        SubDM_Destroy(_insight->m_subDM);
    }

    _insight->m_magic = 0;

    free(_insight);
    
}

/***********************************************************************/
/****************
Insight_Create
*****************/
Insight* Insight_Create(int _projectId)
{
    Insight* insight;
    long readerTriggerEndChanel;
    int msgId;

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(TRIGGER_PROJECT_ID == _projectId)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Invalid project id.", getpid());
        return NULL;
    }

    insight = (Insight*)calloc(sizeof(Insight), 1);

    if(NULL == insight)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Insight allocation fail.", getpid());
        return NULL;
    }

    insight->m_messageUI = Message_Create(FILE_NAME, _projectId);
    if(NULL == insight->m_messageUI)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Message_Create fail.", getpid());
        free(insight);
        return NULL;
    }

    insight->m_messageTrigger = Message_Create(FILE_NAME, TRIGGER_PROJECT_ID);
    if(NULL == insight->m_messageTrigger)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Message_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    s_UIChanelSend = Message_GetChanel(insight->m_messageUI);
    s_UIChanelReceive = Message_GetChanel(insight->m_messageUI);
   
    s_readerDistChanel = Message_GetChanel(insight->m_messageTrigger);
    readerTriggerEndChanel = Message_GetChanel(insight->m_messageTrigger);
   
    msgId = Message_GetID(insight->m_messageTrigger);

    insight->m_trigger = Trigger_Create(CONFIG_FILE, s_readerDistChanel, readerTriggerEndChanel, msgId, 0);
    if(NULL == insight->m_trigger)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Trigger_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    insight->m_subDM = SubDM_Create();
    if(NULL == insight->m_subDM)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, SubDM_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    insight->m_magic = MAGIC;

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, End.", getpid());

    return insight;
}



/****************
Insight_Destroy
*****************/
void Insight_Destroy(Insight* _insight)
{
    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_insight))
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return;
    }

    FreeInsight(_insight);

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, End.", getpid());
}



/****************
Insight_Run
*****************/
int Insight_Run(Insight* _insight)
{
    Msgbuf msg;
    int msgid, stat, i, userCount = 0;
    long chanelQuery, chanelUI;
    pthread_t trigThread, aggTread[NUM_OF_AGG], userTread[NUM_OF_USERS];
    AggContext aggContext[NUM_OF_AGG];

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_insight))
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return -1;
    }

    msgid = Message_GetID(_insight->m_messageTrigger);

    pthread_create(&trigThread, NULL, TriggerThread, _insight->m_trigger);

    for(i = 0 ; i < NUM_OF_AGG ; ++i)
    {
        aggContext[i].m_msqid = msgid;
        aggContext[i].m_chanel = s_readerDistChanel;
        aggContext[i].m_subDM = _insight->m_subDM;
        pthread_create(&aggTread[i], NULL, AggreratorTread, &aggContext[i]);
    }

    msgid = Message_GetID(_insight->m_messageUI);
    
    while(userCount < NUM_OF_USERS)
    {
        stat = Message_Receive(msgid, s_UIChanelReceive, &msg, 0);
        if(-1 == stat)
        {
            ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Insight_Run Massage receive fail.", getpid());
            continue;
        }
        else
        {
            ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Insight_Run Massage receive.", getpid());
        }

        msg.m_chanel = s_UIChanelSend;

        chanelQuery = Message_GetChanel(_insight->m_messageUI);
        chanelUI = Message_GetChanel(_insight->m_messageUI);

        msg.m_size = sprintf(msg.m_context, "%ld,%ld", chanelQuery, chanelUI);

        stat = Message_Send(msgid, &msg, 0);
        if(-1 == stat)
        {
            ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Insight_Run Massage send fail.", getpid());
            continue;
        }
        else
        {
            ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Insight_Run Massage send.", getpid());
        }

        QueryRunFunc(msgid, _insight->m_subDM, chanelQuery, chanelUI, &(userTread[userCount]));
        ++userCount;
    }


    pthread_join(trigThread, NULL);

    for(i = 0 ; i < NUM_OF_AGG ; ++i)
    {
        pthread_join(aggTread[i], NULL);
    }

    for(i = 0 ; i < NUM_OF_USERS ; ++i)
    {
        pthread_join(userTread[i], NULL);
    }

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, End.", getpid());

    return 0;
}


/****************
insight_Connect
*****************/
int Insight_Connect(int _msgid)
{
    Msgbuf msg;
    long chanelQuery, chanelUI;
    UI* ui;
    int stat;
    char* buff;

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(_msgid < 1)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return -1;
    }

    msg.m_chanel = s_UIChanelReceive;
    msg.m_size = 0;

    stat = Message_Send(_msgid, &msg, 0);
    if(-1 == stat)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Insight_Connect Massage send fail.", getpid());
        return -1;
    }

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Insight_Connect Massage send.", getpid());

    Message_Receive(_msgid, s_UIChanelSend, &msg, 0);
    if(-1 == stat)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, Insight_Connect Massage receive fail.", getpid());
        return -1;
    }

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, Insight_Connect Massage receive.", getpid());

    buff = strtok (msg.m_context, ",");
    chanelQuery = atol(buff);

    buff = strtok (NULL, ",");
    chanelUI = atol(buff);
    
    ui = UI_Create(_msgid, chanelQuery, chanelUI);
    if(NULL == ui)
    {
        ZLOG("MainInsight", LOG_ERROR, "Proccess %ld, UI create fail.", getpid());
        return -1;
    }

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, UI create.", getpid());

    UI_Run(ui);
     
    UI_Destroy(ui);

    ZLOG("MainInsight", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}