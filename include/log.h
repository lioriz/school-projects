#ifndef __LOG_H__
#define __LOG_H__

#include "config.h"
#include "logFile.h"
#include "logger_ver.h"


typedef enum
{
    LOG_SUCCESS,
    LOG_UNINITIALIZE,
    LOG_ALOCATION_ERROR,
    LOG_FILE_ERROR
}Log_Stat;

#pragma GCC system_header
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Werror"

#define ZLOG(MODULE, LOG_LEVEL, ...) if(g_logger.m_logFile != NULL && LOG_LEVEL >= g_logger.m_level && LOG_LEVEL <= LOG_NONE)\
                                     {LogPrint(MODULE, LOG_LEVEL, __func__, __FILE__,__LINE__, __VA_ARGS__);}

#pragma GCC diagnostic pop

/**  
 * @brief Create and initiate the logger.  
 * @param[in] 		_config - String contain the configuration file name.
 * @return 			log_status
 * @retval 			LOG_SUCCESS - on success
 * @retval 			LOG_UNINITIALIZE - uninitialized input
 * @retval 			LOG_ALOCATION_ERROR - logger alocation fail
 * @retval 			LOG_FILE_ERROR - file open error
 *
 */
Log_Stat LogInit(char* _config);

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
void LogPrint(const char* _module, LogLevels _logLevel, const char* _func, const char* _sourceFile, const int _line, char* _format, ...);



/**  
 * @brief Close the file and destroy the logger.  
 * @param[in] 			_log - the logger.
 * @return 				Void
 *
 */
void LogClose();

#endif /*__LOG_H__*/
