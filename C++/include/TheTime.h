#ifndef __THETIME_H__
#define __THETIME_H__

#include <iostream>/*print*/

using namespace std;

#include <time.h>

class TheTime
{
    public:

        TheTime() {SetTime();};
        TheTime(TheTime& _time) {   m_time->tm_year = _time.m_time->tm_year;
                                    m_time->tm_mon = _time.m_time->tm_mon;
                                    m_time->tm_yday = _time.m_time->tm_yday;
                                    m_time->tm_hour = _time.m_time->tm_hour;
                                    m_time->tm_min = _time.m_time->tm_min;
                                    m_time->tm_sec = _time.m_time->tm_sec;  };
    
        void SetTime() {time_date = time(0); m_time = localtime(&time_date);};
        
        int GetYear() const           {return m_time->tm_year + 1900;};
        int GetMonth() const          {return m_time->tm_mon + 1;};
        int GetDay() const            {return m_time->tm_yday;};
        int GetHour() const           {return m_time->tm_hour;};
        int GetMin() const            {return m_time->tm_min;};
        int GetSec() const            {return m_time->tm_sec;};

        void SetYear(int _year) {m_time->tm_year  = _year;};
        void SetMonth(int _mon) {m_time->tm_mon = _mon;};
        void SetDay(int _day)   {m_time->tm_yday = _day;};
        void SetHour(int _hr)   {m_time->tm_hour = _hr;};
        void SetMin(int _min)   {m_time->tm_min = _min;};
        void SetSec(int _sec)   {m_time->tm_sec = _sec;};

    protected:
        
        ~TheTime();

    private:

        struct tm* m_time;
        time_t 	time_date;
};


#endif /*__THETIME_H__*/