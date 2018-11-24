#include <stdlib.h>/*malloc*/
#include <stdio.h>/*perror*/
#include <pthread.h>/*thread*/
#include <sys/types.h>/*semaphore*/
#include <sys/ipc.h>/*semaphore*/
#include <sys/sem.h>/*semaphore*/

#include "ThreadVector.h"
#include "vector.h"


#define FILE_NAME "ThreadVector.c"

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

    sem.sem_num = 0;
    sem.sem_op = 1;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop up");
        return -1;
    }

    return 0;
}

/************************
SemDown
*************************/
int SemDown(const int _semid)
{
    Sembuf sem;

    sem.sem_num = 0;
    sem.sem_op = -1;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop down");
        return -1;
    }

    return 0;
}


/************************
KeyCreate
*************************/
key_t KeyCreate(void)
{
    key_t key = 0;

    if ((key = ftok(FILE_NAME, 'A')) == -1) 
    {
        perror("ftok");
        return -1;
    }
    
    return key;
}


/************************
SemCreate
*************************/
int SemCreate(int* _semid, size_t _size)
{
    key_t key = 0;
	int create = 0;
	
	key = KeyCreate();

	create =  IPC_CREAT | 0666;
	
	if(key < 0)
	{
		perror("KeyCreate");
        return -1;
	}
    
    if((*_semid = semget(key, 1, create)) == -1)
    {
        perror("semget");
        return-1;
    }

    if(semctl(*_semid, 0, SETVAL, _size) == -1)
    {
        perror("semctl");
        return -1;
    }

    return 0;
}

/**************************************************************************************/

/*****************
ThreadV_Create
******************/
ThreadV* ThreadV_Create(size_t _nThreads)
{
    ThreadV* threadV;
    int i;
    
    threadV = malloc(sizeof(ThreadV));
                    
    threadV->m_vec = Vector_Create(_nThreads, 0);

    pthread_mutex_init(&(threadV->m_mutex), NULL);

    threadV->m_threads = malloc(_nThreads * sizeof(pthread_t));

    for(i = 0 ; i < _nThreads ; ++i)
    {
        Vector_Append(threadV->m_vec, &(threadV->m_threads[i]));
    }

    SemCreate(&(threadV->m_semid), _nThreads);
    
    threadV->m_nThreads = _nThreads;

    return threadV;
}

/*****************
ThreadV_Destroy
******************/
void ThreadV_Destroy(ThreadV* _threadV)
{
    int i;

    for(i = 0 ; i < _threadV->m_nThreads ; ++i)
    {
        pthread_join(_threadV->m_threads[i], NULL);
    }
    
    free(_threadV->m_threads);

    Vector_Destroy(&(_threadV->m_vec), NULL);

    semctl(_threadV->m_semid, 0, IPC_RMID);

    pthread_mutex_destroy(&(_threadV->m_mutex));

    free(_threadV);
}

/*****************
ThreadV_Start
******************/
pthread_t* ThreadV_Start(ThreadV* _threadV)
{
    pthread_t* thread;

    SemDown(_threadV->m_semid);

    pthread_mutex_lock(&(_threadV->m_mutex));

    Vector_Remove(_threadV->m_vec, (void**)&thread);

    pthread_mutex_unlock(&(_threadV->m_mutex));

    return thread;
}

/*****************
ThreadV_Stop
******************/
void ThreadV_Stop(ThreadV* _threadV, pthread_t* _thread)
{
    SemUp(_threadV->m_semid);

    pthread_mutex_lock(&(_threadV->m_mutex));

    Vector_Append(_threadV->m_vec, _thread);

    pthread_mutex_unlock(&(_threadV->m_mutex));
}
