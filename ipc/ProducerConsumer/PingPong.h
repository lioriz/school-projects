#ifndef __PINGPONG_H__
#define __PINGPONG_H__

#include <sys/types.h>/*key_t*/
#include <sys/ipc.h>/*key_t*/

#define DEFULT_FILE_NAME "ping.c"
#define EXIT_MESSAGE "EOF"
#define MESSAGE_MAX_SIZE 256
#define PING_CHANNEL 5
#define PONG_CHANNEL 6
#define EOF_CHANNEL 4
#define PING_MESSAGE "ping message number"
#define PONG_MESSAGE "pong message number"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wvariadic-macros"

#define VARIADIC(I, ...) if((I).m_verbose){fprintf (stderr, __VA_ARGS__);}

#pragma GCC diagnostic pop

typedef enum
{
    PING_COUNT_SEM = 0,
    PONG_COUNT_SEM,
    EMPTY_SEM,
    FULL_SEM,
    SEM_NUM 
}Sem;

typedef struct
{
    char* m_fileName;
    int m_nOfMessage;
    int m_simulation;
    int m_nOfProducers;
    int m_nOfCostumers;
    char m_verbose;
}Info;

int PingPongUp(const int _semid, const int _index, const short _amount, const short _flag);

int PingPongDown(const int _semid, const int _index, const short _amount, const short _flag);

int PingPongWaitForZero(const int _semid, const int _index);

int SemCreate(int* _semid, Info _info);

int MsqCreate(int* _msqid, Info _info);

key_t KeyCreate(Info _info);

int DeleteFunc(const int _msqid, const int _semid, const Info _info);

int EndMessage(const Info _info, const int _msqid);

int PingPongDecrease(const int _semid, const Info _info, Sem _pingPongCount);

#endif /*__PINGPONG_H__*/
