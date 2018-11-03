#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <string.h>/*strlen*/
#include <sys/types.h>/*msg_func, ftok, semctl, semop, semget*/
#include <sys/ipc.h>/*msg_func, ftok, semctl, semop, semget*/
#include <sys/msg.h>/*msg_func*/
#include <sys/sem.h>/*semctl, semop, semget*/
#include <unistd.h>/*getopt, getpid*/

#include "PingPong.h"

#define PRINT(I) (I).m_verbose

static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_fileName = DEFULT_FILE_NAME;
    _info->m_nOfMessage = 10;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;
    _info->m_create = 0;
    _info->m_delete = 0;

    while((opt = getopt(_argc, _argv, "vcdf:n:s:")) != -1)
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
            default:
                printf("Usage: %s, -v -f[name of file] -s[work simulation [mSec]], -c[create file], -n[# of writes], -d[delete]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, file name is %s, the work simulation is %d mSec, create %d, delete %d, number of writes %d\n", _info->m_verbose, _info->m_fileName, _info->m_simulation / 1000, _info->m_create, _info->m_delete, _info->m_nOfMessage);

    return 1;
}

int main(int argc, char* argv[])
{
    My_msgbuf ping = {0, {0}}, pongMess = {0, {0}};
    Info info;
    int msqid = 0, semid = 0, i = 0, len = 0, create = 0, count = 0, pingCount = 0;
    key_t key = 0;

    if(!Init(argc, argv, &info))
    {
        perror("init");
        return 1;
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     init\n", getpid());
    }

    if ((key = ftok(info.m_fileName, 'A')) == -1) 
    {
        perror("ftok");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     key create: %d\n", getpid(), key);
    }

    create = (info.m_create) ? IPC_CREAT | IPC_EXCL | 0666 : 0666;

    if ((msqid = msgget(key, create)) == -1) 
    {
        perror("msgget");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     message queue create, msqid: %d\n", getpid(), msqid);
    }
    
    ping.m_type = PING_CHANNEL;

    if((semid = semget(key, SEM_NUM, create)) == -1)
    {
        perror("semget");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     semaphore open: %d\n", getpid(), semid);
    }

    if(!PingPongUp(semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT_SEM up");
        return 1;
    } 

    if(PRINT(info))
    {
        printf("Ping pid %d     ping_count_sem up\n", getpid());
    }

    if(info.m_create)
    {
        if(semctl(semid, LOCK_GET_SEM, SETVAL, 1) == -1)
        {
            perror("semctl");
            return errno;
        }

        if(PRINT(info))
        {
            printf("Printer pid %d     lock_get_sem initialize\n", getpid());
        }
    }

    for(i = 0 ; i < info.m_nOfMessage ; ++i)
    {
        len = sprintf(ping.m_text, "%d %s %d", getpid(), PING_MESSAGE, i + 1);
        
        /* ditch newline at end, if it exists */
        if (ping.m_text[len-1] == '\n') 
        {
            ping.m_text[len-1] = '\0';
        }

        /* +1 for '\0' */
        if (msgsnd(msqid, &ping, len + 1, 0) == -1)
        {
            perror("msgsnd");
            return errno;
        } 

        printf("Ping Send:  %s\n", ping.m_text);

        if(msgrcv(msqid, &pongMess, sizeof(pongMess.m_text), PONG_CHANNEL, 0) == -1)
        {
            perror("msgrcv");
        }
     
        printf("Ping pid %d receive:  %s\n", getpid(), pongMess.m_text);
        
        usleep(info.m_simulation);

        ++count;
    }
    /*Lock the GETVAL*/
    if(!PingPongDown(semid, LOCK_GET_SEM, 1, 0))
    {
        perror("LOCK_GET_SEM down");
        return 1;
    } 

    if(PRINT(info))
    {
        printf("Ping pid %d     LOCK_GET_SEM down\n", getpid());
    }

    /*Decrease ping count*/
    if(!PingPongDown(semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT down");
        return 1;
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     ping_count_sem down\n", getpid());
    } 

    /*Get ping count value*/
    if((pingCount = semctl(semid, PING_COUNT_SEM, GETVAL, 0)) == -1)
    {
        perror("semctl PING_COUNT_SEM getval");
        return errno;
    }
    
    if(PRINT(info))
    {
        printf("Ping pid %d     ping_count get value\n", getpid());
    }

    /*Unlock the GETVAL*/
    if(!PingPongUp(semid, LOCK_GET_SEM, 1, 0))
    {
        perror("LOCK_GET_SEM up");
        return 1;
    } 

    if(PRINT(info))
    {
        printf("Ping pid %d     LOCK_GET_SEM up\n", getpid());
    }

    if(pingCount == 0)
    {
        if(PRINT(info))
        {
            printf("Ping pid %d     is the last ping\n", getpid());
        }

        ping.m_type = EOF_CHANNEL;

        len = sprintf(ping.m_text, "%s", EXIT_MESSAGE);

        if (msgsnd(msqid, &ping, len + 1, 0) == -1)
        {
            perror("msgsnd");
        }

        printf("Ping pid %d     send last message: \"%s\"\n", getpid(), ping.m_text);

    }

    if(info.m_delete)
    {
        if (msgctl(msqid, IPC_RMID, NULL) == -1) 
        {
            perror("msgctl");
            return errno;
        }

        if(PRINT(info))
        {
            printf("Ping pid %d     message queue was delited\n", getpid());
        }
        
        if(semctl(semid, 0, IPC_RMID) == -1)
        {
            perror("semctl");
            return errno;
        }

        if(PRINT(info))
        {
            printf("Ping pid %d     semaphore was deleted\n", getpid());
        }
    }

    if(PRINT(info))
    {
        printf("Ping pid %d     send %d messages\n", getpid(), count);
        printf("Ping pid %d     ping is over\n", getpid());
    }

    return 0;
}