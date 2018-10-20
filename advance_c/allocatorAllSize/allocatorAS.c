#include <stdlib.h>
#include "allocatorAS.h"

#define MAGIC 0xdeadbeaf131
#define UNMAGIC 0xfdeadbeaf13
#define PRECENT 0.2
#define ISINVALID(P) ((P) == NULL || (P)->m_magic != MAGIC)

struct Pool
{

    size_t m_magic;
    void* m_firstFree;
    size_t m_size;
    size_t m_OriginalSize;

};

/*********************
PoolAlignment
*********************/
int PoolAlignment(size_t* _size, size_t _metadata)
{
    if((*_size + _metadata) % sizeof(size_t))
    {
        *_size = (*_size + _metadata) + sizeof(size_t) - (*_size + _metadata) % sizeof(size_t);
    }
    else
    {
        *_size = *_size + _metadata;
    }
    
    return (sizeof(Pool) % sizeof(size_t)) ? (sizeof(Pool) + sizeof(size_t) - sizeof(Pool) % sizeof(size_t)) : sizeof(Pool);
}

/*********************
CreatePool
*********************/
Pool* PoolCreate(size_t _size)
{
    Pool* pool;
    char* firstFree;
    int poolSize;
    size_t metadata = 2 + _size * PRECENT;

    if(_size == 0)
    {
        return NULL;
    }

    poolSize = PoolAlignment(&_size, metadata);

    pool = (Pool*)calloc(poolSize + _size, 1);

    if(pool == NULL)
    {
        return NULL;
    }

    firstFree = ((char*)pool + poolSize);
    *firstFree = (char)(_size);
    firstFree = firstFree + sizeof(size_t);

    
    pool->m_firstFree = (void*)firstFree;
    pool->m_size = _size;
    pool->m_OriginalSize = _size;

    pool->m_magic = MAGIC;

    return pool;
}

/*********************
PoolDestroy
*********************/
void PoolDestroy(Pool* _pool)
{
    if(!ISINVALID(_pool))
    {
        _pool->m_magic = UNMAGIC;
        free(_pool);
    }
}

/*********************
FindBestFree
*********************/
void* FindBestFree(Pool* _pool, size_t _size)
{
    void *bestFree = NULL, *nextFree = _pool->m_firstFree;
    size_t freeSize;

    if(_size % sizeof(size_t))
    {
        _size = _size + sizeof(size_t) - _size % sizeof(size_t);
    }

    do
    {
        freeSize = *(size_t*)((char*)nextFree;
        if(freeSize >= _size)
        {

        }

    }while(nextFree);

    return bestFree;
}

/*********************
MyMalloc
*********************/
void* MyMalloc(Pool* _pool, size_t _size)
{
    if(ISINVALID(_pool) || _pool->m_size == 0)
    {
        return NULL;
    }

    return FindBestFree(_pool, _size);
}
/*********************
MyFree
*********************/
/*
void MyFree(Pool* _pool, void* _poolPtr)
{
    void** poolPtr = (void**)_poolPtr;

    if(ISINVALID(_pool) || _poolPtr == NULL || _pool->m_nOfBufs == _pool->m_OriginalNumOfBufs)
    {
        return;
    }

    *poolPtr = (void*)_pool->m_firstFree;
    _pool->m_firstFree = poolPtr;
    ++_pool->m_nOfBufs;
}
*/
/*********************
NumOfBufs
*********************/
size_t MallocSize(Pool* _pool)
{
    return _pool->m_size;
}