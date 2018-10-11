#include <stdilb.h>

#include "task.h"
#include "executor.h"
#include "Heap.h"
#include "Vector.h"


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

    exec = (Executor*)malloc(sizeof(Executor)):
    if(NULL == exec)
    {
        return NULL;
    }
}

void* ExecutorDestroy(Executor** _executor);


ExecutorStat ExecutorRun(Executor* _executor);

ExecutorStat ExecutorAppend(Executor* _executor, TaskFunc _taskFunk, void* _context, double _period);


ExecutorStat ExecutorPause(Executor* _executor);
