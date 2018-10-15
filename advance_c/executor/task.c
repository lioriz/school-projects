#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */

#include <stdlib.h>

#include "task.h"
#include "executeTime.h"
#include "log.h"

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf
#define IS_INVALID(T) ((T) == NULL || (T)->m_magic != MAGIC)


struct Task
{
    size_t      m_magic;
    TaskFunc    m_taskFunk;     /* Pointer to function */
    void*       m_context;       /* The function contex */
    TimeVar     m_period;       /* The function repetition period */
    TimeVar     m_timeToStart;  /* The time fot thr next start time */
};

/********************
TaskCreate
********************/ 
Task* TaskCreate(TaskFunc _taskFunk, void* _context, double _period)
{
    TimeVar timeV;
    Task* tas;

    ZLOG("First test", LOG_TRACE, "task create");

    tas = (Task*)malloc(sizeof(Task));
    if(NULL == tas)
    {
        return NULL;
    }

    timeV = TimeConvert(_period);

    tas->m_taskFunk = _taskFunk;
    tas->m_context = _context;
    tas->m_period = timeV;
    tas->m_timeToStart = TimeAdd(tas->m_period);
    tas->m_magic = MAGIC;

    ZLOG("First test", LOG_TRACE, "task create end");

    return tas;
}

/********************
TaskDestroy
********************/ 
void TaskDestroy(void* _task)
{
    Task* task = (Task*)_task;

    ZLOG("First test", LOG_TRACE, "task destroy");

     if(!IS_INVALID(task))
     {
         (task)->m_magic = UNMAGIC;
         free(task);
     }

     ZLOG("First test", LOG_TRACE, "task destroy end");
}

/********************
TaskStart
********************/ 
int TaskStart(Task* _task)
{
    int funcOut;
    
    ZLOG("First test", LOG_TRACE, "task start");

    if(IS_INVALID(_task))
    {
        return 0;
    }

    TimeSleep(_task->m_timeToStart);

    funcOut = _task->m_taskFunk(_task->m_context);

    _task->m_timeToStart = TimeAdd(_task->m_period);

    ZLOG("First test", LOG_TRACE, "task start end");

    return funcOut;
}


/********************
TaskCmpare
********************/ 
int TaskCmpare(const void* _task_1, const void* _task_2)
{
    Task *task1, *task2;

    ZLOG("First test", LOG_TRACE, "task compare");

    task1 = (Task*)_task_1;
    task2 = (Task*)_task_2;

    return TimeCompare(task1->m_timeToStart, task2->m_timeToStart);
}



