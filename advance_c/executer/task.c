#include <stdilb.h>

#include "task.h"
#include "time.h"


struct Task
{
    TaskFunc    m_taskFunk;     /* Pointer to function */
    void*       m_context;       /* The function contex */
    TimeVar      m_period;       /* The function repetition period */
    TimeVar      m_timeToStart;  /* The time fot thr next start time */
};

Task* TaskCreate(TaskFunc _taskFunk, void* _context, double _period);

void* TaskDestroy(Task** _task);

int TaskStart(Task* _task);


int TaskCmpare(Task* _task_1, Task* _task_2);


