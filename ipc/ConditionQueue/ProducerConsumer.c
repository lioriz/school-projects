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
    Queue* m_queue;
}SharedData;

typedef struct
{
    SharedData* m_shared;
    int m_nOfMessage;
    int m_simulation; 
    int m_threadId;
}DataProducer;

typedef struct
{
    SharedData* m_shared;
    int m_simulation; 
    int m_threadId;
}DataConsumer;


/*******************
Delete
*******************/
void Delete(void* _item)
{
    free(_item);
}


/*******************
Send
*******************/
void* Send(void* _data)
{
    int i, len = 0; 
    char message[MAX_MESSAGE_SIZE], *mesSend;
    ADTErr status;
    DataProducer* data = (DataProducer*)_data;

    printf("Thread #%2d \"sender\" Create \n", data->m_threadId);
    
    for(i = 0 ; i < data->m_nOfMessage ; ++i)
    {
        len = snprintf(message, MAX_MESSAGE_SIZE, "Thread #%2d send message #%2d", data->m_threadId, i);

        mesSend = (char*)malloc(len + 1);

        if(NULL == mesSend)
        {
            perror("malloc");
            return NULL;
        }

        strcpy(mesSend, message);

        status = QueueInsert(data->m_shared->m_queue, mesSend);

        if(status != ERR_OK)
        {
            free(mesSend);
            break;
        }

        printf("%s\n", message);

        usleep(data->m_simulation);

    }
    
    printf("\nThread #%d is over send #%2d messages.\n", data->m_threadId, data->m_nOfMessage);

    return NULL;
}


/*******************
Receive
*******************/
void* Receive(void* _data)
{
    char *message;
    DataConsumer* data = (DataConsumer*)_data;
    ADTErr status;
    int count = 0;

    printf("Thread #%2d \"receiver\" Create \n", data->m_threadId);

    while(1)
    {
        status = QueueRemove(data->m_shared->m_queue, (void**)&message);

        if(status != ERR_OK)
        {
            break;
        }

        printf("Thread #%d receive message: \"%s\" \n", data->m_threadId, message);

        free(message);

        ++count;

        usleep(data->m_simulation);
    }
    
    printf("\nThread #%d is over receave #%2d messages.\n", data->m_threadId,  count);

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
    _info->m_sizeOfQueue = 100;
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
DataInit
****************/
int DataInit(DataProducer** _dataProducer, DataConsumer** _dataConsumer, Info _info, SharedData* _shared)
{
    int i;

    *_dataProducer = (DataProducer*)malloc(_info.m_nOfProducers * sizeof(DataProducer));
    
    if(NULL == *_dataProducer)
    {
        perror("malloc");
        return 0;
    }

    *_dataConsumer = (DataConsumer*)malloc(_info.m_nOfCostumers * sizeof(DataConsumer));

    if(NULL == *_dataConsumer)
    {
        perror("malloc");
        free(*_dataProducer);
        return 0;
    }
    
    srand (time(NULL));

    for(i = 0 ; i < _info.m_nOfProducers ; ++i)
    {
        (*_dataProducer)[i].m_shared = _shared;
        (*_dataProducer)[i].m_threadId = i;

        (*_dataProducer)[i].m_nOfMessage = rand() % _info.m_nOfMessage + 1;
        (*_dataProducer)[i].m_simulation = rand() % _info.m_simulation + 1;
    }

    for(i = 0 ; i < _info.m_nOfCostumers ; ++i)
    {
        (*_dataConsumer)[i].m_shared = _shared;
        (*_dataConsumer)[i].m_threadId = i;

        (*_dataConsumer)[i].m_simulation = rand() % _info.m_simulation + 1;
    }

    return 1;
}

/***************
ThreadsCreate
****************/
int ThreadsCreate(pthread_t** threadsProducer, pthread_t** threadsConsumer, Info _info)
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
ProducerRun
****************/
int ProducerRun(pthread_t* _threads, DataProducer* _data, void* (_Func)(void* _item), int _nOfThreads)
{
    int i, status = 0;

    for(i = 0 ; i < _nOfThreads ; ++i)
    {
        status = pthread_create(&_threads[i], NULL, _Func, (void*)&_data[i]);
        if(status != 0)
        {
            perror("pthread_create");
            return 0;
        }
    }

    return 1;
}

/***************
ConsumerRun
****************/
int ConsumerRun(pthread_t* _threads, DataConsumer* _data, void* (_Func)(void* _item), int _nOfThreads)
{
    int i, status = 0;

    for(i = 0 ; i < _nOfThreads ; ++i)
    {
        status = pthread_create(&_threads[i], NULL, _Func, (void*)&_data[i]);
        if(status != 0)
        {
            perror("pthread_create");
            return 0;
        }
    }

    return 1;
}

/***************
ThreadJoinNDestroy
****************/
int ThreadJoinNDestroy(pthread_t* _threads, void* _data, int _nOfThreads)
{
    int i, status = 0;
    
    for(i = 0 ; i < _nOfThreads ; ++i)
    {
        status = pthread_join(_threads[i], NULL);

        if(status != 0)
        {
            perror("pthread_join");
            
            free(_threads);
            free(_data);
            
            return 0;
        }
    }

    free(_threads);
    free(_data);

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
    Info info;
    Queue* queue;
    int status;
    DataProducer *dataProducer;
    DataConsumer *dataConsumer;
    pthread_t *threadsProducer, *threadsConsumer;
    SharedData shared;

    status = Init(argc, argv, &info);

    if(!status)
    {
        perror("Init");
        return errno;
    }

    VARIADIC(info, "Main     init\n");

    queue = QueueCreate(info.m_sizeOfQueue);

    if(!queue)
    {
        perror("QueueCreate");
        return errno;
    }

    VARIADIC(info, "Main     queue create\n");

    shared.m_queue = queue;

    status = DataInit(&dataProducer, &dataConsumer, info, &shared);

    if(!status)
    {
        perror("DataInit");
        QueueDestroy(queue, Delete);
        return errno;
    }

    VARIADIC(info, "Main     data init\n");

    status = ThreadsCreate(&threadsProducer, &threadsConsumer, info);

    if(!status)
    {
        perror("ThreadsCreate");
        QueueDestroy(queue, Delete);
        free(dataProducer); 
        free(dataConsumer);
        return errno;
    }

    VARIADIC(info, "Main     threads init\n");

    ProducerRun(threadsProducer, dataProducer, Send, info.m_nOfProducers);

    VARIADIC(info, "Main     producers run\n");

    ConsumerRun(threadsConsumer, dataConsumer, Receive, info.m_nOfCostumers);

    VARIADIC(info, "Main     consumers run\n");

    QueueDestroy(queue, Delete);

    VARIADIC(info, "Main     Queue Destroy\n");

    ThreadJoinNDestroy(threadsProducer, dataProducer, info.m_nOfProducers);

    VARIADIC(info, "Main     producers destroyed\n");

    ThreadJoinNDestroy(threadsConsumer, dataConsumer, info.m_nOfCostumers);
   
    VARIADIC(info, "Main     consumers destroyed\n");
   
    VARIADIC(info, "Main     is over\n");

    return 0;
}