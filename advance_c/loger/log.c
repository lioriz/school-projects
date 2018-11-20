#include <stdio.h> /*printf, NULL*/
#include <unistd.h>/*getpid*/
#include <pthread.h>/* pthread*/
#include <stdarg.h> /*va_list*/

#include "log.h"
#include "loggerTimeString.h"/*GetTime*/

#define MAGIC 0Xdeadbeaf
#define UNMAGIC 0Xfeadbeaf

#define MAXWORD 100
#define MAXLINE 1000

#define is_invalid(L) ((L).m_logFile == NULL) || ((L).m_magic != MAGIC)

Logger g_logger = {UNMAGIC, NULL, NULL, LOG_NUM};

/*****************
LogerInit
*****************/
Log_Stat LogInit(char* _config)
{
	char file[MAXWORD] = {0};
	LogLevels level;

	if(_config == NULL)
	{
		return LOG_UNINITIALIZE;
	}	

	GetPrams(_config, &level, file);

	g_logger.m_logFile = File_Open(file);

	if(g_logger.m_logFile == NULL)
	{
		return LOG_FILE_ERROR;
	}

	g_logger.m_level = level;
	g_logger.m_magic = MAGIC;

	return LOG_SUCCESS;
}

/*****************
LogPrint
*****************/
void LogPrint(const char* _module, LogLevels _logLevel, const char* _func, const char* _sourceFile, const int _line, char* _format, ...)
{
	char 	logLevel[] = {'T','D','I','W','E','C','S','F','N'}, 
			logLine[MAXLINE], 
			lineTime[MAXWORD],
			userIn[MAXLINE];
	
	va_list args;
	va_start (args, _format);
	

  	vsprintf (userIn, _format, args);
	sprintf(logLine, "%s %d %ld %c %s %s@%s:%d %s\n\n", GetTime(lineTime), getpid(), pthread_self(), logLevel[_logLevel], _module, _func, _sourceFile, _line, userIn);

	File_write(logLine);

	va_end(args);
}

/*****************
LogClose
*****************/
void LogClose()
{
	if(is_invalid(g_logger))
	{
		fclose(g_logger.m_logFile);
		g_logger.m_logFile = NULL;
		g_logger.m_magic = UNMAGIC;
	}

}
