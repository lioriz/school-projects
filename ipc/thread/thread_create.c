#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif


#include <stdio.h>/*printf, perror*/
#include <errno.h>/*errno*/
#include <stdlib.h>/*atoi, malloc*/
#include <pthread.h>/*thread_funcs*/
#include <unistd.h>/*getopt, getpid, usleep*/

typedef struct
{
    int m_nOfThreads;
    int m_simulation;
    char m_verbose;
}Info;

typedef struct
{
    Info m_info;
    int m_index;
}Tid;


void* PrintFunc(void* _tid)
{
    pthread_attr_t atr; 
  
    printf("Hi i am  thread %d.\n", ((Tid*)_tid)->m_index);

    pthread_attr_setstacksize(&atr, 4073741824); 
  
    usleep(((Tid*)_tid)->m_info.m_simulation);

    printf("Thread %d is finished.\n", ((Tid*)_tid)->m_index);
    
    pthread_exit(_tid);
}

/*******************
Init
*******************/
static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_nOfThreads = 10;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;

    while((opt = getopt(_argc, _argv, "vn:s:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 's':
                _info->m_simulation = atoi(optarg) * 1000;
                break;
            case 'n':
                _info->m_nOfThreads = atoi(optarg);
                break;
            default:
                printf("Usage: %s, -v -s[work simulation [mSec]], -n[# of threads]\n", _argv[0]);
                break;
        }
    }

    printf("v is %ds, the work simulation is %d mSec, number of threads %d\n", _info->m_verbose, _info->m_simulation / 1000, _info->m_nOfThreads);

    return 1;
}

int TidInit(Tid* _tid, Info _info)
{
    int i;

    for(i = 0 ; i < _info.m_nOfThreads ; ++i)
    {
        _tid[i].m_index = i;
        _tid[i].m_info = _info;
    }

    return 1;
}

int main(int argc, char* argv[])
{
    int status, i;
    Info info;
    Tid *tid;
    pthread_t *threads;

    Init(argc, argv, &info);

    tid = (Tid*)malloc(sizeof(Tid) * info.m_nOfThreads);
    
    if(tid == NULL)
    {
        perror("malloc");
        return errno;
    }
    
    threads = (pthread_t*)malloc(sizeof(pthread_t) * info.m_nOfThreads);
    
    if(threads == NULL)
    {
        free(tid);
        perror("malloc");
        return errno;
    }

    TidInit(tid, info);

    for(i = 0 ; i < info.m_nOfThreads ; ++i)
    {
        status = pthread_create(&threads[i], NULL, PrintFunc, (void*)&tid[i]);
        if(status != 0)
        {
            break;
        }
    }
    
    for(i = 0 ; i < info.m_nOfThreads ; ++i)
    {
        pthread_join(threads[i], NULL);
    }

    free(tid);
    free(threads);

    return 0;
}
