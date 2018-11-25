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
    long        m_queryChanel;
    long        m_myChanel;
    int         m_msqid;
};

/*************************  
QueryHandler
**************************/
int QueryHandler(UI* _ui)
{
    char MSISDN[16], fileName[128];
    int msisdnNum, choice;
    Msgbuf msg;

    printf("You chose Quary.\n");
    printf("Please enter user MSISDN (max 15 digits).\n");

    fflush(stdout);

    scanf("%d", &msisdnNum);

    snprintf(MSISDN, 15, "%d", msisdnNum);
    
    printf("Please enter report file name (max 127 letters), the path(../report/) and the type(.queryReport), will be complete automaticaly.\n");

    fflush(stdout);

    scanf("%127s", fileName);

    msg.m_size =sprintf(msg.m_context, "G%s,%s", MSISDN, fileName);
    msg.m_chanel = _ui->m_queryChanel;

    Message_Send(_ui->m_msqid, &msg, 0);

    Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);

    printf("Message receive: \"%s\".\n", msg.m_context);
    printf("To wait for the Query to be complete press 1, or any other key to continue.\n");

    fflush(stdout);

    scanf("%d", &choice);

    if(choice != 1)
    {
        return 0;
    }

    Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);

    printf("Message receive: \"%s\".\n", msg.m_context);

    return 0;

}


/*************************  
ReportHandler
**************************/
int ReportHandler(UI* _ui)
{
    char fileName[128];
    int choice;
    Msgbuf msg;

    printf("You chose All subscriber Report.\n");

    fflush(stdout);

    printf("Please enter report file name (max 127 letters), the path(../report/) and the type(.queryReport), will be complete automaticaly.\n");

    fflush(stdout);

    scanf("%127s", fileName);

    msg.m_size = sprintf(msg.m_context, "A%s", fileName);
    msg.m_chanel = _ui->m_queryChanel;

    Message_Send(_ui->m_msqid, &msg, 0);

    Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);

    printf("Message receive: \"%s\".\n", msg.m_context);
    printf("To wait for the Query to be complete press 1, or any other key to continue.\n");

    fflush(stdout);

    scanf("%d", &choice);

    if(choice != 1)
    {
        return 0;
    }

    Message_Receive(_ui->m_msqid, _ui->m_myChanel, &msg, 0);

    printf("Message receive: \"%s\".\n", msg.m_context);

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
        printf("Please choose an action:.\n");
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
