#include <iostream>/*print*/

using namespace std;

#include "TheTime.h"
#include "cDate.h"

static int DAY_OF_MONTH[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

/********************
operator +
*********************/
Date_t Date_t::operator+(Date_t& _date)
{
    int year = GetYear();
    int month = GetMonth() + _date.GetMonth();
    int day = GetDay() + _date.GetDay();

    Date_t date;
    
    if(day > DAY_OF_MONTH[GetMonth()])
    {
        if(year % 4 || GetMonth() != 2)
        {
            day -= DAY_OF_MONTH[GetMonth()];
            ++month;
        }
        else
        {
            if(day > DAY_OF_MONTH[GetMonth()] + 1)
            {
                day -= (DAY_OF_MONTH[GetMonth()] + 1);
                ++month;
            }
        }
    }

    if(month < 12)
    {
        month -= 12;
        ++year;
    }

    date.SetYear(year);
    date.SetMonth(month);
    date.SetDay(day);

    return date;
}

/********************
operator <<
*********************/
ostream& operator<<(ostream& _os, const Date_t& _date)
{
    
    _os << _date.GetDay() << "." << _date.GetMonth() << "." << _date.GetDay();
    

    return _os;
}
