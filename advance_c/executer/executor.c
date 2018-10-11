#include <stdilb.h>

#include "task.h"
#include "executor.h"


struct Executor
{
    Heap* m_priorityQueue;      /* priority queue that contain the tasks */
};


Executor* ExecutorCreate();

void* ExecutorDestroy(Executor** _executor);


ExecutorStat ExecutorRun(Executor* _executor);

ExecutorStat ExecutorAppend(Executor* _executor, TaskFunc _taskFunk, void* _context, double _period);


ExecutorStat ExecutorPause(Executor* _executor);
