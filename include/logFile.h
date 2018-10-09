#ifndef __LOG_FILE_H__
#define __LOG_FILE_H__

#include <stdio.h> /*FILE*/
#include "logger_ver.h"


typedef enum
{
	FILE_SUCCESS,
	FILE_UNINITIALIZE
} File_Stat;


FILE* File_Open(char* _file);
int File_Close(void);
int File_write(const char* _module, LogLevels _logLevel, const char* _str, const char* _func, const char* _sourceFile, const int _line);


#endif /*__LOG_FILE_H__*/
