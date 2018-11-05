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

/***********************
PongInit
***********************/
static int PongInit(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_fileName = DEFULT_FILE_NAME;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;
    _info->m_delete = 0;
    _info->m_create = 0;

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



/******************
MessageLoop
******************/
static int MessageLoop(const Info _info, const int _msqid, int* _count)
{   
	My_msgbuf pong = {0, {0}}, pingMess = {0, {0}}; 
    int len = 0;
    
    pong.m_type = PONG_CHANNEL;
    
    while(1) 
    {
		if(msgrcv(_msqid, &pingMess, sizeof(pingMess.m_text), -1 * PING_CHANNEL, 0) == -1)
		{
		    perror("msgrcv");
		    return 0;
		}

		if(!strcmp(pingMess.m_text, EXIT_MESSAGE))
		{
		    printf("Pong pid %d     receive EOF message\n", getpid());
		    break;
		}


		printf("Pong pid %d receive:  %s\n", getpid(), pingMess.m_text);
		
		++(*_count);
		
		len = sprintf(pong.m_text, "%d %s %d", getpid(), PONG_MESSAGE, *_count);
		
		if (pong.m_text[len-1] == '\n') 
		{
		    pong.m_text[len-1] = '\0';
		}

		if (msgsnd(_msqid, &pong, len+1, 0) == -1)/* +1 for '\0' */
		{
		    perror("msgsnd");
		    return 0;
		} 

		printf("Pong pid %d Send:  %s\n", getpid(), pong.m_text);

		usleep(_info.m_simulation);
    }
    
    return 1;
}

/******************
main
******************/
int main(int argc, char* argv[])
{
    int msqid = 0, semid = 0, count = 0, pongCount = 0;
    Info info;

    PongInit(argc, argv, &info);

    VARIADIC(info, "Pong pid %d     init\n", getpid());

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

	if(!MessageLoop(info, msqid, &count))
	{
		perror("message loop");
	    return 1;
	}
    
    pongCount = PingPongDecrease(semid, info, PONG_COUNT_SEM);

    if(pongCount > 0)
    {
        VARIADIC(info, "Pong pid %d     is the #%d pong\n", getpid(), pongCount + 1);

        if(!EndMessage(info, msqid))
		{
			perror("EndMessage");
        	return 1;
		}

    }
    else if(pongCount == 0)
    {
        VARIADIC(info, "Pong pid %d     is the last pong\n", getpid());
        
    }

    if(info.m_delete)
    {
        if(!DeleteFunc(msqid, semid, info))
		{
			perror("DeleteFunc");
			return 1;
		}
    }

    VARIADIC(info, "Pong pid %d     send %d messages, pong is over\n", getpid(), count);

    return 0;
}

