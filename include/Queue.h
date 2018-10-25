#ifndef __QUEUE_H_
#define __QUEUE_H__
#include <stddef.h>

typedef struct Queue Queue;

typedef enum 
{
	
}Queue_Stat;

Queue* QueueCreate(void);
void   QueueDestroy(Queue *_queue, void (*_elementDestroy)(void* _item));
Queue_Stat QueueInsert(Queue *_queue, void*  _item);
Queue_Stat QueueRemove(Queue *_queue, void** _item);
int    QueueIsEmpty(const Queue *_queue);
void   QueuePrint(const Queue *_queue);




#endif /*__QUEUE_H__*/
