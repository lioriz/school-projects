#ifndef __QUERYMANAGER_H__
#define __QUERYMANAGER_H__

#include "SubDataManager.h"


/** 
 * @brief Manage the query of the UI. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct QueryM QueryM;

/**  
 * @brief Create the query manager.   
 * @param[in]       _msqid      - message id.
 * @param[in]       _subDM      - Data manager.
 * @return          QueryM*     - on success.
 * @retval          NULL        - on failior. 
 *
 */
QueryM* QueryM_Create(int _msqid, SubDM* _subDM);

/**  
 * @brief Destroy the query manager.   
 * @param[in]       _queryM     - pointer to query manager.
 * @return          void 
 *
 */
void QueryM_Destroy(QueryM* _queryM);

/**  
 * @brief Run the query manager and wait fot query.   
 * @param[in]       _queryM         - pointer to query manager.   
 * @param[in]       _queryChanel    - chanel to send message to the UI manager.
 * @param[in]       _UIChanel       - chanel to receive message from the UI manager.
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int QueryM_Run(QueryM *_queryM, long _queryChanel, long _UIChanel);



#endif /*__QUERYMANAGER_H__*/
