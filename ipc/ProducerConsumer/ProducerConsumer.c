#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi, srand, rand*/
#include <string.h>/*strcpy*/
#include <errno.h>/*errno*/
#include <unistd.h>/*getopt, getpid*/
#include <semaphore.h>/*sem_init*/
#include <pthread.h>/*mutex*/
#include <time.h>/*time*/

#include "Queue.h"

#define MAX_MESSAGE_SIZE 256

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

typedef struct
{
    int m_sizeOfQueue;
    int m_nOfMessage;
    int m_simulation;
    int m_nOfProducers;
    int m_nOfCostumers;
    char m_verbose;
}Info;

typedef struct
{
    pthread_mutex_t* m_mutex;
    sem_t* m_semaphore;
    Info m_info; 
    int m_nOfThread;
    Queue* m_queueu;
}Data;

/*******************
Send
*******************/
void* Send(void* _data)
{
    int i, len = 0, status = 0; 
    ADTErr errorStat;
    char message[MAX_MESSAGE_SIZE], *mesSend;
    Data* data = (Data*)_data;
    
    for(i = 0 ; i < data->m_info.m_nOfMessage ; ++i)
    {
        len = snprintf(message, MAX_MESSAGE_SIZE, "Thread #%d send message #%d", data->m_nOfThread, i);

        mesSend = (char*)malloc(len + 1);

        if(NULL == mesSend)
        {
            perror("malloc");
            return NULL;
        }

        strcpy(mesSend, message);

        status = sem_wait(&(data->m_semaphore[EMPTY_SEM]));

        if(status != 0)
        {
            perror("sem_wait");
            return NULL;
        }

        status = pthread_mutex_lock(data->m_mutex);    

        if(status != 0)
        {
            perror("pthread_mutex_lock");
            return NULL;
        }

        errorStat = QueueInsert(data->m_queueu, mesSend);

        if(errorStat == ERR_OVERFLOW)
        {
            i -= 1;
        }
        else if(errorStat != ERR_OK)
        {
            perror("QueueInsert");
            return NULL;
        }

        status = pthread_mutex_unlock(data->m_mutex);    

        if(status != 0)
        {
            perror("pthread_mutex_unlock");
            return NULL;
        }

        printf("\"%s\" \n", message);

        status = sem_post(&(data->m_semaphore[FULL_SEM]));

        if(status != 0)
        {
            perror("sem_post");
            return NULL;
        }

        usleep(data->m_info.m_simulation);
    }

    return NULL;
}


/*******************
Receive
*******************/
void* Receive(void* _data)
{
    int status = 0;
    ADTErr errorStat;
    char *message;
    Data* data = (Data*)_data;

    while(1)
    {
        status = sem_wait(&(data->m_semaphore[FULL_SEM]));

        if(status != 0)
        {
            perror("sem_wait");
            return NULL;
        }

        status = pthread_mutex_lock(data->m_mutex);    

        if(status != 0)
        {
            perror("pthread_mutex_lock");
            return NULL;
        }

        errorStat = QueueRemove(data->m_queueu, (void**)&message);

        if(errorStat != ERR_OK)
        {
            perror("QueueRemove");
            return NULL;
        }

        status = pthread_mutex_unlock(data->m_mutex);    

        if(status != 0)
        {
            perror("pthread_mutex_unlock");
            return NULL;
        }

        status = sem_post(&(data->m_semaphore[EMPTY_SEM]));

        if(status != 0)
        {
            perror("sem_post");
            return NULL;
        }

        printf("Thread #%d receive message: \"%s\" \n", data->m_nOfThread, message);

        free(message);

        usleep(data->m_info.m_simulation);
    }

    printf("Thread #%d is over\n", data->m_nOfThread);
    
    return NULL;
}



/*******************
Init
*******************/
static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_nOfMessage = 10;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;
    _info->m_sizeOfQueue = 1000;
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


/***************
SemaphoreCreate
****************/
int SemaphoreCreate(sem_t* _sem, int _sizeOfQueue)
{
    if(sem_init(&_sem[EMPTY_SEM], 0, _sizeOfQueue) != 0)
    {
        perror("sem_init");
        return 0;
    }

    if(sem_init(&_sem[FULL_SEM], 0, 0) != 0)
    {
        perror("sem_init");
        return 0;
    }

    return 1;
}

/***************
SemaphoreDestroy
****************/
int SemaphoreDestroy(sem_t* _sem)
{
    if(sem_destroy(&_sem[EMPTY_SEM]) != 0)
    {
        perror("sem_destroy");
        return 0;
    }

    if(sem_destroy(&_sem[FULL_SEM]) != 0)
    {
        perror("sem_destroy");
        return 0;
    }

    return 1;
}

/***************
DataInit
****************/
int DataInit(Data** _dataProducer, Data** _dataConsumer, Info _info, pthread_mutex_t* _mutex, sem_t* _semaphore, Queue* _queueu)
{
    int i;

    *_dataProducer = (Data*)malloc(_info.m_nOfProducers * sizeof(Data));
    
    if(NULL == *_dataProducer)
    {
        perror("malloc");
        return 0;
    }

    *_dataConsumer = (Data*)malloc(_info.m_nOfCostumers * sizeof(Data));

    if(NULL == *_dataConsumer)
    {
        perror("malloc");
        free(*_dataProducer);
        return 0;
    }

    for(i = 0 ; i < _info.m_nOfProducers ; ++i)
    {
        (*_dataProducer)[i].m_info = _info;
        (*_dataProducer)[i].m_mutex = _mutex;
        (*_dataProducer)[i].m_semaphore = _semaphore;
        (*_dataProducer)[i].m_nOfThread = i;
        (*_dataProducer)[i].m_queueu = _queueu;

        srand (time(NULL));

        (*_dataProducer)[i].m_info.m_nOfMessage = rand() % _info.m_nOfMessage + 1;
        (*_dataProducer)[i].m_info.m_simulation = rand() % _info.m_simulation + 1;
    }

    for(i = 0 ; i < _info.m_nOfCostumers ; ++i)
    {
        (*_dataConsumer)[i].m_info = _info;
        (*_dataConsumer)[i].m_mutex = _mutex;
        (*_dataConsumer)[i].m_semaphore = _semaphore;
        (*_dataConsumer)[i].m_nOfThread = i;
        (*_dataConsumer)[i].m_queueu = _queueu;

        srand (time(NULL));

        (*_dataConsumer)[i].m_info.m_nOfMessage = rand() % _info.m_nOfMessage + 1;
        (*_dataConsumer)[i].m_info.m_simulation = rand() % _info.m_simulation + 1;
    }

    return 1;
}

/***************
ThreadsInit
****************/
int ThreadsInit(pthread_t** threadsProducer, pthread_t** threadsConsumer, Info _info)
{
    *threadsProducer = (pthread_t*)malloc(_info.m_nOfProducers * sizeof(pthread_t));

    if(NULL == *threadsProducer)
    {
        perror("malloc");
        return 0;
    }

    *threadsConsumer = (pthread_t*)malloc(_info.m_nOfCostumers * sizeof(pthread_t));

    if(NULL == *threadsConsumer)
    {
        perror("malloc");
        free(*threadsProducer);
        return 0;
    }

    return 1;
}

/***************
ProducerCreate
****************/
int ProducerCreate(pthread_t* _threadsProducer, Data* _dataProducer, Info _info)
{
    int i, status = 0;

    for(i = 0 ; i < _info.m_nOfProducers ; ++i)
    {
        status = pthread_create(&_threadsProducer[i], NULL, Send, (void*)&_dataProducer[i]);
        if(status != 0)
        {
            perror("pthread_create");
            return 0;
        }
    }

    return 1;
}

/***************
ConsumerCreate
****************/
int ConsumerCreate(pthread_t* _threadsConsumer, Data* _dataConsumer, Info _info)
{
    int i, status = 0;

    for(i = 0 ; i < _info.m_nOfProducers ; ++i)
    {
        status = pthread_create(&_threadsConsumer[i], NULL, Receive, (void*)&_dataConsumer[i]);
        if(status != 0)
        {
            perror("pthread_create");
            return 0;
        }
    }

    return 1;
}

/***************
ProducerJoinNDestroy
****************/
int ProducerJoinNDestroy(pthread_t* _threadsProducer, Data* _dataProducer, Info _info)
{
    int i, status = 0;
    
    for(i = 0 ; i < _info.m_nOfProducers ; ++i)
    {
        status = pthread_join(_threadsProducer[i], NULL);

        if(status != 0)
        {
            perror("pthread_join");
            
            free(_threadsProducer);
            free(_dataProducer);
            
            return 0;
        }
    }

    free(_threadsProducer);
    free(_dataProducer);

    return 1;
}

/***************
ConsumerJoinNDestroy
****************/
int ConsumerJoinNDestroy(pthread_t* _threadsConsumer, Data* _dataConsumer, Info _info)
{
    int i, status = 0;
    
    for(i = 0 ; i < _info.m_nOfCostumers ; ++i)
    {
        status = pthread_join(_threadsConsumer[i], NULL);

        if(status != 0)
        {
            perror("pthread_join");
            
            free(_threadsConsumer);
            free(_dataConsumer);
            
            return 0;
        }
    }

    free(_threadsConsumer);
    free(_dataConsumer);

    return 1;
}

/***************
ConsumerCancel
****************/
int ConsumerCancel(pthread_t* _threadsConsumer, Info _info)
{
    int i, status = 0;
    
    for(i = 0 ; i < _info.m_nOfCostumers ; ++i)
    {
        status = pthread_cancel(_threadsConsumer[i]);

        if(status != 0)
        {
            perror("pthread_join");
            return 0;
        }
    }

    return 1;
}

/***************
main
****************/
int main(int argc, char* argv[])
{
    
    sem_t sem[SEM_NUM];
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; 
    Info info;
    Queue* queue;
    int status;
    Data *dataProducer, *dataConsumer;
    pthread_t *threadsProducer, *threadsConsumer;

    status = Init(argc, argv, &info);

    if(!status)
    {
        perror("init");
        pthread_mutex_destroy(&mutex);
        return errno;
    }

    VARIADIC(info, "Main pid %d     init\n", getpid());

    queue = QueueCreate(info.m_sizeOfQueue);

    if(!status)
    {
        perror("QueueCreate");
        pthread_mutex_destroy(&mutex);
        return errno;
    }

    VARIADIC(info, "Main pid %d     queue create\n", getpid());

    status = SemaphoreCreate(sem, info.m_sizeOfQueue);

    if(!status)
    {
        perror("SemaphoreCreate");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        return errno;
    }    

    VARIADIC(info, "Main pid %d     semaphore create\n", getpid());

    status = DataInit(&dataProducer, &dataConsumer, info, &mutex, sem, queue);

    if(!status)
    {
        perror("DataInit");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        return errno;
    }

    VARIADIC(info, "Main pid %d     data init\n", getpid());

    status = ThreadsInit(&threadsProducer, &threadsConsumer, info);

    if(!status)
    {
        perror("ThreadsInit");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        free(dataProducer); 
        free(dataConsumer);
        return errno;
    }

    VARIADIC(info, "Main pid %d     threads init\n", getpid());

    status = ProducerCreate(threadsProducer, dataProducer, info);

    if(!status)
    {
        perror("ProducerCreate");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        free(dataProducer); 
        free(dataConsumer);
        free(threadsProducer); 
        free(threadsConsumer);
        return errno;
    }

    VARIADIC(info, "Main pid %d     producers created\n", getpid());

    status = ConsumerCreate(threadsConsumer, dataConsumer, info);

    if(!status)
    {
        perror("ConsumerCreate");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        free(dataProducer); 
        free(dataConsumer);
        free(threadsProducer); 
        free(threadsConsumer);
        return errno;
    }

    VARIADIC(info, "Main pid %d     consumers created\n", getpid());

    status = ProducerJoinNDestroy(threadsProducer, dataProducer, info);

    if(!status)
    {
        perror("ProducerJoinNDestroy");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        free(dataProducer); 
        free(dataConsumer);
        free(threadsProducer); 
        free(threadsConsumer);
        return errno;
    }

    VARIADIC(info, "Main pid %d     producers destroyed\n", getpid());

    status = ConsumerCancel(threadsConsumer, info);

    if(!status)
    {
        perror("ConsumerCancel");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        free(dataConsumer);
        free(threadsConsumer);
        return errno;
    }

    VARIADIC(info, "Main pid %d     consumers canceled\n", getpid());

    status = ConsumerJoinNDestroy(threadsConsumer, dataConsumer, info);

    if(!status)
    {
        perror("ConsumerJoinNDestroy");
        pthread_mutex_destroy(&mutex);
        QueueDestroy(queue);
        SemaphoreDestroy(sem);
        free(dataConsumer);
        free(threadsConsumer);
        return errno;
    }

    VARIADIC(info, "Main pid %d     consumers destroyed\n", getpid());

    QueueDestroy(queue);

    SemaphoreDestroy(sem);

    pthread_mutex_destroy(&mutex);

    return 0;
}