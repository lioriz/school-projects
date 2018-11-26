#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "UI.h"
#include "Message.h"
#include "log.h"

#define MAGIC 0xffde67eaa

#define IS_INVALID(U) (((U) == NULL) || (U)->m_magic != MAGIC)


struct UI
{
    size_t      m_magic;
    long        m_queryChanel;      /*Chanel to send message to the query manager*/
    long        m_myChanel;         /*Chanel to receive message from the query manager*/
    int         m_msqid;            /*message id*/
};

/*************************  
QueryHandler
**************************/
int QueryHandler(UI* _ui)
{
    char MSISDN[16], fileName[128];
    int msisdnNum, stat;
    Msgbuf msg;

    printf("You chose Quary.\n");
    printf("Please enter user MSISDN (max 15 digits).\n");

    fflush(stdout);

    scanf("%d", &msisdnNum);

    snprintf(MSISDN, 15, "%d", msisdnNum);
    
    printf("Please enter report file name (max 127 letters), the path(../report/) and the type(.queryReport), will be complete automaticaly.\n");

    fflush(stdout);

    scanf("%127s", fileName);

    msg.m_size =sprintf(msg.m_context, "G%s,../report/%s.queryReport", MSISDN, fileName);
    msg.m_chanel = _ui->m_queryChanel;

    stat = Message_Send(_ui->m_msqid, &msg, 0);
    if(stat != 0)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI Query send message fail.", getpid());
        perror("Message_Send");
    }
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI Query send message.", getpid());

    stat = Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);
    if(stat != 0)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI Query receive message fail.", getpid());
        perror("Message_Receive");
    }
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI Query receive message.", getpid());

    printf("Message receive: \"%s\".\n", msg.m_context);

    stat = Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);
    if(stat != 0)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI Query receive message fail.", getpid());
        perror("Message_Receive");
    }
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI Query receive message.", getpid());

    printf("Message receive: \"%s\".\n\n", msg.m_context);

    return 0;

}


/*************************  
ReportHandler
**************************/
int ReportHandler(UI* _ui)
{
    char fileName[128];
    Msgbuf msg;
    int stat;

    printf("You chose All subscriber Report.\n");

    fflush(stdout);

    printf("Please enter report file name (max 127 letters), the path(../report/) and the type(.queryReport), will be complete automaticaly.\n");

    fflush(stdout);

    scanf("%127s", fileName);

    msg.m_size = sprintf(msg.m_context, "A../report/%s.queryReport", fileName);
    msg.m_chanel = _ui->m_queryChanel;

    stat = Message_Send(_ui->m_msqid, &msg, 0);
    if(stat != 0)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI Report send message fail.", getpid());
        perror("Message_Send");
    }
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI Report send message.", getpid());

    stat = Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);
    if(stat != 0)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI Report receive message fail.", getpid());
        perror("Message_Receive");
    }
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI Report receive message.", getpid());

    printf("Message receive: \"%s\".\n", msg.m_context);

    stat = Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);
    if(stat != 0)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI Report receive message fail.", getpid());
        perror("Message_Receive");
    }
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI Report receive message.", getpid());

    printf("Message receive: \"%s\".\n\n", msg.m_context);

    return 0;

}
            

/***********************************************************************/

/*************************  
UI_Create
**************************/
UI* UI_Create(int _msgid, long _queryChanel, long _myChanel)
{
    UI* ui;
    
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(_myChanel < 1 || _queryChanel < 1 || _msgid < 1)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return NULL;
    }
    
    ui = (UI*)malloc(sizeof(UI));

    if(NULL == ui)
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, UI alloction fail.", getpid());
        return NULL;
    }

    ZLOG("Insight", LOG_TRACE, "Proccess %ld, UI alloction.", getpid());

    ui->m_myChanel = _myChanel;
    ui->m_queryChanel = _queryChanel;
    ui->m_msqid = _msgid;

    ui->m_magic = MAGIC;
        
    return ui;
}

/*************************  
UI_Destroy
**************************/
void UI_Destroy(UI* _ui)
{
    ZLOG("Insight", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_ui))
    {
        ZLOG("Insight", LOG_ERROR, "Proccess %ld, Uninitalized argument.", getpid());
        return;
    }

    _ui->m_magic = 0;
    
    free(_ui);

    ZLOG("Insight", LOG_TRACE, "Proccess %ld, End.", getpid());
}

/*************************  
UI_Run
**************************/
int UI_Run(UI* _ui)
{
    int choice = 0;
    while(1)
    {
        printf("\nPlease choose an action:.\n");
        printf("For Query please press 1.\n");
        printf("For Subscriber Report please press 2.\n");
        printf("To Exit please press 3.\n");

        fflush(stdout);

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                QueryHandler(_ui);
                break;
            case 2:
                ReportHandler(_ui);
                break;
            case 3:
                printf("Goodbye.\n");
                return 0;
            default:
                printf("You pressed %d.\n", choice);
                printf("Invalid input.\n");
                break;
            
        }

    }

    return 0;
}
