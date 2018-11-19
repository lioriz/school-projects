#ifndef __CDR_H__
#define __CDR_H__

<<<<<<< HEAD
/** 
 * @brief Cdr structure. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @warning Do not touch the structure. 
 * @TODO Hide the structure and build GetSet functions.
 */ 


typedef struct CDR CDR;

CDR* CDR_Create(void);

void CDR_Destroy(CDR* _CDR);

/*
    The functions get and set the members of cdr struct.
    Return zero on success and none zero on failior. 
*/

int CdrIMSI_Set(CDR* _CDR, char* _imsi);
int CdrMSISDN_Set(CDR* _CDR, char* _msisdn);
int CdrIMEI_Set(CDR* _CDR, char* _imei);
int CdrMCCMNC_Set(CDR* _CDR, char* _mccMnc);
int CdrDuration_Set(CDR* _CDR, char* _duration);
int CdrUpload_Set(CDR* _CDR, char* _upload);
int CdrDownload_Set(CDR* _CDR, char* _download);
int CdrPartyMSISDN_Set(CDR* _CDR, char* _partyMsisdn);
int CdrPartyMCCMNC_Set(CDR* _CDR, char* _partyMccMnc);
int CdrOperatorName_Set(CDR* _CDR, char* _operatorName);
int CdrCallType_Set(CDR* _CDR, char* _callType);
int CdrCallDate_Set(CDR* _CDR, char* _callDate);
int CdrCallTime_Set(CDR* _CDR, char* _callTime);

int CdrIMSI_Get(CDR* _CDR, char* _imsi);
int CdrMSISDN_Get(CDR* _CDR, char* _msisdn);
int CdrIMEI_Get(CDR* _CDR, char* _imei);
int CdrMCCMNC_Get(CDR* _CDR, char* _mccMnc);
int CdrDuration_Get(CDR* _CDR, unsigned long* _duration);
int CdrUpload_Get(CDR* _CDR, unsigned long* _upload);
int CdrDownload_Get(CDR* _CDR, unsigned long* _download);
int CdrPartyMSISDN_Get(CDR* _CDR, char* _partyMsisdn);
int CdrPartyMCCMNC_Get(CDR* _CDR, char* _partyMccMnc);
int CdrOperatorName_Get(CDR* _CDR, char* _operatorName);
int CdrCallType_Get(CDR* _CDR, char* _callType);
int CdrCallDate_Get(CDR* _CDR, char* _callDate);
int CdrCallTime_Get(CDR* _CDR, char* _callTime);
=======
typedef enum 
{
    MOC,
    MTC,
    SMS-MO,
    SMS-MT,
    GPRS
}CallType;

typedef struct CDR
{
    char        m_operator[64];
    char        m_partyOperator[64];
    char        m_callDate[11];
    char        m_callTime[11];
    CallType    m_callType;
    int         m_msisdn;
    int         m_partyMsisdn;
    int         m_duration;
    int         m_download;
    int         m_upload;
}CDR;
>>>>>>> 5bcd381ae292aeac009878d3ff5cb0e1e5ed4900

#endif /*__CDR_H__*/