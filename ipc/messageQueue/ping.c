#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf*/
#include <stdlib.h>/*exit*/
#include <errno.h>/*peror*/
#include <string.h>/*strlen*/
#include <sys/types.h>/*msg func*/
#include <sys/ipc.h>/*msg func*/
#include <sys/msg.h>/*msg func*/
#include <unistd.h>/*getpid*/

#include "PingPong.h"

#define PRINT(I) (I).m_verbose

static int MsgInit(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_fileName = DEFULT_FILE_NAME;
    _info->m_nOfMessage = 20;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;
    _info->m_create = 1;
    _info->m_delete = 1;
    _info->m_eofMessage = 0;

    while((opt = getopt(_argc, _argv, "vcdf:n:es:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 'f':
                _info->m_fileName = optarg;
                break;
            case 's':
                _info->m_simulation = atoi(optarg) * 1000;
                break;
            case 'c':
                _info->m_create = 1;
                break;
            case 'd':
                _info->m_delete = 1;
                break;
            case 'n':
                _info->m_nOfMessage = atoi(optarg);
                break;
            case 'e':
                _info->m_eofMessage = 1;
                break;
            default:
                printf("Usage: %s, -v -f[name of file] -s[work simulation [mSec]], -c[create file], -d[delete] -n[# of writes], -e[change eof channel]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, file name is %s, the work simulation is %d mSec, create %d, delete %d, number of writes %d, change eof channel %d\n", _info->m_verbose, _info->m_fileName, _info->m_simulation / 1000, _info->m_create, _info->m_delete, _info->m_nOfMessage, _info->m_eofMessage);

    return 1;

}

int main(int argc, char* argv[])
{
    My_msgbuf buf;
    Info info;
    int msqid, i, len, create = 0, count = 0;
    key_t key;

    MsgInit(argc, argv, &info);

    if(PRINT(info))
    {
        printf("Ping pid %d     init\n", getpid());
    }

    if ((key = ftok(info.m_fileName, 'A')) == -1) {
        perror("ftok");
        exit(1);
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     key create: %d\n", getpid(), key);
    }

    create = (info.m_create) ? IPC_CREAT : 0;

    if ((msqid = msgget(key, 0644 | create)) == -1) {
        perror("msgget");
        exit(1);
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     message queue create, msqid: %d\n", getpid(), msqid);
    }
    
    buf.m_type = PING_CHANNEL;

    for(i = 0 ; i < info.m_nOfMessage ; ++i)
    {
        sprintf(buf.m_text, "%d %s %d", getpid(), PING_MESSAGE, i + 1);
        
        len = strlen(buf.m_text);

        /* ditch newline at end, if it exists */
        if (buf.m_text[len-1] == '\n') 
        {
            buf.m_text[len-1] = '\0';
        }

        if (msgsnd(msqid, &buf, len+1, 0) == -1)/* +1 for '\0' */
        {
            perror("msgsnd");
        } 

        if(PRINT(info))
        {
            printf("Ping Send:  %s\n", buf.m_text);
        }

        usleep(info.m_simulation);
        ++count;
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     send %d messages\n", getpid(), count);
    }

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     message queue was delited\n", getpid());
    }

    return 0;
}