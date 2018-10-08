#include "config.h"




/*****************
ConfigOpen
*****************/
static File* ConfigOpen(char* _config)
{
	return fopen(_config, "a");
}

/*****************
ConfigClose
*****************/
static int ConfigClose(File* _fp)
{
	return fclose(_fp);
}



/*****************
GetLevel
*****************/
Config_Stat GetLevel(char* _config, int* _level);
{
	File* fp;
	
	fp = ConfigOpen(_config);
	
	if(fp == NULL)
	{
		return CONFIG_INVALID_FILE;
	}
	/*get the level from the file and send it to the pointer*/
	ConfigClose(fp);
}

/*****************
GetFile
*****************/
Config_Stat GetFile(char* _config, char* _file)
{
	File* fp;
	
	fp = ConfigOpen(_config);
	
	if(fp == NULL)
	{
		return CONFIG_INVALID_FILE;
	}
	/*get the file name from the file and send it to the string*/
	ConfigClose(fp);
}
