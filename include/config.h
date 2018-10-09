#ifndef __CONFIG_H__
#define __CONFIG_H__

#include "logger_ver.h"

typedef enum
{
	CONFIG_SUCCESS,
	CONFIG_UNINITIALIZE,
	CONFIG_INVALID_FILE
} Config_Stat;


/**  
 * @brief read the level from the config file.  
 * @param[in] 		_config = string of the file name
 * @param[in/out] 	_level = pointer to the level
 * @return 			Config_Stat		
 * @retval 			CONFIG_SUCCESS - on success
 * @retval			CONFIG_UNINITIALIZE - 
	CONFIG_INVALID_FILE
 * @retval
 * @retval 
 * 
 * warning, the file name array shoyld be long enouth for 
 */
Config_Stat GetPrams(char* _config, LogLevels* _level, FILE* _file);

#endif /*__CONFIG_H__*/
