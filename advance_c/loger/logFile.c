#include "logFile.h"
#include <unistd.h>/*getpid*/
#include <pthread.h>/* pthread*/

/*****************
File_Open
*****************/
FILE* File_Open(char* _file)
{
    return fopen(_file, "a");
}
/*****************
File_Close
*****************/
int File_Close(void)
{
    extern Logger* logger_g;

    return fclose(logger_g->m_logFile);
}

/*****************
File_write
*****************/
int File_write(const char* _module, LogLevels _logLevel, const char* _str, const char* _func, const char* _sourceFile, const int _line)
{
    extern Logger* logger_g;
    char logLevel[] = {'T','D','I','W','E','C','S','F','N'};

    printf("%s %s %d %ld %c %s %s@%s:%d %s\n", __DATE__, __TIME__, getpid(), pthread_self(), logLevel[_logLevel], _module, _func, _sourceFile, _line, _str);

    return fprintf(logger_g->m_logFile, "%s %s %d %ld %c %s %s@%s:%d %s\n", __DATE__, __TIME__, getpid(), pthread_self(), logLevel[_logLevel], _module, _func, _sourceFile, _line, _str);
}
