#ifndef __DATE_H__
#define __DATE_H__

class Date_t: virtual public TheTime
{
    public:
        ~Date_t();
        Date_t();
        Date_t(Date_t& _date): TheTime(_date) {}

        Date_t operator+(Date_t& _date);

    private:
        Date_t operator=(Date_t& _date);
};

ostream& operator<<(ostream& _os, const Date_t& _date);

#endif /*__DATE_H__*/