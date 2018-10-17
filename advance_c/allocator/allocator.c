#include <stdlib.h>
#include "allocator.h"

struct Pool
{

    void* m_firstFree;
    size_t m_bufSize;
    size_t m_nOfBufs;

};


typedef struct 
{

    void* m_nextFree;
    void* m_prevFree;

}Node; 

/*TODO 
no need prev in this case;
dinemic size;
*/
Pool* CreatePool(size_t _bufSize, size_t _nOfBuufs)
{
    Pool pool, *poolTmp;
    Node node_1;

    if(_bufSize == 0 || _nOfBuufs == 0)
    {
        return NULL;
    }

    poolTmp = (Pool*)malloc(sizeof(Pool) + _bufSize * _nOfBuufs);

    if(poolTmp == NULL)
    {
        return NULL;
    }

    pool.m_firstFree = poolTmp + 1;
    pool.m_bufSize = _bufSize;
    pool.m_nOfBufs = _nOfBuufs;

    node_1.m_prevFree = NULL;
    node_1.m_nextFree = ((char*)pool.m_firstFree + pool.m_bufSize);

    *((Node*)pool.m_firstFree) = node_1;

    *((Pool*)poolTmp) = pool;

    return poolTmp;
}

void* MyMalloc(Pool* _pool)
{
    void* myMalloc;
    Node* newNode;

    if(_pool == NULL)
    {
        return NULL;
    }

    myMalloc = _pool->m_firstFree;

    newNode

    _pool->m_firstFree = 

    node.m_nextFree = 
    

    return myMalloc;
}

void MyFree(Pool _pool, void* _poolPtr);
