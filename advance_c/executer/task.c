#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */

#include <stdlib.h>

#include "task.h"
#include "time.h"


struct Task
{
    TaskFunc    m_taskFunk;     /* Pointer to function */
    void*       m_context;       /* The function contex */
    TimeVar     m_period;       /* The function repetition period */
    TimeVar     m_timeToStart;  /* The time fot thr next start time */
};

Task* TaskCreate(TaskFunc _taskFunk, void* _context, double _period);

void TaskDestroy(Task** _task);

int TaskStart(Task* _task);


int TaskCmpare(const void* _task_1, const void* _task_2);


