#ifndef __SUBCONTAINER_H__
#define __SUBCONTAINER_H__
/** 
 * @brief Concarent container for the subscriber DS data, find data by key. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 
                
typedef struct SubContainer SubContainer;

typedef size_t  (*SubContainerFunction) (const void* _msisdn);
typedef int     (*SubEqualityFunction)  (const void* _firstMsisdn, const void* _secondMsisdn);
typedef int	    (*ActionFunc)           (const void* _msisdn, void* _object, void* _context);


/**  
 * @brief Create the subscriber container.   
 * @param[in]       _cpacity        - container capacity.
 * @param[in]       _coinrainer     - key hash function.
 * @param[in]       _equal          - key equal function.
 * @return          SubContainer*   - on success.
 * @retval          NULL            - on failior, zero _capacity. 
 *
 */
SubContainer* SubContainer_Create(size_t _capacity, SubContainerFunction _container, SubEqualityFunction _equal);

/**  
 * @brief Destroy the subscriber container.   
 * @param[in]       _subC           - pointer to container.
 * @param[in]       _keyDestroy     - key destroy func.
 * @param[in]       _objectDestroy  - object destroy func.
 * @return          void 
 *
 */
void SubContainer_Destroy(SubContainer* _subC, void (*_keyDestroy)(void* _key), void (*_objectDestroy)(void* _object));


/**  
 * @brief Insert/Update subscriber DS to the subscriber container.   
 * @param[in]       _subC       - pointer to container.
 * @param[in]       _key        - key to data.
 * @param[in]       _object     - data to insert.
 * @param[in]       _update     - pointer to update function.
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int SubContainer_Upsert(SubContainer* _subC, const void* _key, const void* _object, void* (*_UpDate)(void* _OldValue, void* _NewValue));

/**  
 * @brief GET subscriber DS from the subscriber container.   
 * @param[in]       _subC       - pointer to cointainer.
 * @param[in]       _key        - key to data.
 * @param[in/out]   _object     - out data.
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int SubContainer_Get(SubContainer* _subC, const void* _key, const void** _object);

/**  
 * @brief GET subscriber DS from the subscriber container.   
 * @param[in]       _subC           - pointer to cointainer.
 * @param[in]       _key            - key to data.
 * @param[in]       _action         - action function to assert on the the removed data.
 * @param[in]       _context        - context for the action function.
 * @return          0               - on success.
 * @retval          -1              - on failior. 
 *
 */
size_t SubContainer_GetAll(SubContainer* _subC, const void* _key, ActionFunc _action, void* _context);

/**  
 * @brief Extract all subscriber object from the subscriber container.   
 * @param[in]       _subC           - pointer to cointainer.
 * @param[in]       _key            - key to data.
 * @param[in]       _action         - action function to assert on the the removed data.
 * @param[in]       _keyDestroy     - key destroy function.
 * @param[in]       _objectDestroy  - object destroy function.
 * @param[in]       _context        - context for the action function.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
size_t SubContainer_ExtractAll(SubContainer* _subC, const void* _key, ActionFunc _action, void (*_keyDestroy)(void* _key), void (*_objectDestroy)(void* _object), void* _context);

#endif /*__SUBCONTAINER_H__*/