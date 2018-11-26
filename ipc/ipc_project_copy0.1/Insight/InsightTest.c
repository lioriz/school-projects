#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif


#include <stdlib.h>
#include <unistd.h> /*fork, printf*/
#include <sys/types.h>/*wait*/
#include <sys/wait.h>/*wait*/
#include <pthread.h>

#include "log.h"
#include "Message.h"
#include "Distributor.h"
#include "Reader.h"
#include "mu_test.h"
#include "CDR.h"

#define FILE_NAME       "./mnt/cdr/cdr.cdr"
#define CONFIG_FILE     "../log/config.txt"
#define IPC_FILE_NAME   "InsightTest.c"
#define IPC_PROJECT_ID  'A'

typedef struct
{
    char*           m_fileName;
    char*           m_logConfig;
    int             m_msqid;
    long            m_place;
    unsigned long   m_messageChanel;
    unsigned long   m_endChanel;
}ReaderInfo;


static int ReaderInfoInit(const int _argc, char* const* _argv, ReaderInfo* _info)
{
    int opt = 0;
    
    _info->m_fileName           = FILE_NAME;
    _info->m_logConfig          = CONFIG_FILE;
    _info->m_place              = 0;
    _info->m_msqid              = 0;
    _info->m_messageChanel      = 1;
    _info->m_endChanel          = 2;

    while((opt = getopt(_argc, _argv, "f:l:p:i:c:e:")) != -1)
    {
        switch(opt)
        {
            case 'f':
                _info->m_fileName = optarg;
                break;
            case 'l':
                _info->m_logConfig = optarg;
                break;
            case 'p':
                _info->m_place = atol(optarg);
                break;
            case 'i':
                _info->m_msqid = atoi(optarg);
                break;
            case 'c':
                _info->m_messageChanel = atol(optarg);
                break;
            case 'e':
                _info->m_endChanel = atol(optarg);
                break;
        }
    }

    return 1;
}




/*********************/
/*normal_tests*/
/*********************/

UNIT(reader)
	
    Log_Stat stat;
    Reader* reader;
    ReaderInfo info;
    Message* message;
    int argc = 1;
    char* argv[2];

    ReaderInfoInit(argc, argv, &info);

    if(0 == info.m_msqid)
    {
        message = Message_Create(IPC_FILE_NAME, IPC_PROJECT_ID);

        info.m_msqid = Message_GetID(message);
    }

    stat = LogInit(info.m_logConfig);

    if(LOG_SUCCESS == stat)
    {
        ZLOG("Insight", LOG_TRACE, "Proccess %ld.", getpid());
        perror("Logger open.");
    }
    else
    {
        perror("Logger did not open.");
    }

    reader = Reader_Create(info.m_fileName, info.m_place, info.m_messageChanel, info.m_endChanel, info.m_msqid, NULL);

    Reader_Read(reader);

    Reader_Destroy(reader);

    LogClose();


END_UNIT

UNIT(distributer)

    Log_Stat stat;
    Message* message;
    Distributor* dist;
    SubDM* subDM; 
    int msqid;
    size_t status;  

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

    subDM = SubDM_Create();

    dist = Distributor_Create(msqid, 1, subDM, NULL);

    Distributor_Distribute(dist);/*TODO fix dist loop*/

    status = SubDM_GetSubscriber(subDM, "363839097649373", "../report/SubReport.report");
    if(-1 == status)
    {
        perror("SubDM_GetSubscriber Fail");
    }

    status = SubDM_GetAllSubscribers(subDM, "../report/AllSubReport.report");
    if(-1 == status)
    {
        perror("SubDM_GetAllSubscribers Fail");
    }

    status = SubDM_ExtractAllSubscribers(subDM, "../report/ExtractAllSubReport.report");
    if(-1 == status)
    {
        perror("SubDM_ExtractAllSubscribers Fail");
    }

    SubDM_Destroy(subDM);

    Distributor_Destroy(dist);

    LogClose();


END_UNIT

TEST_SUITE(framework test)

	TEST(reader)
    TEST(distributer)

END_SUITE
