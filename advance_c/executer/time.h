
typedef timespec TimeS



/** 
 * @brief Give the current time plus the added time 
 *
 * @params[in]	_addToNow - The time period of the function
 * @returns     The current time plus the added time
 */
TimeS TimeAdd(TimeS _addToNow);

/** 
 * @brief Convert the the veriable to TimeS 
 *
 * @params[in]	_addToNow - The time period of the function
 * @returns     The current time plus the added time
 */
TimeS TimeCnvert(double);

TimeS TimeCompare(TimeS, TimeS);

/** 
 * @brief Sleep until the time to start
 *
 * @params[in]	_timeToStart - The time that the function need to start in
 * @returns     Void
 */
void TimeSleep(TimeS _timeToStart);