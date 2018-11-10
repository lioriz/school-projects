#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 600
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <unistd.h>/*getopt*/
#include <pthread.h>/*mutex, barrier*/
#include <stdint.h>/*intptr_t*/

#include "barrier.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wvariadic-macros"

#define VARIADIC(I, ...) if((I)->m_verbose){fprintf (stdout, __VA_ARGS__);}

#pragma GCC diagnostic pop

typedef struct
{
    int m_nIterations;
    int m_nCounters;
    int m_simulation;
    char m_verbose;
}Info;

typedef struct
{
    Barrier m_barr;
    pthread_mutex_t m_mutex;
    char m_verbose;
}SharedData;

typedef struct
{
    SharedData* m_shared;
    int m_nIterations;
    int m_simulation;
}CountersSharedData;

typedef struct
{
    SharedData* m_shared;
    int* m_countArr;
    int m_nCounters;
}SummarizeData;

typedef struct
{
    CountersSharedData* m_countersShared;
    int* m_count;
    int m_index;
    int m_counterId;
}CounterData;

/*******************
Init
*******************/
static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_nIterations = 1;
    _info->m_verbose = 0;
    _info->m_nCounters = 5;
    _info->m_simulation = 250000;

    while((opt = getopt(_argc, _argv, "vi:c:s:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 'i':
                _info->m_nIterations = atoi(optarg);
                break;
            case 'c' :
                _info->m_nCounters = atoi(optarg);
                break;
            case 's' :
                _info->m_simulation = atoi(optarg) * 1000;
                break;
            default:
 
                printf("Usage: %s, -v, -i[# of iteration] -s[work simulation [mSec]], -c[# of counters]\n", _argv[0]);
                return 0;
                break;
        }
    }
    printf("v is %d, num of iterations is %d, the work simulation is %d mSec, num of counters id %d\n", _info->m_verbose, _info->m_nIterations, _info->m_simulation / 1000, _info->m_nCounters);

    return 1;
}



/***************
Counter
****************/
void* Counter(void* _data)
{
    CounterData*  data = (CounterData*)_data;
    int i, j;

    for(i = 0 ; i < data->m_countersShared->m_nIterations ; ++i)
    {
        VARIADIC(data->m_countersShared->m_shared, "Counter #%d iteration %d\n", data->m_counterId, i);
        
        *(data->m_count) = 0;

        for(j = 0 ; j < data->m_index ; ++j)
        {
            ++(*(data->m_count));

            usleep(data->m_countersShared->m_simulation);
        }

        VARIADIC(data->m_countersShared->m_shared, "Counter #%d count is %d\n", data->m_counterId, *(data->m_count));

        Barrier_Wait(&(data->m_countersShared->m_shared->m_barr));
        
        pthread_mutex_lock(&(data->m_countersShared->m_shared->m_mutex));
        VARIADIC(data->m_countersShared->m_shared, "Counter #%d lock\n", data->m_counterId);
        
        pthread_mutex_unlock(&(data->m_countersShared->m_shared->m_mutex));
        VARIADIC(data->m_countersShared->m_shared, "Counter #%d unlock\n", data->m_counterId);
    }

    return NULL;
}

/***************
Summarize
****************/
void* Summarize(void* _data)
{
    SummarizeData*  data = (SummarizeData*)_data;
    int i;
    size_t sum = 0;

    pthread_mutex_lock(&(data->m_shared->m_mutex));
    VARIADIC(data->m_shared, "suumarize lock\n");

    VARIADIC(data->m_shared, "suumarize wait\n");
    Barrier_Wait(&(data->m_shared->m_barr));
    
    VARIADIC(data->m_shared, "summarize start\n");


    for(i = 0 ; i < data->m_nCounters ; ++i)
    {
        sum += data->m_countArr[i];
    }

    pthread_mutex_unlock(&(data->m_shared->m_mutex));
    VARIADIC(data->m_shared, "suumarize unlock\n");

    VARIADIC(data->m_shared, "summarize is over\n");

    return (void*)sum;
}

/***************
main
****************/
int main(int argc, char* argv[])
{
    Info info;
    int i, j, status;
    pthread_t summarizeThread, *counterThreads;
    SharedData shared;
    SummarizeData summarizeData;
    CountersSharedData countersShared;
    CounterData* counterData;
    size_t sum = 0;

    status = Init(argc, argv, &info);

    if(!status)
    {
        perror("Init");
        return errno;
    }

    VARIADIC(&info, "Main     init\n");

    Barrier_Init(&(shared.m_barr), NULL, info.m_nCounters + 1);
    pthread_mutex_init(&(shared.m_mutex), NULL);
    shared.m_verbose = info.m_verbose;

    counterData = malloc(sizeof(CounterData) * info.m_nCounters);
    counterThreads = malloc(sizeof(pthread_t) * info.m_nCounters);
    summarizeData.m_countArr = calloc(info.m_nCounters, sizeof(int));

    VARIADIC(&info, "Main     date, threads, counter allocation\n");

    summarizeData.m_shared = &shared;
    summarizeData.m_nCounters = info.m_nCounters;

    countersShared.m_shared = &shared;
    countersShared.m_nIterations = info.m_nIterations;
    countersShared.m_simulation = info.m_simulation;

    for(i = 0 ; i < info.m_nCounters ; ++i)
    {
        counterData[i].m_countersShared = &countersShared;
        counterData[i].m_count = &(summarizeData.m_countArr[i]);
        counterData[i].m_index = i;
        counterData[i].m_counterId = i;
    }

    VARIADIC(&info, "Main     data init\n");

    for(i = 0 ; i < info.m_nCounters ; ++i)
    {
        pthread_create(&counterThreads[i], NULL, Counter, &counterData[i]);
    }

    VARIADIC(&info, "Main     run counters\n");

    for(j = 0 ; j < info.m_nIterations ; ++j)
    {
        sum = 0;

        pthread_create(&summarizeThread, NULL, Summarize, &summarizeData);

        VARIADIC(&info, "Main     run summarize\n");

        pthread_join(summarizeThread, (void*)&sum);

        VARIADIC(&info, "Main     summarize %d is over, sum = %ld\n", j, sum);

        if(sum == ((info.m_nCounters) * (info.m_nCounters - 1) / 2))
        {
            printf("\ngood\n\n");
        }
        else
        {
            printf("\nnot good\n\n");
        }
    }

    for(i = 0 ; i < info.m_nCounters ; ++i)
    {
        pthread_join(counterThreads[i], NULL);
    }

    pthread_mutex_destroy(&(shared.m_mutex));
    Barrier_Destroy(&(shared.m_barr));
    
    VARIADIC(&info, "Main     counters are over,\n main is over\n");

    return 0;
}
