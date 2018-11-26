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
 * @brief Create the subscriber data object.   
 * @param[in]       _type           - call type.
 * @param[in]       _duration       - call duration [sec](zero in GPRS).
 * @param[in]       _download       - MB downloaded (zero in voice call).
 * @param[in]       _upload         - MB downloaded (zero in voice call).
 * @param[in]       _msisdn         - User MSISDN.
 * @param[in]       _mccMnc         - operator MCC/MNC.
 * @param[in]       _partyMccMnc    - operator MCC/MNC.   
 * @param[in/out]   _key            - pointer to key.
 * @return          SubDO*          - on success.
 * @retval          NULL            - on failior. 
 *
 */
SubDO* SubDO_Create(CallType _type, unsigned long _duration, unsigned long _download, unsigned long _upload, const char* _msisdn, const char* _mccMnc, const char* _partyMccMnc, void** _key);

/**  
 * @brief Destroy the subscriber data object.   
 * @param[in]       _subDO          - pointer to subDO.
 * @return          void.
 *
 */
void SubDO_Destroy(void* _subDO);

/**  
 * @brief Destroy the subscriber data key.   
 * @param[in]       _key            - pointer to key.
 * @return          void.
 *
 */
void SubDO_KeyDestroy(void* _key);

/**  
 * @brief Update the old data object values with the new object.   
 * @param[in]       _oldSubDO                     - pointer to old object.
 * @param[in]       _newSubDO                     - pointer to new object.
 * @return          Pointer to updated old object - on success.
 * @retval          NULL                          - on failior. 
 *
 */
void* SubDO_Update(void* _oldSubDO, void* _newSubDO);

/*Get Incoming voice call duration to a subscriber within the mobile operator*/
unsigned long SubDO_GetDurInCallInOp(SubDO* _subDO);        

/*Get Outcoming voice call duration to a subscriber within the mobile operator*/
unsigned long SubDO_GetDurOutCallInOp(SubDO* _subDO);       

/*Get Incoming voice call duration to a subscriber outside the mobile operator*/
unsigned long SubDO_GetDurInCallOutOp(SubDO* _subDO);       

/*Get Outcoming voice call duration to a subscriber outside the mobile operator*/
unsigned long SubDO_GetDurOutCallOutOp(SubDO* _subDO);      

/*Get SMS message sent within the mobile operator*/
unsigned long SubDO_GetNInSmsInOp(SubDO* _subDO);           

/*Get SMS message received within the mobile operator*/
unsigned long SubDO_GetNOurSmsInOp(SubDO* _subDO);          

/*Get SMS message sent outside the mobile operator*/
unsigned long SubDO_GetNInSmsOutOp(SubDO* _subDO);          

/*Get SMS message received outside the mobile operator*/
unsigned long SubDO_GetNOutSmsOutOp(SubDO* _subDO);         

/*Get MB downloaded*/
unsigned long SubDO_GetDownload(SubDO* _subDO);             

/*Get MB uploaded*/
unsigned long SubDO_GetUpload(SubDO* _subDO);  


#endif /*__SUBDATAOBJECT_H__*/