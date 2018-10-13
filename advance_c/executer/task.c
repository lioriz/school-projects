#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */

#include <stdlib.h>

#include "task.h"
#include "time.h"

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

Task* TaskCreate(TaskFunc _taskFunk, void* _context, double _period)
{
    TimeVar timeV;
    Task* tas;

    tas = (Task*)malloc(sizeof(Task));
    if(NULL == tas)
    {
        return NULL;
    }

    timeV = TimeConvert(_period);

    tas->m_taskFunk = _taskFunk;
    tas->m_context = _context;
    tas->m_period = timeV;
    tas->m_timeToStart = timeV;
    tas->m_magic = MAGIC;

    return tas;
}

void TaskDestroy(Task** _task)
{
     if(_task != NULL && !IS_INVALID(*_task))
     {
         (*_task)->m_magic = UNMAGIC;
         free(*_task);
         *_task = NULL;
     }
}

int TaskStart(Task* _task)
{
    
}


int TaskCmpare(const void* _task_1, const void* _task_2);


