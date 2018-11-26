#include <string.h> 
#include <stdlib.h> 
#include <unistd.h>

#include"log.h"
#include "CDR.h"

#define MAGIC 0xdeadbeaf15


#define IS_INVALID(C) (((C) == NULL) || (C)->m_magic != MAGIC)

struct CDR 
{
    size_t              m_magic;
    char                m_IMSI[16];         /*User IMSI*/
    char                m_MSISDN[16];       /*User MSISDN*/
    char                m_OperatorName[64]; /*User operator brand name*/
    char                m_PartyMSISDN[16];  /*Party MSISDN*/
    char                m_IMEI[16];         /*User IMEI*/
    char                m_MCCMNC[8];        /*User MCC/MNC*/
    char                m_PartyMCCMNC[16];  /*Party MCC/MNC*/
    char                m_CallType[8];      /*Call Type [MOC, MTC, SMS-MO, SMS-MT, GPRS]*/
    char                m_CallDate[16];     /*Call date [DD/MM/YYYY]*/
    char                m_CallTime[16];     /*Call time [HH:MM:SS]*/
    unsigned long       m_duration;         /*call duration [sec]*/
    unsigned long       m_upload;           /*Data uploaded [MB]*/
    unsigned long       m_download;         /*Data downloaded [MB]*/
};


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
