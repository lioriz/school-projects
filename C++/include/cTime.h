#ifndef __time_h__
#define __time_h__

#include "TheTime.h"


typedef enum
{
    H12 = 0,
    H24
}TimeFormat;

class Time_t: virtual public TheTime
{
    public:

        ~Time_t();
        Time_t(): m_format(H24) {}
        Time_t(Time_t& _time): TheTime(_time) {m_format = H24;}

        Time_t operator+(Time_t& _time);
        int SetFormat(int _form);
        int GetFormat(void) const {return m_format;}

    private:

        int m_format;
        Time_t operator=(Time_t& _time);

};

ostream& operator<<(ostream& _os, const Time_t& _time);

#endif /*__time_h__*/