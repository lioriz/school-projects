#include "config.h"
#include <string.h>/*strcmp*/
#include <stdio.h>/*fscanf*/

#define MAXWORD 100



/*****************
ConfigOpen
*****************/
static FILE* ConfigOpen(char* _config)
{
	return fopen(_config, "r");
}

/*****************
ConfigClose
*****************/
static int ConfigClose(FILE* _fp)
{
	return fclose(_fp);
}

/*****************
GetEnum
*****************/
void GetEnum(char* _str, LogLevels* _level)
{
	char* arrLog[] = {"LOG_TRACE","LOG_DEGUG","LOG_INFO","LOG_WARNING","LOG_ERROR","LOG_CRITICAL","LOG_SEVERE","LOG_FATAL","LOG_NONE"};

	for(*_level = 0 ; *_level < LOG_NUM ; ++*_level)
	{
		if(!strcmp(_str, arrLog[*_level]))
		{
			return;
		}
	}

}

/*****************
GetLevel
*****************/
void GetLevel(FILE* _fp, LogLevels* _level)
{
	char str[MAXWORD];
	int i;

	for(i = 0 ; i < 3 ; ++i)
    {
        fscanf(_fp, "%s", str);
    }
	GetEnum(str, _level);
}

/*****************
GetFile
*****************/
void GetFile(FILE* _fp, char* _file)
{
	int i;

	for(i = 0 ; i < 3 ; ++i)
    {
        fscanf(_fp, "%s", _file);
    }
}
/*****************
GetPrams
*****************/
Config_Stat GetPrams(char* _config, LogLevels* _level, char* _file)
{
	FILE* fp;
	
	fp = ConfigOpen(_config);
	
	if(fp == NULL)
	{
		return CONFIG_FILE_OPEN_ERROR;
	}
	
	GetLevel(fp, _level);
	if(*_level == LOG_NUM)
	{
		ConfigClose(fp);
		return CONFIG_LOG_LEVEL_ERROR;
	}
	
	GetFile(fp, _file);
	if(_file == NULL)
	{
		ConfigClose(fp);
		return CONFIG_LOGFILE_NAME_ERROR; 
	}

	if(!ConfigClose(fp))
	{
		return CONFIG_FILE_CLOSE_ERROR;
	}

	return CONFIG_SUCCESS; 
}










