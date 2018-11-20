#include <string.h>/*strcpy*/
#include <sys/types.h>/*getpid*/
#include <unistd.h>/*getpid*/
#include <stdlib.h>/*free*/

#include "Parser.h"
#include "log.h"
#include "CDR.h"

#define NUM_OF_PARAMS 13


/*
    Breack the line in to cdr structure. 
*/

typedef int(*CdrFunc)(CDR*, char*);

CDR* Parser_BreakLine(const char* _cdrLine)
{
    int i = 0, status = 0;
    CDR* cdr;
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
    
    cdr = CDR_Create();
    if(!cdr)
    {
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, CDR create fail.", getpid());
        return NULL;
    }

    ZLOG("Reader", LOG_TRACE, "Proccess %ld, CDR create.", getpid());

    strcpy(lineCopy, _cdrLine);
    buff = strtok(lineCopy, "|");

    for(i = 0; i < NUM_OF_PARAMS ; ++i)
    {
        if(buff)
        {
            status = cdrFuncArr[i](cdr, buff);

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
        free(cdr);
        ZLOG("Reader", LOG_ERROR, "Proccess %ld, Parser invalid line.", getpid());
        return NULL;
    } 

    return cdr;
}