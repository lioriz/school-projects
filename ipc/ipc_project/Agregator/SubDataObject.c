#include <stdlib.h>/*malloc, free*/
#include <unistd.h>/*getpid*/
#include <string.h>/*strcmp*/

#include "SubDataObject.h"
#include "log.h"

#define MAGIC 0xdeadeaf15

#define IS_INVALID(O) (((O) == NULL) || (O)->m_magic != MAGIC)


struct SubDO
{
    size_t          m_magic;
    unsigned long   m_durInCallInOp;        /*Incoming voice call duration to a subscriber within the mobile operator*/
    unsigned long   m_durOutCallInOp;       /*Outcoming voice call duration to a subscriber within the mobile operator*/
    unsigned long   m_durInCallOutOp;       /*Incoming voice call duration to a subscriber outside the mobile operator*/
    unsigned long   m_durOutCallOutOp;      /*Outcoming voice call duration to a subscriber outside the mobile operator*/
    unsigned long   m_nInSmsInOp;           /*SMS message sent within the mobile operator*/
    unsigned long   m_nOurSmsInOp;          /*SMS message received within the mobile operator*/
    unsigned long   m_nInSmsOutOp;          /*SMS message sent outside the mobile operator*/
    unsigned long   m_nOutSmsOutOp;         /*SMS message received outside the mobile operator*/
    unsigned long   m_download;             /*MB downloaded*/
    unsigned long   m_upload;               /*MB uploaded*/
};


/***************
SubDO_Create
***************/ 
SubDO* SubDO_Create(CallType _type, unsigned long _duration, unsigned long _download, unsigned long _upload, const char* _msisdn, const char* _mccMnc, const char* _partyMccMnc, void** _key)
{
    SubDO* so;
    char* key;
    int outsideMobileOperator, len;

    ZLOG("Aggrigator", LOG_TRACE, "Proccess %ld Start.", getpid());

    if(_mccMnc == NULL || _partyMccMnc == NULL)
    {
        ZLOG("Aggregator", LOG_ERROR, "Proccess %ld Invalid arguments.", getpid());
        return NULL;
    }

    so = (SubDO*)calloc(1, sizeof(SubDO));

    if(so == NULL)
    {
        ZLOG("Aggregator", LOG_ERROR, "Proccess %ld SubDataObject allocation fail.", getpid());
        return NULL;
    }

    len = strlen(_msisdn);

    if(len < 1 || len > 16)
    {
        ZLOG("Aggregator", LOG_ERROR, "Proccess %ld Invalid MSISDN.", getpid());
        free(so);
        return NULL;
    }

    key = (char*)malloc(sizeof(char) * len);
    if(key == NULL)
    {
        ZLOG("Aggregator", LOG_ERROR, "Proccess %ld Key allocation fail.", getpid());
        free(so);
        return NULL;
    }

    strcpy(key, _msisdn);

    ZLOG("Aggregator", LOG_TRACE, "Proccess %ld SubDataObject, key allocation.", getpid());

    outsideMobileOperator = strcmp(_mccMnc, _partyMccMnc);

    switch(_type)
    {
        case MOC:
            ZLOG("Aggregator", LOG_TRACE, "Proccess %ld MOC duration %d.", getpid(), _duration);
            if(outsideMobileOperator)
            {
                so->m_durOutCallOutOp = _duration;
            }
            else
            {
                so->m_durOutCallInOp = _duration;
            }
            break;

        case MTC:
            ZLOG("Aggregator", LOG_TRACE, "Proccess %ld MTC duration %d.", getpid(), _duration);
            if(outsideMobileOperator)
            {
                so->m_durInCallOutOp = _duration;
            }
            else
            {
                so->m_durInCallInOp = _duration;
            }
            break;

        case SMS_MO:
            ZLOG("Aggregator", LOG_TRACE, "Proccess %ld SMS_MO.", getpid());
            if(outsideMobileOperator)
            {
                ++so->m_nOutSmsOutOp;
            }
            else
            {
                ++so->m_nOurSmsInOp;
            }
            break;

        case SMS_MT:
            ZLOG("Aggregator", LOG_TRACE, "Proccess %ld SMS_MT.", getpid());
            if(outsideMobileOperator)
            {
                ++so->m_nInSmsOutOp;
            }
            else
            {
                ++so->m_nInSmsInOp;
            }
            break;
            
        case GPRS:
            ZLOG("Aggregator", LOG_TRACE, "Proccess %ld GPRS download %d, upload %d.", getpid(), _download, _upload);
            so->m_download = _download;
            so->m_upload = _upload;
            break;

        default:
            ZLOG("Aggregator", LOG_ERROR, "Proccess %ld Unknown call type.", getpid());
            free(so);
            free(key);
            return NULL;
    };

    *_key = key;
    so->m_magic = MAGIC;

    ZLOG("Aggrigator", LOG_TRACE, "Proccess %ld End.", getpid());

    return so;
}


/***************
SubDO_Destroy
***************/ 
void SubDO_Destroy(void* _subDO)
{
    SubDO* subDO = (SubDO*)_subDO;
    
    ZLOG("Aggrigator", LOG_TRACE, "Proccess %ld Start.", getpid());

    if(IS_INVALID(subDO))
    {
        ZLOG("Aggregator", LOG_ERROR, "Proccess %ld Invalid arguments.", getpid());
        return;
    }

    subDO->m_magic = 0;

    free(subDO);
    ZLOG("Aggrigator", LOG_TRACE, "Proccess %ld End.", getpid());

}

/*******************
SubDO_KeyDestroy
*******************/
void SubDO_KeyDestroy(void* _key)
{
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());
    
    free(_key);

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
}



/***************
SubDO_Update
***************/ 
void* SubDO_Update(void* _oldSubDO, void* _newSubDO)
{
    SubDO* oldSo = (SubDO*)_oldSubDO;
    SubDO* newSo = (SubDO*)_newSubDO;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    oldSo->m_durInCallInOp      += newSo->m_durInCallInOp;
    oldSo->m_durOutCallInOp     += newSo->m_durOutCallInOp;
    oldSo->m_durInCallOutOp     += newSo->m_durInCallOutOp;
    oldSo->m_durOutCallOutOp    += newSo->m_durOutCallOutOp;
    oldSo->m_nInSmsInOp         += newSo->m_nInSmsInOp;
    oldSo->m_nOurSmsInOp        += newSo->m_nOurSmsInOp;
    oldSo->m_nInSmsOutOp        += newSo->m_nInSmsOutOp;
    oldSo->m_nOutSmsOutOp       += newSo->m_nOutSmsOutOp;
    oldSo->m_download           += newSo->m_download;
    oldSo->m_upload             += newSo->m_upload;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
    
    return oldSo;
}

/***************
SubDO_Get
***************/ 

/*Get Incoming voice call duration to a subscriber within the mobile operator*/
unsigned long SubDO_GetDurInCallInOp(SubDO* _subDO)
{
    return _subDO->m_durInCallInOp;
}        
/*Get Outcoming voice call duration to a subscriber within the mobile operator*/
unsigned long SubDO_GetDurOutCallInOp(SubDO* _subDO)
{
    return _subDO->m_durOutCallInOp;
}        

/*Get Incoming voice call duration to a subscriber outside the mobile operator*/
unsigned long SubDO_GetDurInCallOutOp(SubDO* _subDO)
{
    return _subDO->m_durInCallOutOp;
}        

/*Get Outcoming voice call duration to a subscriber outside the mobile operator*/
unsigned long SubDO_GetDurOutCallOutOp(SubDO* _subDO)
{
    return _subDO->m_durOutCallOutOp;
}        

/*Get SMS message sent within the mobile operator*/
unsigned long SubDO_GetNInSmsInOp(SubDO* _subDO)
{
    return _subDO->m_nInSmsInOp;
}        

/*Get SMS message received within the mobile operator*/
unsigned long SubDO_GetNOurSmsInOp(SubDO* _subDO)
{
    return _subDO->m_nOurSmsInOp;
}        

/*Get SMS message sent outside the mobile operator*/
unsigned long SubDO_GetNInSmsOutOp(SubDO* _subDO)
{
    return _subDO->m_nInSmsOutOp;
}        

/*Get SMS message received outside the mobile operator*/
unsigned long SubDO_GetNOutSmsOutOp(SubDO* _subDO)
{
    return _subDO->m_nOutSmsOutOp;
}        

/*Get MB downloaded*/
unsigned long SubDO_GetDownload(SubDO* _subDO)
{
    return _subDO->m_download;
}        

/*Get MB uploaded*/
unsigned long SubDO_GetUpload(SubDO* _subDO)
{
    return _subDO->m_upload;
}        
