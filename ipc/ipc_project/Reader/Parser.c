#include <string.h>
#include "Parser.h"
#include "CDR.h"

#define NUM_OF_PARAMS 13


/*
    Breack the line in to cdr structure. 
*/

typedef int(*CdrFunc)(CDR*, char*);

void* Parser_BreakLine(const char* _cdrLine)
{
    int i = 0;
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
    
    cdr = CDR_Create();
    if(!cdr)
    {
        return cdr;
    }

    strcpy(lineCopy, _cdrLine);
    buff = strtok(lineCopy, "|");

    for(i = 0; i < NUM_OF_PARAMS ; ++i)
    {
        if(NULL != buff)
        {
            cdrFuncArr[i](cdr, buff);
            
            buff = strtok(NULL, "|");
        }
        else
        {
            break;
        }
    }

    return (i == NUM_OF_PARAMS) ? cdr : NULL; 
}