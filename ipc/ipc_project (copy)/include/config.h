#ifndef __CONFIG_H__
#define __CONFIG_H__

#include "logger_ver.h"

typedef enum
{
	CONFIG_SUCCESS,
	CONFIG_UNINITIALIZE,
	CONFIG_FILE_OPEN_ERROR,
	CONFIG_FILE_CLOSE_ERROR,
	CONFIG_LOG_LEVEL_ERROR,
	CONFIG_LOGFILE_NAME_ERROR
} Config_Stat;


/**  
 * @brief read the level from the config file.  
 * @param[in] 		_config = string of the file name
 * @param[in/out] 	_level = pointer to the level
 * @return 			Config_Stat		
 * @retval 			CONFIG_SUCCESS - on success
 * @retval			CONFIG_FILE_OPEN_ERROR - file was not open
 * @retval			CONFIG_LOG_LEVEL_ERROR - invalid level
 * @retval			CONFIG_LOGFILE_NAME_ERROR - invalid file name
 * @retval			CONFIG_FILE_CLOSE_ERROR - file was not close
 *
 */
Config_Stat GetPrams(char* _config, LogLevels* _level, char* _file);

#endif /*__CONFIG_H__*/
