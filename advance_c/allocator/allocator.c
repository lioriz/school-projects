#include <stdlib.h>
#include "allocator.h"

#define MAGIC 0xdeadbeaf131
#define UNMAGIC 0xfdeadbeaf13
#define ISINVALID(P) ((P) == NULL || (P)->m_magic != MAGIC)

struct Pool
{

    size_t m_magic;
    void** m_firstFree;
    size_t m_bufSize;
    size_t m_OriginalNumOfBufs;
    size_t m_nOfBufs;

};

/*********************
PoolAlignment
*********************/
int PoolAlignment(size_t* _bufSize)
{
    if(*_bufSize % sizeof(size_t))
    {
        *_bufSize = *_bufSize + sizeof(size_t) - *_bufSize % sizeof(size_t);
    }
    
    return (sizeof(Pool) % sizeof(size_t)) ? (sizeof(Pool) + sizeof(size_t) - sizeof(Pool) % sizeof(size_t)) : sizeof(Pool);
}

/*********************
CreatePool
*********************/
Pool* PoolCreate(size_t _bufSize, size_t _nOfBuufs)
{
    Pool* pool;
    void** firstFree;
    int poolSize;

    if(_bufSize == 0 || _nOfBuufs == 0)
    {
        return NULL;
    }

    poolSize = PoolAlignment(&_bufSize);

    pool = (Pool*)calloc(poolSize + _bufSize * _nOfBuufs, 1);

    if(pool == NULL)
    {
        return NULL;
    }

    firstFree = (void**)((char*)pool + poolSize);
    
    pool->m_firstFree = firstFree;
    pool->m_bufSize = _bufSize;
    pool->m_nOfBufs = _nOfBuufs;
    pool->m_OriginalNumOfBufs = _nOfBuufs;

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
FindNextFree
*********************/
void** FindNextFree(Pool* _pool)
{
    void** firstFree = _pool->m_firstFree;

     if(_pool->m_nOfBufs == 1)
     {
        return NULL; 
     }

    if(!*firstFree)
    {
        *firstFree = (void*)((char*)firstFree + _pool->m_bufSize);
    }

    return (void**)*firstFree;
}

/*********************
MyMalloc
*********************/
void* MyMalloc(Pool* _pool)
{
    void* myMalloc;

    if(ISINVALID(_pool) || _pool->m_nOfBufs == 0)
    {
        return NULL;
    }

    myMalloc = _pool->m_firstFree;

    _pool->m_firstFree = FindNextFree(_pool); 
    --_pool->m_nOfBufs;

    return myMalloc;
}
/*********************
MyFree
*********************/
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

/*********************
NumOfBufs
*********************/
size_t NumOfBufs(Pool* _pool)
{
    return _pool->m_nOfBufs;
}