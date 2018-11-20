#include <stdlib.h>/*malloc, free*/
#include <sys/types.h>/*message_queue, ftok*/
#include <sys/ipc.h>/*message_queue, ftok*/
#include <sys/msg.h>/*message_queue*/

#include "Message.h"
#include "log.h"

#define MAGIC 0xddeeffff76
#define IS_INVALID(M) (((M) == NULL) || (M)->m_magic != MAGIC)

struct Message
{
    size_t          m_magic;
    int             m_msqid;
    unsigned long   m_chanels;
};

typedef struct 
{
    long    m_type;
    void*   m_contex;
} Msgbuf;

/*************
Message_Create
**************/
Message* Message_Create(const char* _fileName, char _projId)
{
    Message* message;
    key_t key;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(NULL == _fileName)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return NULL;
    }

    message = (Message*)malloc(sizeof(Message));

    if(NULL == message)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Message allocate fail.", getpid());
        return NULL;
    }

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Message allocate.", getpid());

    key = ftok(_fileName, _projId);

    message->m_msqid = msgget(key, 0666 | IPC_CREAT);

    if(-1 == message->m_msqid)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Message open fail.", getpid());
        free(message);
        return NULL;
    }

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Message queue open.", getpid());

    message->m_chanels = 0;

    message->m_magic = MAGIC;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return message;
}


/*************
Message_Destroy
**************/
Message* Message_Destroy(Message* _message)
{
    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_TRACE, "Proccess %ld, Invalid message.", getpid());
        return NULL;
    }

    msgctl(_message->m_msqid, IPC_RMID, NULL);
    ZLOG("Message", LOG_TRACE, "Proccess %ld, Message queue removed.", getpid());

    _message->m_magic = 0;

    free(_message);

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());
}

/*************
Message_Send
**************/
int Message_Send(Message* _message, unsigned long _chanel, void* _contex, int _flag)
{
    Msgbuf send;
    int stat = 0;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message.", getpid());
        return -1;
    }

    send.m_type = _chanel;
    send.m_contex = _contex;

    stat = msgsnd(_message->m_msqid, &send, sizeof(Msgbuf), _flag);
    if(0 == stat)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Send message.", getpid());
    }
    else
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Send message fail.", getpid());
    }
    
    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return stat;
}

/*************
Message_Receive
**************/
int Message_Receive(Message* _message, unsigned long _chanel, void** _contex, int _flag)
{
    Msgbuf receive;
    size_t stat = 0;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message.", getpid());
        return -1;
    }

    stat = msgrcv(_message->m_msqid, &receive, sizeof(Msgbuf), _chanel, _flag);
    if(stat > 0)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Receive message.", getpid());
    }
    else
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Receive message fail.", getpid());
    }
    
    *_contex = receive.m_contex;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return (stat == -1) ? stat : 0;
}

/*************
Message_GetChanel
**************/
unsigned long Message_GetChanel(Message* _message)
{
    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message.", getpid());
        return -1;
    }

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return _message->m_chanels ++;
}