#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <string.h>/*strlen, strcmp*/
#include <sys/types.h>/*msg func, ftok, semctl, semop, semget*/
#include <sys/ipc.h>/*msg func, ftok, semctl, semop, semget*/
#include <sys/msg.h>/*msg func*/
#include <sys/sem.h>/*semctl, semop, semget*/
#include <unistd.h>/*getpid*/

#include "PingPong.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wvariadic-macros"

#define VARIADIC(I, ...) if((I).m_verbose){fprintf (stderr, __VA_ARGS__);}

#pragma GCC diagnostic pop

static int PongInit(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_fileName = DEFULT_FILE_NAME;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;
    _info->m_delete = 0;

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
            case 'd':
                _info->m_delete = 1;
            default:
                printf("Usage: %s, -v[verbose], -f[name of file] -s[work simulation [mSec], -d[delete]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, file name is %s, the work simulation is %d mSec, d is %d\n", _info->m_verbose, _info->m_fileName, _info->m_simulation, _info->m_delete / 1000);

    return 1;
}

int main(int argc, char* argv[])
{
    My_msgbuf pong = {0, {0}}, pingMess = {0, {0}};
    int msqid = 0, semid = 0, len = 0, count = 0, pongCount = 0;
    Info info;
    key_t key = 0;

    PongInit(argc, argv, &info);

    VARIADIC(info, "Pong pid %d     init\n", getpid());

    if ((key = ftok(info.m_fileName, 'A')) == -1) 
    {  /* same key as kirk.c */
        perror("ftok");
        return errno;
    }

    VARIADIC(info, "Pong pid %d     key create: %d\n", getpid(), key);

    if ((msqid = msgget(key, 0644)) == -1) 
    { /* connect to the queue */
        perror("msgget");
        return errno;
    }

    VARIADIC(info, "Pong pid %d     message queue create, msqid: %d\n", getpid(), msqid);
    
    pong.m_type = PONG_CHANNEL;

    if((semid = semget(key, SEM_NUM, 0644)) == -1)
    {
        perror("semget");
        return errno;
    }

    VARIADIC(info, "Pong pid %d     semaphore open: %d\n", getpid(), semid);

    if(!PingPongDown(semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT_SEM down");
        return 1;
    } 
    
    if(!PingPongUp(semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT_SEM up");
        return 1;
    }

    VARIADIC(info, "Pong pid %d     ping count down_up\n", getpid());

    if(!PingPongUp(semid, PONG_COUNT_SEM, 1, 0))
    {
        perror("PONG_COUNT_SEM up");
        return 1;
    } 

    VARIADIC(info, "Pong pid %d     pong_count_sem up\n", getpid());

    while(1) 
    {  
        if(msgrcv(msqid, &pingMess, sizeof(pingMess.m_text), -1 * PONG_CHANNEL, 0) == -1)
        {
            perror("msgrcv");
            return errno;
        }

        if(!strcmp(pingMess.m_text, EXIT_MESSAGE))
        {
            printf("Pong pid %d     receive EOF message\n", getpid());
            break;
        }


        printf("Pong pid %d receive:  %s\n", getpid(), pingMess.m_text);
        
        ++count;
        
        len = sprintf(pong.m_text, "%d %s %d", getpid(), PONG_MESSAGE, count);
        
        /* ditch newline at end, if it exists */
        if (pong.m_text[len-1] == '\n') 
        {
            pong.m_text[len-1] = '\0';
        }

        if (msgsnd(msqid, &pong, len+1, 0) == -1)/* +1 for '\0' */
        {
            perror("msgsnd");
            return errno;
        } 

        printf("Pong pid %d Send:  %s\n", getpid(), pong.m_text);

        usleep(info.m_simulation);
    }
    
    /*Lock the GETVAL*/
    if(!PingPongDown(semid, LOCK_GET_SEM, 1, 0))
    {
        perror("LOCK_GET_SEM down");
        return 1;
    } 

    VARIADIC(info, "Pong pid %d     LOCK_GET_SEM down\n", getpid());

    /*Decrease pong count*/
    if(!PingPongDown(semid, PONG_COUNT_SEM, 1, 0))
    {
        perror("PONG_COUNT down");
        return 1;
    }

    VARIADIC(info, "Pong pid %d     pong_count_sem down\n", getpid());

    /*Get pong count value*/
    if((pongCount = semctl(semid, PONG_COUNT_SEM, GETVAL, 0)) == -1)
    {
        perror("semctl PONG_COUNT_SEM getval");
        return errno;
    }
    
    VARIADIC(info, "Pong pid %d     pong_count get value\n", getpid());

    /*Unlock the GETVAL*/
    if(!PingPongUp(semid, LOCK_GET_SEM, 1, 0))
    {
        perror("LOCK_GET_SEM up");
        return 1;
    } 

    VARIADIC(info, "Pong pid %d     LOCK_GET_SEM up\n", getpid());

    if(pongCount > 0)
    {
        VARIADIC(info, "Pong pid %d     is the #%d pong\n", getpid(), pongCount + 1);

        pong.m_type = EOF_CHANNEL;

        len = sprintf(pong.m_text, "%s", EXIT_MESSAGE);

        if (msgsnd(msqid, &pong, len + 1, 0) == -1)
        {
            perror("msgsnd");
            return errno;
        }

        printf("Pong pid %d     send message: \"%s\"\n", getpid(), pong.m_text);

    }
    else if(pongCount == 0)
    {
        VARIADIC(info, "Pong pid %d     is the last pong\n", getpid());
        
        if(info.m_delete)
        {
            if (msgctl(msqid, IPC_RMID, NULL) == -1) 
            {
                perror("msgctl");
                return errno;
            }

            VARIADIC(info, "Ping pid %d     message queue was delited\n", getpid());

            if(semctl(semid, 0, IPC_RMID) == -1)
            {
                perror("semctl");
                return errno;
            }

            VARIADIC(info, "Pong pid %d     semaphore delete\n", getpid());
        }
    }

    VARIADIC(info, "Pong pid %d     send %d messages, pong is over\n", getpid(), count);

    return 0;
}

