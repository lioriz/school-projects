#include <stdlib.h>
#include "allocatorAS.h"

#define MAGIC 0xdeadbeaf131
#define UNMAGIC 0xfdeadbeaf13
#define PRECENT 0.2
#define NODENUM 10
#define ISINVALID(P) ((P) == NULL || (P)->m_magic != MAGIC)

typedef struct Node Node

struct Node
{
    size_t m_size;
    Node* m_prev;
}

struct NodeFree
{
    Node* m_next;
    Node* m_prev; 
}

struct Pool
{

    size_t m_magic;
    NodeFree* m_firstNode;
    size_t m_size;
    size_t m_OriginalSize;

};

/*********************
PoolAlignment
*********************/
void PoolAlignment(size_t* _size, size_t _metadata)
{
    if((*_size + _metadata) % sizeof(size_t))
    {
        *_size = (*_size + _metadata) + sizeof(size_t) - (*_size + _metadata) % sizeof(size_t);
    }
    else
    {
        *_size = *_size + _metadata;
    }
}

/*********************
CreatePool
*********************/
Pool* PoolCreate(size_t _size)
{
    Pool* pool = NULL;
    size_t metadata = 0;

    if(_size == 0)
    {
        return NULL;
    }

    metadata = sizeof(Node) * NODENUM + _size * PRECENT;

    PoolAlignment(&_size, metadata);

    pool = (Pool*)calloc(_size, 1);

    if(pool == NULL)
    {
        return NULL;
    }

    firstFree = (NodeFree*)((char*)(pool) + sizeof(pool) + sizeof(Node)) 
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
void* FindBestFree(Pool* _pool, size_t* _size, void** _bestPrev)
{
    void *bestFree = NULL, *nextFree = _pool->m_firstFree, *prevFree = NULL;
    size_t freeSize, bestSize;

    if(*_size % sizeof(size_t))
    {
        *_size = *_size + sizeof(size_t) - *_size % sizeof(size_t);
    }

    while(nextFree)
    {
        
        freeSize = *(size_t*)((char*)nextFree - sizeof(size_t));
        if(freeSize >= *_size)
        {
            if(bestFree == NULL || bestSize > freeSize)
            {
                bestFree = nextFree;
                bestSize = freeSize;
                *_bestPrev = prevFree;
            }

            if(freeSize == *_size)
            {
                break;
            }
            
            prevFree = nextFree;
            nextFree = *(void**)nextFree;
        }

    }

    return bestFree;
}

/*********************
AllocateFreeSpace
*********************/
void AllocateFreeSpace(Pool* _pool, size_t _size, void* _myMalloc ,void* _bestPrev)
{

}

/*********************
MyMalloc
*********************/
void* MyMalloc(Pool* _pool, size_t _size)
{
    void *myMalloc, *bestPrev;
    
    if(ISINVALID(_pool) || _pool->m_size == 0)
    {
        return NULL;
    }

    myMalloc = FindBestFree(_pool, &_size, &_bestPrev);
    
    if(myMalloc)
    {
        AllocateFreeSpace(_pool, _size, myMalloc, _bestPrev);
    }
    
    return myMalloc;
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