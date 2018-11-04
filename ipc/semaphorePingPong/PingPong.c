#include <stdio.h>/*perror*/
#include <sys/types.h>/*semop*/
#include <sys/ipc.h>/*semop*/
#include <sys/sem.h>/*semop*/

typedef struct sembuf Sembuf;

int PingPongUp(const int _semid, const int _index, const short _amount, const short _flag)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = _amount;
    sem.sem_flg = _flag;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop up");
        return 0;
    }

    return 1;
}

int PingPongDown(const int _semid, const int _index, const short _amount, const short _flag)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = -_amount;
    sem.sem_flg = _flag;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop down");
        return 0;
    }

    return 1;
}

int PingPongWaitForZero(const int _semid, const int _index)
{
    Sembuf sem;

    sem.sem_num = _index;
    sem.sem_op = 0;
    sem.sem_flg = 0;
    
    if(semop(_semid, &sem, 1) == -1)
    {
        perror("semop wait for zero");
        return 0;
    }

    return 1;
}
