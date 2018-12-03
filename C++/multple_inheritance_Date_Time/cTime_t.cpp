#include <iostream>/*print*/

using namespace std;

#include "TheTime.h"
#include "cTime.h"


/********************
operator+
*********************/
Time_t Time_t::operator+(Time_t& _time)
{
    int hour = GetHour() + _time.GetHour();
    int min = GetMin() + _time.GetMin();
    int sec = GetSec() + _time.GetSec();
    Time_t time;

    if(sec / 60)
    {
        sec %= 60;
        ++min;
    }

    if(min / 60)
    {
        min %= 60;
        ++hour;
    }

    if(hour / 24)
    {
        hour %= 24;
    }

    time.SetSec(sec);
    time.SetMin(min);
    time.SetHour(hour);

    return time;
}

/********************
SetFormat
*********************/
int Time_t::SetFormat(int _form)
{
    int oldForm = m_format;

    m_format = (_form == H12) ? H12 : H24;

    return oldForm;
}

/********************
operator <<
*********************/
ostream& operator<<(ostream& _os, const Time_t& _time)
{
    int hour = _time.GetHour();
    
    if(_time.GetFormat() == H12)
    {
        if(hour >= 12)
        {
            hour = (hour == 12) ? 12 : hour - 12;
            _os << hour << ":" << _time.GetMin() << ":" << _time.GetSec() << " PM";
        }
        else
        {
            _os << hour << ":" << _time.GetMin() << ":" << _time.GetSec() << " AM";
        }
    }
    else
    {
        _os << hour << ":" << _time.GetMin() << ":" << _time.GetSec();
    }
    

    return _os;
}

