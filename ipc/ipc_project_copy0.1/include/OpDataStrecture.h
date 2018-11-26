#ifndef __OPDATASTRACTURE_H__
#define __OPDATASTRACTURE_H__
/** 
 * @brief Operator data structure . 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct SubDS SubDS;

typedef enum 
{
    MOC,
    MTC,
    SMS-MO,
    SMS-MT,
    GPRS
}CallType;

/**  
 * @brief Create the Operator data manager.   
 * @param[in]       _type - call type.
 * @param[in]       _duration - call duration [sec](zero in GPRS).
 * @param[in]       _download - MB downloaded (zero in voice call).
 * @param[in]       _upload - MB downloaded (zero in voice call).
 * @return          SubDS* - on success.
 * @retval          NULL - on failior. 
 *
 */
SubDS* SubDS_Create(CallType _type, int _duration, int _download, int _upload);

/**  
 * @brief Destroy the subscriber data manager.   
 * @param[in]       _subDS - pointer SubDS.
 * @return          void.
 *
 */
void SubDS_Destroy(SubDS* _subDS);

/**  
 * @brief Update the old cdr values with the new cdr.   
 * @param[in]       _oldCDR - pointer to old cdr.
 * @param[in]       _newCDR - pointer to new cdr.
 * @return          Pointer to updated old cdr - on success.
 * @retval          NULL - on failior. 
 *
 */
void* SubDS_Update(void* _oldCDR, void* _newCDR);


#endif /*__OPDATASTRACTURE_H__*/