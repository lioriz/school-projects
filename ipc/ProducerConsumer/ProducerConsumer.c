#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <unistd.h>/*getopt, getpid*/
#include <semaphore.h>/*sem_init*/
#include <pthread.h>/*mutex*/

#include "Queue.h"

#define EXIT_MESSAGE "EOF"
#define PING_MESSAGE "ping message number"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wvariadic-macros"

#define VARIADIC(I, ...) if((I).m_verbose){fprintf (stderr, __VA_ARGS__);}

#pragma GCC diagnostic pop

typedef enum
{
    EMPTY_SEM = 0,
    FULL_SEM,
    SEM_NUM
}Sem;

typedef enum
{
    GET_LOCK = 0,
    MESSAGE_LOCK,
    MUTEX_NUM
}Mutex;


typedef struct
{
    int m_sizeOfQueue
    int m_nOfMessage;
    int m_simulation;
    int m_nOfProducers;
    int m_nOfCostumers;
    char m_verbose;
}Info;

typedef struct
{
    pthread_mutex_t m_mutex;
    sem_t* m_semaphore;
    Info m_info; 
}Data;


/*******************
Init
*******************/
static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_nOfMessage = 10;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;
    _info->m_sizeOfQueue = 50;
    _info->m_nOfProducers = 10;
    _info->m_nOfCostumers = 10;

    while((opt = getopt(_argc, _argv, "vc:q:p:n:s:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 'p':
                _info->m_nOfProducers = atoi(optarg);
                break;
            case 's':
                _info->m_simulation = atoi(optarg) * 1000;
                break;
            case 'c':
                _info->m_nOfCostumers = atoi(optarg);
                break;
            case 'q':
                _info->m_sizeOfQueue = atoi(optarg);
                break;
            case 'n':
                _info->m_nOfMessage = atoi(optarg);
                break;
            default:
                printf("Usage: %s, -v, -p[# of producers] -s[work simulation [mSec]], -c[# of consumers], -n[# of writes], -q[size of queue]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, num of producers is %d, the work simulation is %d mSec, num of consumers id %d, queue size is %d, number of writes %d\n", _info->m_verbose, _info->m_nOfProducers, _info->m_simulation / 1000, _info->m_nOfCostumers, _info->m_sizeOfQueue, _info->m_nOfMessage);

    return 1;
}


int SemaphoreCreate(sem_t* _sem, int _sizeOfQueue)
{
    int i = 0;

    if(sem_init(&_sem[EMPTY_SEM], 0, _sizeOfQueue) == -1)
    {
        perror("sem_init");
        return 0;
    }

    if(sem_init(&_sem[FULL_SEM], 0, 0) == -1)
    {
        perror("sem_init");
        return 0;
    }

    return 1;
}




int main(int argc, char* argv[])
{
    
    sem_t sem[MUTEX_NUM];
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; 



    return 0
}