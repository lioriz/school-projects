#ifndef __PRIORITY_QUEUE_H__
#define __PRIORITY_QUEUE_H__


#include "vector.h"

typedef struct PriorityQ* PriorityQ;

typedef int	(*Comparator)(const void *_first, const void *_second);

typedef enum 
{
    
    PRIORITY_SUCCESS,
    PRIORITY_FAIL

} PriorityQ_Stat; 


PriorityQ PriorityQCreate(Vector* _vec, Comparator _comp);


Vector* PriorityQDestroy(PriorityQ* _priority);


void* PriorityQExtract(PriorityQ _priority);


PriorityQ_Stat PriorityQInsert(PriorityQ _priority, void* _task);


size_t PriorityQSize(PriorityQ _priority);


#endif /*__PRIORITY_QUEUE_H__*/