#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */

#include <time.h>

#include "executeTime.h"
#include "log.h"

#define EXP9 1000000000

/********************
TimeAdd
********************/ 
TimeVar TimeAdd(TimeVar _addToNow)
{
    struct timespec nano;

    ZLOG("First test", LOG_TRACE, "time add, apend = %ld . %ld", _addToNow.tv_sec, _addToNow.tv_nsec);

    clock_gettime(CLOCK_REALTIME, &nano);

    nano.tv_sec += _addToNow.tv_sec;

    nano.tv_nsec += _addToNow.tv_nsec;
    if(nano.tv_nsec >= EXP9)
    {
        ++nano.tv_sec;
        nano.tv_nsec -= EXP9;
    }

    ZLOG("First test", LOG_TRACE, "time add end, new time = %ld . %ld", nano.tv_sec, nano.tv_nsec);

    return nano;
}

/********************
TimeConvert
********************/ 
TimeVar TimeConvert(double _toConvert)
{
    TimeVar conver;

    ZLOG("First test", LOG_TRACE, "time convert, time = %f", _toConvert);

    conver.tv_sec = _toConvert;
    conver.tv_nsec = (_toConvert - conver.tv_sec) * EXP9;

    ZLOG("First test", LOG_TRACE, "time convert end, time = %ld . %ld", conver.tv_sec, conver.tv_nsec);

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
    ZLOG("First test", LOG_TRACE, "time compare time1 = %ld . %ld, time2 = %ld . %ld", _time_1.tv_sec, _time_1.tv_nsec, _time_2.tv_sec, _time_2.tv_nsec);

    return IsBigger(_time_1, _time_2);
}
    

/********************
TimeSleep
********************/ 
void TimeSleep(TimeVar _timeToStart)
{
    TimeVar now;
    TimeVar sleep;

    ZLOG("First test", LOG_TRACE, "time sleep, time to start =  %ld . %ld", _timeToStart.tv_sec, _timeToStart.tv_nsec);

    clock_gettime(CLOCK_REALTIME, &now);

    ZLOG("First test", LOG_TRACE, "time sleep, current time =  %ld . %ld", now.tv_sec, now.tv_nsec);

    if(IsBigger(_timeToStart, now))
    {
        sleep.tv_nsec = ((_timeToStart.tv_nsec < now.tv_nsec) ? EXP9 : 0) + _timeToStart.tv_nsec - now.tv_nsec;
        sleep.tv_sec = _timeToStart.tv_sec - now.tv_sec - (_timeToStart.tv_nsec < now.tv_nsec);
        
        ZLOG("First test", LOG_TRACE, "time sleep, sleep time =  %ld . %ld", sleep.tv_sec, sleep.tv_nsec);

        nanosleep(&sleep, NULL);
    }

}
