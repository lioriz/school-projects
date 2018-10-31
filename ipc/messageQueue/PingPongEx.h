#ifndef __PINGPONG_H__
#define __PINGPONG_H__

#define DEFULT_FILE_NAME "pingEx.c"
#define EXIT_MESSAGE "EOF"
#define MESSAGE_MAX_SIZE 256
#define PING_CHANNEL 4
#define PONG_CHANNEL 6
#define PING_COUNT 5
#define PING_MESSAGE "ping message number"
#define PONG_MESSAGE "pong message number"

typedef struct
{
    char* m_fileName;
    int m_nOfMessage;
    int m_simulation;
    char m_verbose;
    char m_create;
    char m_delete;
}PingInfo;

typedef struct
{
    char* m_fileName;
    int m_simulation;
    char m_verbose;
}PongInfo;


typedef struct 
{
    long m_type;
    char m_text[MESSAGE_MAX_SIZE];
}My_msgbuf;







#endif /*__PINGPONG_H__*/