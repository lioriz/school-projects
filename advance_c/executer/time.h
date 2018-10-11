typedef timespec TimeVar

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
TimeVar TimeConvert(double _addToNow);


/** 
 * @brief compare the time of two tasks 
 *
 * @params[in]	_time_1 - 
 * @params[in]	_time_2
 * @returns     The current time plus the added time
 */
TimeVar TimeCompare(TimeVar _time_1, TimeVar _time_2);

/** 
 * @brief Sleep until the time to start
 *
 * @params[in]	_timeToStart - The time that the function need to start in
 * @returns     Void
 */
void TimeSleep(TimeVar _timeToStart);