#include <stdio.h>/*perror*/
#include <sys/types.h>/*msg_func, ftok, semctl, semop, semget*/
#include <sys/ipc.h>/*msg_func, ftok, semctl, semop, semget*/
#include <sys/sem.h>/*semctl, semop, semget*/
#include <sys/msg.h>/*msg_func*/
#include <unistd.h>/*getopt, getpid*/

#include "PingPong.h"

typedef struct sembuf Sembuf;

int PingPongUp(const int _semid, const int _index, const short _amount, const short _flag)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = _amount;
    sem.sem_flg = _flag;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop up");
        return 0;
    }

    return 1;
}

int PingPongDown(const int _semid, const int _index, const short _amount, const short _flag)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = -_amount;
    sem.sem_flg = _flag;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop down");
        return 0;
    }

    return 1;
}

int PingPongWaitForZero(const int _semid, const int _index)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = 0;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop wait for zero");
        return 0;
    }

    return 1;
}


key_t KeyCreate(Info _info)
{
    key_t key = 0;

    if ((key = ftok(_info.m_fileName, 'A')) == -1) 
    {
        perror("ftok");
        return -1;
    }

    VARIADIC(_info, "PingPong pid %d     key create: %d\n", getpid(), key);

    
    return key;
}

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

    VARIADIC(_info, "PingPong pid %d     message queue create, msqid: %d\n", getpid(), *_msqid);
	
	return 1;
}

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

    VARIADIC(_info, "PingPong pid %d     semaphore open: %d\n", getpid(), *_semid);

    if(_info.m_create)
    {
        if(semctl(*_semid, LOCK_GET_SEM, SETVAL, 1) == -1)
        {
            perror("semctl");

            return 0;
        }

        VARIADIC(_info, "PingPong pid %d     lock_get_sem initialize\n", getpid());
    }

    return 1;
}


int DeleteFunc(const int _msqid, const int _semid, const Info _info)
{ 
   	PingPongWaitForZero(_semid, PING_COUNT_SEM);
    PingPongWaitForZero(_semid, PONG_COUNT_SEM);
    
    
    if (msgctl(_msqid, IPC_RMID, NULL) == -1) 
    {
        perror("msgctl");
        return 0;
    }

    VARIADIC(_info, "PingPong pid %d     message queue was delited\n", getpid());
    
    if(semctl(_semid, 0, IPC_RMID) == -1)
    {
        perror("semctl");
        return 0;
    }

    VARIADIC(_info, "PingPong pid %d     semaphore was deleted\n", getpid());
    
    return 1;
}

int EndMessage(const Info _info, const int _msqid)
{
	My_msgbuf ping = {0, {0}};
	int len = 0;
		
    ping.m_type = EOF_CHANNEL;

    len = sprintf(ping.m_text, "%s", EXIT_MESSAGE);

    if (msgsnd(_msqid, &ping, len + 1, 0) == -1)
    {
        perror("msgsnd");
        return 0;
    }

    printf("PingPong pid %d     send last message: \"%s\"\n", getpid(), ping.m_text);
    
    return 1;
}

int PingPongDecrease(const int _semid, const Info _info, Sem _pingPongCount)  
{
    int count = 0;
    
    if(!PingPongDown(_semid, LOCK_GET_SEM, 1, 0))/*Lock*/
    {
        perror("LOCK_GET_SEM down");
        return -1;
    } 

    VARIADIC(_info, "Ping pid %d     LOCK_GET_SEM down\n", getpid());

    if(!PingPongDown(_semid, _pingPongCount, 1, 0))
    {
        perror("PING_COUNT down");
        return -1;
    }

    VARIADIC(_info, "Ping pid %d     ping_count_sem down\n", getpid());

    if((count = semctl(_semid, _pingPongCount, GETVAL, 0)) == -1)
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
 	
 	printf("\n\n\n%d\n\n\n", count);	
 	   
    return count;
}
