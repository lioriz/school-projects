#ifndef __DATETIME_H__
#define __DATETIME_H__

#include "cTime.h"
#include "cDate.h"


class DateTime: public Time_t, public Date_t
{
    public:

        ~DateTime();
        DateTime();
        DateTime(DateTime& _dateTime): TheTime(_dateTime), Time_t(_dateTime), Date_t(_dateTime){}

        DateTime operator+(DateTime& _dateTime); 

    private:

        DateTime operator=(DateTime& _dateTime);
};

#endif /*__DATETIME_H__*/