#include <stdlib.h>
#include <stdio.h>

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
    int m_run;                  /*flag that say if the logger*/
};

/********************
ExecutorCreate
********************/ 
Executor* ExecutorCreate()
{
    Vector* vec;
    Heap* heap;
    Executor* exec;

    ZLOG("good luck", LOG_LEVEL, "create the executor");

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
    exec->m_run = 1;
    exec->m_magic = MAGIC;

    return exec;
}
/********************
ExecutorDestroy
********************/ 

void ExecutorDestroy(Executor** _executor)
{
    Vector* vec;

    if(_executor != NULL && !IS_INVALID(*_executor))
    {
        vec = Heap_Destroy(&((*_executor)->m_priorityQueue));
        Vector_Destroy(&vec, TaskDestroy);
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

    while(Heap_Size(_executor->m_priorityQueue) && _executor->m_run)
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
int ExecutorPause(Executor* _executor)
{
    char toContinue = 0;

    if(NULL == _executor)
    {
        return 0;
    }

    fflush(stdout);
    printf("Do you want to continue? N/Y\n");
    scanf("%c", &toContinue);

    printf("%c\n", toContinue);
    
    if(toContinue == 'n')
    {
        _executor->m_run = 0;
    }

    return 1;
}
