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
MessageLoop
********************/
int MessageLoop(const Info _info, const int _semid, int* _count, void* _shmaddr)
{
    int i = 0, send = 0;

    for(i = 0 ; i < _info.m_nOfMessage ; ++i)
    {
        
        if(!PingPongDown(_semid, LOCK_PING_COUNT_SEM, 1, 0))/*Lock*/
		{
		    perror("LOCK_PING_COUNT_SEM down");
		    return 0;
		}
		
		VARIADIC(_info, "Ping pid %d     LOCK_PING_COUNT_SEM down\n", getpid()); 

		if((send = semctl(_semid, LOCK_PING_COUNT_SEM, GETVAL, 0)) == -1)
		{
		    perror("semctl LOCK_PING_COUNT_SEM getval");
		    return -1;
		}
		
		if(send > 0)
		{
			--i;
		}
		else if(send == 0)
		{
		    snprintf(_shmaddr, SHM_SIZE, "%d %s %d", getpid(), PING_MESSAGE, i);
			
	        printf("Ping Send:  %s\n", _shmaddr);
	        
	        if(!PingPongUp(_semid, LOCK_PING_COUNT_SEM, 1, 0))/*Unlock*/
			{
				perror("LOCK_GET_SEM up");
				return -1;
			} 
			
			VARIADIC(_info, "Ping pid %d     LOCK_PING_COUNT_SEM up\n", getpid());
		}
		
		if(!PingPongUp(_semid, LOCK_PING_COUNT_SEM, 1, 0))/*Unlock*/
		{
		    perror("LOCK_PING_COUNT_SEM up");
		    return 0;
		}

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
main
******************/
int main(int argc, char* argv[])
{
    Info info;
    int semid = 0, count = 0, pingCount = 0;
	void* shmaddr = NULL;

    if(!Init(argc, argv, &info))
    {
        perror("init");
        return 1;
    }

    VARIADIC(info, "Ping pid %d     init\n", getpid());
    
    if(!ShmCreate(&shmaddr, info))
    {
        perror("MsqCreate");
        return 1;
    }
    
    if(!SemCreate(&semid, info))
    {
        perror("SemCreate");
        return 1;
    }
    
    if(!PingPongUp(semid, PING_COUNT_SEM, 1, 0))
    {
        perror("PING_COUNT_SEM up");
        return 0;
    } 

    VARIADIC(info, "Ping pid %d     ping_count_sem up\n", getpid());

    MessageLoop(info, semid, &count, shmaddr);

	pingCount = PingDecrease(semid, info);
	
	if(pingCount < 0)
	{
        perror("PingDecrease");
        return 1;
    }
    
    if(pingCount == 0)
    {
		if(!EndMessage(info, shmaddr))
		{
			perror("EndMessage");
        	return 1;
		}
    }

    if(info.m_delete)
    {
		if(!DeleteFunc(shmid, shmaddr, info))
		{
			perror("DeleteFunc");
		    return 1;
		}
    }

    VARIADIC(info, "Ping pid %d     send %d messages, ping is over\n", getpid(), count);

    return 0;
}








