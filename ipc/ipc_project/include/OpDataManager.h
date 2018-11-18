#ifndef __OPDATAMANAGER_H__
#define __OPDATAMANAGER_H__

/** 
 * @brief Manage the data, convert it from cdr to operator structer, store it in the container. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct OpDM OpDM;

/**  
 * @brief Create the subscriber data manager.   
 * @param[in]       void.   
 * @return          OpDM* - on success.
 * @retval          NULL - on failior. 
 *
 */
OpDM* OpDM_Create(void);


/**  
 * @brief Create the subscriber data manager.   
 * @param[in]       _OpDM - pointer to subscriber data manager.   
 * @param[in]       _cdrDestroyFunc - call back destroy function.
 * @return          void. 
 *
 */
void OpDM_Destroy(OpDM* _OpDM, void(_cdrDestroyFunc)(void* _cdr));

/**  
 * @brief Insert/Update cdr in subscriber data manager.   
 * @param[in]       _OpDM - pointer to subscriber data manager.
 * @param[in]       _opDS - operator DS to be insert/update.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int OpDM_Upsert(OpDM* _OpDM, void* _opDS);

/**  
 * @brief Get cdr by key.   
 * @param[in]       _OpDM - pointer to subscriber data manager.
 * @param[in]       _searchKey - ket value.
 * @param[in/out]   _opDS - out operator DS.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int OpDM_GetCDR(OpDM* _OpDM, void* _searchKey, void** _opDS);

/**  
 * @brief Extract cdr by key.   
 * @param[in]       _OpDM - pointer to subscriber data manager.
 * @param[in]       _searchKey - ket value.
 * @param[in/out]   _cdr - out cdr.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int OpDM_ExtractCDR(OpDM* _OpDM, void* _searchKey, void** _cdr);



#endif /*__OPDATAMANAGER_H__*/