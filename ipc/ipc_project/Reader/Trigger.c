#include <stdlib.h>/*malloc, free*/
#include <sys/types.h>/*forc*/
#include <unistd.h>/*forc*/
#include <semaphore.h>/*semaphore*/
#include <pthread.h>/*mutex, threads*/

#include "Trigger.h"
#include "log.h"
#include "Reader.h"
#include "Message.h"

#define FILEMASK        "*.cdr"
#define DIRECTORY       "../Insight/mnt/cdr"
#define NUM_OF_FILES    6
#define READER_PATH     "../Reader/ReaderMain.out"

#define MAGIC           0xfddeeffff76
#define IS_INVALID(T)   (((T) == NULL) || (T)->m_magic != MAGIC)


/*
    For start i will not use config file.
    I will use fix definition and after the program will work i will add this fitcher.
*/

struct Trigger
{
    size_t          m_magic;
    int             m_messageId;        /*Message id*/
    long            m_messageChanel;    /*Message chanel betwin reader and aggregator*/
    long            m_endChanel;        /*Message chanel with the reader (out chanel)*/
    int             m_semaphoreId;      /*Semaphore id, contain two semaphores one to count the readers and one as mutex*/
};

/****************
argUpdate
*****************/
static char** argUpdate(char* _argvReader[], char* _msqidString, char* _messageChanel, char* _endChanel, char* _fileName)
{
    _argvReader[0] = READER_PATH;
    _argvReader[1] = "-i";
    _argvReader[2] = _msqidString;
    _argvReader[3] = "-f";
    _argvReader[4] = _fileName;
    _argvReader[5] = "-c";
    _argvReader[6] = _messageChanel;
    _argvReader[7] = "-e";
    _argvReader[8] = _endChanel;
    _argvReader[9] = NULL;

    return _argvReader;
}



/****************************************************************************************************************/

/****************
Trigger_Create
*****************/
Trigger* Trigger_Create(const char* _config, long _messageChanel, long _endChanel, int _messageId, int _semaphoreId)
{
    Trigger* trigger;
    
    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(_messageChanel < 1 || _endChanel < 1 || _messageId < 1)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return NULL;
    }

    trigger = (Trigger*)malloc(sizeof(Trigger));

    if(NULL == trigger)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Trigger allocation fail.", getpid());
        return NULL;
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Trigger allocation.", getpid());

    trigger->m_messageId        = _messageId;
    trigger->m_messageChanel    = _messageChanel;
    trigger->m_endChanel        = _endChanel;
    trigger->m_semaphoreId      = _semaphoreId;

    trigger->m_magic = MAGIC;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End.", getpid());

    return trigger;
}

/****************
Trigger_Destroy
*****************/
void Trigger_Destroy(Trigger* _trigger)
{
    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_trigger))
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return;
    }

    _trigger->m_magic = 0;

    free(_trigger);

    ZLOG("Message", LOG_TRACE, "Proccess %ld, End.", getpid());
}

/****************
Trigger_Run
*****************/
int Trigger_Run(const Trigger* _trigger)
{
    char* cdrFile[] = {"../Insight/mnt/cdr/cdrLong.cdr", "../Insight/mnt/cdr/cdr1.cdr", "../Insight/mnt/cdr/cdr2.cdr", "../Insight/mnt/cdr/cdr3.cdr", "../Insight/mnt/cdr/cdr4.cdr", "../Insight/mnt/cdr/cdr5.cdr"};
    char* argvReader[16];
    char msqidStr[32], messageChanelStr[32], endChanelStr[32];
    int i, proccessId;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_trigger))
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return -1;
    }


    sprintf(msqidStr,           "%d",  _trigger->m_messageId);
    sprintf(messageChanelStr,   "%ld", _trigger->m_messageChanel);
    sprintf(endChanelStr,       "%ld", _trigger->m_endChanel);

    for(i = 0 ; i < NUM_OF_FILES ; ++i)
    {
        argUpdate(argvReader, msqidStr, messageChanelStr, endChanelStr, cdrFile[i]);
        proccessId = fork();

        ZLOG("Reader", LOG_TRACE, "Proccess %ld, Fork() = %ld.", getpid(), proccessId);

        if(0 == proccessId)
        {
            execv(READER_PATH, argvReader);
            return 0;
        }
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End.", getpid());

    return 0;
}

/*
    Called by insight.
    Send message for the readers to stop.
*/
int Trigger_Pause(Trigger* _trigger);

