#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */


#include <time.h>

#include "executeTime.h"

#define EXP9 1000000000

/********************
TimeAdd
********************/ 
TimeVar TimeAdd(TimeVar _addToNow)
{
    struct timespec nano;

    clock_gettime(CLOCK_REALTIME, &nano);

    nano.tv_sec += _addToNow.tv_sec;

    nano.tv_nsec += _addToNow.tv_nsec;
    if(nano.tv_nsec >= EXP9)
    {
        ++nano.tv_sec;
        nano.tv_nsec -= EXP9;
    }

    return nano;
}

/********************
TimeConvert
********************/ 
TimeVar TimeConvert(double _toConvert)
{
    TimeVar conver;

    conver.tv_sec = _toConvert;
    conver.tv_nsec = (_toConvert - conver.tv_sec) * EXP9;

    return conver;
}

int IsBigger(TimeVar _time_1, TimeVar _time_2)
{
    int bigger = 0;

    if(_time_1.tv_sec > _time_2.tv_sec)
    {
        bigger = 1;
    }
    else if(_time_1.tv_sec == _time_2.tv_sec &&
            _time_1.tv_nsec > _time_2.tv_nsec)
    {
        bigger = 1;
    }

    return bigger;
}

/********************
TimeCompare
********************/ 
int TimeCompare(TimeVar _time_1, TimeVar _time_2)
{
    return IsBigger(_time_1, _time_2);
}
    

/********************
TimeSleep
********************/ 
void TimeSleep(TimeVar _timeToStart)
{
    TimeVar now;
    TimeVar sleep;

    clock_gettime(CLOCK_REALTIME, &now);\

    if(IsBigger(_timeToStart, now))
    {
        sleep.tv_nsec = ((_timeToStart.tv_nsec < now.tv_nsec) ? EXP9 : 0) + _timeToStart.tv_nsec - now.tv_nsec;
        sleep.tv_sec = _timeToStart.tv_sec - now.tv_sec - (_timeToStart.tv_nsec < now.tv_nsec);
        
        nanosleep(&sleep, NULL);
    }

}
