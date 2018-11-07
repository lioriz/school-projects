#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf, perror*/
#include <stdlib.h>/*atoi*/
#include <errno.h>/*errno*/
#include <unistd.h>/*getopt*/
#include <pthread.h>/*mutex, cond*/

#define MAX_MESSAGE_SIZE 256

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wvariadic-macros"

#define VARIADIC(I, ...) if((I).m_verbose){fprintf (stderr, __VA_ARGS__);}

#pragma GCC diagnostic pop


typedef enum
{
    WRITER = 0,
    READER,
    NUM
}condE;

typedef struct
{
    int m_nReaders;
    int m_nIteration;
    int m_suppressWhile;
    char m_verbose;
}Info;

typedef struct
{
    pthread_mutex_t* m_mutex;
    pthread_cond_t* m_cond;
    int m_readersCount;
    int m_write;
    int m_suppressWhile;
    char m_letter;  
}SharedData;


/*******************
write
*******************/
void* Write(void* _data)
{
    SharedData* shared = (SharedData*)_data;

    pthread_mutex_lock(shared->m_mutex);

    if(shared->m_suppressWhile == 0)
    {
        while(shared->m_readersCount == 0)
        {
            
            pthread_cond_wait(&(shared->m_cond[WRITER]), shared->m_mutex);
        }
    }
    else
    {
        pthread_cond_wait(&(shared->m_cond[WRITER]), shared->m_mutex);
    }
    
    ++ shared->m_letter;

    ++ shared->m_write;
    
    pthread_cond_broadcast(&(shared->m_cond[READER]));
 
    pthread_mutex_unlock(shared->m_mutex);

    return NULL;  

}


/*******************
read
*******************/
void* Read(void* _data)
{
    SharedData* shared = (SharedData*)_data;

    pthread_mutex_lock(shared->m_mutex);

    ++ shared->m_readersCount;

    pthread_cond_signal(&(shared->m_cond[WRITER]));

    if(shared->m_suppressWhile == 0)
    {
        while(shared->m_write == 0)
        {
            
            pthread_cond_wait(&(shared->m_cond[READER]), shared->m_mutex);
        }
    }
    else
    {
        pthread_cond_wait(&(shared->m_cond[READER]), shared->m_mutex);
    }

    printf("%c  ", shared->m_letter);
    
    pthread_mutex_unlock(shared->m_mutex);

    return NULL;
}



/*******************
Init
*******************/
static int Init(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_nReaders = 10;
    _info->m_nIteration = 5;
    _info->m_verbose = 0;
    _info->m_suppressWhile = 0;

    while((opt = getopt(_argc, _argv, "vsr:i:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 's':
                _info->m_suppressWhile = 1;
                break;
            case 'r':
                _info->m_nReaders = atoi(optarg);
                break;
            case 'i':
                _info->m_nIteration = atoi(optarg);
                break;
                break;
            default:
                printf("Usage: %s, -v, -s[suppress while] -i[# iteration], -r[# of readers]\n", _argv[0]);
                break;
        }
    }

    printf("verbose %d, suppress while %d, num of iteration is %d, num of readers is %d\n", _info->m_verbose, _info->m_suppressWhile, _info->m_nIteration, _info->m_nReaders);

    return 1;
}


/***************
main
****************/
int main(int argc, char* argv[])
{
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; 
    Info info;
    pthread_t *readersThreads, writerThread;
    pthread_cond_t cond[NUM] = {PTHREAD_COND_INITIALIZER}; 
    SharedData shared;
    int i, j;

    Init(argc, argv, &info);

    VARIADIC(info, "Main     init\n");

    shared.m_mutex = &mutex;
    shared.m_cond = cond;
    shared.m_suppressWhile = info.m_suppressWhile;
    shared.m_letter = 'a';

    readersThreads = (pthread_t*)malloc(info.m_nReaders * sizeof(pthread_t));

    for(i = 0 ; i < info.m_nIteration ; ++i)
    {
        shared.m_readersCount = 0;
        shared.m_write = 0;

        pthread_create(&writerThread, NULL, Write, &shared);

        for(j = 0 ; j < info.m_nReaders ; ++j)
        {
            pthread_create(&readersThreads[j], NULL, Read, &shared);
        }

        pthread_join(writerThread, NULL);

        for(j = 0 ; j < info.m_nReaders ; ++j)
        {
            pthread_join(readersThreads[j], NULL);
        }

        printf("\n");
    }

    free(readersThreads);
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond[READER]);
    pthread_cond_destroy(&cond[WRITER]);

    return 0;
}