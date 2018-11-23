#include <stdio.h>/*FILE*/
#include <stdlib.h>/*malloc, free*/
#include <string.h>/*strcpy, strcmp*/
#include <unistd.h>/*getpid*/

#include "SubDataManager.h"
#include "log.h"
#include "SubContainer.h"
#include "SubDataObject.h"
#include "CDR.h"

#define MAGIC 0xffddeeca63
#define CAPCITY 1024

#define IS_INVALID(M) (((M) == NULL) || (M)->m_magic != MAGIC)


static int s_callTypeTble[5];


size_t HashMSISDN(const void* _key)
{
    char* key = (char*)_key;
    
    return atol(key); 
}

int MsisdnEqual(const void* _firstKey, const void* _secondKey)
{
    char* firstKey =  (char*)_firstKey;
    char* secondKey =  (char*)_secondKey;

    return !strcmp(firstKey, secondKey);
}

int	ObjactToFile(const void* _key, void* _value, void* _context)
{
    
    
    return 1;
}


struct SubDM
{
    size_t          m_magic;
    SubContainer*   m_subC;
};

void CallTypeTbleInit()
{
    s_callTypeTble[0] = 'M' + 'O' + 'C';
    s_callTypeTble[1] = 'M' + 'T' + 'C';
    s_callTypeTble[2] = 'S' + 'M' + 'S' + '-' + 'M' + 'O';
    s_callTypeTble[3] = 'S' + 'M' + 'S' + '-' + 'M' + 'T';
    s_callTypeTble[4] = 'G' + 'P' + 'R' + 'S';
}

/***************
GetCallType
****************/
CallType GetCallType(char* _callType)
{
    int i, lettersSum = 0;

    for(i = 0 ; _callType[i] && i < 6 ; ++i)
    {
        lettersSum += _callType[i];
    }

    if(lettersSum == s_callTypeTble[0])
    {
        return MOC;
    }
    if(lettersSum == s_callTypeTble[1])
    {
        return MTC;
    }
    if(lettersSum == s_callTypeTble[2])
    {
        return SMS_MO;
    }
    if(lettersSum == s_callTypeTble[3])
    {
        return SMS_MO;
    }
    if(lettersSum == s_callTypeTble[4])
    {
        return GPRS;
    }

    return -1;
}

/**************************************************/
/***************
SubDM_Create
****************/
SubDM* SubDM_Create(void)
{
    SubDM* subDm;
    
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    CallTypeTbleInit();

    subDm = (SubDM*)malloc(sizeof(SubDM));

    if(NULL == subDm)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, SubDataManager allocation fail.", getpid());
        return NULL;    
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, SubDataManager allocation.", getpid());
    
    subDm->m_subC = SubContainer_Create(CAPCITY, HashMSISDN, MsisdnEqual);

    if(NULL == subDm->m_subC)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, SubContainer create fail.", getpid());
        free(subDm);
        return NULL;    
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, SubContainer create.", getpid());
        
    subDm->m_magic = MAGIC;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return subDm;
}


/***************
SubDM_Destroy
****************/
void SubDM_Destroy(SubDM* _subDM)
{
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subDM))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Invalid argument.", getpid());
        return;
    }

    SubContainer_Destroy(_subDM->m_subC, SubDO_KeyDestroy, SubDO_Destroy);

    _subDM->m_magic = 0;
    
    free(_subDM);

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return;
}


/***************
SubDM_Upsert
****************/
int SubDM_Upsert(SubDM* _subDM, void* _cdr)
{
    CallType type;
    unsigned long duration, download, upload;
    char mccMnc[8], partyMccMnc[8], msisdnKey[16], callType[8];
    int stat;
    CDR* cdr = (CDR*)_cdr;
    SubDO* subDobject;
    void* key;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subDM))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Invalid argument.", getpid());
        return -1;
    }

    CdrMSISDN_Get(cdr, msisdnKey);
    CdrMCCMNC_Get(cdr, mccMnc);
    CdrDuration_Get(cdr, &duration);
    CdrUpload_Get(cdr, &upload);
    CdrDownload_Get(cdr, &download);
    CdrPartyMCCMNC_Get(cdr, partyMccMnc);
    CdrCallType_Get(cdr, callType);

    type = GetCallType(callType);
    
    subDobject = SubDO_Create(type, duration, download, upload, msisdnKey, mccMnc, partyMccMnc, &key);

    if(NULL == subDobject)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, SubDO create fail.", getpid());    
        return -1;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, SubDO create.", getpid());    

    stat = SubContainer_Upsert(_subDM->m_subC, key, subDobject, SubDO_Update);
    if(0 == stat)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Upsert fail.", getpid());  
        SubDO_Destroy(subDobject);  
        SubDO_KeyDestroy(key); 
        return -1; 
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Upsert.", getpid());

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}


/***************
SubDM_GetCDR
****************/
int SubDM_GetSubscriber(const SubDM* _subDM, const void* _searchKey, const char* _fileName);
{
    FILE* report;
    SubDO* subDO;
    int stat;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subDM) || _fileName == NULL)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Invalid argument.", getpid());
        return -1;
    }

    report = fopen(_fileName, "w");

    if(NULL == report)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, File open fail.", getpid());
        return -1;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, File open.", getpid());
    
    ReportHeader(report);

    stat = SubContainer_Get(SubContainer* _subC, const void* _key, const void** _object);



    
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return 0;
}


/***************
SubDM_ExtractCDR
****************/
int SubDM_ExtractCDR(SubDM* _subDM, void* _searchKey, void** _cdr);

