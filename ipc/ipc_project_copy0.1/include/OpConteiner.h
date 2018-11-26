#ifndef __OPCONTATINER_H__
#define __OPCONTATINER_H__
/** 
 * @brief Concarent container for the operator DS data, find data by key. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct OpContainer OpContainer;

/**  
 * @brief Create the operator container.   
 * @param[in]       _cpacity - container capacity.
 * @return          OpContainer* - on success.
 * @retval          NULL - on failior. 
 *
 */
OpContainer* OpContainer_Create(size_t _capacity);

/**  
 * @brief Insert/Update operator DS to the operator container.   
 * @param[in]       _OpContainer - pointer to cointainer.
 * @param[in]       _key - key to data.
 * @param[in]       _subDS - data to insert.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int OpContainer_Upsert(OpContainer* _OpContainer, const void* _key, const void* _subDS);


/**  
 * @brief GET operator DS from the operator container.   
 * @param[in]       _OpContainer - pointer to cointainer.
 * @param[in]       _key - key to data.
 * @param[in/out]   _subDS - out data.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int OpContainer_Get(OpContainer* _OpContainer, const void* _key, const void** _subDS);


/**  
 * @brief Extract operator DS from the operator container.   
 * @param[in]       _OpContainer - pointer to cointainer.
 * @param[in]       _key - key to data.
 * @param[in/out]   _subDS - out data.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int OpContainer_Extract(OpContainer* _OpContainer, const void* _key, const void** _subDS);

#endif /*__OPCONTATINER_H__*/