#include <stdio.h> /*printf, NULL*/
#include <stdlib.h> /*malloc*/
#include <string.h> /*strcpy*/

#include "log.h"

/*****************
LogerInit
*****************/
Logger* LogerInit(char* _str);

/*****************
LogPrint
*****************/
void LogPrint(const char* _module, LogLevels _logLevel, const char* _str, const char* _func, const char* _sourceFile, const int _line)
{
	char logLevel[] = {T,D,I,W,E,C,S,F,N};

	printf("%s %s %d %d %c %s %s@%s:%d %s", __DATE__, __TIME__, getpid(), pthread_self(), logLevel[_logLevel], _module, __func__, __FILE__, __LINE, _str);
}

/*****************
LogClose
*****************/
void LogClose(Logger* _log);
