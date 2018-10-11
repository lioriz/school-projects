

struct Executor
{
    Heap* m_executor;      /* Heap queue that contain the tasks */
};
/***********************************************************/
typedef struct Executor Executor;


typedef enum
{
    
    EXECUTOR_SUCCESS,
    EXECUTOR_UNINITIALIZE

} ExecutorStat;
/***********************************************************/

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
void* ExecutorDestroy(Executor** _executor);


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
 * @params[in]	_taskFunction - Function to be executed
 * @params[in]	_contex - Contex to be entered to the function
 * @params[in]	_period - The minimum time period that need to be waited between the function activation 
 * @returns     error code
 * @retval		EXECUTOR_SUCCESS - On success
 * @retval		EXECUTOR_UNINITIALIZE - Uninitialize function, contex
 * @retval		EXECUTOR_INVALID_PERIOD - Zero period
 */
ExecutorStat ExecutorAppend(TaskFunc _taskFunk, void* _contex, size_t _period);


/** 
 * @brief  
 *
 * @params[in]
 * @returns
 * @retval
 */
ExecutorStat ExecutorPause(Executor* _executor);

