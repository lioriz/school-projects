#ifndef __ALLOCATOR_H__
#define __ALLOCATOR_H__

#include <stddef.h>

typedef struct Pool Pool;

Pool* PoolCreate(size_t _bufSize, size_t _nOfBuufs);

void PoolDestroy(Pool* _pool);

void* MyMalloc(Pool* _pool);

void MyFree(Pool* _pool, void* _poolPtr);

size_t NumOfBufs(Pool* _pool);

#endif /*__ALLOCATOR_H__*/