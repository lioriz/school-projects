#include <string.h> 
#include <stdlib.h> 
#include <unistd.h>

#include"log.h"
#include "CDR.h"

#define MAGIC 0xdeadbeaf15
#define NUM_OF_PARAMS 13

#define IS_INVALID(C) (((C) == NULL) || (C)->m_magic != MAGIC)

struct CDR 
{
    size_t              m_magic;
    char                m_IMSI[16];
    char                m_OperatorName[64];
    char                m_MSISDN[16];
    char                m_PartyMSISDN[16];
    char                m_IMEI[16];
    char                m_MCCMNC[8];
    char                m_PartyMCCMNC[16];
    char                m_CallType[8];
    char                m_CallDate[16];
    char                m_CallTime[16];
    unsigned long       m_duration;
    unsigned long       m_upload;
    unsigned long       m_download;
};

typedef int(*CdrFunc)(CDR*, char*);

/****************
CDR_Create
*****************/
CDR* CDR_Create(void)
{
    CDR* cdr;

    cdr = (CDR*)malloc(sizeof(CDR));

    if(!cdr)
    {
        return NULL;
    }

    cdr->m_magic = MAGIC;

    return cdr;
}

/****************
CDR_Destroy
*****************/
void CDR_Destroy(CDR* _CDR)
{
    if(IS_INVALID(_CDR))
    {
        return;
    }

    free(_CDR);
}

/****************
CDR_Size
*****************/
size_t CDR_Size(void)
{
    return sizeof(CDR);
}


/****************
CDR_Set
*****************/

int CdrIMSI_Set(CDR* _CDR, char* _imsi)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_IMSI, _imsi))
    {
        return -1;
    }

    return 0;
}

int CdrMSISDN_Set(CDR* _CDR, char* _msisdn)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_MSISDN, _msisdn))
    {
        return -1;
    }

    return 0;
}

int CdrIMEI_Set(CDR* _CDR, char* _imei)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_IMEI, _imei))
    {
        return -1;
    }

    return 0;
}

int CdrMCCMNC_Set(CDR* _CDR, char* _mccMnc)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_MCCMNC, _mccMnc))
    {
        return -1;
    }

    return 0;
}

int CdrDuration_Set(CDR* _CDR, char* _duration)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    _CDR->m_duration = atol(_duration);

    return 0;
}

int CdrUpload_Set(CDR* _CDR, char* _upload)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    _CDR->m_upload = atol(_upload);

    return 0;
}

int CdrDownload_Set(CDR* _CDR, char* _download)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    _CDR->m_download = atol(_download);

    return 0;
}

int CdrPartyMSISDN_Set(CDR* _CDR, char* _partyMsisdn)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_PartyMCCMNC, _partyMsisdn))
    {
        return -1;
    }

    return 0;
}

int CdrPartyMCCMNC_Set(CDR* _CDR, char* _partyMccMnc)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_PartyMCCMNC, _partyMccMnc))
    {
        return -1;
    }

    return 0;
}

int CdrOperatorName_Set(CDR* _CDR, char* _operatorName)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_OperatorName, _operatorName))
    {
        return -1;
    }

    return 0;
}

int CdrCallType_Set(CDR* _CDR, char* _callType)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_CallType, _callType))
    {
        return -1;
    }

    return 0;
}

int CdrCallDate_Set(CDR* _CDR, char* _callDate)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_CallDate, _callDate))
    {
        return -1;
    }

    return 0;
}

int CdrCallTime_Set(CDR* _CDR, char* _callTime)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_CDR->m_CallTime, _callTime))
    {
        return -1;
    }

    return 0;
}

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

/****************
CDR_Get
*****************/


int CdrIMSI_Get(CDR* _CDR, char* _imsi)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_imsi, _CDR->m_IMSI))
    {
        return -1;
    }

    return 0;
}

int CdrMSISDN_Get(CDR* _CDR, char* _msisdn)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_msisdn, _CDR->m_MSISDN))
    {
        return -1;
    }

    return 0;
}

int CdrIMEI_Get(CDR* _CDR, char* _imei)

{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_imei, _CDR->m_IMEI))
    {
        return -1;
    }

    return 0;
}

int CdrMCCMNC_Get(CDR* _CDR, char* _mccMnc)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_mccMnc, _CDR->m_MCCMNC))
    {
        return -1;
    }

    return 0;
}

int CdrDuration_Get(CDR* _CDR, unsigned long* _duration)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    *_duration = _CDR->m_duration;

    return 0;
}

int CdrUpload_Get(CDR* _CDR, unsigned long* _upload)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    *_upload = _CDR->m_upload;

    return 0;
}

int CdrDownload_Get(CDR* _CDR, unsigned long* _download)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    *_download = _CDR->m_download;

    return 0;
}

int CdrPartyMSISDN_Get(CDR* _CDR, char* _partyMsisdn)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_partyMsisdn, _CDR->m_PartyMSISDN))
    {
        return -1;
    }

    return 0;
}

int CdrPartyMCCMNC_Get(CDR* _CDR, char* _partyMccMnc)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_partyMccMnc, _CDR->m_PartyMCCMNC))
    {
        return -1;
    }

    return 0;
}

int CdrOperatorName_Get(CDR* _CDR, char* _operatorName)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_operatorName, _CDR->m_OperatorName))
    {
        return -1;
    }

    return 0;
}

int CdrCallType_Get(CDR* _CDR, char* _callType)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_callType, _CDR->m_CallType))
    {
        return -1;
    }

    return 0;
}

int CdrCallDate_Get(CDR* _CDR, char* _callDate)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_callDate, _CDR->m_CallDate))
    {
        return -1;
    }

    return 0;
}

int CdrCallTime_Get(CDR* _CDR, char* _callTime)
{
    if(IS_INVALID(_CDR))
    {
        return -1;
    }

    if(!strcpy(_callTime, _CDR->m_CallTime))
    {
        return -1;
    }

    return 0;
}
