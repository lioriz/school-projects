#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h>/*printf*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <sys/types.h>/*ftok, semctl, semop, semget*/
#include <sys/ipc.h>/*ftok, semctl, semop, semget*/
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
    _info->m_nOfMessage = 10;
    _info->m_simulation = 500000;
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
                printf("Usage: %s, -v[verbose], -d[delete], -f[name of file], -s[work simulation [mSec]], -c[create file], -n[# of writes]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, d is %d, file name is %s, the work simulation is %d mSec, create %d, number of writes %d\n", _info->m_verbose, _info->m_delete, _info->m_fileName, _info->m_simulation / 1000, _info->m_create, _info->m_nOfMessage);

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
    int semid, i, create = 0;
    key_t key;
    
    if(!SemInit(argc, argv, &info))
    {
        perror("init");
        return 1;
    }

    if(PRINT(info))
    {
        printf("Printer pid %d     init\n", getpid());
    }

    if((key = ftok(info.m_fileName, 'A')) == -1)
    {
        perror("ftok");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Printer pid %d     key create: %d\n", getpid(), key);
    }

    create = (info.m_create) ? IPC_CREAT | IPC_EXCL | 0666 : 0666;

    if((semid = semget(key, 1, create)) == -1)
    {
        perror("semget");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Printer pid %d     semaphore open: %d\n", getpid(), semid);
    }

    if(semctl(semid, 0, SETVAL, 1) == -1)
    {
        perror("semctl");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Printer pid %d     semaphore initialize\n", getpid());
    }

    for(i = 0 ; i < info.m_nOfMessage ; ++i)
    {
        if(!down(semid, 0, 1, 0))
        {
            perror("down");
            return 1;
        }

        if(PRINT(info))
        {
            printf("Printer pid %d     down\n", getpid());
        }

        printf("process number %d %s %d \n", getpid(), MESSAGE, i + 1);

        if(!up(semid, 0, 1, 0))
        {
            perror("up");
            return 1;
        } 

        if(PRINT(info))
        {
            printf("Printer pid %d     up\n", getpid());
        }

        usleep(info.m_simulation);
    }

    if(info.m_delete)
    {
        if(semctl(semid, 0, IPC_RMID) == -1)
        {
            perror("semctl");
            return errno;
        }

        if(PRINT(info))
        {
            printf("Printer pid %d     semaphore delete\n", getpid());
        }
    }

    return 0;
}



