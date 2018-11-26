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
 * @return          SubDM*      - on success.
 * @retval          NULL        - on failior. 
 *
 */
SubDM* SubDM_Create(void);


/**  
 * @brief Destroy the subscriber data manager.   
 * @param[in]       _subDM      - pointer to subscriber data manager.   
 * @return          void. 
 *
 */
void SubDM_Destroy(SubDM* _subDM);

/**  
 * @brief Insert/Update cdr in subscriber data manager.   
 * @param[in]       _subDM      - pointer to subscriber data manager.
 * @param[in]       _cdr        - cdr to be insert/update.
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int SubDM_Upsert(SubDM* _subDM, void* _cdr);

/**  
 * @brief Get subscriber report by key.   
 * @param[in]       _subDM      - pointer to subscriber data manager.
 * @param[in]       _searchKey  - key value.
 * @param[in]       _fileName   - Name of file to create.
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int SubDM_GetSubscriber(const SubDM* _subDM, const void* _searchKey, const char* _fileName);

/**  
 * @brief Get all subscriber report.   
 * @param[in]       _subDM      - pointer to subscriber data manager.
 * @param[in]       _fileName   - Name of file to create.
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int SubDM_GetAllSubscribers(const SubDM* _subDM, const char* _fileName);

/**  
 * @brief Get all subscriber report and clean the data container.   
 * @param[in]       _subDM      - pointer to subscriber data manager.
 * @param[in]       _fileName   - Name of file to create.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int SubDM_ExtractAllSubscribers(SubDM* _subDM, char* _fileName);


#endif /*__SUBDATAMANAGER_H__*/