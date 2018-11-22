#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "SubDataManager.h"
#include "SubContainer.h"
#include "log.h"

#define MAGIC 0xffddeeca63
#define CAPCITY 1024;

#define IS_INVALID(M) (((M) == NULL) || (M)->m_magic != MAGIC)

int HashMSISDN(const void* _key)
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

int	ActionFunc(const void* _key, void* _value, void* _context)
{
    
    
    return 1;
}


struct SubDM
{
    size_t          m_magic;
    SubContainer*   m_subC;
};

SubDM* SubDM_Create(void)
{
    SubDM* subDm;
    
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    subDm = (SubDM*)malloc(sizeof(SubDM));

    if(NULL == subDm)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, SubDataManager allocation fail.", getpid());
        return NULL;    
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, SubDataManager allocation.", getpid());
    
    subDm->m_subC = SubContainer_Create(12, HashMSISDN, MsisdnEqual);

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


void SubDM_Destroy(SubDM* _subDM)
{
    
}


int SubDM_Upsert(SubDM* _subDM, void* _cdr)
{
    return 0;
}


int SubDM_GetCDR(SubDM* _subDM, void* _searchKey, void** _cdr);


int SubDM_ExtractCDR(SubDM* _subDM, void* _searchKey, void** _cdr);

