#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <unistd.h>/*getopt*/
#include <pthread.h>/*mutex, barrier*/
#include <stdint.h>/*intptr_t*/

typedef struct
{
    int m_nIterations;
    int m_nCounters;
    int m_simulation;
    char m_verbose;
}Info;

typedef struct
{
    pthread_barrier_t* m_barr;
}SharedData;

typedef struct
{
    SharedData* m_shared;
    int* m_countArr;
    int m_nCounters;
}SummarizeData;

typedef struct
{
    SharedData* m_shared;
    int* m_count;
    int m_index;
    int m_nIterations;
}CounterData;

/*******************
Init
*******************/
static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_nIterations = 1;
    _info->m_verbose = 0;
    _info->m_nCounters = 10;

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
            default:
            /*TODO*/
                printf("Usage: %s, -v, -p[# of producers] -s[work simulation [mSec]], -c[# of consumers], -n[# of writes], -q[size of queue]\n", _argv[0]);
                break;
        }
    }
    /*TODO
    printf("v is %d, num of producers is %d, the work simulation is %d mSec, num of consumers id %d, queue size is %d, number of writes %d\n", _info->m_verbose, _info->m_nOfProducers, _info->m_simulation / 1000, _info->m_nOfCostumers, _info->m_sizeOfQueue, _info->m_nOfMessage);
*/
    return 1;
}



/***************
Counter
****************/
void* Counter(void* _data)
{
    CounterData*  data = (CounterData*)_data;
    int i, j;

    for(i = 0 ; i < data->m_nIterations ; ++i)
    {
        for(j = 0 ; j < data->m_index ; ++j)
        {
            ++(*(data->m_count));
            sleep(1);
        }

        pthread_barrier_wait(data->m_shared->m_barr);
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
    intptr_t sum = 0;

    pthread_barrier_wait(data->m_shared->m_barr);

    for(i = 0 ; i < data->m_nCounters ; ++i)\
    {
        sum += data->m_countArr[i];
    }


    return (void*)(intptr_t)sum;
}

/***************
main
****************/
int main(int argc, char* argv[])
{
    Info info;
    int i, j, status, *count;
    pthread_t summarizeThread, *counterThreads;
    SharedData shared;
    pthread_barrier_t barr;
    SummarizeData summarizeData;
    CounterData* counterData;
    void* sum = 0;

    status = Init(argc, argv, &info);

    if(!status)
    {
        perror("Init");
        return errno;
    }

    pthread_barrier_init((shared.m_barr), NULL, info.m_nCounters + 1);

    shared.m_barr = &barr;

    counterData = malloc(sizeof(CounterData) * info.m_nCounters);
    counterThreads = malloc(sizeof(pthread_t) * info.m_nCounters);
    count = calloc(info.m_nCounters, sizeof(int));

    summarizeData.m_shared = &shared;
    summarizeData.m_countArr = count;
    summarizeData.m_nCounters = info.m_nCounters;

    for(i = 0 ; i < info.m_nCounters ; ++i)
    {
        counterData[i].m_shared = &shared;
        counterData[i].m_count = &count[i];
        counterData[i].m_nIterations = info.m_nIterations;
        counterData[i].m_index = i;
    }

    for(i = 0 ; i < info.m_nCounters ; ++i)
    {
        pthread_create(&counterThreads[i], NULL, Counter, &counterData[i]);
    }

    for(j = 0 ; j < info.m_nIterations ; ++j)
    {

        pthread_create(&summarizeThread, NULL, Summarize, &summarizeData);

        pthread_join(summarizeThread, sum);

        if((intptr_t)sum != ((info.m_nCounters)*(info.m_nCounters - 1) / 2))
        {
            printf("not good\n");
        }
        else
        {
            printf("good\n");
        }
    }

    for(i = 0 ; i < info.m_nCounters ; ++i)
    {
        pthread_join(counterThreads[i], NULL);
    }





    return 0;
}
