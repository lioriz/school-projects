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

    conver.tv_sec = test;
    conver.tv_nsec = (test - conver.tv_sec) * 1000000000;

    return conver;
}

/********************
TimeCompare
********************/ 
TimeVar TimeCompare(TimeVar _time_1, TimeVar _time_2);

/********************
TimeSleep
********************/ 
void TimeSleep(TimeVar _timeToStart);
