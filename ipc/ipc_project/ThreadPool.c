#include <stdlib.h>/*malloc*/
#include <stdio.h>/*perror*/
#include <pthread.h>/*thread*/
#include <sys/types.h>/*semaphore*/
#include <sys/ipc.h>/*semaphore*/
#include <sys/sem.h>/*semaphore*/
#include <unistd.h>/*getpid*/

#include "ThreadPool.h"
#include "log.h"
#include "vector.h"


#define FILE_NAME "InsightMain.c"

typedef struct sembuf Sembuf;

struct ThreadP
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

    ZLOG("ThreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    sem.sem_num = 0;
    sem.sem_op = 1;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        ZLOG("ThreadPool", LOG_ERROR, "Proccess %ld, semop.", getpid());
        perror("semop up");
        return -1;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}

/************************
SemDown
*************************/
int SemDown(const int _semid)
{
    Sembuf sem;

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    sem.sem_num = 0;
    sem.sem_op = -1;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, semop.", getpid());
        perror("semop down");
        return -1;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}


/************************
KeyCreate
*************************/
key_t KeyCreate(void)
{
    key_t key = 0;

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    if ((key = ftok(FILE_NAME, 'A')) == -1) 
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, ftok.", getpid());
        perror("ftok");
        return -1;
    }
    
    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return key;
}


/************************
SemCreate
*************************/
int SemCreate(int* _semid, size_t _size)
{
    key_t key = 0;
	int create = 0;
	
    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
	key = KeyCreate();

	create =  IPC_CREAT | 0666;
	
	if(key < 0)
	{
		perror("KeyCreate");
        return -1;
	}
    
    if((*_semid = semget(key, 1, create)) == -1)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, semget.", getpid());
        perror("semget");
        return-1;
    }

    if(semctl(*_semid, 0, SETVAL, _size) == -1)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, semctl.", getpid());
        perror("semctl");
        return -1;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}

/**************************************************************************************/

/*****************
ThreadP_Create
******************/
ThreadP* ThreadP_Create(size_t _nThreads)
{
    ThreadP* ThreadP;
    int i, stat;
    Vector_Result vecStat;

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    threadP = malloc(sizeof(ThreadP));

    if(threadP == NULL)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, Allocation fail.", getpid());
        return NULL;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Allocation.", getpid());
                    
    threadP->m_vec = Vector_Create(_nThreads, 0);

    if(threadP->m_vec == NULL)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, Vector_Create fail.", getpid());
        free(threadP);
        return NULL;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Vector_Create.", getpid());
    

    stat = pthread_mutex_init(&(threadP->m_mutex), NULL);

    if(0 != stat)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, pthread_mutex_init fail.", getpid());
        Vector_Destroy(&(threadP->m_vec), NULL);
        free(threadP);
        perror("pthread_mutex_init");
        return NULL;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, pthread_mutex_init.", getpid());
    
    threadP->m_threads = malloc(_nThreads * sizeof(pthread_t));

    if(NULL == threadP->m_threads)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, Threads allocation fail.", getpid());
        Vector_Destroy(&(threadP->m_vec), NULL);
        free(threadP);
        return NULL;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Threads allocation.", getpid());
    

    for(i = 0 ; i < _nThreads ; ++i)
    {
        vecStat = Vector_Append(threadP->m_vec, &(threadP->m_threads[i]));
        
        if(VECTOR_SUCCESS != vecStat)
        {
            ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, Vector_Append fail.", getpid());
            Vector_Destroy(&(threadP->m_vec), NULL);
            free(threadP);
            return NULL;
        }
    }

    stat = SemCreate(&(threadP->m_semid), _nThreads);
    if(0 != stat)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, SemCreate fail.", getpid());
        Vector_Destroy(&(threadP->m_vec), NULL);
        free(threadP);
        free(threadP->m_threads);
        return NULL;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, SemCreate.", getpid());
    
    
    threadP->m_nThreads = _nThreads;


    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());

    return threadP;
}

/*****************
ThreadP_Destroy
******************/
void ThreadP_Destroy(ThreadP* _threadP)
{
    int i;

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    

    for(i = 0 ; i < _threadP->m_nThreads ; ++i)
    {
        pthread_join(_threadP->m_threads[i], NULL);
    }
    
    free(_threadP->m_threads);

    Vector_Destroy(&(_threadP->m_vec), NULL);

    semctl(_threadP->m_semid, 0, IPC_RMID);

    pthread_mutex_destroy(&(_threadP->m_mutex));

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    free(_threadP);
}

/*****************
ThreadP_Start
******************/
int ThreadP_Start(ThreadP* _threadP, pthread_t** _thread)
{
    int stat;
    Vector_Result vecStat;

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    stat = SemDown(_threadP->m_semid);
    if(stat != 0)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, SemDown fail.", getpid());
        return -1;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, SemDown.", getpid());
    
    stat = pthread_mutex_lock(&(_threadP->m_mutex));
    if(stat != 0)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, pthread_mutex_lock fail.", getpid());
        perror("pthread_mutex_lock");
        return -1;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, SemDown.", getpid());

    vecStat = Vector_Remove(_threadP->m_vec, (void**)_thread);
    if(vecStat != VECTOR_SUCCESS)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, Vector_Remove fail.", getpid());
        return -1;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Vector_Remove.", getpid());

    pthread_mutex_unlock(&(_threadP->m_mutex));

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, pthread_mutex_unlock.", getpid());

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}

/*****************
ThreadP_Stop
******************/
void ThreadP_Stop(ThreadP* _threadP, pthread_t* _thread)
{
    int stat;
    Vector_Result vecStat;
    
    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    stat = SemUp(_threadP->m_semid);
    if(stat != 0)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, SemUp fail.", getpid());
        return;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, SemUp.", getpid());
    
    stat = pthread_mutex_lock(&(_threadP->m_mutex));
    if(stat != 0)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, pthread_mutex_lock fail.", getpid());
        perror("pthread_mutex_lock");
        return;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, SemDown.", getpid());

    vecStat = Vector_Append(_threadP->m_vec, _thread);
    if(vecStat != VECTOR_SUCCESS)
    {
        ZLOG("TreadPool", LOG_ERROR, "Proccess %ld, Vector_Append fail.", getpid());
        return;
    }

    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, Vector_Append.", getpid());

    pthread_mutex_unlock(&(_threadP->m_mutex));
    
    ZLOG("TreadPool", LOG_TRACE, "Proccess %ld, End.", getpid());
}
