#ifndef __DATETIME_H__
#define __DATETIME_H__

class DateTime: Time_t, Date_t
{
    public:

        ~DateTime();
        DateTime();
        DateTime(DateTime& _dateTime): Time_t(_dateTime), Time_t(_dateTime){} 

    private:

        DateTime operator=(DateTime& _dateTime);
};

#endif /*__DATETIME_H__*/