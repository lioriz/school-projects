

#include "priorityQueue.h"
#include "log.h"
#include "Heap.h"

PriorityQ PriorityQCreate(Vector* _vec, Comparator _comp)
{
    return (PriorityQ)Heap_Build(_vec, _comp);
}


Vector* PriorityQDestroy(PriorityQ* _priority)
{
    return Heap_Destroy((Heap**)_priority);
}



void* PriorityQExtract(PriorityQ _priority)
{
    return Heap_Extract((Heap*)_priority);
}


PriorityQ_Stat PriorityQInsert(PriorityQ _priority, void* _task)
{
    if(Heap_Insert((Heap*)_priority, _task) == HEAP_SUCCESS)
    {
        return PRIORITY_SUCCESS;
    }

    return PRIORITY_FAIL;
}

size_t PriorityQSize(PriorityQ _priority)
{
    return Heap_Size((Heap*)_priority);
}
