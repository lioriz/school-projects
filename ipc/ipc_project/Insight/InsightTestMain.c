#include <stdlib.h>
#include <unistd.h> /*fork, printf*/
#include <sys/types.h>/*wait*/
#include <sys/wait.h>/*wait*/
#include <pthread.h>

#include "log.h"
#include "Message.h"
#include "Distributor.h"
#include "Reader.h"

#define IPC_FILE_NAME       "InsightTestMain.c"
#define IPC_PROJECT_ID      'A'
#define READER_PATH         "/home/lioriz/Desktop/work/ipc/ipc_project/Reader/ReaderMain.out"
#define NUM_OF_AGGREGATOR   1
#define CONFIG_FILE         "../log/config.txt"


static void argUpdate(char** _argvReader, char* _msqidString)
{
    _argvReader[0] = READER_PATH;
    _argvReader[1] = "-i";
    _argvReader[2] = _msqidString;
    _argvReader[3] = NULL;
}

typedef struct 
{
    Distributor*    m_dist;
}AddData;


void* Aggrigate(void* _aggData)
{
    AddData* aggData = (AddData*)_aggData;

    Distributor_Distribute(aggData->m_dist);

    return NULL;
}


int main()
{
    char* argvReader[16];
    char msqidString[16];
    int i;
    Log_Stat stat;
    Message* message;
    AddData aggData;   
    int msqid, proccessId;
    pthread_t *thread;

    stat = LogInit(CONFIG_FILE);

    if(LOG_SUCCESS == stat)
    {
        ZLOG("Insight", LOG_TRACE, "Proccess %ld.", getpid());
        perror("Logger open.");
    }
    else
    {
        perror("Logger did not open.");
    }

    message = Message_Create(IPC_FILE_NAME, IPC_PROJECT_ID);

    msqid = Message_GetID(message);

    sprintf(msqidString, "%d", msqid);

    argUpdate(argvReader, msqidString);

    aggData.m_dist = Distributor_Create(msqid, 1, NULL, NULL);

    proccessId = fork();

    if(0 == proccessId)
    {
        execv(READER_PATH, argvReader);
    }

    thread = (pthread_t*)malloc(NUM_OF_AGGREGATOR * sizeof(pthread_t));

    for(i = 0 ; i < NUM_OF_AGGREGATOR ; ++i)
    {
        pthread_create(&thread[i], NULL, Aggrigate, &aggData);
    }

    for(i = 0 ; i < NUM_OF_AGGREGATOR ; ++i)
    {
        pthread_join(thread[i], NULL);
    }

    wait(NULL);

    LogClose();

    return 0;
}