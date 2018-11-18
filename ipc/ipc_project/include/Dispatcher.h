#ifndef __DISPATCHER_H__
#define __DISPATCHER_H__
/** 
 * @brief Receive the cdr massage and distribute it to the data managers. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct Despatcher Despatcher;

/**  
 * @brief Create the despatcher.   
 * @param[in]       _message - Pionter to message.   
 * @return          Despatcher* - on success.
 * @retval          NULL - on failior. 
 *
 */
Despatcher* Despatcher_Create(Message* _message);

/**  
 * @brief Destroy the despatcher.   
 * @param[in]       _despatcher - pointer to despatcher. 
 * @return          void.
 *
 */
void Despatcher_Destroy(Despatcher* _despatcher);

/**  
 * @brief Distribute the element to the data managers.   
 * @param[in]       _despatcher - pointer to despatcher.
 * @param[in]       _cdr - element to be distribute.
 * @return          0 - on success.
 * @retval          -1 - on failior.
 *
 */
int Dispatcher_Distribute(Despatcher* _despatcher, void* _cdr)


#endif /*__DISPATCHER_H__*/