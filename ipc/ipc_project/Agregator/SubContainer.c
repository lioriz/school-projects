#include <stdlib.h>
#include <unistd.h> 

#include "SubContainer.h"
#include "log.h"
#include "HashMap.h"

#define MAGIC 0xffddeeca63

#define IS_INVALID(C) (((C) == NULL) || (C)->m_magic != MAGIC)


struct SubContainer
{
    size_t      m_magic;
    HashMap*    m_hash;
};
/*******************
SubContainer_Create
*******************/
SubContainer* SubContainer_Create(size_t _capacity, SubContainerFunction _containerKey, SubEqualityFunction _equal)
{
    SubContainer* subC;
    HashMap* hash;
    
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(0 == _capacity)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return NULL;    
    }
    
    subC = (SubContainer*)malloc(sizeof(SubContainer));

    if(NULL == subC)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Alocation fail.", getpid());
        return NULL;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Alocation.", getpid());
        
    hash = HashMap_Create(_capacity, _containerKey, _equal);
    if(NULL == hash)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Hash create fail.", getpid());
        free(subC);
        return NULL;    
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Hash create.", getpid());

    subC->m_hash = hash;
    subC->m_magic = MAGIC;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());

    return subC;
}

/*******************
SubContainer_Destroy
*******************/
void SubContainer_Destroy(SubContainer* _subC, void (*_keyDestroy)(void* _key), void (*_objectDestroy)(void* _object))
{
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subC))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return;
    }

    HashMap_Destroy(&(_subC->m_hash), _keyDestroy, _objectDestroy);

    _subC->m_magic = 0;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
}

/*******************
SubContainer_Upsert
*******************/
int SubContainer_Upsert(SubContainer* _subC, const void* _key, const void* _object, void* (*_UpDate)(void* _OldValue, void* _NewValue))
{
    Map_Result stat;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subC))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return -1;
    }
    
    stat = HashMap_UpSert(_subC->m_hash, _key, _object, _UpDate);
    if(stat != MAP_SUCCESS)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Upsert fail %d.", getpid(), stat);
        return -1;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Upsert.", getpid());

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
        
    return 0;
}

/*******************
SubContainer_Get
*******************/
int SubContainer_Get(SubContainer* _subC, const void* _key, const void** _object)
{
    Map_Result stat; 
    
    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subC))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return -1;
    }

    stat = HashMap_Find(_subC->m_hash, _key, (void**)_object);
    if(stat != MAP_SUCCESS)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Get fail %d.", getpid(), stat);
        return -1;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Get.", getpid());

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid(), stat);
        
    return 0;
}

/*******************
SubContainer_GetAll
*******************/
size_t SubContainer_GetAll(SubContainer* _subC, const void* _key, ActionFunc _action, void* _context)
{
    size_t nObject;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subC))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return 0;
    }

    nObject = HashMap_ForEach(_subC->m_hash, _action, _context);

    if(0 == nObject)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, GetAll fail.", getpid());
        return -1;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, GetAll.", getpid());

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
        
    return 0;
}


/*******************
SubContainer_ExtractAll
*******************/
size_t SubContainer_ExtractAll(SubContainer* _subC, const void* _key, ActionFunc _action, void (*_keyDestroy)(void* _key), void (*_objectDestroy)(void* _object), void* _context)
{
    size_t nObject;

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, Start.", getpid());

    if(IS_INVALID(_subC))
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, Uninitialized argument.", getpid());
        return 0;
    }

    nObject = HashMap_RemoveForEach(_subC->m_hash, _action, _keyDestroy, _objectDestroy, _context);

    if(0 == nObject)
    {
        ZLOG("Agregator", LOG_ERROR, "Proccess %ld, ExtractAll fail.", getpid());
        return -1;
    }

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, ExtractAll.", getpid());

    ZLOG("Agregator", LOG_TRACE, "Proccess %ld, End.", getpid());
        
    return 0;
}





