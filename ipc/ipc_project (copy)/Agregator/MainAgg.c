#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>/*getpid*/
#include <unistd.h>/*getpid, getopt*/

#include "SubDataObject.h"
#include "Distributor.h"
#include "SubContainer.h"
#include "SubDataManager.h"
#include "Message.h"
#include "log.h"


#define FILE_NAME       "../Insight/mnt/cdr/cdr.cdr"
#define CONFIG_FILE     "../log/config.txt"
#define IPC_FILE_NAME    "MainAgg.c"
#define IPC_PROJECT_ID  'A'


typedef struct
{
    char*           m_logConfig;
    int             m_msqid;
    unsigned long   m_messageChanel;
    unsigned long   m_endChanel;
}DistributerInfo;


static int DistributerInfoInit(const int _argc, char* const* _argv, DistributerInfo* _info)
{
    int opt = 0;
    
    _info->m_logConfig          = CONFIG_FILE;
    _info->m_msqid              = 0;
    _info->m_messageChanel      = 1;
    _info->m_endChanel          = 2;

    while((opt = getopt(_argc, _argv, "l:i:c:e:")) != -1)
    {
        switch(opt)
        {
            case 'l':
                _info->m_logConfig = optarg;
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


int main(int argc, char* argv[])
{
    Log_Stat stat;
    Distributor* dist;
    DistributerInfo info;
    Message* message;

    DistributerInfoInit(argc, argv, &info);

    if(0 == info.m_msqid)
    {
        message = Message_Create(IPC_FILE_NAME, IPC_PROJECT_ID);

        info.m_msqid = Message_GetID(message);
    }

    stat = LogInit(info.m_logConfig);

    if(LOG_SUCCESS == stat)
    {
        ZLOG("Aggrigator", LOG_TRACE, "Proccess %ld.", getpid());
    }
    else
    {
        perror("Logger did not open.");
    }

    dist = Distributor_Create(info.m_msqid, info.m_messageChanel, NULL, NULL);
    
    Distributor_Distribute(dist);

    Distributor_Destroy(dist);


    LogClose();

    return 0;
}