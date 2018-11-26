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
#define READER_PATH         "../Reader/ReaderMain.out"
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

void* Report(void* _subDM)
{
    int status;

    SubDM* subDM = (SubDM*)_subDM;
    
    status = SubDM_GetSubscriber(subDM, "363839097649373", "../report/SubReport.report");
    if(-1 == status)
    {
        perror("SubDM_GetSubscriber");
    }

    status = SubDM_GetAllSubscribers(subDM, "../report/AllSubReport.report");
    if(-1 == status)
    {
        perror("SubDM_GetAllSubscribers");
    }

    status = SubDM_ExtractAllSubscribers(subDM, "../report/ExtractAllSubReport.report");
    if(-1 == status)
    {
        perror("SubDM_ExtractAllSubscribers");
    }

    return NULL;
}


int main()
{
    char* argvReader[16];
    char msqidString[16];
    Log_Stat stat;
    Message* message;
    int msqid, proccessId;
    AddData aggData;
    SubDM* subDM;   
    int i;
    pthread_t *thread;
    pthread_t uIthread;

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

    subDM = SubDM_Create();

    aggData.m_dist = Distributor_Create(msqid, 1, subDM, NULL);

    proccessId = fork();

    if(0 == proccessId)
    {
        execv(READER_PATH, argvReader);
        return 0;
    }

    thread = (pthread_t*)malloc(NUM_OF_AGGREGATOR * sizeof(pthread_t));

    for(i = 0 ; i < NUM_OF_AGGREGATOR ; ++i)
    {
        pthread_create(&thread[i], NULL, Aggrigate, &aggData);
    }

    sleep(2);

    pthread_create(&uIthread, NULL, Report, subDM);

    perror("pthread_create UI");

    pthread_join(uIthread, NULL);

    for(i = 0 ; i < NUM_OF_AGGREGATOR ; ++i)
    {
        pthread_join(thread[i], NULL);
    }

    wait(NULL);

    LogClose();

    return 0;
}