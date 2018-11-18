#ifndef __SUBDATAMANAGER_H__
#define __SUBDATAMANAGER_H__
/** 
 * @brief Manage the data, convert it from cdr to subscriber structer, store it in the container. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct SubDM SubDM;

/**  
 * @brief Create the subscriber data manager.   
 * @param[in]       void.   
 * @return          SubDM* - on success.
 * @retval          NULL - on failior. 
 *
 */
SubDM* SubDM_Create(void);


/**  
 * @brief Create the subscriber data manager.   
 * @param[in]       _subDM - pointer to subscriber data manager.   
 * @param[in]       _cdrDestroyFunc - call back destroy function.
 * @return          void. 
 *
 */
void SubDM_Destroy(SubDM* _subDM, void(_cdrDestroyFunc)(void* _cdr));

/**  
 * @brief Insert/Update cdr in subscriber data manager.   
 * @param[in]       _subDM - pointer to subscriber data manager.
 * @param[in]       _subDS - subscriber DS to be insert/update.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubDM_Upsert(SubDM* _subDM, void* _subDS);

/**  
 * @brief Get cdr by key.   
 * @param[in]       _subDM - pointer to subscriber data manager.
 * @param[in]       _searchKey - ket value.
 * @param[in/out]   _subDS - out subscriber DS.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubDM_GetCDR(SubDM* _subDM, void* _searchKey, void** _subDS);

/**  
 * @brief Extract cdr by key.   
 * @param[in]       _subDM - pointer to subscriber data manager.
 * @param[in]       _searchKey - ket value.
 * @param[in/out]   _cdr - out cdr.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubDM_ExtractCDR(SubDM* _subDM, void* _searchKey, void** _cdr);


#endif /*__SUBDATAMANAGER_H__*/