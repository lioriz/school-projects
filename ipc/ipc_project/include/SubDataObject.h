#ifndef __SUBDATAOBJECT_H__
#define __SUBDATAOBJECT_H__
/** 
 * @brief Subscriber data object. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct SubDO SubDO;

typedef enum 
{
    MOC = 0,
    MTC,
    SMS_MO,
    SMS_MT,
    GPRS
}CallType;

/**  
 * @brief Create the subscriber data manager.   
 * @param[in]       _type           - call type.
 * @param[in]       _duration       - call duration [sec](zero in GPRS).
 * @param[in]       _download       - MB downloaded (zero in voice call).
 * @param[in]       _upload         - MB downloaded (zero in voice call).
 * @param[in]       _mccMnc         - operator MCC/MNC.
 * @param[in]       _partyMccMnc    - operator MCC/MNC.   
 * @return          SubDO*          - on success.
 * @retval          NULL            - on failior. 
 *
 */
SubDO* SubDO_Create(CallType _type, int _duration, int _download, int _upload, const char* _mccMnc, const char* _partyMccMnc);

/**  
 * @brief Destroy the subscriber data manager.   
 * @param[in]       _subDS          - pointer SubDS.
 * @return          void.
 *
 */
void SubDO_Destroy(SubDO* _subDO);

/**  
 * @brief Update the old cdr values with the new cdr.   
 * @param[in]       _oldCDR                     - pointer to old cdr.
 * @param[in]       _newCDR                     - pointer to new cdr.
 * @return          Pointer to updated old cdr  - on success.
 * @retval          NULL                        - on failior. 
 *
 */
void* SubDO_Update(void* _oldCDR, void* _newCDR);



#endif /*__SUBDATAOBJECT_H__*/