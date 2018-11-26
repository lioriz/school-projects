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
    int             m_msqid;    /*Message id*/
    long            m_chanels;  /*Message chanels counter*/
};
 
/*************
Message_Create
**************/
Message* Message_Create(const char* _fileName, int _projId)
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

    if(key == -1)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid key.", getpid());
    }
    

    message->m_msqid = msgget(key, 0666 | IPC_CREAT);

    if(message->m_msqid < 1)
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
void Message_Destroy(Message* _message)
{
    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message.", getpid());
        return;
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
int Message_Send(int _msqid, Msgbuf* _send, int _flag)
{
    int stat = 0;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(_msqid < 1)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message id.", getpid());
        return -1;
    }

    stat = msgsnd(_msqid, _send, sizeof(long) + _send->m_size, _flag);
    
    if(0 == stat)
    {
        ZLOG("Message", LOG_TRACE, "Proccess %ld, Send message.", getpid());
    }
    else
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Send message fail, msgid- %d.", getpid(), _msqid);
        perror("Message_Send");
    }
    
    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return stat;
}

/*************
Message_Receive
**************/
int Message_Receive(int _msqid, unsigned long _chanel, Msgbuf* _receive, int _flag)
{
    size_t stat = 0;

    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(_msqid < 1)
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message id.", getpid());
        return -1;
    }

    stat = msgrcv(_msqid, _receive, sizeof(Msgbuf), _chanel, _flag);
    if(stat > 0)
    {
        ZLOG("Message", LOG_TRACE, "Proccess %ld, Receive message.", getpid());
    }
    else
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Receive message fail.", getpid());
        perror("Message_Send");
    }
    
    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return 0;
}

/*************
Message_GetChanel
**************/
long Message_GetChanel(Message* _message)
{
    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message.", getpid());
        return 0;
    }

    ++_message->m_chanels;

    if(_message->m_chanels <= 0)
    {
        _message->m_chanels = 1;
    }

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return _message->m_chanels;
}

/*************
Message_GetID
**************/
int Message_GetID(const Message* _message)
{
    ZLOG("Message", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_message))
    {
        ZLOG("Message", LOG_ERROR, "Proccess %ld, Invalid message.", getpid());
        return 0;
    }

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());

    return _message->m_msqid;
}