#ifndef __LOG_H__
#define __LOG_H__

#include "config.h"
#include "logFile.h"

#define ZLOG(MODULE, LOG_LEVEL, STR) LogPrint(MODULE, LOG_LEVEL, STR, __DATE__, __TIME__, getpid(), pthread_t(), __func__, __FILE__,__LINE__)

typedef struct Logger Logger;

typedef enum 
{
	LOG_TRACE = 0,
	LOG_DEGUG,
	LOG_INFO,
	LOG_WARNING,
	LOG_ERROR,
	LOG_CRITICAL,
	LOG_SEVERE,
	LOG_FATAL,
	LOG_NONE
}LogLevels;

/**  
 * @brief Create and initiate the logger.  
 * @param[in] 		_str - String contain the configuration file name.
 * @return 			Logger* - on success.
 * @retval 			NULL on allocation fail / NULL string / invalid file.
 *
 */
Logger* LogerInit(char* _str);

/**  
 * @brief print the log.  
 *
 * @param[in] 			_module - the module name.
 * @param[in]			_log_level - the log level.
 * @param[in]			_str - user input.
 * @param[in]			_date - the current date.
 * @param[in]			_time - the current time.
 * @param[in]			_pid - the process id.
 * @param[in]			_pthread - the thread id.
 * @param[in]			_func - the function name.
 * @param[in]			_file - the file name.
 * @param[in]			_line - the line number.
 * @return 				Void
 *
 *warning: the log level must be correct or the log will not be printed.
 */
void LogPrint(const char* _module, const char* _log_level, const char* _str, const char* _date, const char* _time, pid_t _pid, pthread_t _pthread,  const char* _func, const char* _file, const int _line);


void LogClose(Logger* _log);

#endif /*__LOG_H__*/
