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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wvariadic-macros"

#define VARIADIC(I, ...) if((I).m_verbose){fprintf (stderr, __VA_ARGS__);}

#pragma GCC diagnostic pop


/*******************
Init
*******************/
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


/*******************
KeyCreate
*******************/
key_t KeyCreate(Info _info)
{
    key_t key = 0;

    if ((key = ftok(_info.m_fileName, 'A')) == -1) 
    {
        perror("ftok");
        return -1;
    }

    VARIADIC(_info, "Ping pid %d     key create: %d\n", getpid(), key);

    
    return key;
}

/*******************
MsqCreate
*******************/
int MsqCreate(int* _msqid, Info _info)
{
	key_t key = 0;
    int create = 0;
	
	key = KeyCreate(_info);
    create = (_info.m_create) ? IPC_CREAT | IPC_EXCL | 0666 : 0666;
	
	if(key < 0)
	{
		perror("KeyCreate");
        return 0;
	}
	
    if ((*_msqid = msgget(key, create)) == -1) 
    {
        perror("msgget");
        return 0;
    }

    VARIADIC(_info, "Ping pid %d     message queue create, msqid: %d\n", getpid(), *_msqid);
	
	return 1;
}
/*******************
SemCreate
*******************/
int SemCreate(int* _semid, Info _info)
{
    key_t key = 0;
	int create = 0;
	
	key = KeyCreate(_info);
	create = (_info.m_create) ? IPC_CREAT | IPC_EXCL | 0666 : 0666;
	
	if(key < 0)
	{
		perror("KeyCreate");
        return 0;
	}
    
    if((*_semid = semget(key, SEM_NUM, create)) == -1)
    {
        perror("semget");
        return 0;
    }

    VARIADIC(_info, "Ping pid %d     semaphore open: %d\n", getpid(), *_semid);

    if(!PingPongUp(*_semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT_SEM up");
        return 0;
    } 

    VARIADIC(_info, "Ping pid %d     ping_count_sem up\n", getpid());

    if(_info.m_create)
    {
        if(semctl(*_semid, LOCK_GET_SEM, SETVAL, 1) == -1)
        {
            perror("semctl");

            return 0;
        }

        VARIADIC(_info, "Ping pid %d     lock_get_sem initialize\n", getpid());
    }

    return 1;
}

/*******************
MessageLoop
********************/
int MessageLoop(const Info _info, const int _msqid, int* _count)
{
    My_msgbuf ping = {0, {0}}, pongMess = {0, {0}};
    int len = 0, i = 0;

    ping.m_type = PING_CHANNEL;

    for(i = 0 ; i < _info.m_nOfMessage ; ++i)
    {
        len = snprintf(ping.m_text,sizeof(ping.m_text), "%d %s %d", getpid(), PING_MESSAGE, i);
        
        if (ping.m_text[len-1] == '\n') 
        {
            ping.m_text[len-1] = '\0';
        }

        if (msgsnd(_msqid, &ping, len + 1, 0) == -1)
        {
            perror("msgsnd");
            return 0;
        } 

        printf("Ping Send:  %s\n", ping.m_text);

        if(msgrcv(_msqid, &pongMess, sizeof(pongMess.m_text), PONG_CHANNEL, MSG_NOERROR) == -1)
        {
            perror("msgrcv");
        }
     
        printf("Ping pid %d receive:  %s\n", getpid(), pongMess.m_text);
        
        usleep(_info.m_simulation);

        ++(*_count);
    }

    return 1;
}

/******************
PingDecrease
******************/
int PingDecrease(const int _semid, const Info _info)  
{
    int pingCount = 0;
    
    if(!PingPongDown(_semid, LOCK_GET_SEM, 1, 0))/*Lock*/
    {
        perror("LOCK_GET_SEM down");
        return -1;
    } 

    VARIADIC(_info, "Ping pid %d     LOCK_GET_SEM down\n", getpid());

    if(!PingPongDown(_semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT down");
        return -1;
    }

    VARIADIC(_info, "Ping pid %d     ping_count_sem down\n", getpid());

    if((pingCount = semctl(_semid, PING_COUNT_SEM, GETVAL, 0)) == -1)
    {
        perror("semctl PING_COUNT_SEM getval");
        return -1;
    }
    
    VARIADIC(_info, "Ping pid %d     ping_count get value\n", getpid());

    if(!PingPongUp(_semid, LOCK_GET_SEM, 1, 0))/*Unlock*/
    {
        perror("LOCK_GET_SEM up");
        return -1;
    } 
    
    VARIADIC(_info, "Ping pid %d     LOCK_GET_SEM up\n", getpid());
    
    return pingCount;
}

/******************
EndMessage
******************/
int EndMessage(const Info _info, const int _msqid)
{
	My_msgbuf ping = {0, {0}};
	int len = 0;
		
    VARIADIC(_info, "Ping pid %d     is the last ping\n", getpid());

    ping.m_type = EOF_CHANNEL;

    len = sprintf(ping.m_text, "%s", EXIT_MESSAGE);

    if (msgsnd(_msqid, &ping, len + 1, 0) == -1)
    {
        perror("msgsnd");
        return 0;
    }

    printf("Ping pid %d     send last message: \"%s\"\n", getpid(), ping.m_text);
    
    return 1;
}

/******************
DeleteFunc
******************/
int DeleteFunc(const int _msqid, const int _semid, const Info _info)
{ 
    PingPongWaitForZero(_semid, PING_COUNT_SEM);
    PingPongWaitForZero(_semid, PONG_COUNT_SEM);
    
    
    if (msgctl(_msqid, IPC_RMID, NULL) == -1) 
    {
        perror("msgctl");
        return 0;
    }

    VARIADIC(_info, "Ping pid %d     message queue was delited\n", getpid());
    
    if(semctl(_semid, 0, IPC_RMID) == -1)
    {
        perror("semctl");
        return 0;
    }

    VARIADIC(_info, "Ping pid %d     semaphore was deleted\n", getpid());
    
    return 1;
}

/******************
main
******************/
int main(int argc, char* argv[])
{
    Info info;
    int msqid = 0, semid = 0, count = 0, pingCount = 0;

    if(!Init(argc, argv, &info))
    {
        perror("init");
        return 1;
    }

    VARIADIC(info, "Ping pid %d     init\n", getpid());
    
    if(!MsqCreate(&msqid, info))
    {
        perror("MsqCreate");
        return 1;
    }
    
    if(!SemCreate(&semid, info))
    {
        perror("SemCreate");
        return 1;
    }
    
    MessageLoop(info, msqid, &count);

	pingCount = PingDecrease(semid, info);
	
	if(pingCount < 0)
	{
        perror("PingDecrease");
        return 1;
    }
    
    if(pingCount == 0)
    {
		if(!EndMessage(info, msqid))
		{
			perror("EndMessage");
        	return 1;
		}
    }

    if(info.m_delete)
    {
		if(!DeleteFunc(msqid, semid, info))
		{
			perror("DeleteFunc");
		    return 1;
		}
    }

    VARIADIC(info, "Ping pid %d     send %d messages, ping is over\n", getpid(), count);

    return 0;
}








