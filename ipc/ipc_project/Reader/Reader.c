#include <stdio.h>/*FILE*/
#include <stdlib.h>/*malloc, free*/
#include <string.h>/*memcpy*/
#include <sys/ipc.h>/*semaphore*/
#include <sys/sem.h>/*semaphore*/

#include "Reader.h"
#include "log.h"
#include "CDR.h"

#define DIRECTORY "../Insight/mnt/read"
#define MAGIC 0xffddeeaa
#define MAX_LINE 256

#define IS_INVALID(R) (((R) == NULL) || (R)->m_magic != MAGIC)

struct Reader
{
    size_t          m_magic;
    FILE*           m_cdr;              /*Pointer to CDR file*/
    FILE*           m_statusFile;       /*Pointer to status file. (name of CDR file and place in the file*/
    long            m_messageChanel;    /*Message chanel with the aggregator (out chanel)*/
    long            m_endChanel;        /*Message chanel with the trigger (in chanel)*/
    int             m_messageId;        /*Message id*/
    int             m_semId;            /*Semaphore id, contain two semaphores one to count the readers and one as mutex*/
};

typedef int(*CdrFunc)(CDR*, char*);


/*
    Breack the line in to cdr structure. 
*/
/****************
Parser_BreakLine
*****************/
CDR* Parser_BreakLine(CDR* _cdr, const char* _cdrLine)
{
    int i = 0, status = 0;
    char lineCopy[256], *buff;
    CdrFunc cdrFuncArr[NUM_OF_PARAMS] = {
                                CdrIMSI_Set,
                                CdrMSISDN_Set,
                                CdrIMEI_Set,
                                CdrOperatorName_Set,
                                CdrMCCMNC_Set,
                                CdrCallType_Set,
                                CdrCallDate_Set,
                                CdrCallTime_Set,
                                CdrDuration_Set,
                                CdrDownload_Set,
                                CdrUpload_Set,
                                CdrPartyMSISDN_Set,
                                CdrPartyMCCMNC_Set,
                            };
    
    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Parser start.", getpid());
    
    if(!_cdr)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Invalid CDR.", getpid());
        return NULL;
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, CDR create.", getpid());

    strcpy(lineCopy, _cdrLine);
    buff = strtok(lineCopy, "|");

    for(i = 0; i < NUM_OF_PARAMS ; ++i)
    {
        if(buff)
        {
            status = cdrFuncArr[i](_cdr, buff);

            if(status != 0)
            {
                break;
            }

            buff = strtok(NULL, "|");
        }
        else
        {
            break;
        }
    }

    if(i != NUM_OF_PARAMS)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Parser invalid line.", getpid());
        return NULL;
    } 

    return _cdr;
}

/**********************************************************************************************************/

/***************
Reader_Create
*****************/
Reader* Reader_Create(const char* _fileName, long _place, long _messageChanel, long _endChanel, int _messageId, int _semaphoreId)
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
/*
    StatusFile will be open in the next vertion.
*/
    reader->m_statusFile = NULL;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, Create message.", getpid());

    reader->m_semId         = _semaphoreId;
    reader->m_messageId     = _messageId;
    reader->m_messageChanel = _messageChanel;
    reader->m_endChanel     = _endChanel;
    reader->m_magic         = MAGIC;

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End.", getpid());

    return reader;
}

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
        Update the status file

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
            ZLOG("Reader", LOG_ERROR, "Proccess %ld, Invalid cdr line: line-%s.", getpid(), line);
        }
    }

    CDR_Destroy(cdr);

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, End, send %d lines.", getpid(), nLines);

    return nLines;
}
