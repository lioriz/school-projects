#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h>/*printf*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <sys/types.h>/*ftok, semop, semget*/
#include <sys/ipc.h>/*ftok, semop, semget*/
#include <sys/sem.h>/*semctl, semop, semget*/
#include <unistd.h>/*getopt, getpid*/

#include "PrinterController.h"

#define PRINT(I) (I).m_verbose

typedef struct sembuf Sembuf;

static int SemInit(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_verbose = 0;
    _info->m_fileName = DEFULT_FILE_NAME;
    _info->m_run = 0;
    _info->m_pause = 0;
    _info->m_delete = 0;


    while((opt = getopt(_argc, _argv, "vf:prd")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 'f':
                _info->m_fileName = optarg;
                break;
            case 'r':
                _info->m_run = 1;
                break;
            case 'p':
                _info->m_pause = 1;
                break;
            case 'd':
                _info->m_delete = 1;
                break;
            default:
                printf("Usage: %s, -v[verbose], -f[name of file], -r[run], -p[pause]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, file name is %s, r is %d, p is %d\n", _info->m_verbose, _info->m_fileName, _info->m_run, _info->m_pause);

    return 1;
}



static int up(const int _semid, const int _index, const short _amount, const short _flag)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = _amount;
    sem.sem_flg = _flag;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop");
        return 0;
    }

    return 1;
}

static int down(const int _semid, const int _index, const short _amount, const short _flag)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = -_amount;
    sem.sem_flg = _flag;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop");
        return 0;
    }

    return 1;
}

int main(int argc, char* argv[])
{
    Info info;
    int semid;
    key_t key;
    
    if(!SemInit(argc, argv, &info))
    {
        perror("init");
        return 1;
    }

    if(PRINT(info))
    {
        printf("Controller pid %d     init\n", getpid());
    }

    if((key = ftok(info.m_fileName, 'A')) == -1)
    {
        perror("ftok");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Controller pid %d     key create: %d\n", getpid(), key);
    }

    if((semid = semget(key, 1, 0666)) == -1)
    {
        perror("semget");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Controller pid %d     semaphore open: %d\n", getpid(), semid);
    }

    if(info.m_run)
    {
        if(PRINT(info))
        {
            printf("Controller pid %d     run\n", getpid());
        }   
        
        if(!up(semid, 0, 1, 0))
        {
            perror("up");
            return 1;
        } 
    }

    if(info.m_pause)
    {
        if(PRINT(info))
        {
            printf("Controller pid %d     down\n", getpid());
        }
        
        if(!down(semid, 0, 1, 0))
        {
            perror("down");
            return 1;
        }
    }

    if(info.m_delete)
    {
        if(PRINT(info))
        {
            printf("Controller pid %d     delete\n", getpid());
        }
        
        if(semctl(semid, 0, IPC_RMID) == -1)
        {
            perror("semctl");
            return errno;
        }
    }

    return 0;
}



