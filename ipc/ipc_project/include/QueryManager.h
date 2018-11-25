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
 * @param[in]       _chanel     - message chenel.
 * @param[in]       _subDM      - Data manager.
 * @return          QueryM*     - on success.
 * @retval          NULL        - on failior. 
 *
 */
QueryM* QueryM_Create(int _msqid, SubDM* _subDM);


/**  
 * @brief Run the query manager and wait fot query.   
 * @param[in]       _queryM     - pointer to query manager.   
 * @return          0           - on success.
 * @retval          -1          - on failior. 
 *
 */
int QueryM_Run(QueryM *_queryM, long _queryChanel, long _UIChanel);

/**  
 * @brief Destroy the query manager.   
 * @param[in]       _queryM     - pointer to query manager.
 * @return          void 
 *
 */
void QueryM_Destroy(QueryM* _queryM);


#endif /*__QUERYMANAGER_H__*/
