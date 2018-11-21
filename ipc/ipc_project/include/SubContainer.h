#ifndef __SUBCONTAINER_H__
#define __SUBCONTAINER_H__
/** 
 * @brief Concarent container for the subscriber DS data, find data by key. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 
                
typedef struct SubContainer SubContainer;

/**  
 * @brief Create the subscriber container.   
 * @param[in]       _cpacity - container capacity.
 * @return          SubContainer* - on success.
 * @retval          NULL - on failior. 
 *
 */
SubContainer* SubContainer_Create(size_t _capacity);

/**  
 * @brief Insert/Update subscriber DS to the subscriber container.   
 * @param[in]       _subContainer - pointer to cointainer.
 * @param[in]       _key - key to data.
 * @param[in]       _subDS - data to insert.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubContainer_Upsert(SubContainer* _subContainer, const void* _key, const void* _subDS);


/**  
 * @brief GET subscriber DS from the subscriber container.   
 * @param[in]       _subContainer - pointer to cointainer.
 * @param[in]       _key - key to data.
 * @param[in/out]   _subDS - out data.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubContainer_Get(SubContainer* _subContainer, const void* _key, const void** _subDS);


/**  
 * @brief Extract subscriber DS from the subscriber container.   
 * @param[in]       _subContainer - pointer to cointainer.
 * @param[in]       _key - key to data.
 * @param[in/out]   _subDS - out data.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubContainer_Extract(SubContainer* _subContainer, const void* _key, const void** _subDS);

#endif /*__SUBCONTAINER_H__*/