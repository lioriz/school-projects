#include <stdio.h> /*printf, NULL*/
#include <stdlib.h> /*malloc*/
#include <string.h> /*strcpy*/

#include "log.h"

struct Logger
{
	char* m_config;
	char* m_logFile;
	LogLevels m_level;
}

/*****************
LogerInit
*****************/
Logger* LogerInit(char* _str);

/*****************
LogPrint
*****************/
void LogPrint(const char* _module, const char* _log_level, const char* _str, const char* _date, const char* _time, pid_t _pid, pthread_t _pthread,  const char* _func, const char* _file, const int _line);

/*****************
LogClose
*****************/
void LogClose(Logger* _log);
