#include <stdlib.h>/*malloc, free*/
#include <sys/types.h>/*forc*/
#include <unistd.h>/*forc*/
#include <semaphore.h>/*semaphore*/
#include <pthread.h>/*mutex, threads*/

#include "Trigger.h"

#define FILEMASK "*.cdr"
#define DIRECTORY "../Insight/mnt/cdr"

/*
    For start i will not use config file.
    I will use fix definition and after the program will work i will add this fitcher.
*/

typedef enum
{
    SEND_CHANEL = 0,
    STOP_CHANEL
}SemType;


struct Trigger
{
    size_t          m_magic;
    Message*        m_message;
    long            m_messageChanel;
    int             m_inPause;
};

/*
    Called by insight.
    Create trigger.
    Initialize the parameters.
*/
Trigger* Trigger_Create(const char* _config, Message* _message, long _chanel)
{
    return NULL;
}

/*
    Called by insight.
    Destroy trigger.
*/
void Trigger_Destroy(Trigger* _trigger);

/*
    Called by insight.
    Look for cdr files in the config path.
    Open the reader in new proccess with the cdr file name and the message pointer and chanel.
    Wait for new files in the config path. 
    Open the reader in new proccess with the cdr file name and the message pointer and chanel.
*/
int Trigger_Run(Trigger* _trigger);

/*
    Called by insight.
    Send message for the readers to stop.
*/
int Trigger_Pause(Trigger* _trigger);

