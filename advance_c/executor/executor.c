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
/********************
ExecutorDestroy
********************/ 

void ExecutorDestroy(Executor** _executor, void(*DestroyFunc)(void*))
{
    Vector* vec;

    if(_executor != NULL && !IS_INVALID(*_executor))
    {
        vec = Heap_Destroy(&((*_executor)->m_priorityQueue));
        Vector_Destroy(&vec, DestroyFunc);
        (*_executor)->m_magic = UNMAGIC;
        free(*_executor);
        _executor = NULL;
    }
}


/********************
ExecutorRun
********************/ 
ExecutorStat ExecutorRun(Executor* _executor)
{
    Task* task;

    if(IS_INVALID(_executor))
    {
        return EXECUTOR_UNINITIALIZE;
    }

    while(Heap_Size(_executor->m_priorityQueue))
    {
        task = Heap_Extract(_executor->m_priorityQueue);

        if(TaskStart(task))
        {
            if(Heap_Insert(_executor->m_priorityQueue, task) != HEAP_SUCCESS)
            {
                return EXECUTOR_INSERTION_FAIL;
            }
        }
        else
        {
            TaskDestroy(&task);
        }
    }

    return EXECUTOR_SUCCESS;
}

/********************
ExecutorAppend
********************/ 
ExecutorStat ExecutorAppend(Executor* _executor, TaskFunc _taskFunk, void* _context, double _period)
{
    Task* task;
    
    if(IS_INVALID(_executor) || NULL == _taskFunk)
    {
        return EXECUTOR_UNINITIALIZE;
    }

    if(0 == _period)
    {
        return EXECUTOR_INVALID_PERIOD;
    }

    task = TaskCreate(_taskFunk, _context, _period);
    if(NULL == task)
    {
        return EXECUTOR_ALLOCATION_FAIL;
    }

    if(Heap_Insert(_executor->m_priorityQueue, task) != HEAP_SUCCESS)
    {
        return EXECUTOR_INSERTION_FAIL;
    }
    
    return EXECUTOR_SUCCESS;
}


/********************
ExecutorPause
********************/ 
ExecutorStat ExecutorPause(Executor* _executor);
