#ifndef __ALLOCATOR_H__
#define __ALLOCATOR_H__

#include <stddef.h>

typedef struct Pool Pool;

Pool* CreatePool(size_t _bufSize, size_t _nOfBuufs);

void* MyMalloc(Pool _pool);

void MyFree(Pool _pool, void* _poolPtr);

#endif /*__ALLOCATOR_H__*/