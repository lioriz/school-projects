#include <stdio.h> /*printf, NULL*/
#include <stdlib.h> /*malloc*/
#include <string.h> /*strcpy*/
#include <unistd.h>/*getpid*/
#include <pthread.h>/* pthread*/

#include "log.h"

#define MAGIC 0Xdeadbeaf
#define UNMAGIC 0Xfeadbeaf

#define is_invalid(L) ((L) == NULL) || ((L)->m_magic != MAGIC)

Logger* logger_g;

/*****************
LogerInit
*****************/
Log_Stat LogInit(char* _config)
{
	char* file = NULL;
	LogLevels level;
	extern Logger* logger_g;

	logger_g = (Logger*)malloc(sizeof(Logger));

	if(logger_g == NULL)
	{
		return LOG_ALOCATION_ERROR;
	}

	GetPrams(_config, &level, file);

	logger_g->m_logFile = File_Open(file);

	if(logger_g->m_logFile == NULL)
	{
		return LOG_FILE_ERROR;
	}

	logger_g->m_level = level;
	logger_g->m_magic = MAGIC;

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
void LogClose()
{
	if(is_invalid(logger_g))
	{
		fclose(logger_g->m_logFile);
		logger_g->m_magic = UNMAGIC;
		free(logger_g);
		logger_g = NULL;	
	}

}
