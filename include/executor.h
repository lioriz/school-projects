#ifndef __EXECUTOR_H__
#define __EXECUTOR_H__


#include "task.h"

typedef struct Executor Executor;

typedef enum
{
    
    EXECUTOR_SUCCESS,
    EXECUTOR_UNINITIALIZE,
    EXECUTOR_INVALID_PERIOD,
    EXECUTOR_ALLOCATION_FAIL,
    EXECUTOR_INSERTION_FAIL

} ExecutorStat;

/** 
 * @brief Create the executor
 *
 * @params[in]	Void
 * @returns     Pointer to Executor
 * @retval		Null on failure
 */
Executor* ExecutorCreate();

/** 
 * @brief Destroy the executor
 *
 * @params[in]	_executor - Pointer to executor
 * @returns     Void
 */
void ExecutorDestroy(Executor** _executor, void(*DestroyFunc)(void*));


/** 
 * @brief Run the tasks repeatingly and periodicly. 
 *
 * @params[in]	_executor - Pointer to executor
 * @returns     error code
 * @retval		EXECUTOR_SUCCESS - On success
 * @retval		EXECUTOR_UNINITIALIZE - Uninitialize executor
 */
ExecutorStat ExecutorRun(Executor* _executor);

/** 
 * @brief Add task to the executor. 
 *
 * @params[in]	_executor - Pointer to executor
 * @params[in]	_taskFunction - Function to be executed
 * @params[in]	_context - Contex to be entered to the function
 * @params[in]	_period - The minimum time period that need to be waited between the function activation 
 * @returns     error code
 * @retval		EXECUTOR_SUCCESS - On success
 * @retval		EXECUTOR_UNINITIALIZE - Uninitialize function, contex
 * @retval		EXECUTOR_INVALID_PERIOD - Zero period
 * @retval		EXECUTOR_ALLOCATION_FAIL - allocation failior
 * @retval		EXECUTOR_INSERTION_FAIL - insertion failior
 */
ExecutorStat ExecutorAppend(Executor* _executor, TaskFunc _taskFunk, void* _context, double _period);


/** 
 * @brief  
 *
 * @params[in]
 * @returns
 * @retval
 */
ExecutorStat ExecutorPause(Executor* _executor);

#endif /*__EXECUTOR_H__*/
