
struct Task
{
    TaskFunc    m_taskFunk;     /* Pointer to function */
    void*       m_contex;       /* The function contex */
    size_t      m_period;       /* The function repetition period */
    double      m_timeToStart;  /* The time fot thr next start time */
}



typedef int (*TaskFunc)(void* _contex);
typedef struct Task Task;

typedef enum
{

    TASK_SUCCESS,
    TASK_UNINITIALIZE

}TaskStat;

/** 
 * @brief Create the task
 *
 * @params[in]	_taskFunction - Function to be executed
 * @params[in]	_contex - Contex to be entered to the function
 * @params[in]	_period - The minimum time period that need to be waited between the function activation 
 * @returns     Pointer to task
 */
Task* TaskCreate(TaskFunc _taskFunk, void* _contex, size_t _period);

/** 
 * @brief Destroy the task 
 *
 * @params[in]	_task - Pointer to task
 * @returns     Void
 */
void* TaskDestroy(Task** _task);

/** 
 * @brief Start the function 
 *
 * @params[in]	_task - Pointer to task
 * @returns     error code
 * @retval		TASK_SUCCESS - On success
 * @retval		TASK_UNINITIALIZE - Uninitialize executor
 */
TaskStat TaskStart(Task* _task);


/** 
 * @brief Give the time for the next start 
 *
 * @params[in]	_task - Pointer to task
 * @returns     The time for the next start of the task
 */
double TaskStart(Task* _task);
