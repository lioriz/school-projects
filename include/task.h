#ifndef __TASK_H__
#define __TASK_H__

              
typedef int (*TaskFunc)(void* _context);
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
 * @params[in]	_context - Contex to be entered to the function
 * @params[in]	_period - The minimum time period that need to be waited between the function activation 
 * @returns     Pointer to task
 */
Task* TaskCreate(TaskFunc _taskFunk, void* _context, double _period);

/** 
 * @brief Destroy the task 
 *
 * @params[in]	_task - Pointer to task
 * @returns     Void
 */
void TaskDestroy(Task** _task);

/** 
 * @brief Start the function 
 *
 * @params[in]	_task - Pointer to task
 * @returns     1 to run again, 0 to remove task
 */

int TaskStart(Task* _task);


/** 
 * @brief  
 *
 * @params[in]
 * @returns   
 */
int TaskCmpare(const void* _task_1, const void* _task_2);

#endif /*__TASK_H__*/