#include "config.h"




/*****************
ConfigOpen
*****************/
static FILE* ConfigOpen(char* _config)
{
	return fopen(_config, "a");
}

/*****************
ConfigClose
*****************/
static int ConfigClose(FILE* _fp)
{
	return fclose(_fp);
}



/*****************
GetLevel
*****************/
Config_Stat GetLevel(char* _config, LogLevels* _level)
{
	FILE* fp;
	

	fp = ConfigOpen(_config);
	
	if(fp == NULL)
	{
		return CONFIG_INVALID_FILE;
	}
	/*level*/
	for(i = 0 ; i < 3 ; ++i)
    {
        fscanf(fp, "%s", &str);
        printf("%s\n", str);
    }
	

	ConfigClose(fp);
}


