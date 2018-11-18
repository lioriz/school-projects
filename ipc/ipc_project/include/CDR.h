#ifndef __CDR_H__
#define __CDR_H__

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

#endif /*__CDR_H__*/