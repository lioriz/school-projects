#ifndef __INSIGHT_H__
#define __INSIGHT_H__
/** 
 * @brief Run ang mannge the program. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

extern long g_UIChanelSend;
extern long g_UIChanelReceive;


/**  
 * @brief Create the insight.   
 * @param[in]       void
 * @return          Insight*        -   on success.
 * @retval          NULL            -   on failior. 
 *
 */
Insight* Insight_Create(void);

/**  
 * @brief Destroy the insight.   
 * @param[in]       _insight        -   pointer to insight.
 * @return          void 
 *
 */
void Insight_Destroy(Insight* _insight);

/**  
 * @brief Run the insight.   
 * @param[in]       _insight        -   pointer to insight.
 * @param[in]       _projectId      -   project id to open and conect to the system. 
 * @return          0               -   on success.
 * @retval          -1              -   on failior. 
 *
 */
int Insight_Run(Insight* _insight, int _projectId);

/*TODO*/
/**  
 * @brief Conect to exist insight.   
 * @param[in]       _projectId      -   project id to open and conect to the system. 
 * @return          0               -   on success.
 * @retval          -1              -   on failior. 
 *
 */
int Insight_Conect(int _projectId);



#endif /*__INSIGHT_H__*/