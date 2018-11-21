#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdlib.h>/*atol*/
#include <sys/types.h>/*getpid*/
#include <unistd.h>/*getpid, getopt*/

#include "log.h"
#include "Trigger.h"
#include "Reader.h"
#include "Parser.h"
#include "CDR.h"

#define FILE_NAME       "../Insight/mnt/cdr/cdr.cdr"
#define CONFIG_FILE     "../log/config.txt"
#define IPC_FILE_NAME    "ReaderMain.c"
#define IPC_PROJECT_ID  'A'


typedef struct
{
    char*           m_fileName;
    char*           m_logConfig;
    char*           m_ipcFileName;
    char            m_ipcProjId;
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
    _info->m_ipcFileName        = IPC_FILE_NAME;
    _info->m_ipcProjId          = IPC_PROJECT_ID;
    _info->m_messageChanel      = 1;
    _info->m_endChanel          = 1;

    while((opt = getopt(_argc, _argv, "f:l:p:n:i:c:e:")) != -1)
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
            case 'n':
                _info->m_ipcFileName = optarg;
                break;
            case 'i':
                _info->m_ipcProjId = optarg[0];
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
    Reader* reader;
    ReaderInfo info;

    ReaderInfoInit(argc, argv, &info);

    stat = LogInit(info.m_logConfig);

    if(LOG_SUCCESS == stat)
    {
        ZLOG("Reader", LOG_TRACE, "Proccess %ld.", getpid());
    }

    reader = Reader_Create(info.m_fileName, info.m_place, info.m_messageChanel, info.m_endChanel, info.m_ipcFileName, info.m_ipcProjId);

    Reader_Read(reader);

    Reader_Destroy(reader);

    LogClose();

    return 0;
}