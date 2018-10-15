#include <stdlib.h>
#include <stdio.h>

#include "executor.h"
#include "vector.h"
#include "priorityQueue.h"
#include "log.h"

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf
#define IS_INVALID(E) ((E) == NULL || (E)->m_magic != MAGIC)

struct Executor
{
    size_t m_magic;
    PriorityQ m_priorityQueue;      /* priority queue that contain the tasks */
    int m_run;                  /*flag that say if the logger*/
};

/********************
ExecutorCreate
********************/ 
Executor* ExecutorCreate()
{
    Vector* vec;
    PriorityQ priority;
    Executor* exec;

    ZLOG("First test", LOG_TRACE, "create the executor");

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

    priority = PriorityQCreate(vec, TaskCmpare);
    if(NULL == priority)
    {
        Vector_Destroy(&vec, NULL);
        free(exec);
        return NULL;
    }

    exec->m_priorityQueue = priority;
    exec->m_run = 1;
    exec->m_magic = MAGIC;

    ZLOG("First test", LOG_TRACE, "create the executor end");

    return exec;
}
/********************
ExecutorDestroy
********************/ 

void ExecutorDestroy(Executor** _executor)
{
    Vector* vec;

    ZLOG("First test", LOG_TRACE, "destroy the executor");

    if(_executor != NULL && !IS_INVALID(*_executor))
    {
        vec = PriorityQDestroy(&((*_executor)->m_priorityQueue));
        Vector_Destroy(&vec, TaskDestroy);
        (*_executor)->m_magic = UNMAGIC;
        free(*_executor);
        _executor = NULL;
    }

    ZLOG("First test", LOG_TRACE, "destroy the executor end");
}


/********************
ExecutorRun
********************/ 
ExecutorStat ExecutorRun(Executor* _executor)
{
    Task* task;

    ZLOG("First test", LOG_TRACE, "executor run");

    if(IS_INVALID(_executor))
    {
        return EXECUTOR_UNINITIALIZE;
    }

<<<<<<< HEAD
    if(!_executor->m_run)
    {
        /*Do something after pause*/
        _executor->m_run = 1;
    }

    while(Heap_Size(_executor->m_priorityQueue) && _executor->m_run)
=======
    while(PriorityQSize(_executor->m_priorityQueue) && _executor->m_run)
>>>>>>> 1e93405afd8dba8f702ec641312a0cd43061d8a4
    {
        ZLOG("First test", LOG_TRACE, "executor run ;PriorityQ size- %d", PriorityQSize(_executor->m_priorityQueue));

        task = PriorityQExtract(_executor->m_priorityQueue);

        if(TaskStart(task))
        {
            if(PriorityQInsert(_executor->m_priorityQueue, task) != PRIORITY_SUCCESS)
            {
                /*return EXECUTOR_INSERTION_FAIL;*/
                TaskDestroy(&task);
            }
            ZLOG("First test", LOG_TRACE, "executor run; insert task");
        }
        else
        {
            TaskDestroy(&task);
            ZLOG("First test", LOG_TRACE, "executor run; destroy task");
        }
    }

    ZLOG("First test", LOG_TRACE, "executor run end");

    return EXECUTOR_SUCCESS;
}

/********************
ExecutorAppend
********************/ 
ExecutorStat ExecutorAppend(Executor* _executor, TaskFunc _taskFunk, void* _context, double _period)
{
    Task* task;
    
    ZLOG("First test", LOG_TRACE, "executor add");

    if(IS_INVALID(_executor) || NULL == _taskFunk)
    {
        return EXECUTOR_UNINITIALIZE;
    }

    if(_period < 0.1)
    {
        return EXECUTOR_INVALID_PERIOD;
    }

    task = TaskCreate(_taskFunk, _context, _period);
    if(NULL == task)
    {
        return EXECUTOR_ALLOCATION_FAIL;
    }

    if(PriorityQInsert(_executor->m_priorityQueue, task) != PRIORITY_SUCCESS)
    {
        TaskDestroy(&task);
        return EXECUTOR_INSERTION_FAIL;
    }
    
    ZLOG("First test", LOG_TRACE, "executor add end");
    
    return EXECUTOR_SUCCESS;
}


/********************
ExecutorPause
********************/ 
int ExecutorPause(Executor* _executor)
{
    char toContinue = 0;

    ZLOG("First test", LOG_TRACE, "executor pause ");

    if(NULL == _executor)
    {
        return 0;
    }

    _executor->m_run = 0;

    ZLOG("First test", LOG_TRACE, "executor pause end");

    return 1;
}
