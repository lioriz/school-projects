#include <stdio.h>/*printf*/
#include <unistd.h>/*getpid*/
#include <sys/types.h>/*ftok*/
#include <sys/ipc.h>/*ftok, message queue*/
#include <sys/msg.h>/*message queue*/

#include "log.h"
#include "UI.h"
#include "Insight.h"

#define FILE_NAME           "InsightMain.c"
#define CONFIG_FILE         "../log/config.txt"
    
int GetProjectId(int* _projectId, key_t* key)
{
    int msgid;

    do
    {
        printf("Please enter project id, the id number is a non zero integer different then 1.\n");

        fflush(stdout);

        scanf("%d", _projectId);

        if(*_projectId == 0 || *_projectId == 1)
        {
            printf("Invalid project id.\n");
            continue;
        }

        *key = ftok(FILE_NAME, *_projectId);

        msgid = msgget(*key, 0666 | IPC_CREAT | IPC_EXCL);

        if(msgid == -1)
        {
            perror("Project ID");
        }
        

    }while(*_projectId == 0 || *_projectId == 1);

    return msgid;
}


int main()
{
    int stat = 0, projectId, msgid;
    Insight* insight;
    Log_Stat logStat;
    key_t key;

    logStat = LogInit(CONFIG_FILE);

    if(LOG_SUCCESS == logStat)
    {
        ZLOG("Insight Main", LOG_TRACE, "Proccess %ld.", getpid());
        perror("Logger open.");
    }
    else
    {
        perror("Logger did not open.");
    }

    printf("\n\nHallo, Welcome to Insight.\n\n");
    
    while(stat != 1 && stat != 2)
    {
        printf("To create insight press 1.\n");
        printf("To connect to insight press 2.\n");

        fflush(stdout);

        scanf("%d", &stat);
    }


    if(stat == 1)
    {
        while(GetProjectId(&projectId, &key) == -1)
        {
            printf("Exist project id.\n");
        }

        insight = Insight_Create(projectId);

        Insight_Run(insight);

        Insight_Destroy(insight);

    }
    else if(stat == 2)
    {
        while((stat = GetProjectId(&projectId, &key)) != -1)
        {
            printf("Not exist project id.\n");
        }

        msgid = msgget(key, 0666 | IPC_CREAT);

        Insight_Connect(msgid);

    }

    LogClose();

    return 0;
}