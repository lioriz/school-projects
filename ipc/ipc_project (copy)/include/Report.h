#ifndef __REPORT_H__
#define __REPORT_H__
/** 
 * @brief Make the reports. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

/**  
 * @brief Make report for one subscriber.   
 * @param[in]       _subMD - pointer to subscriber data manager.
 * @param[in]       _key - key to data.
 * @param[in/out]   _fileName - out file name.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int Report_Sub(SubDM* _subDM, void*_key, char* _fileName);

/**  
 * @brief Make report for one operator.   
 * @param[in]       _opMD - pointer to operator data manager.
 * @param[in]       _key - key to data.
 * @param[in/out]   _fileName - out file name.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int Report_Op(SubDM* _opMD, void*_key, char* _fileName);

/**  
 * @brief Make report for all subscriber.   
 * @param[in]       _subMD - pointer to subscriber data manager.
 * @param[in]       _key - key to data.
 * @param[in/out]   _fileName - out file name.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int Report_AllSub(SubDM* _subDM, char* _fileName);

/**  
 * @brief Make report for all operator.   
 * @param[in]       _opMD - pointer to operator data manager.
 * @param[in]       _key - key to data.
 * @param[in/out]   _fileName - out file name.
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int Report_AllOp(SubDM* _opMD, char* _fileName);


#endif /*__REPORT_H__*/