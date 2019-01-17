#ifndef __THETIME_H__
#define __THETIME_H__

#include <time.h>
#include <sstream> 
#include <string> 

class TheTime
{
public:
    inline void SetTime();
    
    inline int GetYear() const;
    inline int GetMonth() const;
    inline int GetDay() const;
    inline int GetHour() const;
    inline int GetMin() const;
    inline int GetSec() const;

    inline void SetYear(int _year);
    inline void SetMonth(int _mon);
    inline void SetDay(int _day);
    inline void SetHour(int _hr);
    inline void SetMin(int _min);
    inline void SetSec(int _sec);

	inline void GetTime(std::string& time);

private:
    struct tm* m_time;
    time_t 	time_date;
};

void TheTime::SetTime() 
{
	time_date = time(0); 
	m_time = localtime(&time_date);
}

int TheTime::GetYear() const      {return m_time->tm_year + 1900;}
int TheTime::GetMonth() const     {return m_time->tm_mon + 1;}
int TheTime::GetDay() const       {return m_time->tm_yday + 1;}
int TheTime::GetHour() const      {return m_time->tm_hour;}
int TheTime::GetMin() const       {return m_time->tm_min;}
int TheTime::GetSec() const       {return m_time->tm_sec;}

void TheTime::SetYear(int _year) {m_time->tm_year  = _year;}
void TheTime::SetMonth(int _mon) {m_time->tm_mon = _mon;}
void TheTime::SetDay(int _day)   {m_time->tm_yday = _day;}
void TheTime::SetHour(int _hr)   {m_time->tm_hour = _hr;}
void TheTime::SetMin(int _min)   {m_time->tm_min = _min;}
void TheTime::SetSec(int _sec)   {m_time->tm_sec = _sec;}
 
void TheTime::GetTime(std::string& time)
{
	std::ostringstream ostr;
	
	SetTime();
	
	ostr << "Date: " << m_time->tm_yday << "." << m_time->tm_mon + 1 << "." << m_time->tm_year + 1900 << " Time: " << m_time->tm_hour << ":" << m_time->tm_min << ":" << m_time->tm_sec << std::endl;

	time = ostr.str();
}
	   

#endif /*__THETIME_H__*/
