#include <stdio.h> /*printf, NULL*/
#include <stdlib.h> /*malloc*/
#include <string.h> /*strcpy*/
#include <unistd.h>/*getpid*/
#include <pthread.h>/* pthread*/

#include "log.h"


Logger* logger_g;

/*****************
LogerInit
*****************/
Log_Stat LogerInit(char* _config)
{
	char* file;
	logLevel level;

	GetPrams(_config, level, file);
	

	return LOG_SUCCESS;
}

/*****************
LogPrint
*****************/
void LogPrint(const char* _module, LogLevels _logLevel, const char* _str, const char* _func, const char* _sourceFile, const int _line)
{
	char logLevel[] = {'T','D','I','W','E','C','S','F','N'};

	File_write(_module, _logLevel, _str, _func, _sourceFile, _line);

	printf("%s %s %d %ld %c %s %s@%s:%d %s\n", __DATE__, __TIME__, getpid(), pthread_self(), logLevel[_logLevel], _module, _func, _sourceFile, _line, _str);
}

/*****************
LogClose
*****************/
void LogClose(Logger* _log)
{

}
