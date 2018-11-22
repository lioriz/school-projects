#include <stdio.h>/*FILE*/
#include <stdlib.h>/*malloc, free*/
#include <string.h>/*memcpy*/
#include <sys/ipc.h>/*semaphore*/
#include <sys/sem.h>/*semaphore*/

#include "Reader.h"
#include "log.h"
#include "CDR.h"

#define FILEMASK "*.status"
#define DIRECTORY "../Insight/mnt/read"
#define MAGIC 0xffddeeaa
#define MAX_LINE 256

#define IS_INVALID(R) (((R) == NULL) || (R)->m_magic != MAGIC)

/*
    For start i will not use config file.
    I will use fix definition and after the program will work i will add this fitcher.
*/

struct Reader
{
    size_t          m_magic;
    FILE*           m_cdr;
    FILE*           m_statusFile;
    int*            m_semId;
    long            m_messageChanel;
    long            m_endChanel;
    int             m_messageId;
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
/***************
Reader_Create
*****************/
Reader* Reader_Create(const char* _fileName, long _place, long _messageChanel, long _endChanel, int _messageId, int* _semaphoreId)
{
    Reader* reader;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(_fileName == NULL)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Uninitialized arguments.", getpid());
        return NULL;
    }
    
    reader = (Reader*)malloc(sizeof(Reader));

    if(NULL == reader)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Reader allocation fail.", getpid());
        return NULL;
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Reader allocation.", getpid());

    reader->m_cdr = fopen(_fileName, "r");

    if(NULL == reader->m_cdr)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Open CDR file fail.", getpid());
        free(reader);
        return NULL;
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Open CDR file.", getpid());

    fseek(reader->m_cdr, _place, SEEK_SET);
 /**/   
    reader->m_statusFile = NULL;
/**/

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Create message.", getpid());

    reader->m_semId         = _semaphoreId;
    reader->m_messageId     = _messageId;
    reader->m_messageChanel = _messageChanel;
    reader->m_endChanel     = _endChanel;
    reader->m_magic         = MAGIC;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End.", getpid());

    return reader;
/*TODO
    Open status file in the read directory with the right path, update the status to un read.
    Change the cdr file path to read directory.
    Use? strtok, sprintf func to create the new and rename func to change path.


    Semaphore up for reader count.  
*/  
}

/*
    Close the status and cdr file.
    Destroy the reader.
*/
/***************
Reader_Destroy
*****************/
void Reader_Destroy(Reader* _reader)
{
    int stat = 0;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_reader))
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Invalid reader.", getpid());

        return;
    }

    if(_reader->m_cdr)
    {
        stat = fclose(_reader->m_cdr);

        if(stat != 0)
        {
            ZLOG("Reader", LOG_ERROR, "Proccess %ld, CDR file close fail.", getpid());
            perror("fclose");
        }

        ZLOG("Reader", LOG_TRACE, "Proccess %ld, CDR file close.", getpid());
    }

    if(_reader->m_statusFile)
    {
        stat = fclose(_reader->m_statusFile);

        if(stat != 0)
        {
            ZLOG("Reader", LOG_ERROR, "Proccess %ld, Status file close fail.", getpid());
            perror("fclose");
        }

        ZLOG("Reader", LOG_TRACE, "Proccess %ld, Status file close.", getpid());
    }

    _reader->m_magic = 0;

    free(_reader);

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End.", getpid());
}


/*
    Read line from the file, pars it and send it to aggregator.
    Update the status file.
    Close and delete the status file on cdr EOF.
*/
/***************
Reader_Read
*****************/
int Reader_Read(Reader* _reader)
{
/*  long place = 0;*/
    int nLines = 0;
    char line[256], *stat;
    size_t size;
    CDR* cdr;
    Msgbuf send;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_reader))
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Invalid reader.", getpid());

        return -1;
    }

    cdr = CDR_Create();

    if(NULL == cdr)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, CDR create fail.", getpid());

        return -1;
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, CDR create.", getpid());

    size = CDR_Size();

    send.m_chanel = _reader->m_messageChanel;
    send.m_size = size;

    while(!feof(_reader->m_cdr))
    {
        stat = fgets(line, MAX_LINE, _reader->m_cdr);

        if(NULL == stat)
        {
            ZLOG("Reader", LOG_TRACE, "Proccess %ld, EOF.", getpid());
            break;
        }

        ZLOG("Reader", LOG_TRACE, "Proccess %ld, Read Line: %s.", getpid(), line);
/*
        place = ftell(_reader->m_cdr);
*/
        cdr = Parser_BreakLine(cdr, line);

        ZLOG("Reader", LOG_TRACE, "Proccess %ld, Parser.", getpid());

        if(cdr)
        {               
            memcpy(send.m_context, cdr, size);
            
            Message_Send(_reader->m_messageId, &send, 0);

            ++nLines;

            ZLOG("Reader", LOG_TRACE, "Proccess %ld, CDR message send.", getpid());
        }
        else
        {
            ZLOG("Reader", LOG_ERROR, "Proccess %ld, Invalid cdr line: %s.", getpid(), line);
        }
    }

    CDR_Destroy(cdr);

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End, send %d lines.", getpid(), nLines);

    return nLines;

/*TODO
    Update the status file.
    Wait for stop message.
    Semaphore down.
    If not the last reader send stop message.
    Close and delete the status file on cdr eof. 
*/  
}
