#ifndef __QUEUE_H__
#define __QUEUE_H__

#include "list_functions.h"

typedef struct Queue Queue;
typedef enum Queue_Result
{
	QUEUE_NOT_INITIALIZED_ERR,
	QUEUE_ALLOCATION_ERR,
	QUEUE_UNDERFLOW_ERR,
	QUEUE_SUCCESS
}Queue_Result;

/**  
 * @brief create new empty queue
 *  
 * @return pinter to the new queue
 */
Queue* QueueCreate();


/**  
 * @brief destroy the list and free the queue
 * 
 * @param[in] queue to destroy
 * @param[in] destroy item function
 * @return void
 */
void QueueDestroy(Queue **_queue, void (*_elementDestroy)(void* _item));

/**  
 * @brief insert items to the end of the queue
 * 
 * @param[in] the queue
 * @param[in] item to insert
 * @return QUEUE_NOT_INITIALIZED_ERR, QUEUE_ALLOCATION_ERR, or QUEUE_SUCCESS if success
 */
Queue_Result QueueInsert(Queue *_queue, void*  _item);

/**  
 * @brief remove the first item from the queue
 * 
 * @param[in] the queue
 * @param[in] var to insert the removed item
 * @return QUEUE_NOT_INITIALIZED_ERR, QUEUE_UNDERFLOW_ERR, or QUEUE_SUCCESS if success
 */
Queue_Result QueueRemove(Queue *_queue, void* *_item);

/**  
 * @brief check if the queue is empty
 * 
 * @param[in] queue
 * @return 1 if empty 0 if not
 */
int    QueueIsEmpty(const Queue *_queue);

/**  
 * @brief do the action function for each item in the queue till the action function return 0
 * 
 * @param[in] queue
 * @param[in] _action to do on each item
 * @param[in] _context to pass to the action function
 * @return void* pointer to the item where the foreach stoped
 */ 
 void* QueueForEach(Queue *_queue, ListActionFunction _action, void* _context);


#endif /*__QUEUE_H__*/

















