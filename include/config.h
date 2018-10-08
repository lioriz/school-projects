#ifndef __CONFIG_H__
#define __CONFIG_H__

typedef enum
{
	CONFIG_SUCCESS,
	CONFIG_UNINITIALIZE,
	CONFIG_INVALID_FILE
} Config_Stat;

Config_Stat GetLevel(char* _config, int* _level);
Config_Stat GetFile(char* _config, char* _file);

#endif /*__CONFIG_H__*/
