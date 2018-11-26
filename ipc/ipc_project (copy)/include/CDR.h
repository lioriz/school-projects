#ifndef __CDR_H__
#define __CDR_H__

/** 
 * @brief Cdr functions, create cdr, Gey/Set the members. 
 * @author Lior Izrael (lioriz888@gmail.com)
 */ 


typedef struct CDR CDR;

/**  
 * @brief Break the line in to cdr struct.   
 * @param[in]       _cdrLine - cdr line. 
 * @return          Pointer to cdr - on success.
 * @retval          NULL - on failior. 
 *
 */
CDR* Parser_BreakLine(CDR* _cdr, const char* _cdrLine);

CDR* CDR_Create(void);

void CDR_Destroy(CDR* _CDR);

size_t CDR_Size(void);

/*
    The functions get and set the members of cdr struct.
    Return zero on success and none zero on failior. 
*/

int CdrIMSI_Set         (CDR* _CDR, char* _imsi);
int CdrMSISDN_Set       (CDR* _CDR, char* _msisdn);
int CdrIMEI_Set         (CDR* _CDR, char* _imei);
int CdrMCCMNC_Set       (CDR* _CDR, char* _mccMnc);
int CdrDuration_Set     (CDR* _CDR, char* _duration);
int CdrUpload_Set       (CDR* _CDR, char* _upload);
int CdrDownload_Set     (CDR* _CDR, char* _download);
int CdrPartyMSISDN_Set  (CDR* _CDR, char* _partyMsisdn);
int CdrPartyMCCMNC_Set  (CDR* _CDR, char* _partyMccMnc);
int CdrOperatorName_Set (CDR* _CDR, char* _operatorName);
int CdrCallType_Set     (CDR* _CDR, char* _callType);
int CdrCallDate_Set     (CDR* _CDR, char* _callDate);
int CdrCallTime_Set     (CDR* _CDR, char* _callTime);

int CdrIMSI_Get         (CDR* _CDR, char* _imsi);
int CdrMSISDN_Get       (CDR* _CDR, char* _msisdn);
int CdrIMEI_Get         (CDR* _CDR, char* _imei);
int CdrMCCMNC_Get       (CDR* _CDR, char* _mccMnc);
int CdrDuration_Get     (CDR* _CDR, unsigned long* _duration);
int CdrUpload_Get       (CDR* _CDR, unsigned long* _upload);
int CdrDownload_Get     (CDR* _CDR, unsigned long* _download);
int CdrPartyMSISDN_Get  (CDR* _CDR, char* _partyMsisdn);
int CdrPartyMCCMNC_Get  (CDR* _CDR, char* _partyMccMnc);
int CdrOperatorName_Get (CDR* _CDR, char* _operatorName);
int CdrCallType_Get     (CDR* _CDR, char* _callType);
int CdrCallDate_Get     (CDR* _CDR, char* _callDate);
int CdrCallTime_Get     (CDR* _CDR, char* _callTime);


#endif /*__CDR_H__*/