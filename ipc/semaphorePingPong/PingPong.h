#ifndef __PINGPONG_H__
#define __PINGPONG_H__

#include <sys/types.h>/*key_t*/

#define DEFULT_FILE_NAME "ping.c"
#define EXIT_MESSAGE "EOF"
#define MESSAGE_MAX_SIZE 256
#define PING_CHANNEL 4
#define PONG_CHANNEL 6
#define EOF_CHANNEL 5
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
    LOCK_GET_SEM,
    SEM_NUM 
}Sem;

typedef struct
{
    char* m_fileName;
    int m_nOfMessage;
    int m_simulation;
    char m_verbose;
    char m_create;
    char m_delete;
}Info;

typedef struct 
{
    long m_type;
    char m_text[MESSAGE_MAX_SIZE];
}My_msgbuf;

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
