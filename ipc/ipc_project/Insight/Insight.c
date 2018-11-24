#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "Insight.h"
#include "log.h"
#include "UI.h"
#include "Trigger.h"
#include "Distributer.h"
#include "SubDM.h"
#include "UI.h"

#define MAGIC 0xffdde67eaa

#define FILE_NAME   "InsightMain.c"
#define CONFIG_FILE "./TriggerConfigFile.txt"

#define IS_INVALID(I) (((I) == NULL) || (I)->m_magic != MAGIC)

long g_UIChanelSend;
long g_UIChanelReceive;

struct Insight
{
    size_t          m_magic;
    Message*        m_message;
    Trigger*        m_trigger;
    SubDM*          m_subDM;
    Distributor*    m_dist;
    QueryM*         m_queryM;
}; 

void FreeInsight(Insight* _insight)
{
    if(_insight->m_message)
    {
        Message_Destroy(_insight->m_message);
    }
    if(_insight->m_trigger)
    {
        Trigger_Destroy(_insight->m_trigger);
    }
    if(_insight->m_subDM)
    {
        SubDM_Destroy(_insight->m_subDM);
    }
    if(_insight->m_dist)
    {
        Distributor_Destroy(_insight->m_dist);
    }
    if(_insight->m_queryM)
    {
        QueryM_Destroy(_insight->m_queryM);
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
    long readerDistChanel, readerTriggerEndChanel, insightUiChanel;
    int msgId;

    ZLOG("Insight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    insight = (Insight*)calloc(sizeof(Insight), 1);

    if(NULL == insight)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, Insight allocation fail.", getpid());
        return NULL;
    }

    insight->m_message = Message_Create(FILE_NAME, _projectId);
    if(NULL == insight->m_message)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, Message_Create fail.", getpid());
        free(insight);
        return NULL;
    }

    g_UIChanelReceive = Message_GetChanel(insight->m_message);
    g_UIChanelSend = Message_GetChanel(insight->m_message);
   
    readerDistChanel = Message_GetChanel(insight->m_message);
    readerTriggerEndChanel = Message_GetChanel(insight->m_message);
   
    msgId = Message_GetID(insight->m_message);

    insight->m_trigger = Trigger_Create(CONFIG_FILE, readerDistChanel, readerTriggerEndChanel, msgId, 0);
    if(NULL == insight->m_trigger)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, Trigger_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    insight->m_subDM = SubDM_Create();
    if(NULL == insight->m_subDM)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, SubDM_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    insight->m_dist = Distributor_Create(msgId, readerDistChanel, insight->m_subDM, NULL);    
    if(NULL == insight->m_dist)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, Distributor_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    insight->m_queryM = QueryM_Create(msgId, insight->m_subDM);    
    if(NULL == insight->m_queryM)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, QueryM_Create fail.", getpid());
        FreeInsight(insight);
        return NULL;
    }

    ZLOG("Insight", LOG_TRACE, "Proccess %ld, End.", getpid());

    return insight;
}



/****************
Insight_Destroy
*****************/
void Insight_Destroy(Insight* _insight)
{
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_insight))
    {
        return;
    }

    FreeInsight(_insight);

    ZLOG("Insight", LOG_TRACE, "Proccess %ld, End.", getpid());
}


/****************
Insight_Run
*****************/
int Insight_Run(Insight* _insight, int _projectId)
{
    Msgbuf msg;
    int msgid;

    msgid = Message_GetID(_insight->m_message);
    while(1)
    {
        Message_Receive(msgid, g_UIChanelReceive, &msg, 0);

        msg.m_chanel = g_UIChanelSend;
        msg.m_size = sprintf(msg.m_context, "%ld", Message_GetChanel(_insight->m_message));

        Message_Send(msgid, &msg, 0);
    }

}




/****************
insight_Conect
*****************/
int Insight_Conect(int _projectId);