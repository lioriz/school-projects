#ifndef __QUEUE_H_
#define __QUEUE_H__
#include "ADTDefs.h"
#include <stddef.h>

typedef struct Queue Queue;

Queue* QueueCreate(size_t _size);
void   QueueDestroy(Queue *_queue);
ADTErr QueueInsert(Queue *_queue, void*  _item);
ADTErr QueueRemove(Queue *_queue, void** _item);
int    QueueIsEmpty(const Queue *_queue);
void   QueuePrint(const Queue *_queue);




#endif /*__QUEUE_H__*/
