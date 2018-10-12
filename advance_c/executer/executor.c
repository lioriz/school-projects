#include <stdlib.h>

#include "executor.h"
#include "Heap.h"
#include "vector.h"

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf
#define IS_INVALID(E) ((E) == NULL || (E)->m_magic != MAGIC)

struct Executor
{
    size_t m_magic;
    Heap* m_priorityQueue;      /* priority queue that contain the tasks */
};

/********************
ExecutorCreate
********************/ 
Executor* ExecutorCreate()
{
    Vector* vec;
    Heap* heap;
    Executor* exec;

    exec = (Executor*)malloc(sizeof(Executor));
    if(NULL == exec)
    {
        return NULL;
    }

    vec = Vector_Create(3, 4);
    if(NULL == vec)
    {
        free(exec);
        return NULL;
    }

    heap = Heap_Build(vec,TaskCmpare);
    if(NULL == heap)
    {
        Vector_Destroy(&vec, NULL);
        free(exec);
        return NULL;
    }

    exec->m_priorityQueue = heap;
    exec->m_magic = MAGIC;

    return exec;
}

void ExecutorDestroy(Executor** _executor, void(*DestroyFunc)(void*))
{
    Vector* vec;
    if(_executor == NULL || !IS_INVALID(*_executor))
    {
        vec = Heap_Destroy(&((*_executor)->m_priorityQueue));
        Vector_Destroy(&vec, DestroyFunc);
        (*_executor)->m_magic = UNMAGIC;
        free(*_executor);
        _executor = NULL;
    }
}


ExecutorStat ExecutorRun(Executor* _executor);

ExecutorStat ExecutorAppend(Executor* _executor, TaskFunc _taskFunk, void* _context, double _period);


ExecutorStat ExecutorPause(Executor* _executor);
