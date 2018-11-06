#ifndef __QUEUE_H_
#define __QUEUE_H__
#include "ADTDefs.h"
#include <stddef.h>

typedef struct Queue Queue;

typedef void (*DeleteFunc)(void* _item);
typedef void (*ActionFunc)(void* _item);

Queue* QueueCreate(size_t _size);
void   QueueDestroy(Queue *_queue, DeleteFunc _delete);
ADTErr QueueInsert(Queue *_queue, void*  _item);
ADTErr QueueRemove(Queue *_queue, void** _item);
int    QueueIsEmpty(const Queue *_queue);
void   QueueForEach(const Queue *_queue, ActionFunc _action);




#endif /*__QUEUE_H__*/
