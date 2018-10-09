#ifndef __LOG_H__
#define __LOG_H__

#include "config.h"
#include "logFile.h"
#include "logger_ver.h"


typedef enum
{
    LOG_SUCCESS,
    LOG_ALOCATION_ERROR,
    LOG_FILE_ERROR
}Log_Stat;

#define ZLOG(MODULE, LOG_LEVEL, STR) File_write(MODULE, LOG_LEVEL, STR, __func__, __FILE__,__LINE__)/*TODO wont work, this is the time of the preprocessor*/

/**  
 * @brief Create and initiate the logger.  
 * @param[in] 		_str - String contain the configuration file name.
 * @return 			Logger* - on success.
 * @retval 			NULL on allocation fail / NULL string / invalid file.
 *
 */
Log_Stat LogInit(char* _str);

/**  
 * @brief print the log, the function in the ZLOG.  
 *
 * @param[in] 			_module - the module name.
 * @param[in]			_log_level - the log level.
 * @param[in]			_str - user input.
 * @param[in]			_func - the function name.
 * @param[in]			_file - the file name.
 * @param[in]			_line - the line number.
 * @return 				Void
 *
 *warning: the log level must be correct or the log will not be printed.
 */
void LogPrint(const char* _module, LogLevels _logLevel, const char* _str, const char* _func, const char* _sourceFile, const int _line);



/**  
 * @brief Close the file and destroy the logger.  
 * @param[in] 		_log = the logger.
 *
 */
void LogClose();

#endif /*__LOG_H__*/
