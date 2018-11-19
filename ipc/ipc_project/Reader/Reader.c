#include <stdio.h>/*FILE*/
#include <stdlib.h>/*malloc, free*/
#include <sys/types.h>/*forc*/
#include <unistd.h>/*forc*/
#include <semaphore.h>/*semaphore*/
#include <pthread.h>/*mutex, threads*/

#include "Reader.h"
#include "Parser.h"

#define FILEMASK "*.status"
#define DIRECTORY "../Insight/mnt/read"

/*
    For start i will not use config file.
    I will use fix definition and after the program will work i will add this fitcher.
*/

struct Reader
{
    size_t          m_magic;
    Message*        m_message;
    long            m_messageChanel;
    FILE*           m_cdr;
    FILE*           m_status;
    int*            m_semId;
};

/*
    The reader function executed in proccess that create by trigger.  
*/

/*
    Create and initialize reader.
    Move the file to read folder.
    Open the cdr file.
    Create status file with the information about cdr readded file 
*/
Reader* Reader_Create(char* _fileName, Message* _message, long _chanel, int* _readerSem);

/*
    Close the status and cdr file.
    Destroy the reader.
*/
void Reader_Destroy(Reader* _reader);


/*
    Read line from the file.
    Update the status file.
    Close the cdr file on cdr EOF.
    Close and delete the status file on cdr EOF.
*/
int Reader_Read(Reader* _reader, char* _line);
