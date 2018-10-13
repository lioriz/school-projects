#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */


#ifndef __TIME_H__
#define __TIME_H__

#include <time.h>
        
typedef struct timespec* TimeVar;

struct test
{
    TimeVar m_check;
};

/** 
 * @brief Give the current time plus the added time 
 *
 * @params[in]	_addToNow - The time period of the function
 * @returns     The current time plus the added time
 */
TimeVar TimeAdd(TimeVar _addToNow);

/** 
 * @brief Convert the the variable to TimeVar 
 *
 * @params[in]	_addToNow - The time period of the function
 * @returns     The current time plus the added time
 */
TimeVar TimeConvert(double _toConvert);


/** 
 * @brief compare the time of two tasks 
 *
 * @params[in]	_time_1 - Time variable to compare
 * @params[in]	_time_2 - Time variable to compare
 * @returns     Non zero on _time_1 > _time_2
 */
TimeVar TimeCompare(TimeVar _time_1, TimeVar _time_2);

/** 
 * @brief Sleep until the time to start
 *
 * @params[in]	_timeToStart - The time that the function need to start in
 * @returns     Void
 */
void TimeSleep(TimeVar _timeToStart);

#endif /*__TIME_H__*/