#include <stdlib.h>/*malloc*/
#include <stdio.h>/*perror*/
#include <pthread.h>/*thread*/
#include <sys/types.h>/*semaphore*/
#include <sys/ipc.h>/*semaphore*/
#include <sys/sem.h>/*semaphore*/
#include <unistd.h>/*getpid*/

#include "ThreadVector.h"
#include "log.h"
#include "vector.h"


#define FILE_NAME "InsightMain.c"

typedef struct sembuf Sembuf;

struct ThreadV
{
    Vector*         m_vec;
    size_t          m_nThreads;
    pthread_t*      m_threads;
    pthread_mutex_t m_mutex;
    int             m_semid;

}; 

/************************
SemUp
*************************/
int SemUp(const int _semid)
{
    Sembuf sem;

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    sem.sem_num = 0;
    sem.sem_op = 1;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, semop.", getpid());
        perror("semop up");
        return -1;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}

/************************
SemDown
*************************/
int SemDown(const int _semid)
{
    Sembuf sem;

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    sem.sem_num = 0;
    sem.sem_op = -1;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, semop.", getpid());
        perror("semop down");
        return -1;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}


/************************
KeyCreate
*************************/
key_t KeyCreate(void)
{
    key_t key = 0;

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    if ((key = ftok(FILE_NAME, 'A')) == -1) 
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, ftok.", getpid());
        perror("ftok");
        return -1;
    }
    
    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return key;
}


/************************
SemCreate
*************************/
int SemCreate(int* _semid, size_t _size)
{
    key_t key = 0;
	int create = 0;
	
    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
	key = KeyCreate();

	create =  IPC_CREAT | 0666;
	
	if(key < 0)
	{
		perror("KeyCreate");
        return -1;
	}
    
    if((*_semid = semget(key, 1, create)) == -1)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, semget.", getpid());
        perror("semget");
        return-1;
    }

    if(semctl(*_semid, 0, SETVAL, _size) == -1)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, semctl.", getpid());
        perror("semctl");
        return -1;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}

/**************************************************************************************/

/*****************
ThreadV_Create
******************/
ThreadV* ThreadV_Create(size_t _nThreads)
{
    ThreadV* threadV;
    int i, stat;
    Vector_Result vecStat;

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    threadV = malloc(sizeof(ThreadV));

    if(threadV == NULL)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, Allocation fail.", getpid());
        return NULL;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Allocation.", getpid());
                    
    threadV->m_vec = Vector_Create(_nThreads, 0);

    if(threadV->m_vec == NULL)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, Vector_Create fail.", getpid());
        free(threadV);
        return NULL;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Vector_Create.", getpid());
    

    stat = pthread_mutex_init(&(threadV->m_mutex), NULL);

    if(0 != stat)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, pthread_mutex_init fail.", getpid());
        Vector_Destroy(&(threadV->m_vec), NULL);
        free(threadV);
        perror("pthread_mutex_init");
        return NULL;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, pthread_mutex_init.", getpid());
    
    threadV->m_threads = malloc(_nThreads * sizeof(pthread_t));

    if(NULL == threadV->m_threads)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, Threads allocation fail.", getpid());
        Vector_Destroy(&(threadV->m_vec), NULL);
        free(threadV);
        return NULL;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Threads allocation.", getpid());
    

    for(i = 0 ; i < _nThreads ; ++i)
    {
        vecStat = Vector_Append(threadV->m_vec, &(threadV->m_threads[i]));
        
        if(VECTOR_SUCCESS != vecStat)
        {
            ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, Vector_Append fail.", getpid());
            Vector_Destroy(&(threadV->m_vec), NULL);
            free(threadV);
            return NULL;
        }
    }

    stat = SemCreate(&(threadV->m_semid), _nThreads);
    if(0 != stat)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, SemCreate fail.", getpid());
        Vector_Destroy(&(threadV->m_vec), NULL);
        free(threadV);
        free(threadV->m_threads);
        return NULL;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, SemCreate.", getpid());
    
    
    threadV->m_nThreads = _nThreads;


    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());

    return threadV;
}

/*****************
ThreadV_Destroy
******************/
void ThreadV_Destroy(ThreadV* _threadV)
{
    int i;

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    

    for(i = 0 ; i < _threadV->m_nThreads ; ++i)
    {
        pthread_join(_threadV->m_threads[i], NULL);
    }
    
    free(_threadV->m_threads);

    Vector_Destroy(&(_threadV->m_vec), NULL);

    semctl(_threadV->m_semid, 0, IPC_RMID);

    pthread_mutex_destroy(&(_threadV->m_mutex));

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    free(_threadV);
}

/*****************
ThreadV_Start
******************/
int ThreadV_Start(ThreadV* _threadV, pthread_t** _thread)
{
    int stat;
    Vector_Result vecStat;

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    stat = SemDown(_threadV->m_semid);
    if(stat != 0)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, SemDown fail.", getpid());
        return -1;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, SemDown.", getpid());
    
    stat = pthread_mutex_lock(&(_threadV->m_mutex));
    if(stat != 0)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, pthread_mutex_lock fail.", getpid());
        perror("pthread_mutex_lock");
        return -1;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, SemDown.", getpid());

    vecStat = Vector_Remove(_threadV->m_vec, (void**)_thread);
    if(vecStat != VECTOR_SUCCESS)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, Vector_Remove fail.", getpid());
        return -1;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Vector_Remove.", getpid());

    pthread_mutex_unlock(&(_threadV->m_mutex));

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, pthread_mutex_unlock.", getpid());

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}

/*****************
ThreadV_Stop
******************/
void ThreadV_Stop(ThreadV* _threadV, pthread_t* _thread)
{
    int stat;
    Vector_Result vecStat;
    
    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    stat = SemUp(_threadV->m_semid);
    if(stat != 0)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, SemUp fail.", getpid());
        return;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, SemUp.", getpid());
    
    stat = pthread_mutex_lock(&(_threadV->m_mutex));
    if(stat != 0)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, pthread_mutex_lock fail.", getpid());
        perror("pthread_mutex_lock");
        return;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, SemDown.", getpid());

    vecStat = Vector_Append(_threadV->m_vec, _thread);
    if(vecStat != VECTOR_SUCCESS)
    {
        ZLOG("ThreadVector", LOG_ERROR, "Proccess %ld, Vector_Append fail.", getpid());
        return;
    }

    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, Vector_Append.", getpid());

    pthread_mutex_unlock(&(_threadV->m_mutex));
    
    ZLOG("ThreadVector", LOG_TRACE, "Proccess %ld, End.", getpid());
}
